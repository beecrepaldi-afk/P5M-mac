// p5m-srlab: Apple's low-latency super-resolution scaler (VideoToolbox,
// Neural Engine) against the app's Catmull-Rom enlarge, for 720p streams.
// Each 1080p picture of a clip is reduced to 1280x720 (box filter), enlarged
// back to 1920x1080 both ways, and scored against the original (luma PSNR).
//
//   p5m-srlab --input clip.hevc [--frames 60] [--step 10]
#import <CoreVideo/CoreVideo.h>
#import <Foundation/Foundation.h>
#import <VideoToolbox/VideoToolbox.h>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/pixdesc.h>
}
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

struct Plane { int w = 0, h = 0; std::vector<uint8_t> p; uint8_t at(int x, int y) const { return p[size_t(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)]; } };

static Plane resize_box(const Plane &s, int w, int h)
{
	Plane d{ w, h, std::vector<uint8_t>(size_t(w) * h) };
	const double fx = double(s.w) / w, fy = double(s.h) / h;
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++) {
			const int x0 = int(x * fx), x1 = std::max(x0 + 1, int((x + 1) * fx)), y0 = int(y * fy), y1 = std::max(y0 + 1, int((y + 1) * fy));
			int sum = 0, n = 0;
			for (int yy = y0; yy < y1; yy++)
				for (int xx = x0; xx < x1; xx++) { sum += s.at(xx, yy); n++; }
			d.p[size_t(y) * w + x] = uint8_t((sum + n / 2) / n);
		}
	return d;
}

static double cr(double t, double a, double b, double c, double d)
{
	return b + 0.5 * t * (c - a + t * (2 * a - 5 * b + 4 * c - d + t * (3 * (b - c) + d - a)));
}

static Plane resize_catmull(const Plane &s, int w, int h)
{
	Plane d{ w, h, std::vector<uint8_t>(size_t(w) * h) };
	for (int y = 0; y < h; y++) {
		const double sy = (y + 0.5) * s.h / h - 0.5;
		const int iy = int(std::floor(sy));
		const double ty = sy - iy;
		for (int x = 0; x < w; x++) {
			const double sx = (x + 0.5) * s.w / w - 0.5;
			const int ix = int(std::floor(sx));
			const double tx = sx - ix;
			double r[4];
			for (int k = 0; k < 4; k++)
				r[k] = cr(tx, s.at(ix - 1, iy - 1 + k), s.at(ix, iy - 1 + k), s.at(ix + 1, iy - 1 + k), s.at(ix + 2, iy - 1 + k));
			d.p[size_t(y) * w + x] = uint8_t(std::clamp(cr(ty, r[0], r[1], r[2], r[3]) + 0.5, 0.0, 255.0));
		}
	}
	return d;
}

static double psnr(const Plane &a, const Plane &b)
{
	double se = 0;
	for (size_t i = 0; i < a.p.size(); i++) { const double e = double(a.p[i]) - b.p[i]; se += e * e; }
	const double mse = se / a.p.size();
	return mse < 1e-9 ? 99 : 10 * std::log10(255.0 * 255.0 / mse);
}

