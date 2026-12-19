// p5m-fgcheck: runs the app's frame generation kernels (taken from
// gui/src/metalrenderer.mm) on a real 60 fps clip with every other picture
// dropped, the way the PS5 streams a 30 fps game, and scores each predicted
// picture against the one that was dropped (PSNR of luma).
//
//   p5m-fgcheck --input clip.hevc [--frames 300] [--shader gui/src/metalrenderer.mm]
//               [--alpha 0.5] [--range 8] [--bad 0.10] [--bias 0.03]
//
// Prints: repeat (showing the previous picture again), predicted, and the
// GPU time of the motion pass.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
}
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

static const char *kWarp = R"METAL(
kernel void fg_check_warp(texture2d<float, access::sample> y [[texture(0)]],
                          texture2d<float, access::sample> mv [[texture(1)]],
                          texture2d<float, access::write> out [[texture(2)]],
                          constant float4 &g [[buffer(0)]],
                          uint2 gid [[thread_position_in_grid]])
{
	if (gid.x >= out.get_width() || gid.y >= out.get_height())
		return;
	constexpr sampler s(filter::linear, address::clamp_to_edge);
	float2 uv = (float2(gid) + 0.5) / float2(out.get_width(), out.get_height());
	float4 m = mv.sample(s, uv);
	float2 v = m.xy * (g.w > 0.5 ? 1.0 : smoothstep(0.03, 0.08, m.z));
	out.write(y.sample(s, uv - v * g.xy * g.z), gid);
}
)METAL";

static double psnr(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b)
{
	double se = 0;
	for (size_t i = 0; i < a.size(); i++) {
		const double d = double(a[i]) - double(b[i]);
		se += d * d;
	}
	const double mse = se / double(a.size());
	return mse <= 1e-9 ? 99.0 : 10.0 * std::log10(255.0 * 255.0 / mse);
}

