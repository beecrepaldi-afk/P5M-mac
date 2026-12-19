// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL


#include "chiaki/common.h"
#include <chiaki/streamconnection.h>
#include <chiaki/p5mlivestats.h>
#include <chiaki/session.h>
#include <chiaki/launchspec.h>
#include <chiaki/base64.h>
#include <chiaki/audio.h>
#include <chiaki/video.h>

#include <string.h>

void p5m_senkusha_stream_up(void); // session.c
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <assert.h>
#include <chiaki/time.h>

/*
 * P5M: o bitrate de verdade, no diario, a cada dez segundos.
 *
 * O console manda de tempos em tempos um relatorio de qualidade da conexao
 * com o bitrate que o codificador dele esta mirando, e o chiaki calcula o que
 * chegou; os dois so saiam no nivel verbose, desligado. Sem eles nao havia
 * como saber se um teto acima de 50 Mbps e aceito pelo console, nem quanto
 * ele de fato usa (dev.212). O maximo da sessao vai junto em cada linha,
 * porque a pergunta e "passou dos 50?" e a resposta tem de sobreviver a uma
 * janela calma no fim.
 *
 * Estaticas porque ha uma sessao por processo; zeradas quando a janela nasce
 * de uma sessao nova (stream_connection diferente).
 */
static void p5m_bitrate_janela(ChiakiStreamConnection *sc, int32_t alvo, double rtt, long long perda)
{
	static ChiakiStreamConnection *dono = NULL;
	static uint64_t inicio_ms = 0;
	static unsigned relatos = 0;
	static int32_t alvo_min = 0, alvo_max = 0, alvo_ultimo = 0, alvo_sessao = 0;
	static double medido_soma = 0.0, medido_max = 0.0, medido_sessao = 0.0, rtt_max = 0.0;
	static long long perda_max = 0;
	uint64_t agora = chiaki_time_now_monotonic_ms();
	if(dono != sc)
	{
		dono = sc;
		inicio_ms = agora;
		relatos = 0;
		alvo_sessao = 0;
		medido_sessao = 0.0;
		alvo_min = alvo_max = 0;
		medido_soma = medido_max = rtt_max = 0.0;
		perda_max = 0;
	}
	double medido = sc->measured_bitrate;
	if(relatos == 0 || alvo < alvo_min) alvo_min = alvo;
	if(relatos == 0 || alvo > alvo_max) alvo_max = alvo;
	if(alvo > alvo_sessao) alvo_sessao = alvo;
	if(medido > medido_max) medido_max = medido;
	if(medido > medido_sessao) medido_sessao = medido;
	sc->p5m_received_peak_mbps = medido_sessao;
	if(rtt > rtt_max) rtt_max = rtt;
	if(perda > perda_max) perda_max = perda;
	alvo_ultimo = alvo;
	medido_soma += medido;
	relatos++;
	if(agora - inicio_ms < 10000)
		return;
	CHIAKI_LOGE(sc->log, "P5M: bitrate 10s: asked %u kbps; console target %d..%d (last %d, session max %d); "
			"received %.1f Mbps avg, %.1f max (session max %.1f); %u reports, rtt max %.4f, loss max %lld",
			(unsigned)sc->session->connect_info.video_profile.bitrate,
			alvo_min, alvo_max, alvo_ultimo, alvo_sessao,
			medido_soma / relatos, medido_max, medido_sessao, relatos, rtt_max, perda_max);
	inicio_ms = agora;
	relatos = 0;
	alvo_min = alvo_max = 0;
	medido_soma = medido_max = rtt_max = 0.0;
	perda_max = 0;
}
#ifndef _WIN32
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#endif

#include <takion.pb.h>
#include <pb_encode.h>
#include <pb_decode.h>
#include <pb.h>

#include "utils.h"
#include "p5m_sonda.h"
#include "pb_utils.h"


#define STREAM_CONNECTION_PORT 9296

#define EXPECT_TIMEOUT_MS 5000
// P5M: the console answers the Takion version request in ~2 ms; without an answer, go on with 12 quickly.
#define P5M_VERSION_TIMEOUT_MS 1000

#define HEARTBEAT_INTERVAL_MS 1000


typedef enum {
	STATE_IDLE,
	STATE_TAKION_CONNECT,
	STATE_EXPECT_BANG,
	STATE_EXPECT_STREAMINFO,
	STATE_EXPECT_PROTOCOL_ACK // only used by the P5M_TAKION_PROBE diagnostic
} StreamConnectionState;

void chiaki_session_send_event(ChiakiSession *session, ChiakiEvent *event);

