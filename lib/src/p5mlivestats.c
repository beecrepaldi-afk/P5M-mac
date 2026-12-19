#include <chiaki/p5mlivestats.h>
#include <chiaki/time.h>

#include <math.h>
#include <stdatomic.h>
#include <string.h>

typedef struct
{
	uint64_t n, max_us;
	double mean_us, m2;
} Timing;

// The snapshot must not split a sample between two windows. Only
// arithmetic and the copy/reset run inside this short critical section.
#ifdef _WIN32
#include <windows.h>
static SRWLOCK timing_lock = SRWLOCK_INIT;
#define LOCK() AcquireSRWLockExclusive(&timing_lock)
#define UNLOCK() ReleaseSRWLockExclusive(&timing_lock)
#else
#include <pthread.h>
static pthread_mutex_t timing_lock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() pthread_mutex_lock(&timing_lock)
#define UNLOCK() pthread_mutex_unlock(&timing_lock)
#endif

static Timing timings[P5M_LIVE_TIMING_COUNT];
static atomic_uint counters[P5M_LIVE_COUNTER_COUNT];
static atomic_uint_fast64_t video_bytes;
static atomic_uint_fast64_t window_start_us;
static int32_t console_target_bps;
static uint32_t rtt_us, rtt_max_us;

void p5m_live_timing(P5MLiveTiming which, uint64_t us)
{
	if((unsigned)which >= P5M_LIVE_TIMING_COUNT)
		return;
	LOCK();
	Timing *t = &timings[which];
	// Welford avoids cancellation and preserves sub-10 us jitter.
	double delta = (double)us - t->mean_us;
	t->mean_us += delta / ++t->n;
	t->m2 += delta * ((double)us - t->mean_us);
	if(us > t->max_us)
		t->max_us = us;
	UNLOCK();
}

void p5m_live_count(P5MLiveCounter which, unsigned n)
{
	if((unsigned)which < P5M_LIVE_COUNTER_COUNT && n)
		atomic_fetch_add_explicit(&counters[which], n, memory_order_relaxed);
}

void p5m_live_bytes(uint64_t bytes)
{
	atomic_fetch_add_explicit(&video_bytes, bytes, memory_order_relaxed);
}

void p5m_live_console_report(int32_t target_bps, double rtt_ms)
{
	LOCK();
	console_target_bps = target_bps;
	rtt_us = rtt_ms > 0 && rtt_ms < 4000 ? (uint32_t)(rtt_ms * 1000) : 0;
	if(rtt_us > rtt_max_us)
		rtt_max_us = rtt_us;
	UNLOCK();
}

void p5m_live_reset(void)
{
	LOCK();
	memset(timings, 0, sizeof(timings));
	console_target_bps = rtt_us = rtt_max_us = 0;
	for(int i = 0; i < P5M_LIVE_COUNTER_COUNT; i++)
		atomic_store(&counters[i], 0);
	atomic_store(&video_bytes, 0);
	atomic_store(&window_start_us, chiaki_time_now_monotonic_us());
	UNLOCK();
}

void p5m_live_snapshot(P5MLiveSnapshot *out)
{
	memset(out, 0, sizeof(*out));
	Timing sample[P5M_LIVE_TIMING_COUNT];
	LOCK();
	const uint64_t now = chiaki_time_now_monotonic_us();
	const uint64_t start = atomic_exchange(&window_start_us, now);
	out->seconds = start && now > start ? (now - start) / 1e6 : 0.0;
	memcpy(sample, timings, sizeof(sample));
	memset(timings, 0, sizeof(timings));
	out->console_target_mbps = console_target_bps / 1e6;
	out->rtt_ms = rtt_us / 1000.0;
	out->rtt_max_ms = rtt_max_us / 1000.0;
	rtt_max_us = 0;
	for(int i = 0; i < P5M_LIVE_COUNTER_COUNT; i++)
		out->counter[i] = atomic_exchange(&counters[i], 0);
	out->video_bytes = atomic_exchange(&video_bytes, 0);
	UNLOCK();
	for(int i = 0; i < P5M_LIVE_TIMING_COUNT; i++)
	{
		const Timing *t = &sample[i];
		if(!t->n)
			continue;
		P5MLiveTimingStats *s = &out->timing[i];
		s->n = (unsigned)t->n;
		s->avg_ms = t->mean_us / 1000.0;
		s->max_ms = t->max_us / 1000.0;
		s->stddev_ms = sqrt(fmax(0, t->m2 / t->n)) / 1000.0;
	}
}