int main(int argc, char **argv)
{
	@autoreleasepool {
		std::string input, shader = "gui/src/metalrenderer.mm";
		int frames = 300, range = 8;
		float alpha = 0.5f, bad = 0.10f, bias = 0.03f, subpx = 0, nomask = 0, dedup = 0;
		std::string dump;
		for (int i = 1; i < argc; i++) {
			std::string a = argv[i];
			auto next = [&]() { return i + 1 < argc ? argv[++i] : (char *)""; };
			if (a == "--input") input = next();
			else if (a == "--frames") frames = atoi(next());
			else if (a == "--shader") shader = next();
			else if (a == "--alpha") alpha = atof(next());
			else if (a == "--range") range = atoi(next());
			else if (a == "--bad") bad = atof(next());
			else if (a == "--bias") bias = atof(next());
			else if (a == "--subpixel") subpx = 1;
			else if (a == "--no-mask") nomask = 1;
			else if (a == "--dedup") dedup = atof(next());
			else if (a == "--dump") dump = next();
		}
		NSString *src = [NSString stringWithContentsOfFile:@(shader.c_str()) encoding:NSUTF8StringEncoding error:nil];
		NSRange b = [src rangeOfString:@"R\"METAL("], e = [src rangeOfString:@")METAL\""];
		if (!src || b.location == NSNotFound || e.location == NSNotFound) {
			fprintf(stderr, "shader source not found in %s\n", shader.c_str());
			return 1;
		}
		NSString *lib_src = [[src substringWithRange:NSMakeRange(b.location + b.length, e.location - b.location - b.length)]
			stringByAppendingString:@(kWarp)];
		id<MTLDevice> dev = MTLCreateSystemDefaultDevice();
		NSError *err = nil;
		id<MTLLibrary> lib = [dev newLibraryWithSource:lib_src options:nil error:&err];
		if (!lib) {
			fprintf(stderr, "compile: %s\n", err.localizedDescription.UTF8String);
			return 1;
		}
		auto pso = [&](const char *n) { return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@(n)] error:nil]; };
		id<MTLComputePipelineState> down = pso("fg_down"), match = pso("fg_match"), median = pso("fg_median"), warp = pso("fg_check_warp");
		id<MTLCommandQueue> q = [dev newCommandQueue];

		AVFormatContext *fmt = nullptr;
		if (avformat_open_input(&fmt, input.c_str(), nullptr, nullptr) < 0 || avformat_find_stream_info(fmt, nullptr) < 0)
			return 1;
		const int si = av_find_best_stream(fmt, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
		const AVCodec *codec = avcodec_find_decoder(fmt->streams[si]->codecpar->codec_id);
		AVCodecContext *cc = avcodec_alloc_context3(codec);
		avcodec_parameters_to_context(cc, fmt->streams[si]->codecpar);
		avcodec_open2(cc, codec, nullptr);
		std::vector<std::vector<uint8_t>> ys;
		int W = 0, H = 0;
		AVPacket *pkt = av_packet_alloc();
		AVFrame *fr = av_frame_alloc();
		while ((int)ys.size() < frames && av_read_frame(fmt, pkt) >= 0) {
			if (pkt->stream_index == si && avcodec_send_packet(cc, pkt) >= 0) {
				while ((int)ys.size() < frames && avcodec_receive_frame(cc, fr) >= 0) {
					W = fr->width;
					H = fr->height;
					std::vector<uint8_t> y(size_t(W) * H);
					const int depth = av_pix_fmt_desc_get(AVPixelFormat(fr->format))->comp[0].depth;
					const bool hi = depth > 8;
					for (int r = 0; r < H; r++)
						for (int c = 0; c < W; c++)
							y[size_t(r) * W + c] = hi ? uint8_t(((const uint16_t *)(fr->data[0] + r * fr->linesize[0]))[c] >> (depth - 8))
							                          : fr->data[0][r * fr->linesize[0] + c];
					ys.push_back(std::move(y));
				}
			}
			av_packet_unref(pkt);
		}
		if (dedup > 0) {
			// Keep real pictures only (a 30 fps game streamed at 60): drop
			// those within `dedup` dB of the one before; then predict each
			// real picture a whole step ahead (alpha 1) instead of half.
			std::vector<std::vector<uint8_t>> real;
			for (auto &y : ys)
				if (real.empty() || psnr(real.back(), y) < dedup)
					real.push_back(std::move(y));
			std::vector<std::vector<uint8_t>> seq = std::move(real);
			ys.clear();
			// layout: even = real i, odd = real i+1, so k-2 -> k is one real step
			for (size_t i = 0; i + 1 < seq.size(); i++) {
				ys.push_back(seq[i]);
				ys.push_back(seq[i + 1]);
			}
			alpha = 1.0f;
		}
		printf("decoded %zu pictures %dx%d\n", ys.size(), W, H);
		auto tex = [&](MTLPixelFormat f, int w, int h, bool shared) {
			MTLTextureDescriptor *d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:f width:w height:h mipmapped:NO];
			d.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
			d.storageMode = shared ? MTLStorageModeShared : MTLStorageModePrivate;
			return [dev newTextureWithDescriptor:d];
		};
		const int qw = std::max(8, (W + 3) / 4), qh = std::max(8, (H + 3) / 4), bw = (qw + 7) / 8, bh = (qh + 7) / 8;
		auto upload = [&](const std::vector<uint8_t> &y) {
			id<MTLTexture> t = tex(MTLPixelFormatR8Unorm, W, H, true);
			[t replaceRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0 withBytes:y.data() bytesPerRow:W];
			return t;
		};
		double sum_rep = 0, sum_gen = 0, worst_gen = 99, worst_rep = 99, gpu_ms = 0;
		int n = 0, better = 0;
		double best_gain = 0;
		std::vector<uint8_t> best_rep, best_pred, best_truth;
		struct { int range; float still_bias; float bad_match; float pad; } mp = { range, bias, bad, subpx };
		// Real pictures 0, 2, 4...; predict k+1 from the motion k-2 -> k.
		for (size_t k = 2; k + 1 < ys.size(); k += 2) {
			id<MTLTexture> yc = upload(ys[k]), yp = upload(ys[k - 2]);
			id<MTLTexture> lc = tex(MTLPixelFormatR16Float, qw, qh, false), lp = tex(MTLPixelFormatR16Float, qw, qh, false);
			id<MTLTexture> raw = tex(MTLPixelFormatRGBA16Float, bw, bh, false), mv = tex(MTLPixelFormatRGBA16Float, bw, bh, false);
			id<MTLTexture> out = tex(MTLPixelFormatR8Unorm, W, H, true);
			id<MTLCommandBuffer> cmd = [q commandBuffer];
			id<MTLComputeCommandEncoder> ce = [cmd computeCommandEncoder];
			[ce setComputePipelineState:down];
			[ce setTexture:yp atIndex:0];
			[ce setTexture:lp atIndex:1];
			[ce dispatchThreads:MTLSizeMake(qw, qh, 1) threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
			[ce setTexture:yc atIndex:0];
			[ce setTexture:lc atIndex:1];
			[ce dispatchThreads:MTLSizeMake(qw, qh, 1) threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
			[ce setComputePipelineState:match];
			[ce setTexture:lc atIndex:0];
			[ce setTexture:lp atIndex:1];
			[ce setTexture:raw atIndex:2];
			[ce setBytes:&mp length:sizeof(mp) atIndex:0];
			[ce dispatchThreads:MTLSizeMake(bw, bh, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
			[ce setComputePipelineState:median];
			[ce setTexture:raw atIndex:0];
			[ce setTexture:mv atIndex:1];
			[ce dispatchThreads:MTLSizeMake(bw, bh, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
			[ce endEncoding];
			[cmd commit];
			[cmd waitUntilCompleted];
			gpu_ms += (cmd.GPUEndTime - cmd.GPUStartTime) * 1000.0;
			cmd = [q commandBuffer];
			ce = [cmd computeCommandEncoder];
			const float g[4] = { 1.0f / qw, 1.0f / qh, alpha, nomask };
			[ce setComputePipelineState:warp];
			[ce setTexture:yc atIndex:0];
			[ce setTexture:mv atIndex:1];
			[ce setTexture:out atIndex:2];
			[ce setBytes:g length:sizeof(g) atIndex:0];
			[ce dispatchThreads:MTLSizeMake(W, H, 1) threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
			[ce endEncoding];
			[cmd commit];
			[cmd waitUntilCompleted];
			std::vector<uint8_t> pred(size_t(W) * H);
			[out getBytes:pred.data() bytesPerRow:W fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
			const double pr = psnr(ys[k], ys[k + 1]), pg = psnr(pred, ys[k + 1]);
			sum_rep += pr;
			sum_gen += pg;
			worst_rep = std::min(worst_rep, pr);
			worst_gen = std::min(worst_gen, pg);
			better += pg > pr;
			// --dump: keep the pair where prediction helped most (luma only).
			if (!dump.empty() && pg - pr > best_gain) {
				best_gain = pg - pr;
				best_rep = ys[k];
				best_pred = pred;
				best_truth = ys[k + 1];
			}
			n++;
		}
		if (!n)
			return 1;
		if (!dump.empty() && !best_pred.empty()) {
			auto pgm = [&](const char *name, const std::vector<uint8_t> &img) {
				FILE *f = fopen((dump + name).c_str(), "wb");
				if (!f) return;
				fprintf(f, "P5\n%d %d\n255\n", W, H);
				fwrite(img.data(), 1, img.size(), f);
				fclose(f);
			};
			pgm("-repeat.pgm", best_rep);
			pgm("-predicted.pgm", best_pred);
			pgm("-truth.pgm", best_truth);
			fprintf(stderr, "dumped the pair with +%.2f dB\n", best_gain);
		}
		printf("{\"pairs\":%d,\"psnr_repeat\":%.2f,\"psnr_predicted\":%.2f,\"worst_repeat\":%.2f,\"worst_predicted\":%.2f,"
		       "\"predicted_better_pct\":%.0f,\"motion_gpu_ms\":%.3f}\n",
		       n, sum_rep / n, sum_gen / n, worst_rep, worst_gen, better * 100.0 / n, gpu_ms / n);
	}
	return 0;
}