static void stream_connection_takion_cb(ChiakiTakionEvent *event, void *user);
static void stream_connection_takion_data(ChiakiStreamConnection *stream_connection, ChiakiTakionMessageDataType data_type, uint8_t *buf, size_t buf_size);
static void stream_connection_takion_data_protobuf(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static void stream_connection_takion_data_rumble(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
// P5M: campos do pad info a partir do byte do índice do jogador (buf[8] na
// v12+ com 0x19/0x1a bytes, buf[0] no formato antigo de 0x11/0x12). Leitura
// do app oficial 9.5.0: +0 índice (nibble baixo; o alto, da v16+, o app
// descarta), +1..3 RGB, +4 reset de movimento (só ==1), +5 correção de
// inclinação, +6 banda morta do giroscópio, +7..10 preset (não DualSense),
// +11 modo de vibração 1..5, +12 intensidade de vibração, +13 intensidade
// dos gatilhos, +14 brilho da barra (0/1/2), +16 haptics nativo. As posições
// +5, +6, +11, +14 e +16 vêm da ordem dos campos, não de leitura direta.
typedef struct
{
	bool led, player_index, motion_reset, haptic_intensity, trigger_intensity, brightness;
} P5MPadInfoChanges;

static void p5m_pad_info_fields(ChiakiStreamConnection *sc, const uint8_t *p, P5MPadInfoChanges *f)
{
	if(sc->haptic_intensity != p[12])
	{
		sc->haptic_intensity = p[12];
		f->haptic_intensity = true;
	}
	if(sc->trigger_intensity != p[13])
	{
		sc->trigger_intensity = p[13];
		f->trigger_intensity = true;
	}
	if(p[4] == 1)
		f->motion_reset = true;
	uint8_t index = p[0] & 0x0f;
	if(index != sc->player_index)
	{
		f->player_index = true;
		sc->player_index = index;
	}
	if(memcmp(p + 1, sc->led_state, 3) != 0)
	{
		f->led = true;
		memcpy(sc->led_state, p + 1, 3);
	}
	bool first = !sc->pad_extras_valid;
	if(first || sc->led_brightness != p[14])
	{
		f->brightness = first || p[14] != sc->led_brightness;
		sc->led_brightness = p[14];
	}
	if(first || sc->vibration_mode != p[11] || sc->native_haptics != p[16]
		|| sc->tilt_correction != p[5] || sc->gyro_deadband != p[6])
	{
		sc->vibration_mode = p[11];
		sc->native_haptics = p[16];
		sc->tilt_correction = p[5];
		sc->gyro_deadband = p[6];
		CHIAKI_LOGW(sc->log, "[pad-info] index byte %#x, vibration mode %u, native haptics %u, tilt correction %u, gyro deadband %u, light bar brightness %u",
			p[0], sc->vibration_mode, sc->native_haptics, sc->tilt_correction, sc->gyro_deadband, sc->led_brightness);
	}
	else if(f->brightness)
		CHIAKI_LOGW(sc->log, "[pad-info] light bar brightness %u", sc->led_brightness);
	sc->pad_extras_valid = true;
}

static void stream_connection_takion_data_pad_info(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static void stream_connection_takion_data_trigger_effects(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static ChiakiErrorCode stream_connection_send_big(ChiakiStreamConnection *stream_connection);
static ChiakiErrorCode stream_connection_send_controller_connection(ChiakiStreamConnection *stream_connection);
static ChiakiErrorCode stream_connection_enable_microphone(ChiakiStreamConnection *stream_connection);
static ChiakiErrorCode stream_connection_send_disconnect(ChiakiStreamConnection *stream_connection);
static void stream_connection_takion_data_idle(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static void stream_connection_takion_data_expect_bang(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static void stream_connection_takion_data_expect_streaminfo(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size);
static ChiakiErrorCode stream_connection_send_streaminfo_ack(ChiakiStreamConnection *stream_connection);
static void p5m_debug_probes(ChiakiStreamConnection *sc);
static void p5m_probe_ext_rtt(ChiakiStreamConnection *sc);
static void stream_connection_takion_av(ChiakiStreamConnection *stream_connection, ChiakiTakionAVPacket *packet);
static ChiakiErrorCode stream_connection_send_heartbeat(ChiakiStreamConnection *stream_connection);

CHIAKI_EXPORT ChiakiErrorCode chiaki_stream_connection_init(ChiakiStreamConnection *stream_connection, ChiakiSession *session, double packet_loss_max)
{
	p5m_live_reset();
	stream_connection->session = session;
	stream_connection->log = session->log;
	stream_connection->packet_loss_max = packet_loss_max;

	stream_connection->ecdh_secret = NULL;
	stream_connection->ecdh_secret_size = 0;
	stream_connection->ecdh_p521_active = false;
	stream_connection->gkcrypt_remote = NULL;
	stream_connection->gkcrypt_local = NULL;
	stream_connection->streaminfo_early_buf = NULL;
	stream_connection->streaminfo_early_buf_size = 0;
	// P5M: valores que o console nunca manda, para o primeiro pacote sempre
	// virar evento. Com zero, um console que manda zero nunca era ouvido, e a
	// dev.199 passou a sessao inteira sem cor e sem jogador.
	stream_connection->player_index = 0xff;
	memset(stream_connection->led_state, 0xff, sizeof(stream_connection->led_state));
	stream_connection->led_state[0] = 0x01;
	stream_connection->pad_extras_valid = false;
	stream_connection->led_brightness = 0xff;

	stream_connection->haptic_intensity = Strong;
	stream_connection->trigger_intensity = Strong;

	ChiakiErrorCode err = chiaki_mutex_init(&stream_connection->state_mutex, false);
	if(err != CHIAKI_ERR_SUCCESS)
		goto error;

	err = chiaki_cond_init(&stream_connection->state_cond);
	if(err != CHIAKI_ERR_SUCCESS)
		goto error_state_mutex;

	err = chiaki_packet_stats_init(&stream_connection->packet_stats);
	if(err != CHIAKI_ERR_SUCCESS)
		goto error_state_cond;

	stream_connection->video_receiver = NULL;
	stream_connection->audio_receiver = NULL;
	stream_connection->haptics_receiver = NULL;

	err = chiaki_mutex_init(&stream_connection->feedback_sender_mutex, false);
	if(err != CHIAKI_ERR_SUCCESS)
		goto error_packet_stats;

	stream_connection->state = STATE_IDLE;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	stream_connection->should_stop = false;
	stream_connection->remote_disconnected = false;
	stream_connection->p5m_video_paused = false;
	stream_connection->p5m_received_peak_mbps = 0.0;
	stream_connection->remote_disconnect_reason = NULL;

	return CHIAKI_ERR_SUCCESS;

error_packet_stats:
	chiaki_packet_stats_fini(&stream_connection->packet_stats);
error_state_cond:
	chiaki_cond_fini(&stream_connection->state_cond);
error_state_mutex:
	chiaki_mutex_fini(&stream_connection->state_mutex);
error:
	return err;
}

CHIAKI_EXPORT void chiaki_stream_connection_fini(ChiakiStreamConnection *stream_connection)
{
	free(stream_connection->remote_disconnect_reason);

	chiaki_gkcrypt_free(stream_connection->gkcrypt_remote);
	chiaki_gkcrypt_free(stream_connection->gkcrypt_local);

	free(stream_connection->ecdh_secret);
	if(stream_connection->ecdh_p521_active)
		chiaki_ecdh_fini(&stream_connection->ecdh_p521);
	if (stream_connection->congestion_control.thread.thread)
		chiaki_congestion_control_stop(&stream_connection->congestion_control);

	chiaki_packet_stats_fini(&stream_connection->packet_stats);

	chiaki_mutex_fini(&stream_connection->feedback_sender_mutex);

	chiaki_cond_fini(&stream_connection->state_cond);
	chiaki_mutex_fini(&stream_connection->state_mutex);
}

static bool state_finished_cond_check(void *user)
{
	ChiakiStreamConnection *stream_connection = user;
	return stream_connection->state_finished || stream_connection->should_stop || stream_connection->remote_disconnected;
}

// P5M: a espera do handshake do Takion acorda tambem com a falha dele. Com o
// predicado comum, um DISCONNECT no meio do handshake esperava o prazo inteiro
// e so entao desistia, sem dizer que a falha ja tinha vindo.
static bool p5m_takion_connect_cond_check(void *user)
{
	ChiakiStreamConnection *stream_connection = user;
	return state_finished_cond_check(user) || stream_connection->state_failed;
}

/*
 * P5M: sonda da versao do Takion (diagnostico, desligada por padrao).
 *
 * O app oficial pede ao console, antes do BIG, a lista de versoes do Takion
 * que sabe falar e usa a que vier no ack; o chiaki manda o BIG direto com a
 * 12. Com P5M_TAKION_PROBE=1 (ou "a-b" para outra faixa) a sessao faz so
 * esse pedido, anota a resposta no diario e sai sem stream, porque os
 * cabecalhos das versoes novas ainda nao sao entendidos aqui.
 */
static bool p5m_takion_probe_range(int *lo, int *hi)
{
	const char *env = getenv("P5M_TAKION_PROBE");
	if(!env || !*env || strcmp(env, "0") == 0)
		return false;
	int a = 12, b = 20;
	if(sscanf(env, "%d-%d", &a, &b) != 2 || a < 1 || b < a || b - a >= 32)
	{
		a = 12;
		b = 20;
	}
	if(lo)
		*lo = a;
	if(hi)
		*hi = b;
	return true;
}

typedef struct
{
	int32_t items[32];
	int num;
} P5MTakionVersions;

static bool p5m_encode_takion_versions(pb_ostream_t *ostream, const pb_field_t *field, void *const *arg)
{
	const P5MTakionVersions *versions = *arg;
	for(int i = 0; i < versions->num; i++)
		if(!pb_encode_tag_for_field(ostream, field) || !pb_encode_varint(ostream, versions->items[i]))
			return false;
	return true;
}

static struct
{
	bool got_ack;
	bool has_version;
	uint32_t version;
	int other_msgs;
	int last_other_type;
} p5m_probe;

// Called with state_mutex held, from the takion thread.
static void p5m_takion_probe_data(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));
	pb_istream_t stream = pb_istream_from_buffer(buf, buf_size);
	if(!pb_decode(&stream, tkproto_TakionMessage_fields, &msg))
	{
		CHIAKI_LOGE(stream_connection->log, "[takion-probe] could not decode a message (%zu bytes)", buf_size);
		return;
	}
	if(msg.type == tkproto_TakionMessage_PayloadType_TAKIONPROTOCOLREQUESTACK)
	{
		p5m_probe.got_ack = true;
		p5m_probe.has_version = msg.has_takion_protocol_request_ack && msg.takion_protocol_request_ack.has_takion_protocol_version;
		p5m_probe.version = msg.takion_protocol_request_ack.takion_protocol_version;
		stream_connection->state_finished = true;
		chiaki_cond_signal(&stream_connection->state_cond);
		return;
	}
	p5m_probe.other_msgs++;
	p5m_probe.last_other_type = msg.type;
	if(msg.type == tkproto_TakionMessage_PayloadType_DISCONNECT)
	{
		stream_connection->state_finished = true;
		chiaki_cond_signal(&stream_connection->state_cond);
	}
}

/*
 * Called with state_mutex held, after the takion connect and before the BIG.
 * Asks for the given versions; returns the one the console chose, 0 without an answer.
 */
static uint32_t p5m_takion_request_versions(ChiakiStreamConnection *stream_connection, const P5MTakionVersions *versions)
{
	int lo = versions->items[0], hi = versions->items[versions->num - 1];
	memset(&p5m_probe, 0, sizeof(p5m_probe));

	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));
	msg.type = tkproto_TakionMessage_PayloadType_TAKIONPROTOCOLREQUEST;
	msg.has_takion_protocol_request = true;
	msg.takion_protocol_request.supported_takion_versions.arg = (void *)versions;
	msg.takion_protocol_request.supported_takion_versions.funcs.encode = p5m_encode_takion_versions;

	uint8_t buf[160];
	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	if(!pb_encode(&stream, tkproto_TakionMessage_fields, &msg))
	{
		CHIAKI_LOGE(stream_connection->log, "[takion-probe] request encoding failed");
		return 0;
	}

	stream_connection->state = STATE_EXPECT_PROTOCOL_ACK;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	CHIAKI_LOGI(stream_connection->log, "[takion-probe] asking the console for Takion versions %d..%d (connected as %u)",
			lo, hi, (unsigned)stream_connection->takion.version);
	ChiakiErrorCode err = chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf, stream.bytes_written, NULL);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "[takion-probe] sending the request failed: %s", chiaki_error_string(err));
		return 0;
	}
	chiaki_cond_timedwait_pred(&stream_connection->state_cond, &stream_connection->state_mutex, P5M_VERSION_TIMEOUT_MS, state_finished_cond_check, stream_connection);

	if(p5m_probe.got_ack && p5m_probe.has_version)
		CHIAKI_LOGI(stream_connection->log, "[takion-probe] console chose Takion version %u", (unsigned)p5m_probe.version);
	else if(p5m_probe.got_ack)
		CHIAKI_LOGE(stream_connection->log, "[takion-probe] console answered without a version");
	else
		CHIAKI_LOGE(stream_connection->log, "[takion-probe] no answer in %d ms (%d other messages, last type %d, remote disconnected %d)",
				P5M_VERSION_TIMEOUT_MS, p5m_probe.other_msgs, p5m_probe.last_other_type, stream_connection->remote_disconnected ? 1 : 0);
	return p5m_probe.got_ack && p5m_probe.has_version ? p5m_probe.version : 0;
}

// P5M_TAKION_PROBE: ask for a range, log the answer, leave without streaming.
static void p5m_takion_probe_run(ChiakiStreamConnection *stream_connection)
{
	int lo = 12, hi = 20;
	p5m_takion_probe_range(&lo, &hi);
	P5MTakionVersions versions = { .num = 0 };
	for(int v = lo; v <= hi; v++)
		versions.items[versions.num++] = v;
	p5m_takion_request_versions(stream_connection, &versions);
	CHIAKI_LOGE(stream_connection->log, "[takion-probe] done, leaving the session without streaming");
}

/*
 * P5M: Takion v20, on by default since 08/10/2026 (P5M_TAKION_V20=0 goes back to 12).
 *
 * The official app negotiates the version on the stream connection before
 * the BIG; the console answers 20 when offered. This build speaks 12 and 20
 * (see mac/TAKION-V20.md), so it offers just those two and switches if the
 * console picks 20. Without an answer the stream goes on with 12, as before.
 */
static bool p5m_takion_v20_wanted(void)
{
	// P5M (Quest): sem variavel de ambiente no headset, quem desliga e o
	// interruptor do Diagnostico (SondasDeProtocolo, patch 0051).
	if(p5m_sonda("p5m_takion_v12") > 0)
		return false;
	const char *env = getenv("P5M_TAKION_V20");
	return !env || strcmp(env, "0") != 0;
}

// Called with state_mutex held, after the takion connect and before the BIG.
static void p5m_takion_v20_negotiate(ChiakiStreamConnection *stream_connection)
{
	P5MTakionVersions versions = { .items = { 12, 20 }, .num = 2 };
	uint32_t chosen = p5m_takion_request_versions(stream_connection, &versions);
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	if(chosen != 20)
	{
		CHIAKI_LOGE(stream_connection->log, "[takion-v20] console chose %u, staying on %u", (unsigned)chosen, (unsigned)stream_connection->takion.version);
		return;
	}
	// From Takion 13 on, the BIG/BANG key exchange runs on secp521r1.
	if(!stream_connection->ecdh_p521_active)
	{
		if(chiaki_ecdh_init_p521(&stream_connection->ecdh_p521) != CHIAKI_ERR_SUCCESS)
			CHIAKI_LOGE(stream_connection->log, "[takion-v20] failed to create the secp521r1 key, the BANG will fail");
		else
			stream_connection->ecdh_p521_active = true;
	}
	if(chiaki_takion_set_version(&stream_connection->takion, 20) == CHIAKI_ERR_SUCCESS)
		CHIAKI_LOGW(stream_connection->log, "[takion-v20] streaming with Takion version 20 (key exchange on secp521r1)");
}

