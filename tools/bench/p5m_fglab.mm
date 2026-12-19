// P5M frame generation lab (offline, no console, no window).
//
// A 30 fps game streamed at 60: every second frame repeats the previous one.
// From a real 60 fps recording, keep the even frames as the "real" ones and
// predict each odd frame from the two real frames before it (extrapolation:
// no extra latency). Compare against the true odd frame (luma PSNR) and
// against simply repeating (what the PS5 sends).
//
//   p5m-fglab --input clip.h264 [--frames 300]
//
// Methods: repeat, vtflow (Apple optical flow, Neural Engine), vtflow+mask
// (prediction only where the two real frames differ, as on the Quest),
// block (own block matching at 1/4 size; the cheap GPU candidate) and block+mask.

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
}

#import <CoreVideo/CoreVideo.h>
#import <Foundation/Foundation.h>
#import <VideoToolbox/VideoToolbox.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

struct Luma {
	int w = 0, h = 0;
	std::vector<uint8_t> y;
	std::vector<uint8_t> uv; // NV12 interleaved, w x h/2
};

std::vector<Luma> decodeAll(const char *path, int max_frames)
{
	std::vector<Luma> out;
	AVFormatContext *fmt = nullptr;
	if (avformat_open_input(&fmt, path, nullptr, nullptr) < 0)
		return out;
	avformat_find_stream_info(fmt, nullptr);
	const int vs = av_find_best_stream(fmt, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
	const AVCodec *codec = avcodec_find_decoder(fmt->streams[vs]->codecpar->codec_id);
	AVCodecContext *ctx = avcodec_alloc_context3(codec);
	avcodec_parameters_to_context(ctx, fmt->streams[vs]->codecpar);
	avcodec_open2(ctx, codec, nullptr);
	AVPacket *pkt = av_packet_alloc();
	AVFrame *f = av_frame_alloc();
	auto take = [&]() {
		while (avcodec_receive_frame(ctx, f) == 0) {
			Luma l;
			l.w = f->width;
			l.h = f->height;
			l.y.resize(size_t(l.w) * l.h);
			l.uv.resize(size_t(l.w) * (l.h / 2));
			for (int r = 0; r < l.h; r++)
				std::memcpy(&l.y[size_t(r) * l.w], f->data[0] + r * f->linesize[0], size_t(l.w));
			for (int r = 0; r < l.h / 2; r++)
				for (int c = 0; c < l.w / 2; c++) {
					l.uv[size_t(r) * l.w + 2 * c] = f->data[1][r * f->linesize[1] + c];
					l.uv[size_t(r) * l.w + 2 * c + 1] = f->data[2][r * f->linesize[2] + c];
				}
			out.push_back(std::move(l));
		}
	};
	while (int(out.size()) < max_frames && av_read_frame(fmt, pkt) >= 0) {
		if (pkt->stream_index == vs && avcodec_send_packet(ctx, pkt) == 0)
			take();
		av_packet_unref(pkt);
	}
	avcodec_send_packet(ctx, nullptr);
	take();
	if (int(out.size()) > max_frames)
		out.resize(size_t(max_frames));
	av_frame_free(&f);
	av_packet_free(&pkt);
	avcodec_free_context(&ctx);
	avformat_close_input(&fmt);
	return out;
}

double psnr(const std::vector<uint8_t> &a, const std::vector<uint8_t> &b)
{
	double se = 0;
	for (size_t i = 0; i < a.size(); i++) {
		const double d = double(a[i]) - double(b[i]);
		se += d * d;
	}
	const double mse = se / double(a.size());
	return mse <= 1e-9 ? 99.0 : 10.0 * std::log10(255.0 * 255.0 / mse);
}

inline float bilinear(const uint8_t *img, int w, int h, float x, float y)
{
	x = std::clamp(x, 0.0f, float(w - 1));
	y = std::clamp(y, 0.0f, float(h - 1));
	const int x0 = int(x), y0 = int(y);
	const int x1 = std::min(x0 + 1, w - 1), y1 = std::min(y0 + 1, h - 1);
	const float fx = x - float(x0), fy = y - float(y0);
	const float a = img[y0 * w + x0] * (1 - fx) + img[y0 * w + x1] * fx;
	const float b = img[y1 * w + x0] * (1 - fx) + img[y1 * w + x1] * fx;
	return a * (1 - fy) + b * fy;
}

// Flow field at (fw x fh) in source pixels: pred(x) = real1(x + step * flow(x)).
struct Flow {
	int w = 0, h = 0;
	float scale = 1; // source pixels per flow cell
	std::vector<float> dx, dy;
};

std::vector<uint8_t> warp(const Luma &real1, const Flow &f, float step)
{
	std::vector<uint8_t> out(real1.y.size());
	for (int y = 0; y < real1.h; y++)
		for (int x = 0; x < real1.w; x++) {
			float vx, vy;
			if (getenv("P5M_FLOW_SMOOTH")) {
				const float gx = std::clamp((x + 0.5f) / f.scale - 0.5f, 0.0f, float(f.w - 1)), gy = std::clamp((y + 0.5f) / f.scale - 0.5f, 0.0f, float(f.h - 1));
				const int x0 = int(gx), y0 = int(gy), x1 = std::min(x0 + 1, f.w - 1), y1 = std::min(y0 + 1, f.h - 1);
				const float ax = gx - x0, ay = gy - y0;
				auto at = [&](const std::vector<float> &v, int xx, int yy) { return v[size_t(yy) * f.w + xx]; };
				vx = (at(f.dx, x0, y0) * (1 - ax) + at(f.dx, x1, y0) * ax) * (1 - ay) + (at(f.dx, x0, y1) * (1 - ax) + at(f.dx, x1, y1) * ax) * ay;
				vy = (at(f.dy, x0, y0) * (1 - ax) + at(f.dy, x1, y0) * ax) * (1 - ay) + (at(f.dy, x0, y1) * (1 - ax) + at(f.dy, x1, y1) * ax) * ay;
			} else {
				const int fx = std::min(f.w - 1, int(x / f.scale)), fy = std::min(f.h - 1, int(y / f.scale));
				const size_t i = size_t(fy) * f.w + fx;
				vx = f.dx[i]; vy = f.dy[i];
			}
			const float v = bilinear(real1.y.data(), real1.w, real1.h, x + step * vx, y + step * vy);
			out[size_t(y) * real1.w + x] = uint8_t(std::clamp(v + 0.5f, 0.0f, 255.0f));
		}
	return out;
}

// Quest rule: prediction only where the last two real frames differ
// (1/8 size, dilated ~32 px, soft edge).
std::vector<uint8_t> masked(const Luma &r0, const Luma &r1, const std::vector<uint8_t> &pred)
{
	const int s = 8, mw = r1.w / s, mh = r1.h / s;
	std::vector<float> m(size_t(mw) * mh), md(m.size());
	for (int by = 0; by < mh; by++)
		for (int bx = 0; bx < mw; bx++) {
			double d = 0;
			for (int y = 0; y < s; y++)
				for (int x = 0; x < s; x++) {
					const size_t i = size_t(by * s + y) * r1.w + bx * s + x;
					d += std::abs(int(r1.y[i]) - int(r0.y[i]));
				}
			m[size_t(by) * mw + bx] = float(d / (s * s) / 255.0);
		}
	const int r = 4; // 4 cells = 32 px
	for (int by = 0; by < mh; by++)
		for (int bx = 0; bx < mw; bx++) {
			float v = 0;
			for (int y = std::max(0, by - r); y <= std::min(mh - 1, by + r); y++)
				for (int x = std::max(0, bx - r); x <= std::min(mw - 1, bx + r); x++)
					v = std::max(v, m[size_t(y) * mw + x]);
			md[size_t(by) * mw + bx] = v;
		}
	std::vector<uint8_t> out(pred.size());
	for (int y = 0; y < r1.h; y++)
		for (int x = 0; x < r1.w; x++) {
			const float v = md[size_t(std::min(mh - 1, y / s)) * mw + std::min(mw - 1, x / s)];
			const float t = std::clamp((v - 0.03f) / 0.05f, 0.0f, 1.0f);
			const float k = t * t * (3 - 2 * t);
			const size_t i = size_t(y) * r1.w + x;
			out[i] = uint8_t(r1.y[i] * (1 - k) + pred[i] * k + 0.5f);
		}
	return out;
}

// Block matching on 1/4 size luma: for each 8x8 block of real1, where was it
// in real0? Motion real0 -> real1 is -offset; pred samples real1 at x - step*motion.
Flow blockFlow(const Luma &r0, const Luma &r1)
{
	static const int envB = getenv("P5M_BLK_B") ? atoi(getenv("P5M_BLK_B")) : 8;
	static const int envR = getenv("P5M_BLK_R") ? atoi(getenv("P5M_BLK_R")) : 8;
	const int q = 4, w = r1.w / q, h = r1.h / q, B = envB, R = envR;
	std::vector<uint8_t> a(size_t(w) * h), b(a.size());
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++) {
			int s0 = 0, s1 = 0;
			for (int yy = 0; yy < q; yy++)
				for (int xx = 0; xx < q; xx++) {
					s0 += r0.y[size_t(y * q + yy) * r0.w + x * q + xx];
					s1 += r1.y[size_t(y * q + yy) * r1.w + x * q + xx];
				}
			a[size_t(y) * w + x] = uint8_t(s0 / (q * q));
			b[size_t(y) * w + x] = uint8_t(s1 / (q * q));
		}
	Flow f;
	f.w = w / B;
	f.h = h / B;
	f.scale = float(q * B);
	f.dx.resize(size_t(f.w) * f.h);
	f.dy.resize(f.dx.size());
	for (int by = 0; by < f.h; by++)
		for (int bx = 0; bx < f.w; bx++) {
			int best = INT32_MAX, bdx = 0, bdy = 0;
			for (int dy = -R; dy <= R; dy++)
				for (int dx = -R; dx <= R; dx++) {
					int sad = 0;
					for (int y = 0; y < B; y++) {
						const int sy = std::clamp(by * B + y + dy, 0, h - 1);
						for (int x = 0; x < B; x++) {
							const int sx = std::clamp(bx * B + x + dx, 0, w - 1);
							sad += std::abs(int(b[size_t(by * B + y) * w + bx * B + x]) - int(a[size_t(sy) * w + sx]));
						}
					}
					sad += (std::abs(dx) + std::abs(dy)) * 2; // prefer small motion
					if (sad < best) { best = sad; bdx = dx; bdy = dy; }
				}
			// The block came from (+bdx,+bdy) in real0: it moves by -offset.
			// Sampling real1 at x + step*offset carries it on.
			f.dx[size_t(by) * f.w + bx] = float(bdx * q);
			f.dy[size_t(by) * f.w + bx] = float(bdy * q);
		}
	if (getenv("P5M_BLK_MEDIAN")) {
		Flow g = f;
		for (int by = 0; by < f.h; by++)
			for (int bx = 0; bx < f.w; bx++) {
				float xs[9], ys[9]; int n = 0;
				for (int y = std::max(0, by - 1); y <= std::min(f.h - 1, by + 1); y++)
					for (int x = std::max(0, bx - 1); x <= std::min(f.w - 1, bx + 1); x++) { xs[n] = f.dx[size_t(y) * f.w + x]; ys[n] = f.dy[size_t(y) * f.w + x]; n++; }
				std::nth_element(xs, xs + n / 2, xs + n); std::nth_element(ys, ys + n / 2, ys + n);
				g.dx[size_t(by) * f.w + bx] = xs[n / 2]; g.dy[size_t(by) * f.w + bx] = ys[n / 2];
			}
		return g;
	}
	return f;
}

