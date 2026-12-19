// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include <chiaki/launchspec.h>
#include <chiaki/session.h>
#include <chiaki/base64.h>

#include "p5m_sonda.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static const char launchspec_fmt[] =
	"{"
		"\"sessionId\":\"sessionId4321\","
		"\"streamResolutions\":["
			"%s" // 0: um item, ou a escada (P5M)
		"],"
		"\"network\":{"
			"\"bwKbpsSent\":%u," // 3
			"%s" // P5M: bwKbpsStart e ccVersion, so com a escada
			"\"bwLoss\":0.001000,"
			"\"mtu\":%u," // 4
			"\"rtt\":%u," // 5
			"\"ports\":[53,2053]"
		"},"
		"\"slotId\":1,"
		"\"appSpecification\":{"
			"\"minFps\":30,"
			"\"minBandwidth\":0,"
			"\"extTitleId\":\"ps3\","
			"\"version\":1,"
			"\"timeLimit\":1,"
			"\"startTimeout\":100,"
			"\"afkTimeout\":100,"
			"\"afkTimeoutDisconnect\":100"
		"},"
		"\"konan\":{"
			"\"ps3AccessToken\":\"accessToken\","
			"\"ps3RefreshToken\":\"refreshToken\""
		"},\"requestGameSpecification\":{"
			"\"model\":\"bravia_tv\","
			"\"platform\":\"android\","
			"\"audioChannels\":\"5.1\","
			"\"language\":\"sp\","
			"\"acceptButton\":\"X\","
			"\"connectedControllers\":[\"xinput\",\"ds3\",\"ds4\"],"
			"\"yuvCoefficient\":\"bt601\","
			"\"videoEncoderProfile\":\"hw4.1\","
			"\"audioEncoderProfile\":\"audio1\"" // 6
			"%s"
		"},"
		"\"userProfile\":{"
			"\"onlineId\":\"psnId\","
			"\"npId\":\"npId\","
			"\"region\":\"US\","
			"\"languagesUsed\":[\"en\",\"jp\"]"
		"},"
		"%s" // 7
		"%s" // 8
		"%s" // 9
		"\"handshakeKey\":\"%s\"" // 10
	"}";

// P5M: teste de áudio multicanal. Com P5M_AUDIO_CHANNELS=n (0..4), declara no
// launch spec o perfil de canais pedido e a lista de perfis aceitos, no mesmo
// formato do app oficial. Perfis: 0 estéreo, 1 5.1, 2 7.1, 3 7.1.4, 4 estéreo.
// Os bitrates (kbps) são palpite: 64 por par de canais, como o estéreo de hoje.
static const char *p5m_audio_settings(char *buf, size_t buf_size)
{
	const char *env = getenv("P5M_AUDIO_CHANNELS");
	if(!env || !*env)
		return "";
	unsigned long profile = strtoul(env, NULL, 10);
	if(profile > 4)
		return "";
	static const unsigned channels[5] = { 2, 6, 8, 12, 2 };
	int w = snprintf(buf, buf_size,
		"\"audioChannelNumRP\":%lu,\"audioSettings\":{\"audioChannels\":[{\"name\":\"main\",\"fecMode\":1,\"settings\":[",
		profile);
	for(unsigned i = 0; i < 5 && w > 0 && (size_t)w < buf_size; i++)
		w += snprintf(buf + w, buf_size - (size_t)w,
			"%s{\"channels\":%u,\"sampleRate\":48000,\"samplesPerFrame\":480,\"bitrate\":%u,\"isRawPcm\":false,\"profileEnumType\":%u}",
			i ? "," : "", channels[i], channels[i] * 32, i);
	if(w > 0 && (size_t)w < buf_size)
		w += snprintf(buf + w, buf_size - (size_t)w, "]}]},");
	if(w < 0 || (size_t)w >= buf_size)
		return "";
	return buf;
}

/*
 * P5M: escada de resolucoes para o modo adaptativo (dev.246, sonda).
 *
 * O chiaki sempre pediu "adaptiveStreamMode: resize", mas com uma resolucao
 * so: o console nao tinha para onde descer, e numa rede ruim a imagem trava
 * em vez de baixar de qualidade. O app oficial (9.5.0) e o Asobi mandam, com o
 * modo ligado, a lista de degraus abaixo da escolhida (360p ate ela), mais
 * "bwKbpsStart" e "ccVersion": 3 no network; ai o console desce resolucao e
 * bitrate numa cena pesada e volta depois, sem reconectar. Ordem e "score" de
 * cada degrau nao vieram da engenharia reversa: a escolhida vai primeiro, com
 * a nota maior. O diario diz o que o console fez ("Decoder output size").
 */
static int p5m_escada(char *buf, size_t buf_size, unsigned w, unsigned h, unsigned fps, bool escada)
{
	static const unsigned degraus[][2] = { { 1920, 1080 }, { 1280, 720 }, { 960, 540 }, { 640, 360 } };
	int n = 0;
	unsigned score = 10;
	n += snprintf(buf + n, buf_size - (size_t)n,
		"{\"resolution\":{\"width\":%u,\"height\":%u},\"maxFps\":%u,\"score\":%u}", w, h, fps, score);
	if(!escada)
		return n;
	for(size_t i = 0; i < sizeof(degraus) / sizeof(degraus[0]); i++)
	{
		if(degraus[i][1] >= h || n <= 0 || (size_t)n >= buf_size)
			continue;
		score--;
		n += snprintf(buf + n, buf_size - (size_t)n,
			",{\"resolution\":{\"width\":%u,\"height\":%u},\"maxFps\":%u,\"score\":%u}",
			degraus[i][0], degraus[i][1], fps, score);
	}
	return n;
}