CHIAKI_EXPORT ChiakiErrorCode chiaki_stream_connection_run(ChiakiStreamConnection *stream_connection, chiaki_socket_t *socket)
{
	ChiakiSession *session = stream_connection->session;
	ChiakiErrorCode err;

	ChiakiTakionConnectInfo takion_info;
	takion_info.log = stream_connection->log;
	takion_info.disable_audio_video = stream_connection->session->connect_info.disable_audio_video;
	takion_info.close_socket = true;
	if(!socket)
	{
		takion_info.sa_len = session->connect_info.host_addrinfo_selected->ai_addrlen;
		takion_info.sa = malloc(takion_info.sa_len);
		if(!takion_info.sa)
			return CHIAKI_ERR_MEMORY;
		memcpy(takion_info.sa, session->connect_info.host_addrinfo_selected->ai_addr, takion_info.sa_len);
		err = set_port(takion_info.sa, htons(STREAM_CONNECTION_PORT));
		assert(err == CHIAKI_ERR_SUCCESS);
	}
	takion_info.ip_dontfrag = session->dontfrag;

	takion_info.enable_crypt = true;
	takion_info.enable_dualsense = session->connect_info.enable_dualsense;
	takion_info.protocol_version = chiaki_target_is_ps5(session->target) ? 12 : 9;

	takion_info.cb = stream_connection_takion_cb;
	takion_info.cb_user = stream_connection;

	err = chiaki_mutex_lock(&stream_connection->state_mutex);
	assert(err == CHIAKI_ERR_SUCCESS);

#define CHECK_STOP(quit_label) do { \
	if(stream_connection->should_stop) \
	{ \
		goto quit_label; \
	} } while(0)

	stream_connection->audio_receiver = chiaki_audio_receiver_new(session, &stream_connection->packet_stats);
	if(!stream_connection->audio_receiver)
	{
		CHIAKI_LOGE(session->log, "StreamConnection failed to initialize Audio Receiver");
		if(!socket)
			free(takion_info.sa);
		chiaki_mutex_unlock(&stream_connection->state_mutex);
		return CHIAKI_ERR_UNKNOWN;
	}

	stream_connection->haptics_receiver = chiaki_audio_receiver_new(session, NULL);
	if(!stream_connection->haptics_receiver)
	{
		CHIAKI_LOGE(session->log, "StreamConnection failed to initialize Haptics Receiver");
		err = CHIAKI_ERR_UNKNOWN;
		chiaki_mutex_unlock(&stream_connection->state_mutex);
		goto err_audio_receiver;
	}

	stream_connection->video_receiver = chiaki_video_receiver_new(session, &stream_connection->packet_stats);
	if(!stream_connection->video_receiver)
	{
		CHIAKI_LOGE(session->log, "StreamConnection failed to initialize Video Receiver");
		err = CHIAKI_ERR_UNKNOWN;
		chiaki_mutex_unlock(&stream_connection->state_mutex);
		goto err_haptics_receiver;
	}

	stream_connection->state = STATE_TAKION_CONNECT;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	err = chiaki_takion_connect(&stream_connection->takion, &takion_info, socket);

	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(session->log, "StreamConnection connect failed");
		chiaki_mutex_unlock(&stream_connection->state_mutex);
		goto err_video_receiver;
	}

	err = chiaki_congestion_control_start(&stream_connection->congestion_control, &stream_connection->takion, &stream_connection->packet_stats, stream_connection->packet_loss_max);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(session->log, "StreamConnection failed to start Congestion Control");
		goto close_takion;
	}

	// P5M: tres tentativas de 1 s em cada passo do handshake (INIT e COOKIE)
	// mais a folga; o prazo comum de 5 s nao cobria nem a segunda tentativa.
	err = chiaki_cond_timedwait_pred(&stream_connection->state_cond, &stream_connection->state_mutex, 7500, p5m_takion_connect_cond_check, stream_connection);
	assert(err == CHIAKI_ERR_SUCCESS || err == CHIAKI_ERR_TIMEOUT);
	CHECK_STOP(close_takion);
	if(err == CHIAKI_ERR_SUCCESS && !stream_connection->state_finished)
	{
		CHIAKI_LOGE(session->log, "StreamConnection Takion connect failed: the handshake with the console did not complete");
		err = CHIAKI_ERR_UNKNOWN;
		goto err_congestion_control;
	}
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(session->log, "StreamConnection Takion connect failed: no answer from the console in 7.5 s");
		goto err_congestion_control;
	}

	if(p5m_takion_probe_range(NULL, NULL))
	{
		// Diagnostic only: ask which Takion versions the console accepts, then leave without streaming.
		p5m_takion_probe_run(stream_connection);
		err = CHIAKI_ERR_CANCELED;
		goto disconnect;
	}

	if(chiaki_target_is_ps5(session->target) && p5m_takion_v20_wanted())
		p5m_takion_v20_negotiate(stream_connection);
	else if(chiaki_target_is_ps5(session->target))
		CHIAKI_LOGW(session->log, "[takion-v20] turned off, streaming with Takion version 12");

	CHIAKI_LOGI(session->log, "StreamConnection sending big");

	stream_connection->state = STATE_EXPECT_BANG;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	err = stream_connection_send_big(stream_connection);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(session->log, "StreamConnection failed to send big");
		goto disconnect;
	}

	err = chiaki_cond_timedwait_pred(&stream_connection->state_cond, &stream_connection->state_mutex, EXPECT_TIMEOUT_MS, state_finished_cond_check, stream_connection);
	assert(err == CHIAKI_ERR_SUCCESS || err == CHIAKI_ERR_TIMEOUT);
	CHECK_STOP(disconnect);

	if(!stream_connection->state_finished)
	{
		if(err == CHIAKI_ERR_TIMEOUT)
			CHIAKI_LOGE(session->log, "StreamConnection bang receive timeout");

		CHIAKI_LOGE(session->log, "StreamConnection didn't receive bang or failed to handle it");
		err = CHIAKI_ERR_UNKNOWN;
		goto disconnect;
	}
	CHIAKI_LOGI(session->log, "StreamConnection successfully received bang");
	p5m_senkusha_stream_up(); // P5M: the network test led to a stream: worth reusing
	stream_connection->state = STATE_EXPECT_STREAMINFO;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;
	if(stream_connection->streaminfo_early_buf)
	{
		stream_connection_takion_data_expect_streaminfo(stream_connection, stream_connection->streaminfo_early_buf, stream_connection->streaminfo_early_buf_size);
		free(stream_connection->streaminfo_early_buf);
		stream_connection->streaminfo_early_buf = NULL;
	}
	if(!stream_connection->state_finished)
		err = chiaki_cond_timedwait_pred(&stream_connection->state_cond, &stream_connection->state_mutex, EXPECT_TIMEOUT_MS, state_finished_cond_check, stream_connection);
	assert(err == CHIAKI_ERR_SUCCESS || err == CHIAKI_ERR_TIMEOUT);
	CHECK_STOP(disconnect);

	if(!stream_connection->state_finished)
	{
		if(err == CHIAKI_ERR_TIMEOUT)
			CHIAKI_LOGE(session->log, "StreamConnection streaminfo receive timeout");

		CHIAKI_LOGE(session->log, "StreamConnection didn't receive streaminfo");
		err = CHIAKI_ERR_UNKNOWN;
		goto disconnect;
	}

	CHIAKI_LOGI(session->log, "StreamConnection successfully received streaminfo");

	err = chiaki_mutex_lock(&stream_connection->feedback_sender_mutex);
	assert(err == CHIAKI_ERR_SUCCESS);
	err = chiaki_feedback_sender_init(&stream_connection->feedback_sender, &stream_connection->takion);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		chiaki_mutex_unlock(&stream_connection->feedback_sender_mutex);
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to start Feedback Sender");
		goto disconnect;
	}
	stream_connection->feedback_sender_active = true;
	chiaki_feedback_sender_set_controller_state(&stream_connection->feedback_sender, &session->controller_state);
	chiaki_mutex_unlock(&stream_connection->feedback_sender_mutex);

	stream_connection->state = STATE_IDLE;
	stream_connection->state_finished = false;
	stream_connection->state_failed = false;

	ChiakiEvent event = { 0 };
	event.type = CHIAKI_EVENT_CONNECTED;
	chiaki_mutex_unlock(&stream_connection->state_mutex);
	chiaki_session_send_event(session, &event);
	err = chiaki_mutex_lock(&stream_connection->state_mutex);
	assert(err == CHIAKI_ERR_SUCCESS);

	while(true)
	{
		err = chiaki_cond_timedwait_pred(&stream_connection->state_cond, &stream_connection->state_mutex, HEARTBEAT_INTERVAL_MS, state_finished_cond_check, stream_connection);
		if(err != CHIAKI_ERR_TIMEOUT)
			break;

		err = stream_connection_send_heartbeat(stream_connection);
		if(err != CHIAKI_ERR_SUCCESS)
			CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to send heartbeat");
		else
			CHIAKI_LOGV(stream_connection->log, "StreamConnection sent heartbeat");
		if(stream_connection->video_receiver)
			chiaki_video_receiver_idr_heartbeat(stream_connection->video_receiver);
		p5m_probe_ext_rtt(stream_connection);
	}

	err = chiaki_mutex_lock(&stream_connection->feedback_sender_mutex);
	assert(err == CHIAKI_ERR_SUCCESS);
	stream_connection->feedback_sender_active = false;
	chiaki_feedback_sender_fini(&stream_connection->feedback_sender);
	chiaki_mutex_unlock(&stream_connection->feedback_sender_mutex);

	err = CHIAKI_ERR_SUCCESS;

disconnect:
	CHIAKI_LOGI(session->log, "StreamConnection is disconnecting");
	p5m_senkusha_stream_up(); // P5M: still good at the end of the stream (refreshes its age)
	if(stream_connection->streaminfo_early_buf)
	{
		free(stream_connection->streaminfo_early_buf);
		stream_connection->streaminfo_early_buf = NULL;
	}
	stream_connection_send_disconnect(stream_connection);

	if(stream_connection->should_stop)
	{
		CHIAKI_LOGI(stream_connection->log, "StreamConnection was requested to stop");
		err = CHIAKI_ERR_CANCELED;
	}
	else if(stream_connection->remote_disconnected)
	{
		CHIAKI_LOGI(stream_connection->log, "StreamConnection closing after Remote disconnected");
		err = CHIAKI_ERR_DISCONNECTED;
	}

err_congestion_control:
	chiaki_congestion_control_stop(&stream_connection->congestion_control);

close_takion:
	chiaki_mutex_unlock(&stream_connection->state_mutex);

	chiaki_takion_close(&stream_connection->takion);
	CHIAKI_LOGI(session->log, "StreamConnection closed takion");

err_video_receiver:
	chiaki_mutex_lock(&stream_connection->state_mutex);
	chiaki_video_receiver_free(stream_connection->video_receiver);
	stream_connection->video_receiver = NULL;
	chiaki_mutex_unlock(&stream_connection->state_mutex);

err_haptics_receiver:
	chiaki_mutex_lock(&stream_connection->state_mutex);
	chiaki_audio_receiver_free(stream_connection->haptics_receiver);
	stream_connection->haptics_receiver = NULL;
	chiaki_mutex_unlock(&stream_connection->state_mutex);