CVPixelBufferRef makeBuffer(const Luma &l, NSDictionary *attrs)
{
	CVPixelBufferRef pb = nullptr;
	CVPixelBufferCreate(nullptr, size_t(l.w), size_t(l.h), kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange, (__bridge CFDictionaryRef)attrs, &pb);
	CVPixelBufferLockBaseAddress(pb, 0);
	auto *y = static_cast<uint8_t *>(CVPixelBufferGetBaseAddressOfPlane(pb, 0));
	const size_t ys = CVPixelBufferGetBytesPerRowOfPlane(pb, 0);
	for (int r = 0; r < l.h; r++)
		std::memcpy(y + size_t(r) * ys, &l.y[size_t(r) * l.w], size_t(l.w));
	auto *uv = static_cast<uint8_t *>(CVPixelBufferGetBaseAddressOfPlane(pb, 1));
	const size_t uvs = CVPixelBufferGetBytesPerRowOfPlane(pb, 1);
	for (int r = 0; r < l.h / 2; r++)
		std::memcpy(uv + size_t(r) * uvs, &l.uv[size_t(r) * l.w], size_t(l.w));
	CVPixelBufferUnlockBaseAddress(pb, 0);
	return pb;
}

Flow readFlow(CVPixelBufferRef pb, int src_w)
{
	Flow f;
	CVPixelBufferLockBaseAddress(pb, kCVPixelBufferLock_ReadOnly);
	f.w = int(CVPixelBufferGetWidth(pb));
	f.h = int(CVPixelBufferGetHeight(pb));
	f.scale = float(src_w) / float(f.w);
	f.dx.resize(size_t(f.w) * f.h);
	f.dy.resize(f.dx.size());
	const OSType fmt = CVPixelBufferGetPixelFormatType(pb);
	const auto *base = static_cast<const uint8_t *>(CVPixelBufferGetBaseAddress(pb));
	const size_t stride = CVPixelBufferGetBytesPerRow(pb);
	for (int y = 0; y < f.h; y++)
		for (int x = 0; x < f.w; x++) {
			float vx = 0, vy = 0;
			if (fmt == kCVPixelFormatType_TwoComponent16Half) {
				const auto *p = reinterpret_cast<const __fp16 *>(base + size_t(y) * stride) + 2 * x;
				vx = p[0]; vy = p[1];
			} else if (fmt == kCVPixelFormatType_TwoComponent32Float) {
				const auto *p = reinterpret_cast<const float *>(base + size_t(y) * stride) + 2 * x;
				vx = p[0]; vy = p[1];
			}
			// Vectors come in flow-buffer pixels unless P5M_VTFLOW_UNSCALED.
			const float k = getenv("P5M_VTFLOW_UNSCALED") ? 1.0f : f.scale;
			f.dx[size_t(y) * f.w + x] = vx * k;
			f.dy[size_t(y) * f.w + x] = vy * k;
		}
	CVPixelBufferUnlockBaseAddress(pb, kCVPixelBufferLock_ReadOnly);
	return f;
}

} // namespace