CHIAKI_EXPORT int chiaki_launchspec_format(char *buf, size_t buf_size, ChiakiLaunchSpec *launch_spec)
{
	char handshake_key_b64[CHIAKI_HANDSHAKE_KEY_SIZE * 2];
	ChiakiErrorCode err = chiaki_base64_encode(launch_spec->handshake_key, CHIAKI_HANDSHAKE_KEY_SIZE, handshake_key_b64, sizeof(handshake_key_b64));
	if(err != CHIAKI_ERR_SUCCESS)
		return -1;

	char *extras[3];
	if(chiaki_target_is_ps5(launch_spec->target)) // TODO: probably also for ps4, but only 12
	{
		extras[0] = ",\"adaptiveStreamMode\": \"resize\"";
		extras[1] = chiaki_codec_is_h265(launch_spec->codec)
			? "\"videoCodec\":\"hevc\","
			: "\"videoCodec\":\"avc\",";
		extras[2] = chiaki_codec_is_hdr(launch_spec->codec)
			? "\"dynamicRange\":\"HDR\","
			: "\"dynamicRange\":\"SDR\",";
	}
	else
		extras[0] = extras[1] = extras[2] = "";

	// P5M: o app oficial (9.5.0) tem tres valores para maxFps: 30, 60 e 999,
	// este ultimo o "sem teto" que ele pede quando o quadro e variavel. A
	// sonda pede o mesmo, para ver se o PS5 passa de 60 num jogo de 120 Hz.
	// O decodificador e o resto do chiaki continuam com o max_fps do perfil.
	unsigned int max_fps = launch_spec->max_fps;
	int sonda_fps = p5m_sonda("p5m_probe_max_fps");
	if(sonda_fps > 0)
		max_fps = (unsigned int)sonda_fps;
	// P5M probes on desktop: P5M_PROBE_MAX_FPS=n asks the PS5 for maxFps n,
	// P5M_PROBE_RES=WxH declares that resolution in the launch spec (the
	// decoder follows the SPS, so nothing else needs to change).
	const char *probe_fps = getenv("P5M_PROBE_MAX_FPS");
	if(probe_fps && atoi(probe_fps) > 0)
		max_fps = (unsigned int)atoi(probe_fps);
	unsigned int spec_w = launch_spec->width, spec_h = launch_spec->height;
	const char *probe_res = getenv("P5M_PROBE_RES");
	unsigned int pw = 0, ph = 0;
	if(probe_res && sscanf(probe_res, "%ux%u", &pw, &ph) == 2 && pw && ph)
	{
		spec_w = pw;
		spec_h = ph;
	}
	char audio_settings[768];
	const char *audio = chiaki_target_is_ps5(launch_spec->target) ? p5m_audio_settings(audio_settings, sizeof(audio_settings)) : "";

	const bool escada = chiaki_target_is_ps5(launch_spec->target) && p5m_sonda("p5m_probe_adaptive_ladder") > 0;
	char resolucoes[512];
	if(p5m_escada(resolucoes, sizeof(resolucoes), spec_w, spec_h, max_fps, escada) <= 0
			|| strlen(resolucoes) >= sizeof(resolucoes) - 1)
		return -1;
	char rede[96] = "";
	if(escada)
		snprintf(rede, sizeof(rede), "\"bwKbpsStart\":%u,\"ccVersion\":3,", launch_spec->bw_kbps_sent);
	// O oficial grava o modo tambem no raiz, nao so dentro do
	// requestGameSpecification, que e onde o chiaki o pos.
	char raiz[96];
	if(escada)
	{
		snprintf(raiz, sizeof(raiz), "\"adaptiveStreamMode\":\"resize\",%s", extras[1]);
		extras[1] = raiz;
	}

	int written = snprintf(buf, buf_size, launchspec_fmt,
			resolucoes,
			launch_spec->bw_kbps_sent, rede, launch_spec->mtu, launch_spec->rtt,
			extras[0], extras[1], extras[2], audio, handshake_key_b64);
	if(written < 0 || written >= buf_size)
		return -1;
	// P5M probes (RE round 11, official requestGameSpecification fields):
	// P5M_ENC_PROFILE=hw5.1 replaces the encoder profile "hw4.1" (HEVC level
	// 4.1 tops out near 2.2 Mpixel, below 1440p); P5M_SLICE_ENCODE=n adds
	// "sliceEncodeEnabled":n (the official client sends it only when set).
	const char *prof = getenv("P5M_ENC_PROFILE");
	const char *slice = getenv("P5M_SLICE_ENCODE");
	if((prof && *prof) || (slice && *slice))
	{
		char tmp[8192];
		if((size_t)written >= sizeof(tmp))
			return written;
		memcpy(tmp, buf, (size_t)written + 1);
		char *at = strstr(tmp, "\"videoEncoderProfile\":\"hw4.1\"");
		char *audio_at = strstr(tmp, "\"audioEncoderProfile\":\"audio1\"");
		if(!at || !audio_at || audio_at < at)
			return written;
		const char *tail = audio_at + strlen("\"audioEncoderProfile\":\"audio1\"");
		*at = '\0';
		char slice_part[48] = "";
		if(slice && *slice)
			snprintf(slice_part, sizeof(slice_part), ",\"sliceEncodeEnabled\":%d", atoi(slice));
		int w2 = snprintf(buf, buf_size, "%s\"videoEncoderProfile\":\"%s\",\"audioEncoderProfile\":\"audio1\"%s%s",
				tmp, (prof && *prof) ? prof : "hw4.1", slice_part, tail);
		if(w2 < 0 || (size_t)w2 >= buf_size)
			return -1;
		written = w2;
	}
	return written;
}