err_audio_receiver:
	chiaki_mutex_lock(&stream_connection->state_mutex);
	chiaki_audio_receiver_free(stream_connection->audio_receiver);
	stream_connection->audio_receiver = NULL;
	chiaki_mutex_unlock(&stream_connection->state_mutex);
	if(!socket)
		free(takion_info.sa);
	return err;
}

CHIAKI_EXPORT ChiakiErrorCode chiaki_stream_connection_stop(ChiakiStreamConnection *stream_connection)
{
	ChiakiErrorCode err = chiaki_mutex_lock(&stream_connection->state_mutex);
	if(err != CHIAKI_ERR_SUCCESS)
		return err;
	stream_connection->should_stop = true;
	ChiakiErrorCode unlock_err = chiaki_mutex_unlock(&stream_connection->state_mutex);
	err = chiaki_cond_signal(&stream_connection->state_cond);
	return err == CHIAKI_ERR_SUCCESS ? unlock_err : err;
}

static void stream_connection_takion_cb(ChiakiTakionEvent *event, void *user)
{
	ChiakiStreamConnection *stream_connection = user;
	switch(event->type)
	{
		case CHIAKI_TAKION_EVENT_TYPE_CONNECTED:
		case CHIAKI_TAKION_EVENT_TYPE_DISCONNECT:
			chiaki_mutex_lock(&stream_connection->state_mutex);
			if(stream_connection->state == STATE_TAKION_CONNECT)
			{
				stream_connection->state_finished = event->type == CHIAKI_TAKION_EVENT_TYPE_CONNECTED;
				stream_connection->state_failed = event->type == CHIAKI_TAKION_EVENT_TYPE_DISCONNECT;
				chiaki_cond_signal(&stream_connection->state_cond);
			}
			// P5M: o Takion morreu com a sessao no ar (silencio do console ou
			// erro do socket). Antes isso era ignorado: video e audio paravam,
			// o heartbeat seguia e nenhum QuitEvent saia. Vira desconexao com
			// motivo, que o app mostra. Fora do IDLE (BANG, streaminfo) o prazo
			// de cada passo ja encerra; quem parou de proposito nao entra aqui.
			else if(event->type == CHIAKI_TAKION_EVENT_TYPE_DISCONNECT
					&& stream_connection->state == STATE_IDLE
					&& !stream_connection->should_stop
					&& !stream_connection->remote_disconnected)
			{
				stream_connection->remote_disconnected = true;
				free(stream_connection->remote_disconnect_reason);
				stream_connection->remote_disconnect_reason = strdup("Connection to the console lost (nothing received for a while, or the console closed the session)");
				chiaki_cond_signal(&stream_connection->state_cond);
			}
			chiaki_mutex_unlock(&stream_connection->state_mutex);
			break;
		case CHIAKI_TAKION_EVENT_TYPE_DATA:
			stream_connection_takion_data(stream_connection, event->data.data_type, event->data.buf, event->data.buf_size);
			break;
		case CHIAKI_TAKION_EVENT_TYPE_AV:
			stream_connection_takion_av(stream_connection, event->av);
			break;
		default:
			break;
	}
}

static void stream_connection_takion_data(ChiakiStreamConnection *stream_connection, ChiakiTakionMessageDataType data_type, uint8_t *buf, size_t buf_size)
{
	switch(data_type)
	{
		case CHIAKI_TAKION_MESSAGE_DATA_TYPE_PROTOBUF:
			stream_connection_takion_data_protobuf(stream_connection, buf, buf_size);
			break;
		case CHIAKI_TAKION_MESSAGE_DATA_TYPE_RUMBLE:
			stream_connection_takion_data_rumble(stream_connection, buf, buf_size);
			break;
		case CHIAKI_TAKION_MESSAGE_DATA_TYPE_PAD_INFO:
			stream_connection_takion_data_pad_info(stream_connection, buf, buf_size);
			break;
		case CHIAKI_TAKION_MESSAGE_DATA_TYPE_TRIGGER_EFFECTS:
			stream_connection_takion_data_trigger_effects(stream_connection, buf, buf_size);
			break;
		default:
			break;
	}
}

static void stream_connection_takion_data_protobuf(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	chiaki_mutex_lock(&stream_connection->state_mutex);
	switch(stream_connection->state)
	{
		case STATE_EXPECT_BANG:
			stream_connection_takion_data_expect_bang(stream_connection, buf, buf_size);
			break;
		case STATE_EXPECT_STREAMINFO:
			stream_connection_takion_data_expect_streaminfo(stream_connection, buf, buf_size);
			break;
		case STATE_EXPECT_PROTOCOL_ACK:
			p5m_takion_probe_data(stream_connection, buf, buf_size);
			break;
		default: // STATE_IDLE
			stream_connection_takion_data_idle(stream_connection, buf, buf_size);
			break;
	}
	chiaki_mutex_unlock(&stream_connection->state_mutex);
}

static void stream_connection_takion_data_rumble(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	if(buf_size < 3)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection got rumble packet with size %#llx < 3",
				(unsigned long long)buf_size);
		return;
	}
	ChiakiEvent event = { 0 };
	event.type = CHIAKI_EVENT_RUMBLE;
	event.rumble.unknown = buf[0];
	event.rumble.left = buf[1];
	event.rumble.right = buf[2];
	chiaki_session_send_event(stream_connection->session, &event);
}


static void stream_connection_takion_data_trigger_effects(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	// P5M: on Takion 20 the trigger message carries 8 extra bytes in front
	// (the extended header); the 25 bytes after them are the v12 layout.
	if(stream_connection->takion.version >= 20 && buf_size >= 33)
	{
		buf += 8;
		buf_size -= 8;
	}
	if(buf_size < 25)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection got trigger effects packet with size %#llx < 25",
				(unsigned long long)buf_size);
		return;
	}
	ChiakiEvent event = { 0 };
	event.type = CHIAKI_EVENT_TRIGGER_EFFECTS;
	event.trigger_effects.type_left = buf[1];
	event.trigger_effects.type_right = buf[2];
	memcpy(&event.trigger_effects.left, buf + 5, 10);
	memcpy(&event.trigger_effects.right, buf + 15, 10);
	chiaki_session_send_event(stream_connection->session, &event);
}

static char* DualSenseIntensity(ChiakiDualSenseEffectIntensity intensity)
{
	switch(intensity)
	{
		case Strong:
			return "Strong";
			break;
		case Weak:
			return "Weak";
			break;
		case Medium:
			return "Medium";
			break;
		case Off:
			return "Off";
			break;
		default:
			return "Invalid";
			break;
	}
}
static void stream_connection_takion_data_pad_info(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	P5MPadInfoChanges f = { 0 };

	CHIAKI_LOGV(stream_connection->log, "Pad info packet: ");
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_VERBOSE, buf, buf_size);

	switch(buf_size)
	{
		case 0x1a: // Takion v20 appends one byte
		case 0x19:
		{
			// sequence number of feedback packet this is responding to
			uint16_t feedback_packet_seq_num = ntohs(*(chiaki_unaligned_uint16_t *)(buf));
			// int16_t unknown = ntohs(*(chiaki_unaligned_uint16_t *)(buf + 2));
			uint32_t timestamp = ntohl(*(chiaki_unaligned_uint32_t *)(buf + 4));
			p5m_pad_info_fields(stream_connection, buf + 8, &f);
			(void)feedback_packet_seq_num; (void)timestamp;
			break;
		}
		case 0x12: // Takion v20 appends one byte
		case 0x11:
		{
			p5m_pad_info_fields(stream_connection, buf, &f);
			break;
		}
		default:
		{
			CHIAKI_LOGE(stream_connection->log, "StreamConnection got pad info with size %#llx not equal to 0x19 or 0x11",
					(unsigned long long)buf_size);
			return;
		}
	}
	if(f.motion_reset)
	{
		CHIAKI_LOGI(stream_connection->log, "Setting motion control origin to current position");
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_MOTION_RESET;
		chiaki_session_send_event(stream_connection->session, &event);
	}
	if(f.haptic_intensity)
	{
		CHIAKI_LOGI(stream_connection->log, "Set haptic intensity to: %s", DualSenseIntensity(stream_connection->haptic_intensity));
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_HAPTIC_INTENSITY;
		event.intensity = stream_connection->haptic_intensity;
		chiaki_session_send_event(stream_connection->session, &event);
	}
	if(f.trigger_intensity)
	{
		CHIAKI_LOGI(stream_connection->log, "Set adaptive trigger intensity to: %s", DualSenseIntensity(stream_connection->trigger_intensity));
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_TRIGGER_INTENSITY;
		event.intensity = stream_connection->trigger_intensity;
		chiaki_session_send_event(stream_connection->session, &event);
	}
	if(f.led)
	{
		CHIAKI_LOGV(stream_connection->log, "Set LED state to - red: %x, green: %x, blue: %x", stream_connection->led_state[0], stream_connection->led_state[1], stream_connection->led_state[2]);
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_LED_COLOR;
		memcpy(event.led_state, stream_connection->led_state, 3);
		chiaki_session_send_event(stream_connection->session, &event);
	}
	if(f.brightness)
	{
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_LED_BRIGHTNESS;
		event.led_brightness = stream_connection->led_brightness;
		chiaki_session_send_event(stream_connection->session, &event);
	}
	if(f.player_index)
	{
		CHIAKI_LOGV(stream_connection->log, "Set player index to - %d", stream_connection->player_index);
		ChiakiEvent event = { 0 };
		event.type = CHIAKI_EVENT_PLAYER_INDEX;
		event.player_index = stream_connection->player_index;
		chiaki_session_send_event(stream_connection->session, &event);
	}
}

static void stream_connection_takion_data_handle_disconnect(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	char reason[256];
	ChiakiPBDecodeBuf decode_buf;
	decode_buf.size = 0;
	decode_buf.max_size = sizeof(reason) - 1;
	decode_buf.buf = (uint8_t *)reason;
	msg.disconnect_payload.reason.arg = &decode_buf;
	msg.disconnect_payload.reason.funcs.decode = chiaki_pb_decode_buf;

	pb_istream_t stream = pb_istream_from_buffer(buf, buf_size);
	bool r = pb_decode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!r)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to decode data protobuf");
		chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_ERROR, buf, buf_size);
		return;
	}

	reason[decode_buf.size] = '\0';
	CHIAKI_LOGI(stream_connection->log, "Remote disconnected from StreamConnection with reason \"%s\"", reason);

	stream_connection->remote_disconnected = true;
	free(stream_connection->remote_disconnect_reason);
	stream_connection->remote_disconnect_reason = strdup(reason);
	chiaki_cond_signal(&stream_connection->state_cond);
}

