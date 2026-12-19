// P5M bench: plays a recorded PS5-like stream through the app's own decoder
// (VideoToolbox direct) and Metal renderer, on this Mac's screen, with no
// console and no network. Prints one line a second and a JSON summary.
//
//   p5m-bench --input clip.hevc [--seconds 30] [--mode smooth|low|lowest]
//             [--metalfx] [--fullscreen] [--jitter-ms 2.0] [--trace pacing_trace.csv]
//             [--dup30]
//
// --jitter-ms   adds Gaussian jitter to the 60 fps arrival clock (network).
// --trace       uses the arrival times of a real session (pacing_trace_*.csv).
// --dup30       a 30 fps game: every second frame repeats the previous one,
//               the way the PS5 streams it at 60.

#include "metalrenderer.h"

extern "C" {
#include <chiaki/ffmpegdecoder.h>
#include <chiaki/log.h>
#include <chiaki/p5mlivestats.h>
#include <chiaki/takion.h>
#include <chiaki/time.h>
#include <libavcodec/avcodec.h>
}

#import <AppKit/AppKit.h>
#include <mach/mach_time.h>
#include <pthread.h>

#include <QGuiApplication>
#include <QLoggingCategory>
#include <QScreen>
#include <QTimer>
#include <QWindow>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

Q_LOGGING_CATEGORY(chiakiGui, "chiaki.gui")

namespace {

struct Options {
	std::string input;
	std::string trace;
	std::string mode = "smooth";
	double seconds = 30;
	double jitter_ms = 0;
	bool metalfx = false;
	bool framegen = false;
	bool fullscreen = false;
	bool dup30 = false;
	bool quiet_log = true;
};

std::vector<std::vector<uint8_t>> splitAccessUnits(const std::string &path, AVCodecID codec)
{
	std::ifstream f(path, std::ios::binary);
	std::vector<uint8_t> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
	std::vector<std::vector<uint8_t>> units;
	AVCodecParserContext *parser = av_parser_init(codec);
	const AVCodec *dec = avcodec_find_decoder(codec);
	AVCodecContext *ctx = avcodec_alloc_context3(dec);
	const uint8_t *p = data.data();
	size_t left = data.size();
	while (true) {
		uint8_t *out = nullptr;
		int out_size = 0;
		const int used = av_parser_parse2(parser, ctx, &out, &out_size, left ? p : nullptr, int(left), AV_NOPTS_VALUE, AV_NOPTS_VALUE, 0);
		p += used;
		left -= size_t(used);
		if (out_size)
			units.emplace_back(out, out + out_size);
		if (!left && !out_size)
			break;
	}
	av_parser_close(parser);
	avcodec_free_context(&ctx);
	return units;
}

std::vector<double> traceIntervals(const std::string &path)
{
	std::ifstream f(path);
	std::string line;
	std::getline(f, line); // header
	std::vector<double> arrivals;
	while (std::getline(f, line)) {
		const double a = std::atof(line.c_str());
		if (a > 0)
			arrivals.push_back(a);
	}
	std::vector<double> out;
	for (size_t i = 1; i < arrivals.size(); i++) {
		const double d = arrivals[i] - arrivals[i - 1];
		if (d > 0 && d < 0.25)
			out.push_back(d);
	}
	return out;
}

void sleepUntil(uint64_t target_us)
{
	static mach_timebase_info_data_t tb = [] { mach_timebase_info_data_t t; mach_timebase_info(&t); return t; }();
	for (;;) {
		const uint64_t now = chiaki_time_now_monotonic_us();
		if (now >= target_us)
			return;
		const uint64_t wait_us = target_us - now;
		const uint64_t ticks = wait_us * 1000 * tb.denom / tb.numer;
		mach_wait_until(mach_absolute_time() + ticks);
	}
}

double median(std::vector<double> v)
{
	if (v.empty())
		return 0;
	std::sort(v.begin(), v.end());
	return v[v.size() / 2];
}

double pct(std::vector<double> v, double q)
{
	if (v.empty())
		return 0;
	std::sort(v.begin(), v.end());
	return v[std::min(v.size() - 1, size_t(q * v.size()))];
}

} // namespace

