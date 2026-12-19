// P5M: live performance numbers for the on-screen stats.
//
// Every stage of the picture path (network, decoder, renderer) adds samples
// from its own thread; the interface takes a snapshot about once a second,
// which also starts the next window. Safe from any thread.

#ifndef CHIAKI_P5MLIVESTATS_H
#define CHIAKI_P5MLIVESTATS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
	P5M_LIVE_NET_SPAN = 0,      // first -> last packet of a frame (kernel time)
	P5M_LIVE_NET_INTERVAL,      // first packet of a frame -> first of the next
	P5M_LIVE_DECODE,            // decoder call
	P5M_LIVE_GPU,               // GPU time of one render
	P5M_LIVE_DECODED_TO_SCREEN, // picture handed to the renderer -> on the glass
	P5M_LIVE_SUBMIT_TO_SCREEN,  // present call -> on the glass
	P5M_LIVE_PRESENT_INTERVAL,  // one new picture on the glass -> the next
	P5M_LIVE_TIMING_COUNT
} P5MLiveTiming;

typedef enum
{
	P5M_LIVE_FRAMES_RECEIVED = 0, // complete frames from the network
	P5M_LIVE_FRAMES_DECODED,
	P5M_LIVE_FRAMES_SHOWN,        // presents that reached the screen with video
	P5M_LIVE_FRAMES_REPEATED,     // refreshes that showed the previous picture again (fixed-rate screens)
	P5M_LIVE_FRAMES_DROPPED,      // pictures the renderer skipped to win latency back
	P5M_LIVE_FRAMES_NOT_SHOWN,    // presents macOS never put on screen
	P5M_LIVE_FRAMES_LOST,         // frames the network lost (FEC could not cover)
	P5M_LIVE_FRAMES_GENERATED,    // repeated pictures replaced by a predicted one
	P5M_LIVE_COUNTER_COUNT
} P5MLiveCounter;

typedef struct
{
	unsigned n;
	double avg_ms;
	double max_ms;
	double stddev_ms;
} P5MLiveTimingStats;

typedef struct
{
	double seconds; // length of the window
	P5MLiveTimingStats timing[P5M_LIVE_TIMING_COUNT];
	unsigned counter[P5M_LIVE_COUNTER_COUNT];
	uint64_t video_bytes; // video payload received in the window
	// Last connection-quality report from the console (about every 200 ms).
	double console_target_mbps; // what its encoder aims at
	double rtt_ms;
	double rtt_max_ms; // in this window
} P5MLiveSnapshot;

void p5m_live_reset(void);
void p5m_live_timing(P5MLiveTiming which, uint64_t us);
void p5m_live_count(P5MLiveCounter which, unsigned n);
void p5m_live_bytes(uint64_t bytes);
void p5m_live_console_report(int32_t target_bps, double rtt_ms);

// Fills out and starts a new window.
void p5m_live_snapshot(P5MLiveSnapshot *out);

#ifdef __cplusplus
}
#endif

#endif // CHIAKI_P5MLIVESTATS_H