// P5M: envia um AUDIOSTATE (Takion 15+) com o tipo e os dados dados.
static void p5m_send_audio_state(ChiakiStreamConnection *stream_connection, tkproto_AudioStatePayload_AudioStateType type,
		uint8_t *data, size_t data_size, const char *what)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));
	msg.type = tkproto_TakionMessage_PayloadType_AUDIOSTATE;
	msg.has_audio_state = true;
	msg.audio_state.audio_state_type = type;
	ChiakiPBBuf buf_data = { data_size, data };
	msg.audio_state.audio_state_data.arg = &buf_data;
	msg.audio_state.audio_state_data.funcs.encode = chiaki_pb_encode_buf;

	uint8_t buf[48];
	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	if(!pb_encode(&stream, tkproto_TakionMessage_fields, &msg))
	{
		CHIAKI_LOGE(stream_connection->log, "[audio-channels] %s: protobuf encoding failed", what);
		return;
	}
	ChiakiErrorCode err = chiaki_takion_send_message_data(&stream_connection->takion, 1, 9, buf, stream.bytes_written, NULL);
	CHIAKI_LOGI(stream_connection->log, "[audio-channels] sent %s: %s", what, chiaki_error_string(err));
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_INFO, buf, stream.bytes_written);
}

// P5M: teste de áudio multicanal. Com P5M_AUDIO_CHANNELS=n (perfil 0..4: 0 estéreo,
// 1 5.1, 2 7.1, 3 7.1.4, 4 estéreo) faz o que o app oficial faz ao receber o
// STREAMINFO: AUDIOSTATE FLAGS com 9 bytes. O inteiro de 32 bits no byte 1 é
// availableBits; o app manda 3 e zeros no resto. Hipótese em teste: availableBits diz
// quais bits de flag valem e o inteiro no byte 5 traz os valores. P5M_AUDIO_MASK e
// P5M_AUDIO_FLAGS (hexa) trocam os dois. Depois, CHANNELNUM = n.
static void p5m_send_audio_channels(ChiakiStreamConnection *stream_connection)
{
	const char *env = getenv("P5M_AUDIO_CHANNELS");
	if(!env || !*env)
		return;
	if(stream_connection->takion.version < 15)
	{
		CHIAKI_LOGI(stream_connection->log, "[audio-channels] Takion %u has no AUDIOSTATE, skipping", (unsigned)stream_connection->takion.version);
		return;
	}
	unsigned long profile = strtoul(env, NULL, 10);
	uint32_t mask = 0x3;
	const char *mask_env = getenv("P5M_AUDIO_MASK");
	if(mask_env && *mask_env)
		mask = (uint32_t)strtoul(mask_env, NULL, 16);
	// Acima de 0xff só com o recurso 16 (Takion 18+); o app força 0xff nos outros.
	if(mask > 0xff && stream_connection->takion.version < 18)
		mask = 0xff;
	uint32_t values = 0;
	const char *values_env = getenv("P5M_AUDIO_FLAGS");
	if(values_env && *values_env)
		values = (uint32_t)strtoul(values_env, NULL, 16);

	uint8_t flags[9];
	memset(flags, 0, sizeof(flags));
	for(int i = 0; i < 4; i++)
	{
		flags[1 + i] = (uint8_t)((mask >> (8 * i)) & 0xff);
		flags[5 + i] = (uint8_t)((values >> (8 * i)) & 0xff);
	}
	char what[64];
	snprintf(what, sizeof(what), "FLAGS availableBits=%#x values=%#x", (unsigned)mask, (unsigned)values);
	p5m_send_audio_state(stream_connection, tkproto_AudioStatePayload_AudioStateType_FLAGS, flags, sizeof(flags), what);

	uint8_t channels = (uint8_t)profile;
	snprintf(what, sizeof(what), "CHANNELNUM=%u", (unsigned)channels);
	p5m_send_audio_state(stream_connection, tkproto_AudioStatePayload_AudioStateType_CHANNELNUM, &channels, 1, what);
}

// P5M: mensagens que o P5M ainda não trata vão para o diário (3 por tipo), para
// ver o que o console manda nas versões novas.
static void p5m_log_unhandled(ChiakiStreamConnection *stream_connection, int type, uint8_t *buf, size_t buf_size)
{
	if(type == tkproto_TakionMessage_PayloadType_HEARTBEAT)
		return;
	static uint8_t seen[64];
	size_t idx = type >= 0 && type < 64 ? (size_t)type : 63;
	if(seen[idx] >= 3)
		return;
	seen[idx]++;
	CHIAKI_LOGI(stream_connection->log, "[unhandled] StreamConnection msg.type == %d, %zu bytes", type, buf_size);
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_INFO, buf, buf_size > 128 ? 128 : buf_size);
}

// P5M: lista as faixas de áudio do STREAMINFO (campo 7), só para o diário.
static bool p5m_decode_audio_channel(pb_istream_t *stream, const pb_field_t *field, void **arg)
{
	ChiakiStreamConnection *stream_connection = *arg;
	tkproto_AudioChannelPayload ch;
	memset(&ch, 0, sizeof(ch));
	uint8_t header[64];
	ChiakiPBDecodeBuf header_buf = { sizeof(header), 0, header };
	ch.audio_header.arg = &header_buf;
	ch.audio_header.funcs.decode = chiaki_pb_decode_buf;
	if(!pb_decode(stream, tkproto_AudioChannelPayload_fields, &ch))
	{
		CHIAKI_LOGW(stream_connection->log, "[audio-channels] failed to decode audio_channel entry");
		return false;
	}
	CHIAKI_LOGI(stream_connection->log, "[audio-channels] streaminfo audio_channel type=%u raw_pcm=%d header %zu bytes:",
		(unsigned)ch.audio_channel_type, ch.has_is_raw_pcm ? (int)ch.is_raw_pcm : -1, header_buf.size);
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_INFO, header, header_buf.size);
	return true;
}

static void stream_connection_takion_data_idle(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	pb_istream_t stream = pb_istream_from_buffer(buf, buf_size);
	bool r = pb_decode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!r)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to decode data protobuf");
		chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_ERROR, buf, buf_size);
		return;
	}

	CHIAKI_LOGV(stream_connection->log, "StreamConnection received data with msg.type == %d", msg.type);
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_VERBOSE, buf, buf_size);

	switch (msg.type)
	{
	case tkproto_TakionMessage_PayloadType_DISCONNECT:
		stream_connection_takion_data_handle_disconnect(stream_connection, buf, buf_size);
		break;
	case tkproto_TakionMessage_PayloadType_CONNECTIONQUALITY:
	{
		tkproto_ConnectionQualityPayload q = msg.connection_quality_payload;
		CHIAKI_LOGV(
			stream_connection->log,
			"StreamConnection received connection quality: target_bitrate=%d, "
			"upstream_bitrate=%d, upstream_loss=%.4f, "
			"disable_upstream_audio=%d, rtt=%.4f, loss=%lld",
			 q.target_bitrate, q.upstream_bitrate,
			 q.upstream_loss,
			 q.disable_upstream_audio, q.rtt, q.loss);
		stream_connection->measured_bitrate = chiaki_stream_stats_bitrate(&stream_connection->video_receiver->frame_processor.stream_stats, stream_connection->session->connect_info.video_profile.max_fps) / 1000000.0;
		CHIAKI_LOGV(stream_connection->log, "StreamConnection measured bitrate: %.4f MBit/s", stream_connection->measured_bitrate);
		p5m_bitrate_janela(stream_connection, q.target_bitrate, q.rtt, q.loss);
		p5m_live_console_report(q.target_bitrate, q.rtt);
		chiaki_stream_stats_reset(&stream_connection->video_receiver->frame_processor.stream_stats);
		break;
	}
	case tkproto_TakionMessage_PayloadType_CORRUPTFRAME:
		CHIAKI_LOGE(stream_connection->log, "StreamConnection received corrupt frame from %d to %d",
			msg.corrupt_payload.start, msg.corrupt_payload.end);
		break;
	case tkproto_TakionMessage_PayloadType_STREAMINFOACK:
		if(msg.has_stream_info_ack_payload)
			CHIAKI_LOGI(stream_connection->log, "P5M: streaminfo ack from the PS5: bandwidth %u (has %d), loss %f (has %d)",
				msg.stream_info_ack_payload.bandwidth, msg.stream_info_ack_payload.has_bandwidth,
				msg.stream_info_ack_payload.loss, msg.stream_info_ack_payload.has_loss);
		else
			CHIAKI_LOGV(stream_connection->log, "StreamConnection received streaminfo ack");
		break;
	case tkproto_TakionMessage_PayloadType_METRICSOVERLAY:
	{
		const tkproto_LimitedMetricsOverlayPayload *m = &msg.metrics_overlay_payload.limited_metrics_overlay_payload;
		CHIAKI_LOGI(stream_connection->log, "P5M: metrics overlay from the PS5: avail %u kbps, used %u kbps, up %u kbps, rtt %u ms, "
			"loss %.2f%%, up loss %.2f%%, gw rtt %u us, %ux%u, corrupt %u (limited %d)",
			m->available_downstream_bandwidth_kbps, m->used_downstream_bandwidth_kbps, m->used_upstream_kbps,
			m->latest_round_trip_time_ms, m->loss_pct, m->upstream_loss_pct, m->gateway_rtt_us,
			m->width, m->height, m->corrupt_frame_count, msg.metrics_overlay_payload.has_limited_metrics_overlay_payload);
		break;
	}
	default:
		p5m_log_unhandled(stream_connection, (int)msg.type, buf, buf_size);
		break;
	}
}

static ChiakiECDH *stream_connection_ecdh(ChiakiStreamConnection *stream_connection)
{
	return stream_connection->ecdh_p521_active ? &stream_connection->ecdh_p521 : &stream_connection->session->ecdh;
}

static ChiakiErrorCode stream_connection_init_crypt(ChiakiStreamConnection *stream_connection)
{
	ChiakiSession *session = stream_connection->session;

	stream_connection->gkcrypt_local = chiaki_gkcrypt_new_secret(stream_connection->log, CHIAKI_GKCRYPT_KEY_BUF_BLOCKS_DEFAULT, 2, session->handshake_key, stream_connection->ecdh_secret, stream_connection->ecdh_secret_size);
	if(!stream_connection->gkcrypt_local)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to initialize local GKCrypt with index 2");
		return CHIAKI_ERR_UNKNOWN;
	}
	stream_connection->gkcrypt_remote = chiaki_gkcrypt_new_secret(stream_connection->log, CHIAKI_GKCRYPT_KEY_BUF_BLOCKS_DEFAULT, 3, session->handshake_key, stream_connection->ecdh_secret, stream_connection->ecdh_secret_size);
	if(!stream_connection->gkcrypt_remote)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to initialize remote GKCrypt with index 3");
		free(stream_connection->gkcrypt_local);
		stream_connection->gkcrypt_local = NULL;
		return CHIAKI_ERR_UNKNOWN;
	}

	chiaki_takion_set_crypt(&stream_connection->takion, stream_connection->gkcrypt_local, stream_connection->gkcrypt_remote);

	return CHIAKI_ERR_SUCCESS;
}