struct Bench {
	Options opt;
	QWindow *window = nullptr;
	std::unique_ptr<MetalRenderer> renderer;
	ChiakiLog log;
	ChiakiFfmpegDecoder decoder;
	std::atomic<bool> deferred { false };
	std::atomic<bool> render_queued { false };
	std::atomic<bool> stop { false };
	std::thread feeder;
	QTimer stats_timer;
	std::vector<P5MLiveSnapshot> windows;

	static void frameAvailable(ChiakiFfmpegDecoder *dec, void *user)
	{
		auto *b = static_cast<Bench *>(user);
		int32_t lost = 0;
		ChiakiFfmpegFrame f = chiaki_ffmpeg_decoder_pull_frame(dec, &lost);
		if (!f.frame)
			return;
		AVFrame *frame = f.frame;
		QMetaObject::invokeMethod(b->window, [b, frame]() {
			AVFrame *fr = frame;
			if (!b->renderer->setVideoFrame(fr))
				return;
			b->renderNow();
		}, Qt::QueuedConnection);
	}

	void renderNow()
	{
		// Same rule as QmlMainWindow::renderMetal: never queue behind a
		// present that is still waiting for the display.
		if (!renderer->presentSlotFree()) {
			deferred.store(true);
			if (renderer->presentSlotFree(false) && deferred.exchange(false))
				scheduleRender();
			return;
		}
		renderer->render(renderer->hasVideoFrame(), false, MetalRenderer::Fit::Normal, 1.0f);
	}

	void scheduleRender()
	{
		if (render_queued.exchange(true))
			return;
		QMetaObject::invokeMethod(window, [this]() {
			render_queued.store(false);
			renderNow();
		}, Qt::QueuedConnection);
	}