int main(int argc, char **argv)
{
	@autoreleasepool {
		std::string input;
		int frames = 60, step = 10;
		for (int i = 1; i < argc; i++) {
			std::string a = argv[i];
			if (a == "--input" && i + 1 < argc) input = argv[++i];
			else if (a == "--frames" && i + 1 < argc) frames = atoi(argv[++i]);
			else if (a == "--step" && i + 1 < argc) step = atoi(argv[++i]);
		}
		const int SW = 1280, SH = 720, DW = 1920, DH = 1080;
		VTLowLatencySuperResolutionScalerConfiguration *cfg =
			[[VTLowLatencySuperResolutionScalerConfiguration alloc] initWithFrameWidth:SW frameHeight:SH scaleFactor:1.5f];
		VTFrameProcessor *proc = [[VTFrameProcessor alloc] init];
		NSError *err = nil;
		if (![proc startSessionWithConfiguration:cfg error:&err]) {
			fprintf(stderr, "session: %s\n", err.localizedDescription.UTF8String);
			return 1;
		}
		printf("source formats:");
		for (NSNumber *n in cfg.frameSupportedPixelFormats) {
			const uint32_t f = n.unsignedIntValue;
			printf(" %c%c%c%c", f >> 24, (f >> 16) & 255, (f >> 8) & 255, f & 255);
		}
		printf("\n");
		NSMutableDictionary *sa = [cfg.sourcePixelBufferAttributes mutableCopy];
		sa[(id)kCVPixelBufferWidthKey] = @(SW);
		sa[(id)kCVPixelBufferHeightKey] = @(SH);
		sa[(id)kCVPixelBufferPixelFormatTypeKey] = @(kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange);
		NSMutableDictionary *da = [cfg.destinationPixelBufferAttributes mutableCopy];
		da[(id)kCVPixelBufferWidthKey] = @(DW);
		da[(id)kCVPixelBufferHeightKey] = @(DH);
		da[(id)kCVPixelBufferPixelFormatTypeKey] = @(kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange);

		AVFormatContext *fmt = nullptr;
		if (avformat_open_input(&fmt, input.c_str(), nullptr, nullptr) < 0 || avformat_find_stream_info(fmt, nullptr) < 0)
			return 1;
		const int si = av_find_best_stream(fmt, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
		const AVCodec *codec = avcodec_find_decoder(fmt->streams[si]->codecpar->codec_id);
		AVCodecContext *cc = avcodec_alloc_context3(codec);
		avcodec_parameters_to_context(cc, fmt->streams[si]->codecpar);
		avcodec_open2(cc, codec, nullptr);
		AVPacket *pkt = av_packet_alloc();
		AVFrame *fr = av_frame_alloc();
		int seen = 0, done = 0;
		double sum_cr = 0, sum_sr = 0, sum_ms = 0, max_ms = 0;
		std::vector<double> ms;
		while (done < frames && av_read_frame(fmt, pkt) >= 0) {
			if (pkt->stream_index == si && avcodec_send_packet(cc, pkt) >= 0) {
				while (done < frames && avcodec_receive_frame(cc, fr) >= 0) {
					if (seen++ % step)
						continue;
					const int depth = av_pix_fmt_desc_get(AVPixelFormat(fr->format))->comp[0].depth;
					auto plane = [&](int i, int w, int h) {
						Plane p{ w, h, std::vector<uint8_t>(size_t(w) * h) };
						for (int y = 0; y < h; y++)
							for (int x = 0; x < w; x++)
								p.p[size_t(y) * w + x] = depth > 8 ? uint8_t(((const uint16_t *)(fr->data[i] + y * fr->linesize[i]))[x] >> (depth - 8))
								                                   : fr->data[i][y * fr->linesize[i] + x];
						return p;
					};
					if (fr->width != DW || fr->height != DH)
						continue;
					const Plane Y = plane(0, DW, DH), U = plane(1, DW / 2, DH / 2), V = plane(2, DW / 2, DH / 2);
					const Plane y720 = resize_box(Y, SW, SH), u720 = resize_box(U, SW / 2, SH / 2), v720 = resize_box(V, SW / 2, SH / 2);
					CVPixelBufferRef src = nullptr, dst = nullptr;
					CVPixelBufferCreate(nullptr, SW, SH, kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange, (__bridge CFDictionaryRef)sa, &src);
					CVPixelBufferCreate(nullptr, DW, DH, kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange, (__bridge CFDictionaryRef)da, &dst);
					CVPixelBufferLockBaseAddress(src, 0);
					uint8_t *py = (uint8_t *)CVPixelBufferGetBaseAddressOfPlane(src, 0), *pc = (uint8_t *)CVPixelBufferGetBaseAddressOfPlane(src, 1);
					const size_t sy = CVPixelBufferGetBytesPerRowOfPlane(src, 0), sc = CVPixelBufferGetBytesPerRowOfPlane(src, 1);
					for (int y = 0; y < SH; y++)
						memcpy(py + y * sy, &y720.p[size_t(y) * SW], SW);
					for (int y = 0; y < SH / 2; y++)
						for (int x = 0; x < SW / 2; x++) {
							pc[y * sc + 2 * x] = u720.p[size_t(y) * (SW / 2) + x];
							pc[y * sc + 2 * x + 1] = v720.p[size_t(y) * (SW / 2) + x];
						}
					CVPixelBufferUnlockBaseAddress(src, 0);
					VTFrameProcessorFrame *sf = [[VTFrameProcessorFrame alloc] initWithBuffer:src presentationTimeStamp:CMTimeMake(done, 60)];
					VTFrameProcessorFrame *df = [[VTFrameProcessorFrame alloc] initWithBuffer:dst presentationTimeStamp:CMTimeMake(done, 60)];
					VTLowLatencySuperResolutionScalerParameters *par =
						[[VTLowLatencySuperResolutionScalerParameters alloc] initWithSourceFrame:sf destinationFrame:df];
					const auto t0 = std::chrono::steady_clock::now();
					if (![proc processWithParameters:par error:&err]) {
						fprintf(stderr, "process: %s\n", err.localizedDescription.UTF8String);
						return 1;
					}
					const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
					CVPixelBufferLockBaseAddress(dst, kCVPixelBufferLock_ReadOnly);
					Plane sr{ DW, DH, std::vector<uint8_t>(size_t(DW) * DH) };
					const uint8_t *oy = (const uint8_t *)CVPixelBufferGetBaseAddressOfPlane(dst, 0);
					const size_t so = CVPixelBufferGetBytesPerRowOfPlane(dst, 0);
					for (int y = 0; y < DH; y++)
						memcpy(&sr.p[size_t(y) * DW], oy + y * so, DW);
					CVPixelBufferUnlockBaseAddress(dst, kCVPixelBufferLock_ReadOnly);
					CVPixelBufferRelease(src);
					CVPixelBufferRelease(dst);
					const double pc_cr = psnr(resize_catmull(y720, DW, DH), Y), pc_sr = psnr(sr, Y);
					sum_cr += pc_cr;
					sum_sr += pc_sr;
					if (done > 2) { // the first calls warm the model up
						sum_ms += took;
						max_ms = std::max(max_ms, took);
						ms.push_back(took);
					}
					done++;
				}
			}
			av_packet_unref(pkt);
		}
		[proc endSession];
		if (!done)
			return 1;
		std::sort(ms.begin(), ms.end());
		printf("{\"pictures\":%d,\"psnr_catmull\":%.2f,\"psnr_superres\":%.2f,\"sr_ms_avg\":%.2f,\"sr_ms_median\":%.2f,\"sr_ms_max\":%.2f}\n",
		       done, sum_cr / done, sum_sr / done, ms.empty() ? 0 : sum_ms / ms.size(), ms.empty() ? 0 : ms[ms.size() / 2], max_ms);
	}
	return 0;
}