static void stream_connection_takion_data_expect_bang(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	char ecdh_pub_key[160]; // 133 bytes on secp521r1
	ChiakiPBDecodeBuf ecdh_pub_key_buf = { sizeof(ecdh_pub_key), 0, (uint8_t *)ecdh_pub_key };
	char ecdh_sig[32];
	ChiakiPBDecodeBuf ecdh_sig_buf = { sizeof(ecdh_sig), 0, (uint8_t *)ecdh_sig };

	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	msg.bang_payload.ecdh_pub_key.arg = &ecdh_pub_key_buf;
	msg.bang_payload.ecdh_pub_key.funcs.decode = chiaki_pb_decode_buf;
	msg.bang_payload.ecdh_sig.arg = &ecdh_sig_buf;
	msg.bang_payload.ecdh_sig.funcs.decode = chiaki_pb_decode_buf;

	pb_istream_t stream = pb_istream_from_buffer(buf, buf_size);
	bool r = pb_decode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!r)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to decode data protobuf (%s)", PB_GET_ERROR(&stream));
		chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_ERROR, buf, buf_size);
		return;
	}

	if(msg.type != tkproto_TakionMessage_PayloadType_BANG || !msg.has_bang_payload)
	{
		if(msg.type == tkproto_TakionMessage_PayloadType_DISCONNECT)
		{
			stream_connection_takion_data_handle_disconnect(stream_connection, buf, buf_size);
			return;
		}
		if(msg.type == tkproto_TakionMessage_PayloadType_STREAMINFO)
		{
			if(!stream_connection->streaminfo_early_buf)
			{
				stream_connection->streaminfo_early_buf = malloc(buf_size);
				memcpy(stream_connection->streaminfo_early_buf, buf, buf_size);
				stream_connection->streaminfo_early_buf_size = buf_size;
				CHIAKI_LOGI(stream_connection->log, "StreamConnection received streaminfo early, saving ...");
				return;
			}

		}
		CHIAKI_LOGW(stream_connection->log, "StreamConnection expected bang payload but received something else: %d", msg.type);
		chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_WARNING, buf, buf_size);
		return;
	}

	CHIAKI_LOGI(stream_connection->log, "BANG received");

	if(!msg.bang_payload.version_accepted)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection bang remote didn't accept version");
		goto error;
	}

	if(!msg.bang_payload.encrypted_key_accepted)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection bang remote didn't accept encrypted key");
		goto error;
	}

	if(!ecdh_pub_key_buf.size)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection didn't get remote ECDH pub key from bang");
		goto error;
	}

	if(!ecdh_sig_buf.size)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection didn't get remote ECDH sig from bang");
		goto error;
	}

	assert(!stream_connection->ecdh_secret);
	ChiakiECDH *ecdh = stream_connection_ecdh(stream_connection);
	stream_connection->ecdh_secret_size = ecdh->secret_size;
	stream_connection->ecdh_secret = malloc(CHIAKI_ECDH_SECRET_SIZE_MAX);
	if(!stream_connection->ecdh_secret)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to alloc ECDH secret memory");
		goto error;
	}

	ChiakiErrorCode err = chiaki_ecdh_derive_secret(ecdh,
			stream_connection->ecdh_secret,
			ecdh_pub_key_buf.buf, ecdh_pub_key_buf.size,
			stream_connection->session->handshake_key,
			ecdh_sig_buf.buf, ecdh_sig_buf.size);

	if(err != CHIAKI_ERR_SUCCESS)
	{
		free(stream_connection->ecdh_secret);
		stream_connection->ecdh_secret = NULL;
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to derive secret from bang");
		goto error;
	}

	err = stream_connection_init_crypt(stream_connection);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to init crypt after receiving bang");
		goto error;
	}

	// stream_connection->state_mutex is expected to be locked by the caller of this function
	stream_connection->state_finished = true;
	chiaki_cond_signal(&stream_connection->state_cond);
	return;
error:
	stream_connection->state_failed = true;
	chiaki_cond_signal(&stream_connection->state_cond);
}

typedef struct decode_resolutions_context_t
{
	ChiakiStreamConnection *stream_connection;
	ChiakiVideoProfile video_profiles[CHIAKI_VIDEO_PROFILES_MAX];
	size_t video_profiles_count;
} DecodeResolutionsContext;

static bool pb_decode_resolution(pb_istream_t *stream, const pb_field_t *field, void **arg)
{
	DecodeResolutionsContext *ctx = *arg;

	tkproto_ResolutionPayload resolution = { 0 };
	ChiakiPBDecodeBufAlloc header_buf = { 0 };
	resolution.video_header.arg = &header_buf;
	resolution.video_header.funcs.decode = chiaki_pb_decode_buf_alloc;
	if(!pb_decode(stream, tkproto_ResolutionPayload_fields, &resolution))
		return false;

	if(!header_buf.buf)
	{
		CHIAKI_LOGE(ctx->stream_connection->session->log, "Failed to decode video header");
		return true;
	}

	uint8_t *header_buf_padded = realloc(header_buf.buf, header_buf.size + CHIAKI_VIDEO_BUFFER_PADDING_SIZE);
	if(!header_buf_padded)
	{
		free(header_buf.buf);
		CHIAKI_LOGE(ctx->stream_connection->session->log, "Failed to realloc video header with padding");
		return true;
	}
	memset(header_buf_padded + header_buf.size, 0, CHIAKI_VIDEO_BUFFER_PADDING_SIZE);

	if(ctx->video_profiles_count >= CHIAKI_VIDEO_PROFILES_MAX)
	{
		CHIAKI_LOGE(ctx->stream_connection->session->log, "Received more resolutions than the maximum");
		return true;
	}

	ChiakiVideoProfile *profile = &ctx->video_profiles[ctx->video_profiles_count++];
	profile->width = resolution.width;
	profile->height = resolution.height;
	profile->header_sz = header_buf.size;
	profile->header = header_buf_padded;
	return true;
}

static void stream_connection_takion_data_expect_streaminfo(ChiakiStreamConnection *stream_connection, uint8_t *buf, size_t buf_size)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	uint8_t audio_header[CHIAKI_AUDIO_HEADER_SIZE];
	ChiakiPBDecodeBuf audio_header_buf = { sizeof(audio_header), 0, (uint8_t *)audio_header };
	msg.stream_info_payload.audio_header.arg = &audio_header_buf;
	msg.stream_info_payload.audio_header.funcs.decode = chiaki_pb_decode_buf;

	DecodeResolutionsContext decode_resolutions_context;
	decode_resolutions_context.stream_connection = stream_connection;
	memset(decode_resolutions_context.video_profiles, 0, sizeof(decode_resolutions_context.video_profiles));
	decode_resolutions_context.video_profiles_count = 0;
	msg.stream_info_payload.resolution.arg = &decode_resolutions_context;
	msg.stream_info_payload.resolution.funcs.decode = pb_decode_resolution;
	msg.stream_info_payload.audio_channel.arg = stream_connection;
	msg.stream_info_payload.audio_channel.funcs.decode = p5m_decode_audio_channel;

	pb_istream_t stream = pb_istream_from_buffer(buf, buf_size);
	bool r = pb_decode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!r)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to decode data protobuf");
		return;
	}

	if(msg.type != tkproto_TakionMessage_PayloadType_STREAMINFO || !msg.has_stream_info_payload)
	{
		if(msg.type == tkproto_TakionMessage_PayloadType_DISCONNECT)
		{
			stream_connection_takion_data_handle_disconnect(stream_connection, buf, buf_size);
			return;
		}

		CHIAKI_LOGW(stream_connection->log, "StreamConnection expected streaminfo payload but received something else");
		chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_WARNING, buf, buf_size);
		return;
	}

	CHIAKI_LOGI(stream_connection->log, "StreamConnection received audio header:");
	chiaki_log_hexdump(stream_connection->log, CHIAKI_LOG_DEBUG, audio_header, audio_header_buf.size);

	if(audio_header_buf.size != CHIAKI_AUDIO_HEADER_SIZE)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection received invalid audio header in streaminfo");
		goto error;
	}

	ChiakiAudioHeader audio_header_s;
	chiaki_audio_header_load(&audio_header_s, audio_header);
	chiaki_audio_receiver_stream_info(stream_connection->audio_receiver, &audio_header_s);

	chiaki_video_receiver_stream_info(stream_connection->video_receiver,
			decode_resolutions_context.video_profiles,
			decode_resolutions_context.video_profiles_count);

	// TODO: do some checks?

	stream_connection_send_streaminfo_ack(stream_connection);
	p5m_debug_probes(stream_connection);
	p5m_send_audio_channels(stream_connection);

	ChiakiErrorCode err = stream_connection_send_controller_connection(stream_connection);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to send controller connection");
		goto error;
	}

	err = stream_connection_enable_microphone(stream_connection);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to enable microphone input");
		goto error;
	}

	// stream_connection->state_mutex is expected to be locked by the caller of this function
	stream_connection->state_finished = true;
	chiaki_cond_signal(&stream_connection->state_cond);
	return;
error:
	stream_connection->state_failed = true;
	chiaki_cond_signal(&stream_connection->state_cond);
}

static bool chiaki_pb_encode_zero_encrypted_key(pb_ostream_t *stream, const pb_field_t *field, void *const *arg)
{
	if(!pb_encode_tag_for_field(stream, field))
		return false;
	uint8_t data[] = { 0, 0, 0, 0 };
	return pb_encode_string(stream, data, sizeof(data));
}

// P5M: 2048 -> 3072. Com o audio multicanal e a escada de resolucoes
// (sondas), o JSON passa de 2 KB.
#define LAUNCH_SPEC_JSON_BUF_SIZE 3072

