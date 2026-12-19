#include <chiaki/packetstats.h>
#include <chiaki/p5mlivestats.h>
#include <assert.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>

static atomic_bool finished;
static void *producer(void *unused)
{
	(void)unused;
	for(unsigned i = 0; i < 100000; ++i)
		p5m_live_timing(P5M_LIVE_GPU, 1234);
	atomic_store(&finished, true);
	return NULL;
}

int main(void)
{
	ChiakiPacketStats stats;
	assert(chiaki_packet_stats_init(&stats) == CHIAKI_ERR_SUCCESS);
	stats.video_by_index = true;
	uint64_t received, lost;
	chiaki_packet_stats_push_video_index(&stats, 65534);
	chiaki_packet_stats_push_video_index(&stats, 65534);
	chiaki_packet_stats_push_video_index(&stats, 0);
	chiaki_packet_stats_get(&stats, false, &received, &lost);
	assert(received == 2 && lost == 1);
	chiaki_packet_stats_push_video_index(&stats, 65535);
	chiaki_packet_stats_get(&stats, true, &received, &lost);
	assert(received == 3 && !lost);
	chiaki_packet_stats_push_video_index(&stats, 65535);
	chiaki_packet_stats_push_video_index(&stats, 2);
	chiaki_packet_stats_get(&stats, true, &received, &lost);
	assert(received == 1 && lost == 1);
	chiaki_packet_stats_fini(&stats);

	P5MLiveSnapshot sample;
	p5m_live_console_report(50000000, 3.5);
	p5m_live_timing(P5M_LIVE_NET_INTERVAL, 16665);
	p5m_live_timing(P5M_LIVE_NET_INTERVAL, 16669);
	p5m_live_snapshot(&sample);
	assert(fabs(sample.timing[P5M_LIVE_NET_INTERVAL].stddev_ms - .002) < 1e-8);
	assert(sample.console_target_mbps == 50 && sample.rtt_ms == 3.5);
	p5m_live_reset();
	p5m_live_snapshot(&sample);
	assert(!sample.console_target_mbps && !sample.rtt_ms && !sample.rtt_max_ms);

	pthread_t worker;
	assert(!pthread_create(&worker, NULL, producer, NULL));
	unsigned total = 0;
	for(;;)
	{
		bool last = atomic_load(&finished);
		p5m_live_snapshot(&sample);
		P5MLiveTimingStats t = sample.timing[P5M_LIVE_GPU];
		if(t.n)
			assert(t.avg_ms == 1.234 && t.max_ms == 1.234 && t.stddev_ms == 0);
		total += t.n;
		if(last) break;
	}
	assert(!pthread_join(worker, NULL));
	assert(total == 100000);
}