int main(int argc, char **argv)
{
	@autoreleasepool {
		const char *input = nullptr;
		int max_frames = 300;
		bool dedup = false; // keep only new pictures (a 30 fps game streamed at 60) and predict the next one a full step ahead
		for (int i = 1; i < argc; i++) {
			if (!std::strcmp(argv[i], "--input") && i + 1 < argc) input = argv[++i];
			else if (!std::strcmp(argv[i], "--frames") && i + 1 < argc) max_frames = std::atoi(argv[++i]);
			else if (!std::strcmp(argv[i], "--dedup")) dedup = true;
		}
		if (!input) {
			std::fprintf(stderr, "usage: p5m-fglab --input clip.h264 [--frames N]\n");
			return 2;
		}
		auto frames = decodeAll(input, max_frames);
		size_t repeats_dropped = 0;
		if (dedup) {
			// How far apart new pictures and repeats are (luma PSNR to the previous frame).
			unsigned hist[7] = {};
			for (size_t i = 1; i < frames.size(); i++) {
				const double v = psnr(frames[i - 1].y, frames[i].y);
				hist[v < 30 ? 0 : v < 35 ? 1 : v < 40 ? 2 : v < 42 ? 3 : v < 45 ? 4 : v < 50 ? 5 : 6]++;
			}
			std::fprintf(stderr, "p5m-fglab: PSNR to previous <30 %u, 30-35 %u, 35-40 %u, 40-42 %u, 42-45 %u, 45-50 %u, >=50 %u\n",
			             hist[0], hist[1], hist[2], hist[3], hist[4], hist[5], hist[6]);
			std::vector<Luma> kept;
			for (auto &f : frames) {
				static const double thr = getenv("P5M_REPEAT_DB") ? atof(getenv("P5M_REPEAT_DB")) : 32.0;
				if (!kept.empty() && psnr(kept.back().y, f.y) > thr) { repeats_dropped++; continue; }
				kept.push_back(std::move(f));
			}
			frames = std::move(kept);
		}
		if (frames.size() < 8) {
			std::fprintf(stderr, "p5m-fglab: decoded %zu frames\n", frames.size());
			return 1;
		}
		const int W = frames[0].w, H = frames[0].h;
		std::fprintf(stderr, "p5m-fglab: %zu frames %dx%d\n", frames.size(), W, H);

		VTFrameProcessor *proc = nil;
		VTOpticalFlowConfiguration *cfg = nil;
		if (@available(macOS 15.4, *)) {
			if (VTOpticalFlowConfiguration.supported) {
				cfg = [[VTOpticalFlowConfiguration alloc] initWithFrameWidth:W frameHeight:H
				                                       qualityPrioritization:VTOpticalFlowConfigurationQualityPrioritizationNormal
				                                                    revision:VTOpticalFlowConfiguration.defaultRevision];
				proc = [[VTFrameProcessor alloc] init];
				NSError *err = nil;
				if (!cfg || ![proc startSessionWithConfiguration:cfg error:&err]) {
					std::fprintf(stderr, "p5m-fglab: optical flow session failed: %s\n", err.localizedDescription.UTF8String);
					proc = nil;
				}
			}
		}
		if (!proc)
			std::fprintf(stderr, "p5m-fglab: VT optical flow unavailable\n");

		struct Acc { double sum = 0; int n = 0; double worst = 99; void add(double v) { sum += v; n++; worst = std::min(worst, v); } };
		Acc repeat, vt_fwd, vt_bwd, vt_mask, blk, blk_mask;
		std::vector<double> vt_ms, blk_ms;
		CVPixelBufferRef fwd = nullptr, bwd = nullptr;
		if (proc) {
			NSDictionary *dst = cfg.destinationPixelBufferAttributes;
			CVPixelBufferCreate(nullptr, size_t([dst[(id)kCVPixelBufferWidthKey] intValue] ?: W), size_t([dst[(id)kCVPixelBufferHeightKey] intValue] ?: H),
			                    OSType([dst[(id)kCVPixelBufferPixelFormatTypeKey] isKindOfClass:NSArray.class] ? [dst[(id)kCVPixelBufferPixelFormatTypeKey][0] unsignedIntValue] : [dst[(id)kCVPixelBufferPixelFormatTypeKey] unsignedIntValue]),
			                    (__bridge CFDictionaryRef)dst, &fwd);
			CVPixelBufferCreate(nullptr, CVPixelBufferGetWidth(fwd), CVPixelBufferGetHeight(fwd), CVPixelBufferGetPixelFormatType(fwd), (__bridge CFDictionaryRef)dst, &bwd);
			std::fprintf(stderr, "p5m-fglab: flow buffer %zux%zu format %.4s\n", CVPixelBufferGetWidth(fwd), CVPixelBufferGetHeight(fwd),
			             [&] { static char s[5]; OSType t = CVPixelBufferGetPixelFormatType(fwd); s[0] = char(t >> 24); s[1] = char(t >> 16); s[2] = char(t >> 8); s[3] = char(t); return s; }());
		}

		// Real frames: even indices. Predict odd i from (i-3, i-1), half a step on.
		// With --dedup every frame is new: predict i from (i-2, i-1), a full step on.
		const size_t first = dedup ? 2 : 3, stride = dedup ? 1 : 2;
		const float step = dedup ? 1.0f : 0.5f;
		for (size_t i = first; i < frames.size(); i += stride) {
			const Luma &r0 = frames[i - (dedup ? 2 : 3)], &r1 = frames[i - 1], &truth = frames[i];
			repeat.add(psnr(r1.y, truth.y));

			if (proc) {
				@autoreleasepool {
					CVPixelBufferRef p0 = makeBuffer(r0, cfg.sourcePixelBufferAttributes);
					CVPixelBufferRef p1 = makeBuffer(r1, cfg.sourcePixelBufferAttributes);
					VTFrameProcessorFrame *f0 = [[VTFrameProcessorFrame alloc] initWithBuffer:p0 presentationTimeStamp:CMTimeMake(int64_t(i - 3), 60)];
					VTFrameProcessorFrame *f1 = [[VTFrameProcessorFrame alloc] initWithBuffer:p1 presentationTimeStamp:CMTimeMake(int64_t(i - 1), 60)];
					VTFrameProcessorOpticalFlow *dst = [[VTFrameProcessorOpticalFlow alloc] initWithForwardFlow:fwd backwardFlow:bwd];
					VTOpticalFlowParameters *params = [[VTOpticalFlowParameters alloc] initWithSourceFrame:f0 nextFrame:f1
					                                                                        submissionMode:VTOpticalFlowParametersSubmissionModeSequential
					                                                                destinationOpticalFlow:dst];
					const auto t0 = std::chrono::steady_clock::now();
					NSError *err = nil;
					const BOOL ok = [proc processWithParameters:params error:&err];
					vt_ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
					if (ok) {
						// Forward flow lives on real0 (where each pixel goes in real1);
						// backward lives on real1 (where it came from in real0).
						// pred(x) = real1(x + 0.5 * backward(x)) carries the motion on.
						const Flow fb = readFlow(bwd, W);
						const auto pb = warp(r1, fb, step);
						vt_bwd.add(psnr(pb, truth.y));
						vt_mask.add(psnr(masked(r0, r1, pb), truth.y));
						const Flow ff = readFlow(fwd, W);
						vt_fwd.add(psnr(warp(r1, ff, -step), truth.y));
					} else if (vt_ms.size() < 3) {
						std::fprintf(stderr, "p5m-fglab: optical flow failed: %s\n", err.localizedDescription.UTF8String);
					}
					CVPixelBufferRelease(p0);
					CVPixelBufferRelease(p1);
				}
			}

			const auto t0 = std::chrono::steady_clock::now();
			const Flow bf = blockFlow(r0, r1);
			blk_ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
			const auto pblk = warp(r1, bf, step);
			blk.add(psnr(pblk, truth.y));
			blk_mask.add(psnr(masked(r0, r1, pblk), truth.y));
		}
		if (proc)
			[proc endSession];
		auto avg = [](const Acc &a) { return a.n ? a.sum / a.n : 0.0; };
		auto med = [](std::vector<double> v) { if (v.empty()) return 0.0; std::sort(v.begin(), v.end()); return v[v.size() / 2]; };
		std::fprintf(stderr, "p5m-fglab: repeats dropped %zu\n", repeats_dropped);
		std::printf("{\"frames\":%d,\"psnr_repeat\":%.2f,\"psnr_vtflow_bwd\":%.2f,\"psnr_vtflow_fwd\":%.2f,\"psnr_vtflow_mask\":%.2f,"
		            "\"psnr_block\":%.2f,\"psnr_block_mask\":%.2f,\"worst_repeat\":%.2f,\"worst_vtflow_mask\":%.2f,\"worst_block_mask\":%.2f,"
		            "\"vtflow_ms_median\":%.2f,\"block_cpu_ms_median\":%.2f}\n",
		            repeat.n, avg(repeat), avg(vt_bwd), avg(vt_fwd), avg(vt_mask), avg(blk), avg(blk_mask),
		            repeat.worst, vt_mask.worst, blk_mask.worst, med(vt_ms), med(blk_ms));
		if (fwd) CVPixelBufferRelease(fwd);
		if (bwd) CVPixelBufferRelease(bwd);
	}
	return 0;
}