static ChiakiErrorCode stream_connection_send_big(ChiakiStreamConnection *stream_connection)
{
	ChiakiSession *session = stream_connection->session;

	ChiakiLaunchSpec launch_spec;
	launch_spec.target = session->target;
	launch_spec.mtu = session->mtu_in;
	launch_spec.rtt = session->rtt_us / 1000;
	launch_spec.handshake_key = session->handshake_key;

	launch_spec.width = session->connect_info.video_profile.width;
	launch_spec.height = session->connect_info.video_profile.height;
	launch_spec.max_fps = session->connect_info.video_profile.max_fps;
	launch_spec.codec = session->connect_info.video_profile.codec;
	// P5M: above 100 Mbps the launch spec stays at 100 and the streaminfo ack
	// carries the real figure: that is the pairing measured on 19/12 (150, 200
	// and 250 clean; 275 and 300 stop the PS5's encoder).
	launch_spec.bw_kbps_sent = session->connect_info.video_profile.bitrate > 100000 ? 100000 : session->connect_info.video_profile.bitrate;

	union
	{
		char json[LAUNCH_SPEC_JSON_BUF_SIZE];
		char b64[LAUNCH_SPEC_JSON_BUF_SIZE * 2];
	} launch_spec_buf;
	int launch_spec_json_size = chiaki_launchspec_format(launch_spec_buf.json, sizeof(launch_spec_buf.json), &launch_spec);
	if(launch_spec_json_size < 0)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to format LaunchSpec json");
		return CHIAKI_ERR_UNKNOWN;
	}
	launch_spec_json_size += 1; // we also want the trailing 0

	CHIAKI_LOGV(stream_connection->log, "LaunchSpec: %s", launch_spec_buf.json);
	{
		// P5M: o que foi pedido ao console vai ao diario, para uma sonda de
		// launchSpec ser conferida pela linha e nao pela suposicao. Corta antes
		// do handshakeKey, que e segredo da sessao; o resto e constante ou vem
		// do perfil.
		const char *chave = strstr(launch_spec_buf.json, "\"handshakeKey\"");
		int visivel = chave ? (int)(chave - launch_spec_buf.json) : launch_spec_json_size - 1;
		CHIAKI_LOGE(stream_connection->log, "P5M: launchSpec sent: %.*s", visivel, launch_spec_buf.json);
	}
	if(getenv("P5M_AUDIO_CHANNELS"))
		CHIAKI_LOGI(stream_connection->log, "[audio-channels] launch spec %d bytes, audioSettings %s", launch_spec_json_size,
			strstr(launch_spec_buf.json, "\"audioSettings\"") ? "included" : "missing");

	uint8_t launch_spec_json_enc[LAUNCH_SPEC_JSON_BUF_SIZE];
	memset(launch_spec_json_enc, 0, (size_t)launch_spec_json_size);
	ChiakiErrorCode err = chiaki_rpcrypt_encrypt(&session->rpcrypt, 0, launch_spec_json_enc, launch_spec_json_enc,
			(size_t)launch_spec_json_size);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to encrypt LaunchSpec");
		return err;
	}

	xor_bytes(launch_spec_json_enc, (uint8_t *)launch_spec_buf.json, (size_t)launch_spec_json_size);
	err = chiaki_base64_encode(launch_spec_json_enc, (size_t)launch_spec_json_size, launch_spec_buf.b64, sizeof(launch_spec_buf.b64));
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to encode LaunchSpec as base64");
		return err;
	}

	uint8_t ecdh_pub_key[160]; // 133 bytes on secp521r1
	ChiakiPBBuf ecdh_pub_key_buf = { sizeof(ecdh_pub_key), ecdh_pub_key };
	uint8_t ecdh_sig[32];
	ChiakiPBBuf ecdh_sig_buf = { sizeof(ecdh_sig), ecdh_sig };
	err = chiaki_ecdh_get_local_pub_key(stream_connection_ecdh(stream_connection),
			ecdh_pub_key, &ecdh_pub_key_buf.size,
			session->handshake_key,
			ecdh_sig, &ecdh_sig_buf.size);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection failed to get ECDH key and sig");
		return err;
	}

	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	msg.type = tkproto_TakionMessage_PayloadType_BIG;
	msg.has_big_payload = true;
	msg.big_payload.client_version = stream_connection->takion.version;
	msg.big_payload.session_key.arg = session->session_id;
	msg.big_payload.session_key.funcs.encode = chiaki_pb_encode_string;
	msg.big_payload.launch_spec.arg = launch_spec_buf.b64;
	msg.big_payload.launch_spec.funcs.encode = chiaki_pb_encode_string;
	msg.big_payload.encrypted_key.funcs.encode = chiaki_pb_encode_zero_encrypted_key;
	msg.big_payload.ecdh_pub_key.arg = &ecdh_pub_key_buf;
	msg.big_payload.ecdh_pub_key.funcs.encode = chiaki_pb_encode_buf;
	msg.big_payload.ecdh_sig.arg = &ecdh_sig_buf;
	msg.big_payload.ecdh_sig.funcs.encode = chiaki_pb_encode_buf;

	uint8_t buf[4096];
	size_t buf_size;

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection big protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	int32_t total_size = stream.bytes_written;
	uint32_t mtu = (session->mtu_in < session->mtu_out) ? session->mtu_in : session->mtu_out;
	// Take into account overhead of network
	mtu -= 50;
	uint32_t buf_pos = 0;
	bool first = true;
	while((mtu < total_size + 26) || (mtu < total_size + 25 && !first))
	{
		if(first)
		{
			buf_size = mtu - 26;
			err = chiaki_takion_send_message_data(&stream_connection->takion, 0, 1, buf + buf_pos, buf_size, NULL);
			first = false;
		}
		else
		{
			buf_size = mtu - 25;
			err = chiaki_takion_send_message_data_cont(&stream_connection->takion, 0, 1, buf + buf_pos, buf_size, NULL);
		}
		buf_pos += buf_size;
		total_size -= buf_size;
	}
	if(total_size > 0)
	{
		if(first)
		  err = chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf + buf_pos, total_size, NULL);
		else
		  err = chiaki_takion_send_message_data_cont(&stream_connection->takion, 1, 1, buf + buf_pos, total_size, NULL);
	}
	return err;
}

static ChiakiErrorCode stream_connection_send_controller_connection(ChiakiStreamConnection *stream_connection)
{
	ChiakiSession *session = stream_connection->session;
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	msg.type = tkproto_TakionMessage_PayloadType_CONTROLLERCONNECTION;
	msg.has_controller_connection_payload = true;
	msg.controller_connection_payload.has_connected = true;
	msg.controller_connection_payload.connected = true;
	msg.controller_connection_payload.has_controller_id = false;
	msg.controller_connection_payload.has_controller_type = true;
	msg.controller_connection_payload.controller_type = session->connect_info.enable_dualsense
		? tkproto_ControllerConnectionPayload_ControllerType_DUALSENSE
		: tkproto_ControllerConnectionPayload_ControllerType_DUALSHOCK4;

	uint8_t buf[2048];
	size_t buf_size;

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection controller connection protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	buf_size = stream.bytes_written;
	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf, buf_size, NULL);
}

static ChiakiErrorCode stream_connection_enable_microphone(ChiakiStreamConnection *stream_connection)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	ChiakiAudioHeader audio_header_input;
	chiaki_audio_header_set(&audio_header_input, 16, 1, 48000, 480);
	uint8_t audio_header[CHIAKI_AUDIO_HEADER_SIZE];
	chiaki_audio_header_save(&audio_header_input, audio_header);
	ChiakiPBBuf audio_header_buf = { sizeof(audio_header), (uint8_t *)audio_header };

	msg.type = tkproto_TakionMessage_PayloadType_STREAMINFO;
	msg.has_stream_info_payload = true;
	msg.stream_info_payload.audio_header.arg = &audio_header_buf;
	msg.stream_info_payload.audio_header.funcs.encode = chiaki_pb_encode_buf;
	msg.stream_info_payload.has_start_timeout = false;
	msg.stream_info_payload.has_afk_timeout = false;
	msg.stream_info_payload.has_afk_timeout_disconnect = false;
	msg.stream_info_payload.has_congestion_control_interval = false;

	uint8_t buf[2048];
	size_t buf_size;

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection controller connection protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	buf_size = stream.bytes_written;
	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf, buf_size, NULL);
}

// P5M probes (RE round 11): DebugOption from the official descriptor.
// P5M_PROBE_OVERLAY=1 asks for the metrics overlay (and sends an empty
// METRICSOVERLAY); P5M_PROBE_BITRATE=f sends a BITRATE debug option with
// bitrateChange f. What the PS5 does with them is the question.
static void p5m_send_msg(ChiakiStreamConnection *sc, tkproto_TakionMessage *msg, const char *what)
{
	uint8_t buf[64];
	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	if(!pb_encode(&stream, tkproto_TakionMessage_fields, msg))
	{
		CHIAKI_LOGE(sc->log, "P5M: %s encoding failed", what);
		return;
	}
	ChiakiErrorCode err = chiaki_takion_send_message_data(&sc->takion, 1, 1, buf, stream.bytes_written, NULL);
	CHIAKI_LOGI(sc->log, "P5M: probe %s sent (%zu bytes, %s)", what, stream.bytes_written, chiaki_error_string(err));
}

static void p5m_debug_probes(ChiakiStreamConnection *sc)
{
	const char *ov = getenv("P5M_PROBE_OVERLAY");
	if(ov && atoi(ov) > 0)
	{
		tkproto_TakionMessage msg;
		memset(&msg, 0, sizeof(msg));
		msg.type = tkproto_TakionMessage_PayloadType_DEBUG;
		msg.has_debug_payload = true;
		msg.debug_payload.type = tkproto_DebugOption_Type_OVERLAY;
		msg.debug_payload.has_overlay = true;
		msg.debug_payload.overlay.has_enable = true;
		msg.debug_payload.overlay.enable = true;
		p5m_send_msg(sc, &msg, "debug overlay");
		memset(&msg, 0, sizeof(msg));
		msg.type = tkproto_TakionMessage_PayloadType_METRICSOVERLAY;
		msg.has_metrics_overlay_payload = true;
		p5m_send_msg(sc, &msg, "metrics overlay");
	}
	const char *br = getenv("P5M_PROBE_BITRATE");
	if(br && *br)
	{
		tkproto_TakionMessage msg;
		memset(&msg, 0, sizeof(msg));
		msg.type = tkproto_TakionMessage_PayloadType_DEBUG;
		msg.has_debug_payload = true;
		msg.debug_payload.type = tkproto_DebugOption_Type_BITRATE;
		msg.debug_payload.has_bitrate = true;
		msg.debug_payload.bitrate.has_bitrate_change = true;
		msg.debug_payload.bitrate.bitrate_change = (float)atof(br);
		p5m_send_msg(sc, &msg, "debug bitrate");
	}
}