	bool start()
	{
		const bool hevc = opt.input.size() > 5 && opt.input.substr(opt.input.size() - 5) == ".hevc";
		auto units = splitAccessUnits(opt.input, hevc ? AV_CODEC_ID_HEVC : AV_CODEC_ID_H264);
		if (units.size() < 10) {
			std::fprintf(stderr, "p5m-bench: %s: only %zu frames\n", opt.input.c_str(), units.size());
			return false;
		}
		std::fprintf(stderr, "p5m-bench: %zu frames from %s\n", units.size(), opt.input.c_str());

		chiaki_log_init(&log, opt.quiet_log ? (CHIAKI_LOG_INFO | CHIAKI_LOG_WARNING | CHIAKI_LOG_ERROR) : CHIAKI_LOG_ALL, chiaki_log_cb_print, nullptr);
		if (chiaki_ffmpeg_decoder_init(&decoder, &log, hevc ? CHIAKI_CODEC_H265 : CHIAKI_CODEC_H264, 60, "videotoolbox", nullptr,
		                               &Bench::frameAvailable, this) != CHIAKI_ERR_SUCCESS) {
			std::fprintf(stderr, "p5m-bench: decoder init failed\n");
			return false;
		}

		window = new QWindow;
		window->setSurfaceType(QSurface::MetalSurface);
		window->setTitle(QStringLiteral("P5M bench"));
		window->resize(1280, 720);
		if (opt.fullscreen)
			window->showFullScreen();
		else
			window->show();
		renderer = MetalRenderer::create(window);
		if (!renderer) {
			std::fprintf(stderr, "p5m-bench: Metal renderer failed\n");
			return false;
		}
		const int mode = opt.mode == "lowest" ? 2 : opt.mode == "low" ? 1 : 0;
		static const unsigned reorder[] = { 16000, 6000, 3000 };
		chiaki_takion_set_av_reorder_timeout_us(reorder[mode]);
		renderer->setVSync(mode == 0);
		renderer->setTearSteer(mode == 1);
		renderer->setMetalFx(opt.metalfx);
		renderer->setFrameGen(opt.framegen);
		renderer->setHoldLimit(30);
		renderer->setSourceFrameRate(60);
		renderer->setPresentedCallback([this]() {
			if (deferred.exchange(false))
				scheduleRender();
		});
		auto resize = [this]() {
			const QSize px = window->size() * window->devicePixelRatio();
			renderer->resize(px);
		};
		resize();
		QObject::connect(window, &QWindow::widthChanged, window, resize);
		QObject::connect(window, &QWindow::heightChanged, window, resize);

		std::vector<double> intervals;
		if (!opt.trace.empty())
			intervals = traceIntervals(opt.trace);

		feeder = std::thread([this, units = std::move(units), intervals]() mutable {
			pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
			std::mt19937 rng(1234);
			std::normal_distribution<double> jitter(0.0, opt.jitter_ms / 1000.0);
			// Warm up the decoder and the window for a second before measuring.
			const uint64_t t0 = chiaki_time_now_monotonic_us() + 300000;
			double clock = 0; // ideal 60 fps schedule (or the trace)
			size_t i = 0, k = 0;
			std::vector<uint8_t> prev;
			while (!stop.load()) {
				double send = clock;
				if (opt.jitter_ms > 0)
					send += std::clamp(jitter(rng), -0.008, 0.030);
				sleepUntil(t0 + uint64_t(std::max(0.0, send) * 1e6));
				auto &unit = units[i % units.size()];
				// A 30 fps game streamed at 60: the odd frames repeat the picture.
				// (Sent as the same frame again: the decoder shows it twice, as
				// the PS5's near-empty repeat frames do.)
				std::vector<uint8_t> buf = (opt.dup30 && (k & 1) && !prev.empty()) ? prev : unit;
				if (!(opt.dup30 && (k & 1)))
					prev = unit;
				chiaki_ffmpeg_decoder_video_sample_cb(buf.data(), buf.size(), 0, false, &decoder);
				if (!(opt.dup30 && (k & 1)))
					i++;
				k++;
				clock += intervals.empty() ? 1.0 / 60.0 : intervals[k % intervals.size()];
			}
		});

		p5m_live_snapshot(&windows.emplace_back()); // reset
		windows.clear();
		stats_timer.setInterval(1000);
		QObject::connect(&stats_timer, &QTimer::timeout, window, [this]() {
			P5MLiveSnapshot s;
			p5m_live_snapshot(&s);
			const auto &T = s.timing;
			std::fprintf(stderr,
				"[bench] in %3.0f shown %3.0f fps | decode %.2f/%.1f gpu %.2f/%.1f dec->screen %.1f/%.1f submit->screen %.1f | pace %.1f±%.2f max %.1f | rep %u drop %u notshown %u\n",
				s.counter[P5M_LIVE_FRAMES_DECODED] / s.seconds, s.counter[P5M_LIVE_FRAMES_SHOWN] / s.seconds,
				T[P5M_LIVE_DECODE].avg_ms, T[P5M_LIVE_DECODE].max_ms, T[P5M_LIVE_GPU].avg_ms, T[P5M_LIVE_GPU].max_ms,
				T[P5M_LIVE_DECODED_TO_SCREEN].avg_ms, T[P5M_LIVE_DECODED_TO_SCREEN].max_ms, T[P5M_LIVE_SUBMIT_TO_SCREEN].avg_ms,
				T[P5M_LIVE_PRESENT_INTERVAL].avg_ms, T[P5M_LIVE_PRESENT_INTERVAL].stddev_ms, T[P5M_LIVE_PRESENT_INTERVAL].max_ms,
				s.counter[P5M_LIVE_FRAMES_REPEATED], s.counter[P5M_LIVE_FRAMES_DROPPED], s.counter[P5M_LIVE_FRAMES_NOT_SHOWN]);
			windows.push_back(s);
		});
		stats_timer.start();
		QTimer::singleShot(int((opt.seconds + 1.3) * 1000), window, [this]() { finish(); });
		return true;
	}

