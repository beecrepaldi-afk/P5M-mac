// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include <chiaki/packetstats.h>
#include <chiaki/log.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

CHIAKI_EXPORT ChiakiErrorCode chiaki_packet_stats_init(ChiakiPacketStats *stats)
{
	ChiakiErrorCode err = chiaki_mutex_init(&stats->mutex, false);
	if(err != CHIAKI_ERR_SUCCESS)
		return err;
	err = chiaki_mutex_lock(&stats->mutex);
	assert(err == CHIAKI_ERR_SUCCESS);
	stats->gen_received = 0;
	stats->gen_lost = 0;
	stats->seq_min = 0;
	stats->seq_max = 0;
	stats->seq_received = 0;
	memset(stats->vseq_seen, 0, sizeof(stats->vseq_seen));
	// P5M_CC_LOSS=frames goes back to chiaki's per-frame count.
	const char *mode = getenv("P5M_CC_LOSS");
	stats->video_by_index = !(mode && !strcmp(mode, "frames"));
	stats->vseq_started = false;
	stats->vseq_min = stats->vseq_max = 0;
	stats->vseq_received = 0;
	err = chiaki_mutex_unlock(&stats->mutex);
	return err;
}

CHIAKI_EXPORT void chiaki_packet_stats_fini(ChiakiPacketStats *stats)
{
	chiaki_mutex_fini(&stats->mutex);
}

static void reset_stats(ChiakiPacketStats *stats)
{
	stats->gen_received = 0;
	stats->gen_lost = 0;
	stats->seq_min = stats->seq_max;
	stats->seq_received = 0;
	memset(stats->vseq_seen, 0, sizeof(stats->vseq_seen));
	stats->vseq_min = stats->vseq_max;
	stats->vseq_received = 0;
}

CHIAKI_EXPORT void chiaki_packet_stats_reset(ChiakiPacketStats *stats)
{
	chiaki_mutex_lock(&stats->mutex);
	reset_stats(stats);
	chiaki_mutex_unlock(&stats->mutex);
}

CHIAKI_EXPORT void chiaki_packet_stats_push_generation(ChiakiPacketStats *stats, uint64_t received, uint64_t lost)
{
	if(stats->video_by_index)
		return; // video is counted by packet index instead
	chiaki_mutex_lock(&stats->mutex);
	stats->gen_received += received;
	stats->gen_lost += lost;
	chiaki_mutex_unlock(&stats->mutex);
}

CHIAKI_EXPORT void chiaki_packet_stats_push_seq(ChiakiPacketStats *stats, ChiakiSeqNum16 seq_num)
{
	// P5M: under the mutex, now that the video thread pushes too.
	chiaki_mutex_lock(&stats->mutex);
	stats->seq_received++;
	if(chiaki_seq_num_16_gt(seq_num, stats->seq_max))
		stats->seq_max = seq_num;
	chiaki_mutex_unlock(&stats->mutex);
}

CHIAKI_EXPORT void chiaki_packet_stats_push_video_index(ChiakiPacketStats *stats, ChiakiSeqNum16 packet_index)
{
	if(!stats->video_by_index)
		return;
	chiaki_mutex_lock(&stats->mutex);
	if(!stats->vseq_started)
	{
		// Start just before the first packet, so it counts as received.
		stats->vseq_started = true;
		stats->vseq_min = stats->vseq_max = (ChiakiSeqNum16)(packet_index - 1);
	}
	// Only unique packets belonging to the open window can fill a gap.
	uint64_t *word = &stats->vseq_seen[packet_index >> 6];
	const uint64_t bit = UINT64_C(1) << (packet_index & 63);
	if(!chiaki_seq_num_16_gt(packet_index, stats->vseq_min) || (*word & bit))
	{
		chiaki_mutex_unlock(&stats->mutex);
		return;
	}
	*word |= bit;
	stats->vseq_received++;
	if(chiaki_seq_num_16_gt(packet_index, stats->vseq_max))
		stats->vseq_max = packet_index;
	chiaki_mutex_unlock(&stats->mutex);
}

CHIAKI_EXPORT void chiaki_packet_stats_get(ChiakiPacketStats *stats, bool reset, uint64_t *received, uint64_t *lost)
{
	chiaki_mutex_lock(&stats->mutex);

	// gen
	*received = stats->gen_received;
	*lost = stats->gen_lost;

	//CHIAKI_LOGD(NULL, "gen received: %llu, lost: %llu",
	//		(unsigned long long)stats->gen_received,
	//		(unsigned long long)stats->gen_lost);

	// seq
	// P5M: the sequence numbers are 16 bits; take the difference in 16 bits so a
	// wrap (audio frame index, every ~11 min) does not count as 2^64 lost packets.
	uint64_t seq_diff = (ChiakiSeqNum16)(stats->seq_max - stats->seq_min);
	uint64_t seq_lost = stats->seq_received >= seq_diff ? 0 : seq_diff - stats->seq_received;
	*received += stats->seq_received;
	*lost += seq_lost;
	if(stats->video_by_index)
	{
		uint64_t vdiff = (ChiakiSeqNum16)(stats->vseq_max - stats->vseq_min);
		*received += stats->vseq_received;
		*lost += stats->vseq_received >= vdiff ? 0 : vdiff - stats->vseq_received;
	}

	//CHIAKI_LOGD(NULL, "seq received: %llu, lost: %llu",
	//		(unsigned long long)stats->seq_received,
	//		(unsigned long long)seq_lost);

	if(reset)
		reset_stats(stats);
	chiaki_mutex_unlock(&stats->mutex);
}