// P5M probe: P5M_PROBE_EXT_RTT=1 sends an ExtMessage RTT ping each heartbeat.
static void p5m_probe_ext_rtt(ChiakiStreamConnection *sc)
{
	static int on = -1;
	static uint32_t entry = 0;
	if(on < 0)
	{
		const char *e = getenv("P5M_PROBE_EXT_RTT");
		on = e && atoi(e) > 0;
	}
	if(!on)
		return;
	tkproto_ExtMessage m = tkproto_ExtMessage_init_zero;
	m.has_type = true;
	m.type = tkproto_ExtMessage_PayloadType_RTT;
	m.has_rtt_payload = true;
	m.rtt_payload.has_ping = true;
	m.rtt_payload.ping = true;
	m.rtt_payload.has_entry_index = true;
	m.rtt_payload.entry_index = entry++;
	m.rtt_payload.has_orig_send_timestamp_us = true;
	m.rtt_payload.orig_send_timestamp_us = (int64_t)chiaki_time_now_monotonic_us();
	uint8_t buf[64];
	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	if(!pb_encode(&stream, tkproto_ExtMessage_fields, &m))
		return;
	ChiakiErrorCode err = chiaki_takion_p5m_send_ext_message(&sc->takion, buf, stream.bytes_written);
	if(entry <= 3 || entry % 10 == 0)
		CHIAKI_LOGI(sc->log, "P5M: probe ext RTT #%u sent (%zu bytes, %s)", entry - 1, stream.bytes_written, chiaki_error_string(err));
}

static ChiakiErrorCode stream_connection_send_streaminfo_ack(ChiakiStreamConnection *stream_connection)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));
	msg.type = tkproto_TakionMessage_PayloadType_STREAMINFOACK;
	// P5M (RE round 11): the ack carries {bandwidth kbps, loss}; the official
	// client puts its senkusha measurement there. The PS5 takes the bandwidth
	// as the encoder's starting target and paces its sending by it. Left
	// empty (as chiaki did), the target settles near 97% of the launch spec.
	// We send the session's bitrate, so the PS5 aims at exactly what was asked,
	// and a lowered bitrate (the per-network learning) also spreads the bursts.
	// P5M_SIA_BW=kbps overrides it, 0 leaves the ack empty; P5M_SIA_LOSS=f adds loss.
	uint32_t sia_kbps = stream_connection->session->connect_info.video_profile.bitrate;
	// The PS5's encoder stops after the first frame ("video send timeout -
	// AvCap") when a frame's share of the bandwidth passes about 4 Mbit:
	// measured 19/12, 60 fps clean at 250 Mbps and dead at 275; 30 fps clean
	// at 120 and dead at 150. Cap the ask by the frame rate.
	const unsigned p5m_fps = stream_connection->session->connect_info.video_profile.max_fps;
	const uint32_t sia_cap = p5m_fps && p5m_fps <= 30 ? 120000 : 250000;
	if(sia_kbps > sia_cap)
	{
		CHIAKI_LOGI(stream_connection->log, "P5M: bitrate %u kbps lowered to %u kbps, the PS5's encoder limit at %u fps", sia_kbps, sia_cap, p5m_fps);
		sia_kbps = sia_cap;
	}
	const char *sia_bw = getenv("P5M_SIA_BW");
	if(sia_bw && *sia_bw)
		sia_kbps = (uint32_t)atoi(sia_bw);
	if(sia_kbps > 0)
	{
		msg.has_stream_info_ack_payload = true;
		msg.stream_info_ack_payload.has_bandwidth = true;
		msg.stream_info_ack_payload.bandwidth = sia_kbps;
		const char *sia_loss = getenv("P5M_SIA_LOSS");
		if(sia_loss && *sia_loss)
		{
			msg.stream_info_ack_payload.has_loss = true;
			msg.stream_info_ack_payload.loss = atof(sia_loss);
		}
		CHIAKI_LOGI(stream_connection->log, "P5M: streaminfo ack with bandwidth %u kbps", sia_kbps);
	}

	uint8_t buf[32];
	size_t buf_size;

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection streaminfo ack protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	buf_size = stream.bytes_written;
	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 9, buf, buf_size, NULL);
}

static ChiakiErrorCode stream_connection_send_disconnect(ChiakiStreamConnection *stream_connection)
{
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));

	msg.type = tkproto_TakionMessage_PayloadType_DISCONNECT;
	msg.has_disconnect_payload = true;
	msg.disconnect_payload.reason.arg = "Client Disconnecting";
	msg.disconnect_payload.reason.funcs.encode = chiaki_pb_encode_string;

	uint8_t buf[26];
	size_t buf_size;

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection disconnect protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	CHIAKI_LOGI(stream_connection->log, "StreamConnection sending Disconnect");

	buf_size = stream.bytes_written;
	ChiakiErrorCode err = chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf, buf_size, NULL);

	return err;
}

// P5M: registra cada combinação nova de pacote de áudio (byte de tipo, codec,
// tamanho da unidade), para ver se o console passa a mandar outra faixa.
static void p5m_log_audio_kind(ChiakiStreamConnection *stream_connection, ChiakiTakionAVPacket *packet)
{
	static uint32_t seen[16];
	static size_t seen_count;
	if(stream_connection->takion.version < 12 || !packet->data)
		return;
	uint8_t kind = packet->audio_kind;
	uint8_t unit_size = packet->audio_single_unit ? 0 : chiaki_takion_av_packet_audio_unit_size(packet);
	uint32_t key = ((uint32_t)kind << 16) | ((uint32_t)packet->codec << 8) | unit_size;
	for(size_t i = 0; i < seen_count; i++)
		if(seen[i] == key)
			return;
	if(seen_count < sizeof(seen) / sizeof(seen[0]))
		seen[seen_count++] = key;
	CHIAKI_LOGI(stream_connection->log, "[audio-packets] new audio packet kind 0x%02x (low nibble %u) codec %u unit size %u, units %u+%u fec, %zu bytes",
		kind, kind & 0xf, packet->codec, unit_size,
		chiaki_takion_av_packet_audio_source_units_count(packet),
		chiaki_takion_av_packet_audio_fec_units_count(packet), packet->data_size);
}

static void stream_connection_takion_av(ChiakiStreamConnection *stream_connection, ChiakiTakionAVPacket *packet)
{
	if(!packet->is_video)
		p5m_log_audio_kind(stream_connection, packet);
	chiaki_gkcrypt_decrypt(stream_connection->gkcrypt_remote, packet->key_pos + CHIAKI_GKCRYPT_BLOCK_SIZE, packet->data, packet->data_size);

	if(packet->is_video)
		chiaki_video_receiver_av_packet(stream_connection->video_receiver, packet);
	else if(packet->is_haptics)
	    chiaki_audio_receiver_av_packet(stream_connection->haptics_receiver, packet);
	else
		chiaki_audio_receiver_av_packet(stream_connection->audio_receiver, packet);
}

static ChiakiErrorCode stream_connection_send_heartbeat(ChiakiStreamConnection *stream_connection)
{
	tkproto_TakionMessage msg = { 0 };
	msg.type = tkproto_TakionMessage_PayloadType_HEARTBEAT;

	uint8_t buf[8];

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection heartbeat protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 1, buf, stream.bytes_written, NULL);
}

CHIAKI_EXPORT ChiakiErrorCode stream_connection_send_corrupt_frame(ChiakiStreamConnection *stream_connection, ChiakiSeqNum16 start, ChiakiSeqNum16 end)
{
	tkproto_TakionMessage msg = { 0 };
	msg.type = tkproto_TakionMessage_PayloadType_CORRUPTFRAME;
	msg.has_corrupt_payload = true;
	msg.corrupt_payload.start = start;
	msg.corrupt_payload.end = end;

	uint8_t buf[0x10];

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection heartbeat protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	CHIAKI_LOGW(stream_connection->log, "StreamConnection reporting corrupt frame(s) from %u to %u", (unsigned int)start, (unsigned int)end);
	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 2, buf, stream.bytes_written, NULL);
}

CHIAKI_EXPORT ChiakiErrorCode chiaki_stream_connection_set_video_paused(ChiakiStreamConnection *sc, bool paused)
{
	ChiakiErrorCode err = chiaki_mutex_lock(&sc->feedback_sender_mutex);
	if(err != CHIAKI_ERR_SUCCESS)
		return err;
	// Only while streaming: the feedback sender lives exactly that long.
	if(!sc->feedback_sender_active)
	{
		chiaki_mutex_unlock(&sc->feedback_sender_mutex);
		return CHIAKI_ERR_UNINITIALIZED;
	}
	if(sc->p5m_video_paused == paused)
	{
		chiaki_mutex_unlock(&sc->feedback_sender_mutex);
		return CHIAKI_ERR_SUCCESS;
	}
	tkproto_TakionMessage msg;
	memset(&msg, 0, sizeof(msg));
	msg.type = tkproto_TakionMessage_PayloadType_PAUSEMODE;
	msg.has_pause_state = true;
	msg.pause_state.pause_mode_state = tkproto_PauseModePayload_PauseModeState_VIDEO;
	msg.pause_state.enabled = paused;
	uint8_t buf[0x20];
	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	if(!pb_encode(&stream, tkproto_TakionMessage_fields, &msg))
	{
		chiaki_mutex_unlock(&sc->feedback_sender_mutex);
		CHIAKI_LOGE(sc->log, "StreamConnection pause protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}
	// Resuming: from here on pictures wait for a key frame. The P-frames that
	// come first reference pictures from before the pause (VideoToolbox -12909
	// in the 14/10 probe).
	if(!paused && sc->video_receiver)
		chiaki_video_receiver_set_waiting_for_idr(sc->video_receiver, true);
	err = chiaki_takion_send_message_data(&sc->takion, 1, 1, buf, stream.bytes_written, NULL);
	if(err == CHIAKI_ERR_SUCCESS)
		sc->p5m_video_paused = paused;
	chiaki_mutex_unlock(&sc->feedback_sender_mutex);
	CHIAKI_LOGI(sc->log, "P5M: video %s (stream window %s): %s", paused ? "paused" : "resumed",
		paused ? "hidden" : "visible again", chiaki_error_string(err));
	if(!paused && err == CHIAKI_ERR_SUCCESS)
		stream_connection_send_idr_request(sc);
	return err;
}

CHIAKI_EXPORT ChiakiErrorCode stream_connection_send_idr_request(ChiakiStreamConnection *stream_connection)
{
	tkproto_TakionMessage msg = { 0 };
	msg.type = tkproto_TakionMessage_PayloadType_IDRREQUEST;

	uint8_t buf[0x10];

	pb_ostream_t stream = pb_ostream_from_buffer(buf, sizeof(buf));
	bool pbr = pb_encode(&stream, tkproto_TakionMessage_fields, &msg);
	if(!pbr)
	{
		CHIAKI_LOGE(stream_connection->log, "StreamConnection IDR request protobuf encoding failed");
		return CHIAKI_ERR_UNKNOWN;
	}

	CHIAKI_LOGI(stream_connection->log, "StreamConnection requesting IDR frame");
	return chiaki_takion_send_message_data(&stream_connection->takion, 1, 2, buf, stream.bytes_written, NULL);
}