	void finish()
	{
		stop.store(true);
		if (feeder.joinable())
			feeder.join();
		renderer->waitIdle();
		// The first two windows hold the start-up.
		std::vector<double> fps, dec, gpu, d2s, s2s, pace_sd, pace_max, rep, drop, nshown, d2s_max;
		for (size_t i = 2; i < windows.size(); i++) {
			const auto &s = windows[i];
			const auto &T = s.timing;
			fps.push_back(s.counter[P5M_LIVE_FRAMES_SHOWN] / s.seconds);
			dec.push_back(T[P5M_LIVE_DECODE].avg_ms);
			gpu.push_back(T[P5M_LIVE_GPU].avg_ms);
			d2s.push_back(T[P5M_LIVE_DECODED_TO_SCREEN].avg_ms);
			d2s_max.push_back(T[P5M_LIVE_DECODED_TO_SCREEN].max_ms);
			s2s.push_back(T[P5M_LIVE_SUBMIT_TO_SCREEN].avg_ms);
			pace_sd.push_back(T[P5M_LIVE_PRESENT_INTERVAL].stddev_ms);
			pace_max.push_back(T[P5M_LIVE_PRESENT_INTERVAL].max_ms);
			rep.push_back(s.counter[P5M_LIVE_FRAMES_REPEATED]);
			drop.push_back(s.counter[P5M_LIVE_FRAMES_DROPPED]);
			nshown.push_back(s.counter[P5M_LIVE_FRAMES_NOT_SHOWN]);
		}
		auto sum = [](const std::vector<double> &v) { double t = 0; for (double x : v) t += x; return t; };
		const double secs = double(fps.size());
		std::printf("{\"mode\":\"%s\",\"metalfx\":%s,\"fullscreen\":%s,\"jitter_ms\":%.1f,\"trace\":%s,\"dup30\":%s,\"seconds\":%.0f,"
		            "\"fps_shown_median\":%.1f,\"decode_ms\":%.2f,\"gpu_ms\":%.2f,\"decoded_to_screen_ms\":%.1f,\"decoded_to_screen_p95_of_max\":%.1f,"
		            "\"submit_to_screen_ms\":%.1f,\"pace_stddev_ms\":%.2f,\"pace_max_p95_ms\":%.1f,"
		            "\"repeats_per_10s\":%.1f,\"drops_per_10s\":%.1f,\"not_shown_per_10s\":%.1f}\n",
		            opt.mode.c_str(), opt.metalfx ? "true" : "false", opt.fullscreen ? "true" : "false", opt.jitter_ms,
		            opt.trace.empty() ? "false" : "true", opt.dup30 ? "true" : "false", secs,
		            median(fps), median(dec), median(gpu), median(d2s), pct(d2s_max, 0.95), median(s2s),
		            median(pace_sd), pct(pace_max, 0.95),
		            secs ? sum(rep) * 10 / secs : 0, secs ? sum(drop) * 10 / secs : 0, secs ? sum(nshown) * 10 / secs : 0);
		std::fflush(stdout);
		renderer.reset();
		chiaki_ffmpeg_decoder_fini(&decoder);
		QCoreApplication::exit(0);
	}
};

int main(int argc, char **argv)
{
	Options opt;
	for (int i = 1; i < argc; i++) {
		const std::string a = argv[i];
		auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : std::string(); };
		if (a == "--input") opt.input = next();
		else if (a == "--trace") opt.trace = next();
		else if (a == "--mode") opt.mode = next();
		else if (a == "--seconds") opt.seconds = std::atof(next().c_str());
		else if (a == "--jitter-ms") opt.jitter_ms = std::atof(next().c_str());
		else if (a == "--metalfx") opt.metalfx = true;
		else if (a == "--framegen") opt.framegen = true;
		else if (a == "--fullscreen") opt.fullscreen = true;
		else if (a == "--dup30") opt.dup30 = true;
		else if (a == "--verbose") opt.quiet_log = false;
		else { std::fprintf(stderr, "p5m-bench: unknown option %s\n", a.c_str()); return 2; }
	}
	if (opt.input.empty()) {
		std::fprintf(stderr, "usage: p5m-bench --input clip.hevc [--seconds N] [--mode smooth|low|lowest] [--metalfx] [--fullscreen] [--jitter-ms X] [--trace csv] [--dup30]\n");
		return 2;
	}
	if (opt.quiet_log)
		QLoggingCategory::setFilterRules(QStringLiteral("chiaki.gui.debug=false"));
	QGuiApplication app(argc, argv);
	Bench bench;
	bench.opt = opt;
	if (!bench.start())
		return 1;
	return app.exec();
}
