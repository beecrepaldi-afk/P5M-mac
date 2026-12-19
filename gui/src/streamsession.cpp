// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include <streamsession.h>
#include "macAudioReserve.h"
#include <cmath>
#include <settings.h>
#include <controllermanager.h>

#include <chiaki/base64.h>
#include <chiaki/streamconnection.h>
#include <chiaki/remote/holepunch.h>
#include <chiaki/session.h>
#include <chiaki/time.h>
#include <string>
#include "../../lib/src/utils.h"

#include <QKeyEvent>
#include <QSettings>
#ifdef Q_OS_MACOS
#include "macStreamActivity.h"
#endif
#include <QCoreApplication>
#include <QPointer>
#include <QThread>
#include <QMutexLocker>
#include <QtMath>
#include <atomic>

#include <algorithm>

#include <cstring>

#define SETSU_UPDATE_INTERVAL_MS 4
#define STEAMDECK_UPDATE_INTERVAL_MS 4
#define STEAMDECK_HAPTIC_INTERVAL_MS 10 // check every interval
#define STEAMDECK_HAPTIC_CONNECT_DELAY_MS 1100
#define NEW_DPAD_TOUCH_INTERVAL_MS 500
#define DPAD_TOUCH_UPDATE_INTERVAL_MS 10
#define STEAMDECK_HAPTIC_PACKETS_PER_ANALYSIS 4 // send packets every interval * packets per analysis
#define RUMBLE_HAPTICS_PACKETS_PER_RUMBLE 3
#define STEAMDECK_HAPTIC_SAMPLING_RATE 3000
// DualShock4 touchpad is 1920 x 942
#define PS4_TOUCHPAD_MAX_X 1920.0f
#define PS4_TOUCHPAD_MAX_Y 942.0f
// DualSense touchpad is 1919 x 1079
#define PS5_TOUCHPAD_MAX_X 1919.0f
#define PS5_TOUCHPAD_MAX_Y 1079.0f
#define SESSION_RETRY_SECONDS 20
// P5M: wait between session requests while the console still says "already in use".
// Upstream passed SESSION_RETRY_SECONDS / 3 as milliseconds, which hammered the
// console about 60 times a second (measured 08/10/2026: ~290 requests in 5 s).
#define SESSION_RETRY_INTERVAL_MS 500
#define HAPTIC_RUMBLE_MIN_STRENGTH 100

#define MICROPHONE_SAMPLES 480
#ifdef Q_OS_LINUX
#define DUALSENSE_AUDIO_DEVICE_NEEDLE "DualSense"
#else
#define DUALSENSE_AUDIO_DEVICE_NEEDLE "Wireless Controller"
#endif
#if CHIAKI_GUI_ENABLE_SPEEX
#define ECHO_QUEUE_MAX 40
#endif
// Highest bitrate the learning will ask the PS5 for (kbps).
static constexpr unsigned LEARN_MAX_KBPS = 100000;

static FILE *p5m_dump_video = nullptr, *p5m_dump_times = nullptr;
static bool p5m_dumping_video_sample_cb(uint8_t *buf, size_t buf_size, int32_t frames_lost, bool frame_recovered, void *user)
{
	if(p5m_dump_video)
	{
		fwrite(buf, 1, buf_size, p5m_dump_video);
		fflush(p5m_dump_video);
	}
	if(p5m_dump_times)
		fprintf(p5m_dump_times, "%.6f,%zu,%d,%d\n", chiaki_time_now_monotonic_us() / 1e6, buf_size, (int)frames_lost, frame_recovered ? 1 : 0);
	if(p5m_dump_times)
		fflush(p5m_dump_times);
	return chiaki_ffmpeg_decoder_video_sample_cb(buf, buf_size, frames_lost, frame_recovered, user);
}

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
class SdeckHapticsWorker : public QObject
{
	public:
		SdeckHapticsWorker(SDeck *sdeck, QMutex *sdeck_mutex, ChiakiLog *log)
			: sdeck(sdeck), sdeck_mutex(sdeck_mutex), log(log)
		{
		}

		~SdeckHapticsWorker() override
		{
			Stop();
		}

		bool Start()
		{
			if(running || !sdeck || !sdeck_mutex)
				return false;

			const int num_channels = 2; // Left and right haptics
			const uint32_t samples_per_packet = 120 * sizeof(uint8_t) / (2.0 * sizeof(int16_t));
			sdeck_queue_segment = samples_per_packet * STEAMDECK_HAPTIC_PACKETS_PER_ANALYSIS;
			{
				QMutexLocker locker(sdeck_mutex);
				if(sdeck_haptic_init(sdeck, sdeck_queue_segment) < 0)
				{
					CHIAKI_LOGE(log, "Steam Deck Haptics Audio could not be connected :(");
					sdeck_haptic_fini(sdeck);
					return false;
				}
			}

			sdeck_haptics_senderl = static_cast<int16_t *>(calloc(sdeck_queue_segment, sizeof(int16_t)));
			if(!sdeck_haptics_senderl)
			{
				CHIAKI_LOGE(log, "Steam Deck Haptics senderl buf could not be allocated :(");
				sdeck_haptic_fini(sdeck);
				return false;
			}
			sdeck_haptics_senderr = static_cast<int16_t *>(calloc(sdeck_queue_segment, sizeof(int16_t)));
			if(!sdeck_haptics_senderr)
			{
				CHIAKI_LOGE(log, "Steam Deck Haptics senderr buf could not be allocated :(");
				sdeck_haptic_fini(sdeck);
				free(sdeck_haptics_senderl);
				sdeck_haptics_senderl = nullptr;
				return false;
			}

			CHIAKI_LOGI(log,
			            "Steam Deck Haptics Audio opened with %d channels @ %d Hz with %u samples per audio analysis.",
			            num_channels,
			            STEAMDECK_HAPTIC_SAMPLING_RATE,
			            sdeck_queue_segment);
			sdeck_hapticl.reserve(20);
			sdeck_hapticr.reserve(20);
			sdeck_last_haptic = chiaki_time_now_monotonic_ms();
			running = true;

			timer = new QTimer(this);
			connect(timer, &QTimer::timeout, this, [this] {
				ProcessQueuedHaptics();
			});
			timer->start(STEAMDECK_HAPTIC_PACKETS_PER_ANALYSIS * STEAMDECK_HAPTIC_INTERVAL_MS);
			return true;
		}

		void Stop()
		{
			running = false;
			if(timer)
			{
				timer->stop();
				delete timer;
				timer = nullptr;
			}
			sdeck_hapticl.clear();
			sdeck_hapticr.clear();
			if(sdeck_haptics_senderl)
			{
				free(sdeck_haptics_senderl);
				sdeck_haptics_senderl = nullptr;
			}
			if(sdeck_haptics_senderr)
			{
				free(sdeck_haptics_senderr);
				sdeck_haptics_senderr = nullptr;
			}
		}

		void EnqueueHaptics(haptic_packet_t packetl, haptic_packet_t packetr)
		{
			if(!running)
				return;
			sdeck_hapticl.enqueue(packetl);
			sdeck_hapticr.enqueue(packetr);
		}

	private:
		void ProcessQueuedHaptics()
		{
			if(!running || !sdeck_haptics_senderl || !sdeck_haptics_senderr)
				return;

			haptic_packet_t haptic_packetl = {}, haptic_packetr = {};
			bool changedl = false, changedr = false;
			for(uint64_t i = 0; i < STEAMDECK_HAPTIC_PACKETS_PER_ANALYSIS; i++)
			{
				uint64_t current_tick = sdeck_last_haptic + i * STEAMDECK_HAPTIC_INTERVAL_MS;
				if(!sdeck_hapticl.isEmpty())
				{
					uint64_t next_timestamp = sdeck_hapticl.head().timestamp;
					if(next_timestamp > (current_tick + STEAMDECK_HAPTIC_INTERVAL_MS))
						memset(sdeck_haptics_senderl + 30 * i, 0, 30 * sizeof(int16_t));
					else
					{
						haptic_packetl = sdeck_hapticl.dequeue();
						memcpy(sdeck_haptics_senderl + 30 * i, haptic_packetl.haptic_packet, 30 * sizeof(int16_t));
						changedl = true;
					}
				}
				else
					memset(sdeck_haptics_senderl + 30 * i, 0, 30 * sizeof(int16_t));

				if(!sdeck_hapticr.isEmpty())
				{
					uint64_t next_timestamp = sdeck_hapticr.head().timestamp;
					if(next_timestamp > (current_tick + STEAMDECK_HAPTIC_INTERVAL_MS))
						memset(sdeck_haptics_senderr + 30 * i, 0, 30 * sizeof(int16_t));
					else
					{
						haptic_packetr = sdeck_hapticr.dequeue();
						memcpy(sdeck_haptics_senderr + 30 * i, haptic_packetr.haptic_packet, 30 * sizeof(int16_t));
						changedr = true;
					}
				}
				else
					memset(sdeck_haptics_senderr + 30 * i, 0, 30 * sizeof(int16_t));
			}

			if(!changedl || sdeck_skipl)
				sdeck_skipl = false;
			else
			{
				int intervals = 0;
				{
					QMutexLocker locker(sdeck_mutex);
					intervals = play_pcm_haptic(sdeck, TRACKPAD_LEFT, sdeck_haptics_senderl, sdeck_queue_segment, STEAMDECK_HAPTIC_SAMPLING_RATE);
				}
				if(intervals < 0)
					CHIAKI_LOGE(log, "Failed to submit haptics audio to SteamDeck");
				else if(intervals == 2)
					sdeck_skipl = true;
			}
			if(!changedr || sdeck_skipr)
				sdeck_skipr = false;
			else
			{
				int intervals = 0;
				{
					QMutexLocker locker(sdeck_mutex);
					intervals = play_pcm_haptic(sdeck, TRACKPAD_RIGHT, sdeck_haptics_senderr, sdeck_queue_segment, STEAMDECK_HAPTIC_SAMPLING_RATE);
				}
				if(intervals < 0)
					CHIAKI_LOGE(log, "Failed to submit haptics audio to SteamDeck");
				else if(intervals == 2)
					sdeck_skipr = true;
			}
			sdeck_last_haptic = chiaki_time_now_monotonic_ms();
		}

		SDeck *sdeck = nullptr;
		QMutex *sdeck_mutex = nullptr;
		ChiakiLog *log = nullptr;
		QTimer *timer = nullptr;
		QQueue<haptic_packet_t> sdeck_hapticl;
		QQueue<haptic_packet_t> sdeck_hapticr;
		int16_t *sdeck_haptics_senderl = nullptr;
		int16_t *sdeck_haptics_senderr = nullptr;
		int sdeck_queue_segment = 0;
		uint64_t sdeck_last_haptic = 0;
		bool sdeck_skipl = false;
		bool sdeck_skipr = false;
		bool running = false;
};
#endif

static bool isLocalAddress(QString host)
{
    if(host.contains("."))
    {
        if(host.startsWith("10."))
            return true;
        else if(host.startsWith("192.168."))
            return true;
        for (int j = 16; j < 32; j++)
        {
            if(host.startsWith(QString("172.") + QString::number(j) + QString(".")))
                return true;
        }
    }
    else if(host.contains(":"))
    {
        if(host.startsWith("FC", Qt::CaseInsensitive))
            return true;
        if(host.startsWith("FD", Qt::CaseInsensitive))
            return true;
    }
    return false;
}

StreamSessionConnectInfo::StreamSessionConnectInfo(
		Settings *settings,
		ChiakiTarget target,
		QString host,
		QString nickname,
		QByteArray regist_key,
		QByteArray morning,
		QString initial_login_pin,
		QString duid,
		bool auto_regist,
		bool fullscreen, 
		bool zoom, 
		bool stretch)
	: settings(settings)
{
	key_map = settings->GetControllerMappingForDecoding();
	decoder = settings->GetDecoder();
	hw_decoder = settings->GetHardwareDecoder();
	hw_device_ctx = nullptr;
	audio_out_device = settings->GetAudioOutDevice();
	audio_in_device = settings->GetAudioInDevice();
	log_level_mask = settings->GetLogLevelMask();
	log_sanitize = settings->GetLogSanitize();
	audio_volume = settings->GetAudioVolume();
	mac_spatial_audio = settings->GetMacSpatialAudio();
	mac_head_tracking = settings->GetMacHeadTracking();
	log_file = CreateLogFilename();
	// local connection
	if(duid.isEmpty() && isLocalAddress(host))
		video_profile = chiaki_target_is_ps5(target) ? settings->GetVideoProfileLocalPS5(): settings->GetVideoProfileLocalPS4();
	// remote connection
	else
		video_profile = chiaki_target_is_ps5(target) ? settings->GetVideoProfileRemotePS5(): settings->GetVideoProfileRemotePS4();
	// P5M: frame generation replaces the repeats the PS5 sends when a 30 fps
	// game is streamed at 60. Asked for 30, the PS5 sends no repeats and frame
	// generation has nothing to work on, so ask for 60 while it is on.
	if(settings->GetFrameGenEnabled() && video_profile.max_fps < 60)
		video_profile.max_fps = 60;
	this->target = target;
	this->nickname = std::move(nickname);
	this->host = std::move(host);
	this->regist_key = std::move(regist_key);
	this->morning = std::move(morning);
	this->initial_login_pin = std::move(initial_login_pin);
	audio_buffer_size = settings->GetAudioBufferSize();
	this->fullscreen = fullscreen;
	this->zoom = zoom;
	this->stretch = stretch;
	const bool keyboard_controller_enabled_setting = settings->GetKeyboardEnabled();
	this->keyboard_controller_enabled = keyboard_controller_enabled_setting;
	this->mouse_touch_enabled = settings->GetMouseTouchEnabled();
	this->enable_keyboard = false;
	this->enable_dualsense = true;
	this->enable_idr_on_fec_failure = settings->GetIDROnFECFailureEnabled();
	this->rumble_haptics_intensity = settings->GetRumbleHapticsIntensity();
	this->buttons_by_pos = settings->GetButtonsByPosition();
	this->start_mic_unmuted = settings->GetStartMicUnmuted();
	this->port_guessing_enabled = settings->GetPortGuessingEnabled();
	this->port_guess_count = settings->GetPortGuessCount();
	this->port_guess_socket_count = settings->GetPortGuessSocketCount();
	this->packet_loss_max = settings->GetPacketLossReportedMax();
	this->bitrate_auto_mode = settings->GetBitrateAutoMode();
	this->audio_video_disabled = settings->GetAudioVideoDisabled();
	// P5M: the PS5's own vibration setting is the one control; a second
	// scale here only doubled it (and a stale value silently weakened it).
	this->haptic_override = 1.0f;
	this->mac_bt_haptics = settings->GetMacBluetoothHaptics();
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	this->enable_steamdeck_haptics = settings->GetSteamDeckHapticsEnabled();
	this->vertical_sdeck = settings->GetVerticalDeckEnabled();
#endif
#if CHIAKI_GUI_ENABLE_SPEEX
	this->speech_processing_enabled = settings->GetSpeechProcessingEnabled();
	this->noise_suppress_level = settings->GetNoiseSuppressLevel();
	this->echo_suppress_level = settings->GetEchoSuppressLevel();
#endif
	this->psn_token = settings->GetPsnAuthToken();
	this->psn_account_id = settings->GetPsnAccountId();
	this->duid = std::move(duid);
	this->auto_regist = auto_regist;
	this->dpad_touch_increment = settings->GetDpadTouchEnabled() ? settings->GetDpadTouchIncrement(): 0;
	this->dpad_touch_shortcut1 = settings->GetDpadTouchShortcut1();
	if(this->dpad_touch_shortcut1 > 0)
		this->dpad_touch_shortcut1 = 1 << (this->dpad_touch_shortcut1 - 1);
	this->dpad_touch_shortcut2 = settings->GetDpadTouchShortcut2();
	if(this->dpad_touch_shortcut2 > 0)
		this->dpad_touch_shortcut2 = 1 << (this->dpad_touch_shortcut2 - 1);
	this->dpad_touch_shortcut3 = settings->GetDpadTouchShortcut3();
	if(this->dpad_touch_shortcut3 > 0)
		this->dpad_touch_shortcut3 = 1 << (this->dpad_touch_shortcut3 - 1);
	this->dpad_touch_shortcut4 = settings->GetDpadTouchShortcut4();
	if(this->dpad_touch_shortcut4 > 0)
		this->dpad_touch_shortcut4 = 1 << (this->dpad_touch_shortcut4 - 1);
}

static void AudioSettingsCb(uint32_t channels, uint32_t rate, void *user);
static void AudioFrameCb(int16_t *buf, size_t samples_count, void *user);
static void HapticsFrameCb(uint8_t *buf, size_t buf_size, void *user);
#ifdef Q_OS_MACOS
static void MacMicRequestCb(Authorization authorization, void *user);
#endif
static void CantDisplayCb(void *user, bool cant_display);
static void EventCb(ChiakiEvent *event, void *user);
#if CHIAKI_GUI_ENABLE_SETSU
static void SessionSetsuCb(SetsuEvent *event, void *user);
#endif
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
static void SessionSDeckCb(SDeckEvent *event, void *user);
#endif
static void FfmpegFrameCb(ChiakiFfmpegDecoder *decoder, void *user);

StreamSession::StreamSession(const StreamSessionConnectInfo &connect_info, QObject *parent)
	: QObject(parent),
		log(this, connect_info.log_level_mask, connect_info.log_file, connect_info.log_sanitize),
	ffmpeg_decoder(nullptr),
#if CHIAKI_LIB_ENABLE_PI_DECODER
	pi_decoder(nullptr),
#endif
	audio_out(0),
	audio_in(0),
	haptics_output(0),
	haptics_handheld(0),
	session_started(false),
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	sdeck(nullptr),
#endif
#if CHIAKI_GUI_ENABLE_SPEEX
		echo_resampler_buf(nullptr),
		mic_resampler_buf(nullptr),
#endif
	haptics_resampler_buf(nullptr),
	holepunch_session(nullptr),
	rumble_multiplier(1),
	ps5_rumble_intensity(0x00),
	ps5_trigger_intensity(0x00),
	rumble_haptics_connected(false),
	rumble_haptics_on(false)
{
	mic_buf.buf = nullptr;
	connected = false;
	muted = true;
	mic_connected = false;
	port_guessing_enabled = connect_info.port_guessing_enabled;
	port_guess_count = connect_info.port_guess_count;
	port_guess_socket_count = connect_info.port_guess_socket_count;
#ifdef Q_OS_MACOS
	mic_authorization = false;
#endif
	allow_unmute = false;
	dpad_regular = true;
	dpad_regular_touch_switched = false;
	rumble_haptics_intensity = RumbleHapticsIntensity::Off;
	input_block = 0;
	player_index = 0;
	memset(led_color, 0, sizeof(led_color));
	led_brightness = 0;
	packet_loss_max = connect_info.packet_loss_max;
	ChiakiErrorCode err;
#if CHIAKI_LIB_ENABLE_PI_DECODER
	if(connect_info.decoder == Decoder::Pi)
	{
		pi_decoder = CHIAKI_NEW(ChiakiPiDecoder);
		if(chiaki_pi_decoder_init(pi_decoder, log.GetChiakiLog()) != CHIAKI_ERR_SUCCESS)
			throw ChiakiException("Failed to initialize Raspberry Pi Decoder");
	}
	else
	{
#endif
		ffmpeg_decoder = new ChiakiFfmpegDecoder;
		ChiakiLogSniffer sniffer;
		chiaki_log_sniffer_init(&sniffer, CHIAKI_LOG_ALL, GetChiakiLog());
		err = chiaki_ffmpeg_decoder_init(ffmpeg_decoder,
				chiaki_log_sniffer_get_log(&sniffer),
				chiaki_target_is_ps5(connect_info.target) ? connect_info.video_profile.codec : CHIAKI_CODEC_H264,
				connect_info.video_profile.max_fps,
				connect_info.hw_decoder.isEmpty() ? NULL : connect_info.hw_decoder.toUtf8().constData(),
				connect_info.hw_device_ctx, FfmpegFrameCb, this);
		if(err != CHIAKI_ERR_SUCCESS)
		{
			QString log = QString::fromUtf8(chiaki_log_sniffer_get_buffer(&sniffer));
			chiaki_log_sniffer_fini(&sniffer);
			throw ChiakiException("Failed to initialize FFMPEG Decoder:\n" + log);
		}
		chiaki_log_sniffer_fini(&sniffer);
		ffmpeg_decoder->log = GetChiakiLog();
#if CHIAKI_LIB_ENABLE_PI_DECODER
	}
#endif
	audio_volume = connect_info.audio_volume;
#ifdef Q_OS_MACOS
	mac_spatial_audio = connect_info.mac_spatial_audio;
	mac_head_tracking = connect_info.mac_head_tracking;
#endif
	start_mic_unmuted = connect_info.start_mic_unmuted;
	audio_out_device_name = connect_info.audio_out_device;
	audio_in_device_name = connect_info.audio_in_device;

	chiaki_opus_decoder_init(&opus_decoder, log.GetChiakiLog());
	chiaki_opus_encoder_init(&opus_encoder, log.GetChiakiLog());
#if CHIAKI_GUI_ENABLE_SPEEX
	speech_processing_enabled = connect_info.speech_processing_enabled;
	if(speech_processing_enabled)
	{
		echo_state = speex_echo_state_init(MICROPHONE_SAMPLES, MICROPHONE_SAMPLES * 10);
		preprocess_state = speex_preprocess_state_init(MICROPHONE_SAMPLES, MICROPHONE_SAMPLES * 100);
		int32_t noise_suppress_level = -1 * connect_info.noise_suppress_level;
		int32_t echo_suppress_level = -1 * connect_info.echo_suppress_level;
		speex_preprocess_ctl(preprocess_state, SPEEX_PREPROCESS_SET_ECHO_STATE, echo_state);
		speex_preprocess_ctl(preprocess_state, SPEEX_PREPROCESS_SET_NOISE_SUPPRESS, &noise_suppress_level);
		speex_preprocess_ctl(preprocess_state, SPEEX_PREPROCESS_GET_NOISE_SUPPRESS, &noise_suppress_level);
		CHIAKI_LOGI(GetChiakiLog(), "Noise suppress level is %i dB", noise_suppress_level);
		speex_preprocess_ctl(preprocess_state, SPEEX_PREPROCESS_SET_ECHO_SUPPRESS, &echo_suppress_level);
		speex_preprocess_ctl(preprocess_state, SPEEX_PREPROCESS_GET_ECHO_SUPPRESS, &echo_suppress_level);
		CHIAKI_LOGI(GetChiakiLog(), "Echo suppress level is %i dB", echo_suppress_level);
		CHIAKI_LOGI(GetChiakiLog(), "Started microphone echo cancellation and noise suppression");
	}
#endif
	audio_buffer_size = connect_info.audio_buffer_size;
	mouse_touch_enabled = connect_info.mouse_touch_enabled;
	keyboard_controller_enabled = connect_info.keyboard_controller_enabled;
	host = connect_info.host;
	QByteArray host_str = connect_info.host.toUtf8();

	ChiakiConnectInfo chiaki_connect_info = {};
	chiaki_connect_info.ps5 = chiaki_target_is_ps5(connect_info.target);
	chiaki_connect_info.host = host_str.constData();
	chiaki_connect_info.video_profile = connect_info.video_profile;
	// Two output blocks queued until this network has taught us better.
	audio_target_ms = 2.0 * audio_buffer_size / (sizeof(int16_t) * 2) * 1000.0 / audio_out_rate;
#ifdef Q_OS_MACOS
	{
		// P5M learning: what this network allowed last time (per router,
		// home and away apart). The bitrate setting is only where a new
		// network starts: clean sessions keep climbing until the network
		// loses packets, and that point becomes the ceiling.
		const bool local = connect_info.duid.isEmpty() && isLocalAddress(connect_info.host);
		QString net = macNetworkKey();
		if(!net.isEmpty())
		{
			learn_key = QStringLiteral("learn/%1-%2").arg(local ? QStringLiteral("local") : QStringLiteral("remote"), net.replace(QLatin1Char(':'), QLatin1Char('-')));
			QSettings learn;
			learn_cap_kbps = learn.value(learn_key + QStringLiteral("/bad_kbps"), 0).toUInt();
			// Same modes as the Quest: off keeps the setting; only lowers
			// treats it as the ceiling; up and down starts there.
			learn_bitrate = connect_info.bitrate_auto_mode != 0;
			learn_ceiling_kbps = connect_info.bitrate_auto_mode == 1 ? chiaki_connect_info.video_profile.bitrate : 0;
			const unsigned learned = learn.value(learn_key + QStringLiteral("/bitrate_kbps"), 0).toUInt();
			// A bitrate chosen above the learning ceiling (150-250 Mbps) is
			// kept unless this network already lost packets at or below it.
			const unsigned chosen = chiaki_connect_info.video_profile.bitrate;
			const bool high_choice = chosen > LEARN_MAX_KBPS && !(learn_cap_kbps && learn_cap_kbps <= chosen);
			if(learned && learn_bitrate && !high_choice)
				chiaki_connect_info.video_profile.bitrate = std::min(learned, learn_ceiling_kbps ? learn_ceiling_kbps : LEARN_MAX_KBPS);
			learn_used_kbps = chiaki_connect_info.video_profile.bitrate;
			const double queue = learn.value(learn_key + QStringLiteral("/audio_queue_ms"), 0).toDouble();
			if(queue > 0)
				audio_target_ms = queue;
		}
	}
#endif
	requested_kbps = chiaki_connect_info.video_profile.bitrate;
	// P5M experiment: P5M_STREAM_SIZE=WxH asks the console for another size.
	if(const char *size = getenv("P5M_STREAM_SIZE"))
	{
		unsigned w = 0, h = 0;
		if(sscanf(size, "%ux%u", &w, &h) == 2 && w && h)
		{
			chiaki_connect_info.video_profile.width = w;
			chiaki_connect_info.video_profile.height = h;
		}
	}
	chiaki_connect_info.video_profile_auto_downgrade = true;
	chiaki_connect_info.enable_keyboard = false;
	chiaki_connect_info.enable_idr_on_fec_failure = connect_info.enable_idr_on_fec_failure;
	chiaki_connect_info.enable_dualsense = connect_info.enable_dualsense;
	chiaki_connect_info.packet_loss_max = connect_info.packet_loss_max;
	chiaki_connect_info.auto_regist = connect_info.auto_regist;
	chiaki_connect_info.audio_video_disabled = connect_info.audio_video_disabled;

	dpad_touch_shortcut1 = connect_info.dpad_touch_shortcut1;
	dpad_touch_shortcut2 = connect_info.dpad_touch_shortcut2;
	dpad_touch_shortcut3 = connect_info.dpad_touch_shortcut3;
	dpad_touch_shortcut4 = connect_info.dpad_touch_shortcut4;
	haptic_override = connect_info.haptic_override;
#ifdef Q_OS_MACOS
	mac_bt_haptics = connect_info.mac_bt_haptics;
#endif
#if CHIAKI_LIB_ENABLE_PI_DECODER
	if(connect_info.decoder == Decoder::Pi && chiaki_connect_info.video_profile.codec != CHIAKI_CODEC_H264)
	{
		CHIAKI_LOGW(GetChiakiLog(), "A codec other than H264 was requested for Pi Decoder. Falling back to it.");
		chiaki_connect_info.video_profile.codec = CHIAKI_CODEC_H264;
	}
#endif
	if(connect_info.duid.isEmpty())
	{
		if(connect_info.regist_key.size() != sizeof(chiaki_connect_info.regist_key))
			throw ChiakiException("RegistKey invalid");
		memcpy(chiaki_connect_info.regist_key, connect_info.regist_key.constData(), sizeof(chiaki_connect_info.regist_key));

		if(connect_info.morning.size() != sizeof(chiaki_connect_info.morning))
			throw ChiakiException("Morning invalid");
		memcpy(chiaki_connect_info.morning, connect_info.morning.constData(), sizeof(chiaki_connect_info.morning));
	}

	if(chiaki_connect_info.ps5)
	{
		PS_TOUCHPAD_MAX_X = PS5_TOUCHPAD_MAX_X;
		PS_TOUCHPAD_MAX_Y = PS5_TOUCHPAD_MAX_Y;
	}
	else
	{
		PS_TOUCHPAD_MAX_X = PS4_TOUCHPAD_MAX_X;
		PS_TOUCHPAD_MAX_Y = PS4_TOUCHPAD_MAX_Y;
	}

	chiaki_controller_state_set_idle(&keyboard_state);
	chiaki_controller_state_set_idle(&touch_state);
	touch_tracker=QMap<int, uint8_t>();
	mouse_touch_id=-1;
	dpad_touch_id =-1;
	chiaki_controller_state_set_idle(&dpad_touch_state);
	dpad_touch_value = QPair<uint16_t, uint16_t>(0,0);
	dpad_touch_increment = connect_info.dpad_touch_increment;
	dpad_touch_timer = new QTimer(this);
	connect(dpad_touch_timer, &QTimer::timeout, this, &StreamSession::DpadSendFeedbackState);
	dpad_touch_timer->setInterval(DPAD_TOUCH_UPDATE_INTERVAL_MS);
	dpad_touch_stop_timer = new QTimer(this);
	dpad_touch_stop_timer->setSingleShot(true);
	connect(dpad_touch_stop_timer, &QTimer::timeout, this, [this]{
		if(dpad_touch_id >= 0)
		{
			dpad_touch_timer->stop();
			chiaki_controller_state_stop_touch(&dpad_touch_state, (uint8_t)dpad_touch_id);
			dpad_touch_id = -1;
			SendFeedbackState();
		}
	});
	// If duid isn't empty connect with psn
	chiaki_connect_info.holepunch_session = NULL;
	if(!connect_info.duid.isEmpty())
	{
		err = InitiatePsnConnection(connect_info.psn_token);
		if (err != CHIAKI_ERR_SUCCESS)
			throw ChiakiException("Psn Connection Failed " + QString::fromLocal8Bit(chiaki_error_string(err)));
		chiaki_connect_info.holepunch_session = holepunch_session;
        QByteArray psn_account_id = QByteArray::fromBase64(connect_info.psn_account_id.toUtf8());
        if (psn_account_id.size() != CHIAKI_PSN_ACCOUNT_ID_SIZE) {
            throw ChiakiException((tr("Invalid Account-ID"), tr("The PSN Account-ID must be exactly %1 bytes encoded as base64.")).arg(CHIAKI_PSN_ACCOUNT_ID_SIZE));
        }
        memcpy(chiaki_connect_info.psn_account_id, psn_account_id.constData(), CHIAKI_PSN_ACCOUNT_ID_SIZE);
	}
	err = chiaki_session_init(&session, &chiaki_connect_info, GetChiakiLog());
	if(err != CHIAKI_ERR_SUCCESS)
		throw ChiakiException("Chiaki Session Init failed: " + QString::fromLocal8Bit(chiaki_error_string(err)));
	ChiakiCtrlDisplaySink display_sink;
	display_sink.user = this;
	display_sink.cantdisplay_cb = CantDisplayCb;
	chiaki_session_ctrl_set_display_sink(&session, &display_sink);
	chiaki_opus_decoder_set_cb(&opus_decoder, AudioSettingsCb, AudioFrameCb, this);
	ChiakiAudioSink audio_sink;
	chiaki_opus_decoder_get_sink(&opus_decoder, &audio_sink);
	chiaki_session_set_audio_sink(&session, &audio_sink);
	ChiakiAudioHeader audio_header;
	chiaki_audio_header_set(&audio_header, 2, 16, MICROPHONE_SAMPLES * 100, MICROPHONE_SAMPLES);
	chiaki_opus_encoder_header(&audio_header, &opus_encoder, &session);

	if (connect_info.enable_dualsense)
	{
		ChiakiAudioSink haptics_sink;
		haptics_sink.user = this;
		haptics_sink.frame_cb = HapticsFrameCb;
		chiaki_session_set_haptics_sink(&session, &haptics_sink);
	}
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	if (connect_info.enable_steamdeck_haptics)
		enable_steamdeck_haptics = true;
	else
		enable_steamdeck_haptics = false;
#endif
#if CHIAKI_LIB_ENABLE_PI_DECODER
	if(pi_decoder)
		chiaki_session_set_video_sample_cb(&session, chiaki_pi_decoder_video_sample_cb, pi_decoder);
	else
	{
#endif
	{
		// P5M bench: P5M_DUMP_VIDEO=/path/name writes the raw stream to
		// name.hevc/.h264 and the arrival time of every frame to name.csv,
		// for tools/bench (p5m-bench --trace, p5m-fglab).
		const char *dump = getenv("P5M_DUMP_VIDEO");
		if(dump && *dump)
		{
			const bool hevc = connect_info.video_profile.codec != CHIAKI_CODEC_H264;
			const std::string base(dump);
			p5m_dump_video = fopen((base + (hevc ? ".hevc" : ".h264")).c_str(), "wb");
			p5m_dump_times = fopen((base + ".csv").c_str(), "w");
			if(p5m_dump_times)
				fprintf(p5m_dump_times, "arrival,size,lost,recovered\n");
			CHIAKI_LOGI(log.GetChiakiLog(), "P5M: recording the video stream to %s", dump);
		}
	}
		chiaki_session_set_video_sample_cb(&session, p5m_dump_video ? p5m_dumping_video_sample_cb : chiaki_ffmpeg_decoder_video_sample_cb, ffmpeg_decoder);
#if CHIAKI_LIB_ENABLE_PI_DECODER
	}
#endif

	chiaki_session_set_event_cb(&session, EventCb, this);

#if CHIAKI_GUI_ENABLE_SDL_GAMECONTROLLER
	connect(ControllerManager::GetInstance(), &ControllerManager::AvailableControllersUpdated, this, &StreamSession::UpdateGamepads);
	connect(this, &StreamSession::DualSenseIntensityChanged, ControllerManager::GetInstance(), &ControllerManager::SetDualSenseIntensity);
	if(connect_info.buttons_by_pos)
		ControllerManager::GetInstance()->SetButtonsByPos();
#endif
#if CHIAKI_GUI_ENABLE_SETSU
	setsu_motion_device = nullptr;
	chiaki_controller_state_set_idle(&setsu_state);
	chiaki_accel_new_zero_set_inactive(&setsu_accel_zero, false);
	chiaki_accel_new_zero_set_inactive(&setsu_real_accel, true);
	setsu_ids=QMap<QPair<QString, SetsuTrackingId>, uint8_t>();
	orient_dirty = true;
	chiaki_orientation_tracker_init(&orient_tracker);
	setsu = setsu_new();
	auto timer = new QTimer(this);
	connect(timer, &QTimer::timeout, this, [this]{
		setsu_poll(setsu, SessionSetsuCb, this);
		if(orient_dirty)
		{
			chiaki_orientation_tracker_apply_to_controller_state(&orient_tracker, &setsu_state);
			SendFeedbackState();
			orient_dirty = false;
		}
	});
	timer->start(SETSU_UPDATE_INTERVAL_MS);
#endif

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	chiaki_controller_state_set_idle(&sdeck_state);
	sdeck = sdeck_new();
	// no concept of hotplug for Steam Deck so turn off if not detected immediately
	if(!sdeck)
		CHIAKI_LOGI(GetChiakiLog(), "Steam Deck not found ... Steam Deck native features disabled\n\n");
	else
	{
		CHIAKI_LOGI(GetChiakiLog(), "Connected Steam Deck ... gyro online\n\n");
		vertical_sdeck = connect_info.vertical_sdeck;
		chiaki_accel_new_zero_set_inactive(&sdeck_accel_zero, false);
		chiaki_accel_new_zero_set_inactive(&sdeck_real_accel, true);
		chiaki_orientation_tracker_init(&sdeck_orient_tracker);
		sdeck_orient_dirty = true;

		auto sdeck_timer = new QTimer(this);
		connect(sdeck_timer, &QTimer::timeout, this, [this]{
			if (!sdeck_mutex.tryLock())
				return;
			{
				sdeck_read(sdeck, SessionSDeckCb, this);
			}
			sdeck_mutex.unlock();
			if(sdeck_orient_dirty)
			{
				chiaki_orientation_tracker_apply_to_controller_state(&sdeck_orient_tracker, &sdeck_state);
				SendFeedbackState();
				sdeck_orient_dirty = false;
			}
		});
		sdeck_timer->start(STEAMDECK_UPDATE_INTERVAL_MS);
	}
#endif
	key_map = connect_info.key_map;
	if (connect_info.enable_dualsense)
	{
		InitHaptics();
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
		// Connect Steam Deck haptics with a delay to give other potential haptics time to set up
		if(sdeck)
		{
			haptics_handheld++;
			QTimer::singleShot(STEAMDECK_HAPTIC_CONNECT_DELAY_MS, this, &StreamSession::ConnectSdeckHaptics);
		}
#endif
		rumble_haptics_intensity = connect_info.rumble_haptics_intensity;
		ConnectRumbleHaptics();
	}
	UpdateGamepads();
	QTimer *packet_loss_timer = new QTimer(this);
	packet_loss_timer->setInterval(200);
	packet_loss_timer->start();
	connect(packet_loss_timer, &QTimer::timeout, this, [this]() {
		if(packet_loss_history.size() > 10)
			packet_loss_history.takeFirst();
		packet_loss_history.append(session.stream_connection.congestion_control.packet_loss);
		double packet_loss = 0;
		for(auto v : std::as_const(packet_loss_history))
			packet_loss += v / packet_loss_history.size();
		if(packet_loss != average_packet_loss)
		{
			average_packet_loss = packet_loss;
			emit AveragePacketLossChanged();
		}
		if(session.stream_connection.video_receiver)
		{
			int32_t total = chiaki_video_receiver_get_frames_lost_total(session.stream_connection.video_receiver);
			if(total > pending_frames_lost)
			{
				frames_lost += total - pending_frames_lost;
				emit FramesLostChanged();
			}
			pending_frames_lost = total;
		}
	});

}

void StreamSession::LearnFromSession()
{
	if(learn_saved || learn_key.isEmpty() || !learn_timer.isValid())
		return;
	learn_saved = true;
	const double minutes = learn_timer.elapsed() / 60000.0;
	QSettings learn;
	learn.setValue(learn_key + QStringLiteral("/audio_queue_ms"), audio_target_ms.load());
	if(minutes < 1.0 || !learn_bitrate)
		return; // too short to judge the bitrate, or automatic bitrate off
	const unsigned top_kbps = learn_ceiling_kbps ? std::min(learn_ceiling_kbps, LEARN_MAX_KBPS) : LEARN_MAX_KBPS;
	const uint64_t rx = session.stream_connection.congestion_control.total_received;
	const uint64_t lost = session.stream_connection.congestion_control.total_lost;
	const double loss = rx + lost ? double(lost) / double(rx + lost) : 0.0;
	const double lost_per_min = frames_lost / minutes;
	// learn_cap_kbps is the lowest bitrate that lost packets on this
	// network (0 = none yet). Climb by a fifth while nothing is known,
	// then halfway to that point; on loss, step back and mark it.
	unsigned bad = learn_cap_kbps;
	int clean_at_top = learn.value(learn_key + QStringLiteral("/clean_at_top"), 0).toInt();
	unsigned next = learn_used_kbps;
	const char *what = "kept";
	// The console sends what the game needs, up to the bitrate asked: a
	// still menu uses 1 Mbit/s of 100. A session only says something about
	// the network at the rates it really reached.
	const unsigned peak_kbps = unsigned(session.stream_connection.p5m_received_peak_mbps * 1000.0);
	const bool reached = peak_kbps >= learn_used_kbps * 6 / 10;
	if((loss > 0.01 || lost_per_min > 3) && !reached && peak_kbps > 0)
	{
		what = "kept (losses at a low rate, not the bitrate's fault)";
	}
	else if(loss > 0.01 || lost_per_min > 3)
	{
		bad = bad ? std::min(bad, learn_used_kbps) : learn_used_kbps;
		// Step under the rate that failed, not only under the one asked.
		next = std::max(8000u, std::min(unsigned(learn_used_kbps * 0.85), peak_kbps ? unsigned(peak_kbps * 0.95) : ~0u));
		clean_at_top = 0;
		what = "lowered";
	}
	else if(loss < 0.002 && lost_per_min < 0.5 && !reached && peak_kbps > 0)
	{
		what = "kept (clean, but the stream never came near the bitrate)";
	}
	else if(loss < 0.002 && lost_per_min < 0.5)
	{
		unsigned up = std::min(top_kbps, unsigned(learn_used_kbps * 1.2));
		if(bad)
		{
			up = std::min(up, learn_used_kbps + (bad > learn_used_kbps ? (bad - learn_used_kbps) / 2 : 0));
			if(up < learn_used_kbps + 2000)
			{
				// Right under the known limit. Networks change: after five
				// clean sessions here, try above it again.
				if(++clean_at_top >= 5)
				{
					bad = 0;
					clean_at_top = 0;
					up = std::min(top_kbps, unsigned(learn_used_kbps * 1.1));
				}
				else
					up = learn_used_kbps;
			}
		}
		if(up > learn_used_kbps)
		{
			next = up;
			what = "raised";
		}
	}
	next = next / 1000 * 1000;
	learn.setValue(learn_key + QStringLiteral("/bitrate_kbps"), next);
	learn.setValue(learn_key + QStringLiteral("/bad_kbps"), bad);
	learn.setValue(learn_key + QStringLiteral("/clean_at_top"), clean_at_top);
	learn.setValue(learn_key + QStringLiteral("/sessions"), learn.value(learn_key + QStringLiteral("/sessions"), 0).toInt() + 1);
	CHIAKI_LOGI(log.GetChiakiLog(), "[learn] %.1f min, packet loss %.2f%%, %.1f frames lost/min, peak received %u kbps: next bitrate %s %u -> %u kbps (lost packets at %u, 0 = not yet), sound queue %.1f ms",
		minutes, loss * 100.0, lost_per_min, peak_kbps, what, learn_used_kbps, next, bad, audio_target_ms.load());
}

StreamSession::~StreamSession()
{
	shutting_down.store(true);
	mic_active.storeRelaxed(false);
	if(session_started)
	{
		// The app can be torn down with the stream still running (quit while
		// connected): stop it first, or the join waits on the network forever.
		chiaki_session_stop(&session);
		chiaki_session_join(&session);
	}

	// As callbacks de áudio e congestionamento pertencem às threads da sessão.
	// Mantenha buffers e diário vivos até chiaki_session_join() terminar.
	LearnFromSession();
#ifdef Q_OS_MACOS
	// O produtor já saiu; close espera o consumidor CoreAudio antes de liberar PCM.
	mac_audio_output.reset();
	// The takion thread (the only pusher) is joined: the sender can go.
	bt_haptics_live.store(nullptr);
	bt_haptics.reset();
#endif

	if(haptics_opener_thread)
	{
		QThread *opener = haptics_opener_thread.data();
		if(opener->isRunning())
			opener->wait();
		delete opener;
		haptics_opener_thread = nullptr;
	}
	SDL_AudioDeviceID pending_haptics_device = 0;
	SDL_AudioDeviceID connected_haptics_device = 0;
	{
		QMutexLocker locker(&haptics_opener_mutex);
		pending_haptics_device = haptics_opener_result;
		haptics_opener_result = 0;
		connected_haptics_device = haptics_output;
		haptics_output = 0;
	}
	if(pending_haptics_device > 0)
		SDL_CloseAudioDevice(pending_haptics_device);
	if(connected_haptics_device > 0)
		SDL_CloseAudioDevice(connected_haptics_device);

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	StopSdeckHaptics();
#endif

	StopAudioOutDrainThread();
	if(audio_out)
	{
		SDL_CloseAudioDevice(audio_out);
		audio_out = 0;
	}
	if(audio_in)
	{
		SDL_CloseAudioDevice(audio_in);
		audio_in = 0;
	}
	{
		QMutexLocker locker(&audio_out_ring_mutex);
		audio_out_ring_buf.clear();
		audio_out_ring_read_pos = 0;
		audio_out_ring_write_pos = 0;
		audio_out_ring_fill = 0;
		audio_out_overflow_logged = false;
	}

	chiaki_session_fini(&session);
	chiaki_opus_decoder_fini(&opus_decoder);
	chiaki_opus_encoder_fini(&opus_encoder);
#if CHIAKI_GUI_ENABLE_SPEEX
	if(speech_processing_enabled)
	{
		speex_echo_state_destroy(echo_state);
		speex_preprocess_state_destroy(preprocess_state);
	}
#endif
#if CHIAKI_GUI_ENABLE_SDL_GAMECONTROLLER
	QMetaObject::invokeMethod(this, [this]() {
		for(auto controller : controllers)
		{
			const uint8_t clear_effect[10] = { 0 };
			controller->SetTriggerEffects(0x05, clear_effect, 0x05, clear_effect);
			controller->SetRumble(0,0);
			controller->RestoreDualSenseLights();
			controller->Unref();
		}
	});
#endif
#if CHIAKI_GUI_ENABLE_SETSU
	setsu_free(setsu);
#endif
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	sdeck_free(sdeck);
#endif
#if CHIAKI_LIB_ENABLE_PI_DECODER
	if(pi_decoder)
	{
		chiaki_pi_decoder_fini(pi_decoder);
		free(pi_decoder);
	}
#endif
	if(ffmpeg_decoder)
	{
		chiaki_ffmpeg_decoder_fini(ffmpeg_decoder);
		delete ffmpeg_decoder;
	}
	if (haptics_resampler_buf)
	{
		free(haptics_resampler_buf);
		haptics_resampler_buf = nullptr;
	}
	if(mic_buf.buf)
	{
		free(mic_buf.buf);
		mic_buf.buf = nullptr;
	}
#if CHIAKI_GUI_ENABLE_SPEEX
	if(speech_processing_enabled)
	{
		{
			QMutexLocker locker(&echo_to_cancel_mutex);
			echo_to_cancel.clear();
		}
		if(mic_resampler_buf)
		{
			free(mic_resampler_buf);
			mic_resampler_buf = nullptr;
		}
		if(echo_resampler_buf)
		{
			free(echo_resampler_buf);
			echo_resampler_buf = nullptr;
		}
	}
#endif
	// Todos os produtores e a abertura assíncrona do dispositivo terminaram.
	log.PrepareShutdown();
}

void StreamSession::Start()
{
	if(!connect_timer.isValid())
		connect_timer.start();
	ChiakiErrorCode err = chiaki_session_start(&session);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		throw ChiakiException("Chiaki Session Start failed");
	}
	session_started = true;
}

void StreamSession::Stop()
{
	mic_active.storeRelaxed(false);
	chiaki_session_stop(&session);
}

void StreamSession::GoToBed()
{
	chiaki_session_goto_bed(&session);
}

void StreamSession::ToggleMute()
{
	if(!allow_unmute)
		return;
	if(!mic_connected)
	{
#ifdef Q_OS_MACOS
		if(!mic_authorization)
		{
			macMicPermission(MacMicRequestCb, this);
			return;
		}
#endif
		OpenSessionMic();
			if(!audio_in)
			{
				CHIAKI_LOGE(GetChiakiLog(), "Microphone initialization failed, leaving microphone muted");
				return;
			}
			chiaki_session_connect_microphone(&session);
			mic_connected = true;
		}
	chiaki_session_toggle_microphone(&session, muted);
	if (muted)
		muted = false;
	else
		muted = true;
	QMetaObject::invokeMethod(this, [this]() {
		for(auto controller : controllers)
			controller->SetDualsenseMic(muted);
	});
	// P5M: muted closes the device, so macOS turns its microphone-in-use
	// indicator off; unmuting opens it again.
	if(muted)
	{
		if(audio_in)
		{
			SDL_CloseAudioDevice(audio_in);
			audio_in = 0;
		}
	}
	else if(!audio_in && mic_connected)
	{
		OpenSessionMic();
		if(!audio_in)
			CHIAKI_LOGE(GetChiakiLog(), "Microphone could not be reopened after unmuting");
	}
	else if(audio_in)
		SDL_PauseAudioDevice(audio_in, 0);
	emit MutedChanged();
}

void StreamSession::OpenSessionMic()
{
#if CHIAKI_GUI_ENABLE_SPEEX
	if(speech_processing_enabled)
	{
		//Use 1 channel for SPEEX processing and then mix to 2 channels
		InitMic(1, opus_encoder.audio_header.rate);
	}
	else
		InitMic(2, opus_encoder.audio_header.rate);
#else
	InitMic(2, opus_encoder.audio_header.rate);
#endif
}

void StreamSession::SetLoginPIN(const QString &pin)
{
	QByteArray data = pin.toUtf8();
	chiaki_session_set_login_pin(&session, (const uint8_t *)data.constData(), data.size());
}

void StreamSession::GoHome()
{
	chiaki_session_go_home(&session);
}

void StreamSession::HandleMousePressEvent(QMouseEvent *event)
{
	if(!mouse_touch_enabled)
		return;
	// left button for touchpad gestures, others => touchpad click
	if (event->button() != Qt::MouseButton::LeftButton)
		keyboard_state.buttons |= CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
	SendFeedbackState();
}

void StreamSession::HandleMouseReleaseEvent(QMouseEvent *event)
{
	if(!mouse_touch_enabled)
		return;
	// left button => end of touchpad gesture
	if (event->button() == Qt::LeftButton)
	{
		if(mouse_touch_id >= 0)
		{
			chiaki_controller_state_stop_touch(&keyboard_state, (uint8_t)mouse_touch_id);
			mouse_touch_id = -1;
		}
	}
	keyboard_state.buttons &= ~CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
	SendFeedbackState();
}

void StreamSession::HandleMouseMoveEvent(QMouseEvent *event, qreal width, qreal height)
{
	if(!mouse_touch_enabled)
		return;
	// left button with move => touchpad gesture, otherwise ignore
	if (event->buttons() == Qt::LeftButton)
	{
		float x = std::clamp(event->scenePosition().x(), 0.0, width);
		float y = std::clamp(event->scenePosition().y(), 0.0, height);
		float psx = x * (PS_TOUCHPAD_MAX_X / width);
		float psy = y * (PS_TOUCHPAD_MAX_Y / height);
		// if touch id is set, move, otherwise start
		if(mouse_touch_id >= 0)
			chiaki_controller_state_set_touch_pos(&keyboard_state, (uint8_t)mouse_touch_id, (uint16_t)psx, (uint16_t)psy);
		else
			mouse_touch_id=chiaki_controller_state_start_touch(&keyboard_state, (uint16_t)psx, (uint16_t)psy);	
	}
	SendFeedbackState();
}

void StreamSession::SetStreamWindowVisible(bool visible)
{
	// P5M: what the Quest does when the headset comes off. Nobody can see the
	// picture, so the console stops encoding and sending it (PAUSEMODE VIDEO);
	// the session, the sound and the controller stay up, and coming back is a
	// key frame away, with no reconnection. The pause waits a moment so that a
	// quick Cmd+Tab or a window passing over does not pause and resume.
	// P5M_NO_HIDDEN_PAUSE=1 turns it off.
	static const bool disabled = qEnvironmentVariableIntValue("P5M_NO_HIDDEN_PAUSE") != 0;
	if(disabled)
		return;
	if(!p5m_hidden_pause_timer)
	{
		p5m_hidden_pause_timer = new QTimer(this);
		p5m_hidden_pause_timer->setSingleShot(true);
		p5m_hidden_pause_timer->setInterval(qEnvironmentVariableIsSet("P5M_HIDDEN_PAUSE_MS")
			? qEnvironmentVariableIntValue("P5M_HIDDEN_PAUSE_MS") : 1500);
		connect(p5m_hidden_pause_timer, &QTimer::timeout, this, [this]() {
			chiaki_stream_connection_set_video_paused(&session.stream_connection, true);
		});
	}
	if(visible)
	{
		p5m_hidden_pause_timer->stop();
		if(session.stream_connection.p5m_video_paused)
			chiaki_stream_connection_set_video_paused(&session.stream_connection, false);
	}
	else if(!p5m_hidden_pause_timer->isActive() && !session.stream_connection.p5m_video_paused)
		p5m_hidden_pause_timer->start();
}

void StreamSession::HandleKeyboardEvent(QKeyEvent *event)
{
	if(!keyboard_controller_enabled)
		return;
	if(key_map.contains(Qt::Key(event->key())) == false)
		return;

	if(event->isAutoRepeat())
		return;

	int button = key_map[Qt::Key(event->key())];
	bool press_event = event->type() == QEvent::Type::KeyPress;

	switch(button)
	{
		case CHIAKI_CONTROLLER_ANALOG_BUTTON_L2:
			keyboard_state.l2_state = press_event ? 0xff : 0;
			break;
		case CHIAKI_CONTROLLER_ANALOG_BUTTON_R2:
			keyboard_state.r2_state = press_event ? 0xff : 0;
			break;
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_Y_UP):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_Y_DOWN):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_X_UP):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_X_DOWN):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_Y_UP):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_Y_DOWN):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_X_UP):
		case static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_X_DOWN):
		{
			// P5M: each axis remembers which of its two keys are held. Letting
			// go of one key while the opposite one is still down keeps the
			// stick there (upstream set it to the centre: A held, D tapped,
			// D released = the character stopped). Both held: the last wins.
			struct Axis { int neg, pos; int16_t ChiakiControllerState::*value; int16_t neg_value, pos_value; };
			static const Axis axes[] = {
				{ static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_Y_UP), static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_Y_DOWN), &ChiakiControllerState::right_y, -0x7fff, 0x7fff },
				{ static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_X_DOWN), static_cast<int>(ControllerButtonExt::ANALOG_STICK_RIGHT_X_UP), &ChiakiControllerState::right_x, -0x7fff, 0x7fff },
				{ static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_Y_UP), static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_Y_DOWN), &ChiakiControllerState::left_y, -0x7fff, 0x7fff },
				{ static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_X_DOWN), static_cast<int>(ControllerButtonExt::ANALOG_STICK_LEFT_X_UP), &ChiakiControllerState::left_x, -0x7fff, 0x7fff },
			};
			for(int i = 0; i < 4; i++)
			{
				const Axis &a = axes[i];
				if(button != a.neg && button != a.pos)
					continue;
				const uint8_t bit = button == a.neg ? 1 : 2;
				if(press_event)
				{
					keyboard_axis_held[i] |= bit;
					keyboard_state.*a.value = button == a.neg ? a.neg_value : a.pos_value;
				}
				else
				{
					keyboard_axis_held[i] &= ~bit;
					keyboard_state.*a.value = keyboard_axis_held[i] & 1 ? a.neg_value : keyboard_axis_held[i] & 2 ? a.pos_value : 0;
				}
			}
			break;
		}
		default:
			if(press_event)
				keyboard_state.buttons |= button;
			else
				keyboard_state.buttons &= ~button;
			break;
	}

	SendFeedbackState();
}

void StreamSession::HandleTouchEvent(QTouchEvent *event, qreal width, qreal height)
{
	//unset touchpad (we will set it if user touches edge of screen)
	touch_state.buttons &= ~CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;

	const QList<QTouchEvent::TouchPoint> touchPoints = event->points();

	for (const QTouchEvent::TouchPoint &touchPoint : touchPoints)
	{
		int id = touchPoint.id();
		switch (touchPoint.state())
		{
			//skip unchanged touchpoints
			case QEventPoint::State::Stationary:
				continue;
			case QEventPoint::State::Pressed:
			case QEventPoint::State::Updated:
			{
				float norm_x = std::clamp(touchPoint.scenePosition().x() / width, 0.0, 1.0);
				float norm_y = std::clamp(touchPoint.scenePosition().y() / height, 0.0, 1.0);

				// Touching edges of screen is a touchpad click
				if(norm_x <= 0.05 || norm_x >= 0.95 || norm_y <= 0.05 || norm_y >= 0.95)
					touch_state.buttons |= CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
				else if(touch_tracker.empty()) // Double tap is a touchpad click
				{
					if(double_tap_timer.isValid() && double_tap_timer.elapsed() < 500)
						touch_state.buttons |= CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
					double_tap_timer.restart();
				}
				// Scale to PS TouchPad since that's what PS Console expects
				float psx = norm_x * PS_TOUCHPAD_MAX_X;
				float psy = norm_y * PS_TOUCHPAD_MAX_Y;
				auto it = touch_tracker.find(id);
				if(it == touch_tracker.end())
				{
					int8_t cid = chiaki_controller_state_start_touch(&touch_state, (uint16_t)psx, (uint16_t)psy);
					// if cid < 0 => already too many multi-touches
					if(cid >= 0)
						touch_tracker[id] = (uint8_t)cid;
					else
						break;
				}
				else
					chiaki_controller_state_set_touch_pos(&touch_state, it.value(), (uint16_t)psx, (uint16_t)psy);
				break;
			}
			case QEventPoint::State::Released:
			{
				for(auto it=touch_tracker.begin(); it!=touch_tracker.end(); it++)
				{
					if(it.key() == id)
					{
						chiaki_controller_state_stop_touch(&touch_state, it.value());
						touch_tracker.erase(it);
						break;
					}
				}
				break;
			}
		}
	}
	SendFeedbackState();
}

void StreamSession::HandleDpadTouchEvent(ChiakiControllerState *state, bool placeholder)
{
	ChiakiControllerState placeholder_touch_state;
	if(!placeholder)
		dpad_touch_timer->start();
	if(state->buttons & CHIAKI_CONTROLLER_BUTTON_DPAD_LEFT)
	{
		state->buttons &= ~CHIAKI_CONTROLLER_BUTTON_DPAD_LEFT;
		if(dpad_touch_id < 0)
		{
			dpad_touch_value = QPair<uint16_t, uint16_t>((uint16_t)(0), (uint16_t)(PS_TOUCHPAD_MAXY / 2));
			dpad_touch_id = chiaki_controller_state_start_touch(&dpad_touch_state, dpad_touch_value.first, dpad_touch_value.second);
			if(dpad_touch_stop_timer->isActive() && !placeholder)
				dpad_touch_stop_timer->stop();
			return;
		}
		if(dpad_touch_stop_timer->isActive() && !placeholder)
			dpad_touch_stop_timer->stop();
		if(dpad_touch_value.first < dpad_touch_increment)
			dpad_touch_value.first = 0;
		else
			dpad_touch_value.first -= dpad_touch_increment;
		chiaki_controller_state_set_touch_pos(&dpad_touch_state, dpad_touch_id, dpad_touch_value.first, dpad_touch_value.second);
		return;
	}
	if(state->buttons & CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT)
	{
		state->buttons &= ~CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT;
		// starting new touch
		if(dpad_touch_id < 0)
		{
			dpad_touch_value = QPair<uint16_t, uint16_t>((uint16_t)(PS_TOUCHPAD_MAXX), (uint16_t)(PS_TOUCHPAD_MAXY / 2));
			dpad_touch_id = chiaki_controller_state_start_touch(&dpad_touch_state, dpad_touch_value.first, dpad_touch_value.second);
			if(dpad_touch_stop_timer->isActive() && !placeholder)
				dpad_touch_stop_timer->stop();
			return;
		}
		if(dpad_touch_stop_timer->isActive() && !placeholder)
			dpad_touch_stop_timer->stop();
		if(dpad_touch_value.first > (PS_TOUCHPAD_MAXX - dpad_touch_increment))
			dpad_touch_value.first = PS_TOUCHPAD_MAXX;
		else
			dpad_touch_value.first += dpad_touch_increment;
		chiaki_controller_state_set_touch_pos(&dpad_touch_state, dpad_touch_id, dpad_touch_value.first, dpad_touch_value.second);
		return;
	}
	if(state->buttons & CHIAKI_CONTROLLER_BUTTON_DPAD_DOWN)
	{
		state->buttons &= ~CHIAKI_CONTROLLER_BUTTON_DPAD_DOWN;
		// starting new touch
		if(dpad_touch_id < 0)
		{
			dpad_touch_value = QPair<uint16_t, uint16_t>((uint16_t)(PS_TOUCHPAD_MAXX / 2), (uint16_t)(PS_TOUCHPAD_MAXY));
			dpad_touch_id = chiaki_controller_state_start_touch(&dpad_touch_state, dpad_touch_value.first, dpad_touch_value.second);
			if(dpad_touch_stop_timer->isActive() && !placeholder)
				dpad_touch_stop_timer->stop();
			return;
		}
		if(dpad_touch_stop_timer->isActive() && !placeholder)
			dpad_touch_stop_timer->stop();
		if(dpad_touch_value.second > PS_TOUCHPAD_MAXY - dpad_touch_increment)
			dpad_touch_value.second = PS_TOUCHPAD_MAXY;
		else
			dpad_touch_value.second += dpad_touch_increment;
		chiaki_controller_state_set_touch_pos(&dpad_touch_state, dpad_touch_id, dpad_touch_value.first, dpad_touch_value.second);
		return;
	}
	if(state->buttons & CHIAKI_CONTROLLER_BUTTON_DPAD_UP)
	{
		state->buttons &= ~CHIAKI_CONTROLLER_BUTTON_DPAD_UP;
		// starting new touch
		if(dpad_touch_id < 0)
		{
			dpad_touch_value = QPair<uint16_t, uint16_t>((uint16_t)(PS_TOUCHPAD_MAXX / 2), (uint16_t)(0));
			dpad_touch_id = chiaki_controller_state_start_touch(&dpad_touch_state, dpad_touch_value.first, dpad_touch_value.second);
			if(dpad_touch_stop_timer->isActive() && !placeholder)
				dpad_touch_stop_timer->stop();
			return;
		}
		if(dpad_touch_stop_timer->isActive() && !placeholder)
			dpad_touch_stop_timer->stop();
		if(dpad_touch_value.second < dpad_touch_increment)
			dpad_touch_value.second = 0;
		else
			dpad_touch_value.second -= dpad_touch_increment;
		chiaki_controller_state_set_touch_pos(&dpad_touch_state, dpad_touch_id, dpad_touch_value.first, dpad_touch_value.second);
		return;
	}
	CHIAKI_LOGW(GetChiakiLog(), "Dpad Touch event called without dpad press, ignoring...");
}

void StreamSession::UpdateGamepads()
{
#if CHIAKI_GUI_ENABLE_SDL_GAMECONTROLLER
	for(auto controller_id : controllers.keys())
	{
		auto controller = controllers[controller_id];
		if(!controller->IsConnected())
		{
			CHIAKI_LOGI(log.GetChiakiLog(), "Controller %d disconnected", controller->GetDeviceID());
			controllers.remove(controller_id);
			if (controller->IsDualSense() || controller->IsDualSenseEdge())
			{
				DisconnectHaptics();
			}
			if (!controller->IsHandheld() && !controller->IsSteamVirtualUnmasked())
			{
				haptics_handheld++;
			}
			controller->Unref();
		}
	}

	const auto available_controllers = ControllerManager::GetInstance()->GetAvailableControllers();
	for(auto controller_id : available_controllers)
	{
		if(!controllers.contains(controller_id))
		{
			auto controller = ControllerManager::GetInstance()->OpenController(controller_id);
			if(!controller)
			{
				CHIAKI_LOGE(log.GetChiakiLog(), "Failed to open controller %d", controller_id);
				continue;
			}
			CHIAKI_LOGI(log.GetChiakiLog(), "Controller %d opened: \"%s\"", controller_id, controller->GetName().toLocal8Bit().constData());
			connect(controller, &Controller::StateChanged, this, &StreamSession::SendFeedbackState);
			connect(controller, &Controller::MicButtonPush, this, &StreamSession::ToggleMute);
			controllers[controller_id] = controller;
			if(controller->IsHandheld())
			{
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
				// let sdeck handle haptics bc sdeck works even if Steam is running whereas checking via SDL only works if Steam is not running
				if(!sdeck)
					haptics_handheld++;
#else
				haptics_handheld++;
#endif
			}
			if (!controller->IsHandheld() && !controller->IsSteamVirtualUnmasked())
			{
				haptics_handheld--;
			}
			// The controller can go away within that second (dropped, turned
			// off); QPointer turns that into a no-op instead of a crash.
			QTimer::singleShot(1000, this, [this, controller = QPointer<Controller>(controller)] {
				if (!controller)
					return;
				controller->ChangePlayerIndex(player_index);
				{
					uint8_t scaled[3];
					ScaledLedColor(scaled);
					controller->ChangeLEDColor(scaled);
					controller->SetDualSenseLedBrightness(led_brightness);
				}
				// SDL's own setup right after opening the controller turns the
				// mute light off; apply it again with the rest (lit = muted).
				controller->SetDualsenseMic(muted);
			});
			if (controller->IsDualSense() || controller->IsDualSenseEdge())
			{
				uint8_t trigger_intensity = (ps5_trigger_intensity < 0) ? 0xF0 : ps5_trigger_intensity;
				uint8_t rumble_intensity = (ps5_rumble_intensity < 0) ? 0x0F : ps5_rumble_intensity;
				controller->SetDualsenseMic(muted);
				if(this->haptics_output > 0)
					continue;
				// Connect haptics audio device with a delay to give the sound system time to set up
				QTimer::singleShot(1000, this, &StreamSession::WaitHaptics);
			}
		}
	}
	SendFeedbackState();
#endif
}

void StreamSession::WaitHaptics()
{
	ConnectHaptics();
	// ConnectHaptics finishes asynchronously; the retry is a no-op once it
	// has connected or while it is still trying.
	QTimer::singleShot(14000, this, &StreamSession::ConnectHaptics);
}

void StreamSession::DpadSendFeedbackState()
{
	ChiakiControllerState state;
	chiaki_controller_state_set_idle(&state);

#if CHIAKI_GUI_ENABLE_SETSU
	// setsu is the one that potentially has gyro/accel/orient so copy that directly first
	state = setsu_state;
#endif

	for(auto controller : controllers)
	{
		auto controller_state = controller->GetState();
		chiaki_controller_state_or(&state, &state, &controller_state);
	}

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	chiaki_controller_state_or(&state, &state, &sdeck_state);
#endif
	chiaki_controller_state_or(&state, &state, &keyboard_state);
	chiaki_controller_state_or(&state, &state, &touch_state);

	if(input_block)
	{
		// Only unblock input after all buttons were released
		if(input_block == 2 && !state.buttons)
			input_block = 0;
		else
		{
			chiaki_controller_state_set_idle(&state);
			chiaki_controller_state_set_idle(&keyboard_state);
		}
	}
	if((dpad_touch_shortcut1 || dpad_touch_shortcut2 || dpad_touch_shortcut3 || dpad_touch_shortcut4) && (!dpad_touch_shortcut1 || (state.buttons & dpad_touch_shortcut1)) && (!dpad_touch_shortcut2 || (state.buttons & dpad_touch_shortcut2)) && (!dpad_touch_shortcut3 || (state.buttons & dpad_touch_shortcut3)) && (!dpad_touch_shortcut4 || (state.buttons & dpad_touch_shortcut4)))
	{
		if(!dpad_regular_touch_switched)
		{
			dpad_regular_touch_switched = true;
			dpad_regular = !dpad_regular;
		}
	}
	else
		dpad_regular_touch_switched = false;
	if(dpad_touch_increment && !dpad_regular && (state.buttons & (CHIAKI_CONTROLLER_BUTTON_DPAD_DOWN | CHIAKI_CONTROLLER_BUTTON_DPAD_LEFT | CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT | CHIAKI_CONTROLLER_BUTTON_DPAD_UP)))
	{
		HandleDpadTouchEvent(&state, true);
	}
	else
	{
		if(dpad_touch_id >= 0 && !dpad_touch_stop_timer->isActive())
			dpad_touch_stop_timer->start(NEW_DPAD_TOUCH_INTERVAL_MS);
	}
	chiaki_controller_state_or(&state, &state, &dpad_touch_state);
	chiaki_session_set_controller_state(&session, &state);
}

void StreamSession::SendFeedbackState()
{
	ChiakiControllerState state;
	chiaki_controller_state_set_idle(&state);

#if CHIAKI_GUI_ENABLE_SETSU
	// setsu is the one that potentially has gyro/accel/orient so copy that directly first
	state = setsu_state;
#endif

	for(auto controller : controllers)
	{
		auto controller_state = controller->GetState();
		chiaki_controller_state_or(&state, &state, &controller_state);
	}

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	chiaki_controller_state_or(&state, &state, &sdeck_state);
#endif
	chiaki_controller_state_or(&state, &state, &keyboard_state);
	chiaki_controller_state_or(&state, &state, &touch_state);

	if(input_block)
	{
		// Only unblock input after all buttons were released
		if(input_block == 2 && !state.buttons)
			input_block = 0;
		else
		{
			chiaki_controller_state_set_idle(&state);
			chiaki_controller_state_set_idle(&keyboard_state);
		}
	}
	if((dpad_touch_shortcut1 || dpad_touch_shortcut2 || dpad_touch_shortcut3 || dpad_touch_shortcut4) && (!dpad_touch_shortcut1 || (state.buttons & dpad_touch_shortcut1)) && (!dpad_touch_shortcut2 || (state.buttons & dpad_touch_shortcut2)) && (!dpad_touch_shortcut3 || (state.buttons & dpad_touch_shortcut3)) && (!dpad_touch_shortcut4 || (state.buttons & dpad_touch_shortcut4)))
	{
		if(!dpad_regular_touch_switched)
		{
			dpad_regular_touch_switched = true;
			dpad_regular = !dpad_regular;
		}
	}
	else
		dpad_regular_touch_switched = false;
	if(dpad_touch_increment && !dpad_regular && (state.buttons & (CHIAKI_CONTROLLER_BUTTON_DPAD_DOWN | CHIAKI_CONTROLLER_BUTTON_DPAD_LEFT | CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT | CHIAKI_CONTROLLER_BUTTON_DPAD_UP)))
	{
		HandleDpadTouchEvent(&state);
	}
	else
	{
		if(dpad_touch_id >= 0 && !dpad_touch_stop_timer->isActive())
			dpad_touch_stop_timer->start(NEW_DPAD_TOUCH_INTERVAL_MS);
	}
	chiaki_controller_state_or(&state, &state, &dpad_touch_state);
	chiaki_session_set_controller_state(&session, &state);
}

void StreamSession::SetAudioOutputStatus(const QString &status)
{
	// Status pertence à GUI; o produtor de áudio nunca escreve a QString dela.
	QMetaObject::invokeMethod(this, [this, status]() {
		if(audio_output_status != status)
		{
			audio_output_status = status;
			emit AudioOutputChanged();
		}
	}, Qt::QueuedConnection);
}

void StreamSession::InitAudio(unsigned int channels, unsigned int rate)
{
	StopAudioOutDrainThread();
#ifdef Q_OS_MACOS
	mac_audio_output.reset();
#endif
	QMetaObject::invokeMethod(this, [this]() {
		const bool first_format = !allow_unmute;
		allow_unmute = true;
		if(first_format && start_mic_unmuted && muted)
			ToggleMute();
	}, Qt::QueuedConnection);
	if(audio_out)
	{
		SDL_CloseAudioDevice(audio_out);
		audio_out = 0;
	}
	{
		QMutexLocker locker(&audio_out_ring_mutex);
		audio_out_ring_buf.clear();
		audio_out_ring_read_pos = 0;
		audio_out_ring_write_pos = 0;
		audio_out_ring_fill = 0;
		audio_out_overflow_logged = false;
	}

	if(!rate || !channels || channels > UINT8_MAX)
	{
		SetAudioOutputStatus(QStringLiteral("Audio unavailable: invalid stream format"));
		CHIAKI_LOGE(log.GetChiakiLog(), "Audio output rejected an invalid format: %u channels @ %u Hz", channels, rate);
		return;
	}
	audio_out_rate = rate;
	audio_out_channels = channels;
	audio_out_sample_size = sizeof(int16_t) * channels;
#ifdef Q_OS_MACOS
	mac_audio_reopen_us = chiaki_time_now_monotonic_us();
	mac_audio_output = std::make_unique<MacAudioOutput>();
	mac_audio_last_underruns = 0;
	std::string native_error;
	// P5M: com P5M_AUDIO_CHANNELS o PS5 manda 5.1/7.1 em Opus multistream com mapeamento
	// identidade. A ordem WAVE (L R C LFE Ls Rs ...) é a hipótese em teste.
	const MacAudioLayout layout = !qEnvironmentVariableIsEmpty("P5M_AUDIO_CHANNELS")
		? (channels == 6 ? MacAudioLayout::Wave51 : channels == 8 ? MacAudioLayout::Wave71 : MacAudioLayout::Unknown)
		: MacAudioLayout::Unknown;
	if(mac_audio_output->open(rate, static_cast<uint8_t>(channels), audio_out_device_name.toUtf8().toStdString(),
		mac_spatial_audio, mac_head_tracking, static_cast<uint32_t>(audio_target_ms.load()), native_error, layout))
	{
		const QString mode = QString::fromStdString(mac_audio_output->description());
		SetAudioOutputStatus(mode);
		CHIAKI_LOGI(log.GetChiakiLog(), "Audio: %s (%u channels @ %u Hz)", qPrintable(mode), channels, rate);
		return;
	}
	mac_audio_output.reset();
	CHIAKI_LOGW(log.GetChiakiLog(), "CoreAudio unavailable: %s; trying regular audio output", native_error.c_str());
	if(channels > 2)
	{
		// Não enviar um layout Sony desconhecido a uma saída que suponha WAVE.
		SetAudioOutputStatus(QStringLiteral("Audio unavailable: the surround channel layout is not verified"));
		CHIAKI_LOGE(log.GetChiakiLog(), "Surround output rejected: the stream channel layout is not verified");
		return;
	}
#endif
	SDL_AudioSpec spec = {0};
	spec.freq = rate;
	spec.channels = channels;
	spec.format = AUDIO_S16SYS;
	audio_out_sample_size = sizeof(int16_t) * channels;
	spec.samples = audio_buffer_size / audio_out_sample_size;

	SDL_AudioSpec obtained;
	audio_out = SDL_OpenAudioDevice(audio_out_device_name.isEmpty() ? nullptr : qUtf8Printable(audio_out_device_name), false, &spec, &obtained, false);
	if(!audio_out)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to open Audio Output Device '%s': %s", qPrintable(audio_out_device_name), SDL_GetError());
		if(audio_out_device_name.isEmpty())
		{
			SetAudioOutputStatus(QStringLiteral("Audio unavailable: regular output could not open"));
			return;
		}
		audio_out_device_name.clear();
		audio_out = SDL_OpenAudioDevice(nullptr, false, &spec, &obtained, false);
		if(!audio_out)
		{
			SetAudioOutputStatus(QStringLiteral("Audio unavailable: default output could not open"));
			CHIAKI_LOGE(log.GetChiakiLog(), "Failed to open default Audio Output Device: %s", SDL_GetError());
			return;
		}
	}

	if(obtained.format != spec.format || obtained.channels != spec.channels || obtained.freq != spec.freq)
		CHIAKI_LOGW(log.GetChiakiLog(),
			"Audio output '%s' opened with converted format %#x, %u channels @ %u Hz (requested %#x, %u channels @ %u Hz)",
			qPrintable(audio_out_device_name), obtained.format, obtained.channels, obtained.freq, spec.format, spec.channels, spec.freq);

	{
		QMutexLocker locker(&audio_out_ring_mutex);
		audio_out_ring_buf.resize((int)(audio_buffer_size * 8));
		audio_out_ring_read_pos = 0;
		audio_out_ring_write_pos = 0;
		audio_out_ring_fill = 0;
		audio_out_overflow_logged = false;
	}

	SDL_PauseAudioDevice(audio_out, 0);
	StartAudioOutDrainThread();
	SetAudioOutputStatus(QStringLiteral("Regular audio output · %1-channel input · %2 Hz").arg(channels).arg(rate));

	CHIAKI_LOGI(log.GetChiakiLog(), "Audio Device '%s' opened with %u channels @ %d Hz, buffer size %u",
				qPrintable(audio_out_device_name), obtained.channels, obtained.freq, obtained.size);
}

void StreamSession::InitMic(unsigned int channels, unsigned int rate)
{
	auto clear_mic_buffers = [this]() {
		if(mic_buf.buf)
		{
			free(mic_buf.buf);
			mic_buf.buf = nullptr;
		}
		{
			QMutexLocker locker(&mic_ring_mutex);
			mic_ring_buf.clear();
			mic_ring_read_pos = 0;
			mic_ring_write_pos = 0;
			mic_ring_fill = 0;
			mic_ring_drain_queued = false;
			mic_ring_overflow_logged = false;
		}
#if CHIAKI_GUI_ENABLE_SPEEX
		if(mic_resampler_buf)
		{
			free(mic_resampler_buf);
			mic_resampler_buf = nullptr;
		}
		if(echo_resampler_buf)
		{
			free(echo_resampler_buf);
			echo_resampler_buf = nullptr;
		}
		{
			QMutexLocker locker(&echo_to_cancel_mutex);
			echo_to_cancel.clear();
		}
#endif
	};

	if(audio_in)
	{
		SDL_CloseAudioDevice(audio_in);
		audio_in = 0;
	}

	clear_mic_buffers();

	mic_buf.current_byte = 0;
	int16_t mic_buf_size = channels * MICROPHONE_SAMPLES;
	mic_buf.size_bytes = mic_buf_size * sizeof(int16_t);
	mic_buf.buf = (int16_t*) calloc(mic_buf_size, sizeof(int16_t));
	if(!mic_buf.buf)
	{
		CHIAKI_LOGE(GetChiakiLog(), "Could not allocate memory for mic buf, aborting mic startup");
		return;
	}
	{
		QMutexLocker locker(&mic_ring_mutex);
		mic_ring_buf.resize((int)(mic_buf.size_bytes * 8));
		mic_ring_read_pos = 0;
		mic_ring_write_pos = 0;
		mic_ring_fill = 0;
		mic_ring_drain_queued = false;
		mic_ring_overflow_logged = false;
	}

#if CHIAKI_GUI_ENABLE_SPEEX
	if(speech_processing_enabled)
	{
		if(SDL_BuildAudioCVT(&mic_speex_cvt, AUDIO_S16SYS, 1, 48000, AUDIO_S16SYS, 2, 48000) < 0)
		{
			CHIAKI_LOGE(GetChiakiLog(), "Failed to build mic audio converter: %s", SDL_GetError());
			clear_mic_buffers();
			return;
		}
		mic_speex_cvt.len = mic_buf.size_bytes;
		mic_resampler_buf = (uint8_t*) calloc(mic_speex_cvt.len * mic_speex_cvt.len_mult, sizeof(uint8_t));
		if(!mic_resampler_buf)
		{
			CHIAKI_LOGE(GetChiakiLog(), "Mic resampler buf could not be created, aborting mic startup");
			clear_mic_buffers();
			return;
		}

		if(SDL_BuildAudioCVT(&echo_speex_cvt, AUDIO_S16SYS, 2, 48000, AUDIO_S16SYS, 1, 48000) < 0)
		{
			CHIAKI_LOGE(GetChiakiLog(), "Failed to build echo audio converter: %s", SDL_GetError());
			clear_mic_buffers();
			return;
		}
		echo_speex_cvt.len = mic_speex_cvt.len * mic_speex_cvt.len_ratio;
		echo_resampler_buf = (uint8_t*) calloc(echo_speex_cvt.len * echo_speex_cvt.len_mult, sizeof(uint8_t));
		if(!echo_resampler_buf)
		{
			CHIAKI_LOGE(GetChiakiLog(), "Echo resampler buf could not be created, aborting mic startup");
			clear_mic_buffers();
			return;
		}
	}
#endif

	SDL_AudioSpec spec = {0};
	spec.freq = rate;
	spec.channels = channels;
	spec.format = AUDIO_S16SYS;
	spec.samples = audio_buffer_size / 4;
	spec.callback = [](void *userdata, Uint8 *stream, int len) {
		auto s = static_cast<StreamSession*>(userdata);
		s->QueueMicData(stream, (size_t)len);
	};
	spec.userdata = this;

	SDL_AudioSpec obtained;
	// "Auto" is the label set after the first open, not a device name.
	const bool mic_auto = audio_in_device_name.isEmpty() || audio_in_device_name == "Auto";
	audio_in = SDL_OpenAudioDevice(mic_auto ? nullptr : qUtf8Printable(audio_in_device_name), true, &spec, &obtained, false);
	if(!audio_in)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to open Microphone '%s': %s", qPrintable(audio_in_device_name), SDL_GetError());
		if(audio_in_device_name.isEmpty())
		{
			clear_mic_buffers();
			return;
		}
		audio_in_device_name.clear();
		audio_in = SDL_OpenAudioDevice(nullptr, true, &spec, &obtained, false);
		if(!audio_in)
		{
			CHIAKI_LOGE(log.GetChiakiLog(), "Failed to open default Microphone: %s", SDL_GetError());
			clear_mic_buffers();
			return;
		}
	}

	if(audio_in_device_name.isEmpty())
		audio_in_device_name = "Auto";

	if(obtained.format != spec.format || obtained.channels != spec.channels || obtained.freq != spec.freq)
		CHIAKI_LOGW(log.GetChiakiLog(),
			"Microphone '%s' opened with converted format %#x, %u channels @ %u Hz (requested %#x, %u channels @ %u Hz)",
			qPrintable(audio_in_device_name), obtained.format, obtained.channels, obtained.freq, spec.format, spec.channels, spec.freq);

	CHIAKI_LOGI(log.GetChiakiLog(), "Microphone '%s' opened with %u channels @ %u Hz, buffer size %u",
			qPrintable(audio_in_device_name), obtained.channels, obtained.freq, obtained.size);
}

void StreamSession::QueueMicData(const uint8_t *micdata, size_t micdata_size)
{
	bool schedule_drain = false;
	if(!mic_active.loadRelaxed())
		return;

	{
		QMutexLocker locker(&mic_ring_mutex);
		size_t capacity = (size_t)mic_ring_buf.size();
		if(capacity == 0 || micdata_size == 0)
			return;

		if(micdata_size >= capacity)
		{
			micdata += micdata_size - capacity;
			micdata_size = capacity;
			mic_ring_read_pos = 0;
			mic_ring_write_pos = 0;
			mic_ring_fill = 0;
		}
		else if(micdata_size > capacity - mic_ring_fill)
		{
			size_t bytes_to_drop = micdata_size - (capacity - mic_ring_fill);
			mic_ring_read_pos = (mic_ring_read_pos + bytes_to_drop) % capacity;
			mic_ring_fill -= bytes_to_drop;
			if(!mic_ring_overflow_logged)
			{
				CHIAKI_LOGW(log.GetChiakiLog(), "Mic ring buffer overflow, dropping stale captured audio");
				mic_ring_overflow_logged = true;
			}
		}

		size_t first_copy = qMin(micdata_size, capacity - mic_ring_write_pos);
		memcpy(mic_ring_buf.data() + mic_ring_write_pos, micdata, first_copy);
		if(micdata_size > first_copy)
			memcpy(mic_ring_buf.data(), micdata + first_copy, micdata_size - first_copy);
		mic_ring_write_pos = (mic_ring_write_pos + micdata_size) % capacity;
		mic_ring_fill += micdata_size;

		if(!mic_ring_drain_queued)
		{
			mic_ring_drain_queued = true;
			schedule_drain = true;
		}
	}

	if(schedule_drain)
	{
		QMetaObject::invokeMethod(this, [this]() {
			DrainMicRingBuffer();
		});
	}
}

void StreamSession::DrainMicRingBuffer()
{
	while(true)
	{
		QByteArray micdata;
		{
			QMutexLocker locker(&mic_ring_mutex);
			if(mic_ring_fill == 0)
			{
				mic_ring_drain_queued = false;
				mic_ring_overflow_logged = false;
				return;
			}

			size_t capacity = (size_t)mic_ring_buf.size();
			size_t chunk_size = qMin(mic_ring_fill, capacity - mic_ring_read_pos);
			micdata = QByteArray(mic_ring_buf.constData() + mic_ring_read_pos, (int)chunk_size);
			mic_ring_read_pos = (mic_ring_read_pos + chunk_size) % capacity;
			mic_ring_fill -= chunk_size;
		}

		if(!mic_active.loadRelaxed())
		{
			QMutexLocker locker(&mic_ring_mutex);
			mic_ring_drain_queued = false;
			mic_ring_buf.clear();
			mic_ring_read_pos = 0;
			mic_ring_write_pos = 0;
			mic_ring_fill = 0;
			mic_ring_overflow_logged = false;
			return;
		}

		ReadMic(micdata);
	}
}

#if CHIAKI_GUI_ENABLE_SPEEX
bool StreamSession::ProcessMicFrame(int16_t *echo_buf)
{
	if(!speech_processing_enabled)
	{
		chiaki_opus_encoder_frame(mic_buf.buf, &opus_encoder);
		return true;
	}

	SDL_AudioCVT cvt = mic_speex_cvt;
	cvt.len = mic_buf.size_bytes;
	cvt.buf = mic_resampler_buf;

	QByteArray echo_data;
	{
		QMutexLocker locker(&echo_to_cancel_mutex);
		if(!echo_to_cancel.isEmpty())
			echo_data = echo_to_cancel.dequeue();
	}

	if(!echo_data.isEmpty())
	{
		auto echo = reinterpret_cast<const int16_t *>(echo_data.constData());
		speex_echo_cancellation(echo_state, mic_buf.buf, echo, echo_buf);
		speex_preprocess_run(preprocess_state, echo_buf);
		memcpy(mic_resampler_buf, echo_buf, mic_buf.size_bytes);
	}
	else
	{
		speex_preprocess_run(preprocess_state, mic_buf.buf);
		memcpy(mic_resampler_buf, mic_buf.buf, mic_buf.size_bytes);
	}

	if(SDL_ConvertAudio(&cvt) != 0)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to resample mic audio: %s", SDL_GetError());
		return false;
	}

	chiaki_opus_encoder_frame(reinterpret_cast<int16_t *>(mic_resampler_buf), &opus_encoder);
	return true;
}
#endif

void StreamSession::ReadMic(const QByteArray &micdata)
{
	if(!mic_active.loadRelaxed())
		return;
#if CHIAKI_GUI_ENABLE_SPEEX
	QByteArray echo_buf_storage(mic_buf.size_bytes, 0);
	auto echo_buf = reinterpret_cast<int16_t *>(echo_buf_storage.data());
#endif
	const uint8_t *micdata_ptr = reinterpret_cast<const uint8_t *>(micdata.constData());
	size_t micdata_size = (size_t)micdata.size();
	uint32_t mic_bytes_left = mic_buf.size_bytes - mic_buf.current_byte;
	// Don't send mic data if muted
	if(muted)
		return;
	size_t bytes_read = micdata_size;
	if(bytes_read == 0)
		return;
	if(bytes_read < mic_bytes_left)
	{
		memcpy((uint8_t *)mic_buf.buf + mic_buf.current_byte, micdata_ptr, bytes_read);
		mic_buf.current_byte += bytes_read;
	}
	else
	{
		memcpy((uint8_t *)mic_buf.buf + mic_buf.current_byte, micdata_ptr, mic_bytes_left);
#if CHIAKI_GUI_ENABLE_SPEEX
		if(!ProcessMicFrame(echo_buf))
			return;
#else
	    chiaki_opus_encoder_frame(mic_buf.buf, &opus_encoder);
#endif
		bytes_read -= mic_bytes_left;
		uint32_t frames = bytes_read / mic_buf.size_bytes;
		for (int i = 0; i < frames; i++)
		{
			memcpy((uint8_t *)mic_buf.buf, micdata_ptr + mic_bytes_left + i * mic_buf.size_bytes, mic_buf.size_bytes);
#if CHIAKI_GUI_ENABLE_SPEEX
			if(!ProcessMicFrame(echo_buf))
				return;
#else
	    chiaki_opus_encoder_frame(mic_buf.buf, &opus_encoder);
#endif
		}
		mic_buf.current_byte = bytes_read % mic_buf.size_bytes;
		if(mic_buf.current_byte == 0)
			return;
		memcpy((uint8_t *)mic_buf.buf, micdata_ptr + mic_bytes_left + frames * mic_buf.size_bytes, mic_buf.current_byte);
	}
}
void StreamSession::InitHaptics()
{
	haptics_output = 0;
	haptics_buffer_size = 480; //10ms * number of ms delay configured
	haptics_resampler_buf = nullptr;
#ifdef Q_OS_LINUX
	// Haptics work most reliably with Pipewire, so try to use that if available
	SDL_SetHint("SDL_AUDIODRIVER", "pipewire");
#endif

#ifdef Q_OS_LINUX
	if (!strstr(SDL_GetCurrentAudioDriver(), "pipewire"))
	{
		CHIAKI_LOGW(
			log.GetChiakiLog(),
			"Haptics output is not using Pipewire, this may not work reliably. (was: '%s')",
			SDL_GetCurrentAudioDriver());
	}
#endif

	SDL_AudioCVT cvt;
	if(SDL_BuildAudioCVT(&haptics_cvt, AUDIO_S16SYS, 4, 3000, AUDIO_S16SYS, 4, 48000) < 0)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to build haptics audio converter: %s", SDL_GetError());
		return;
	}
	haptics_cvt.len = 240;  // 10 16bit stereo samples
	haptics_resampler_buf = (uint8_t*) calloc(haptics_cvt.len * haptics_cvt.len_mult, sizeof(uint8_t));
	if(!haptics_resampler_buf)
		CHIAKI_LOGE(log.GetChiakiLog(),"Haptics resampler buf could not be allocated");
}

void StreamSession::DisconnectHaptics()
{
	if (this->haptics_output > 0)
	{
		SDL_CloseAudioDevice(haptics_output);
		this->haptics_output = 0;
	}
}

void StreamSession::ConnectRumbleHaptics()
{
	if(rumble_haptics_connected)
		return;
	rumble_haptics = {};
	rumble_haptics.reserve(20);
	connect(this, &StreamSession::RumbleHapticPushed, this, &StreamSession::QueueRumbleHaptics);
	auto rumble_haptics_interval = RUMBLE_HAPTICS_PACKETS_PER_RUMBLE * 10;
	auto rumble_haptics_timer = new QTimer(this);
	connect(rumble_haptics_timer, &QTimer::timeout, this, [this]{
		bool changed = false;
		uint32_t strength = 0;
		for(size_t i = 0; i < RUMBLE_HAPTICS_PACKETS_PER_RUMBLE; i++)
		{
			if(!rumble_haptics.isEmpty())
				strength += rumble_haptics.dequeue();
		}
		strength /= RUMBLE_HAPTICS_PACKETS_PER_RUMBLE;
		QMetaObject::invokeMethod(this, [this, strength]() {
			for(auto controller : controllers)
			{
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
				if(haptics_handheld < 1 && (controller->IsHandheld() || (sdeck && controller->IsSteamVirtualUnmasked())))
#else
				if(haptics_handheld < 1 && controller->IsHandheld())
#endif
					continue;

				if(strength > 0 || rumble_haptics_on)
					controller->SetHapticRumble(strength, strength);
			}
		});
		rumble_haptics_on = strength > 0 ? true : false;
	});
	rumble_haptics_timer->start(rumble_haptics_interval);
	rumble_haptics_connected = true;
}

void StreamSession::QueueRumbleHaptics(uint16_t strength)
{
	if(!rumble_haptics_connected)
		return;
	rumble_haptics.enqueue(strength);
}

#ifdef Q_OS_MACOS
void StreamSession::StartBluetoothHaptics()
{
	if(bt_haptics || haptics_output > 0)
		return;
	if(mac_bt_haptics == 2)
	{
		CHIAKI_LOGI(log.GetChiakiLog(), "[haptics-bt] set to rumble; haptics stay as rumble");
		return;
	}
	if(mac_bt_haptics == 1)
		bt_haptics = MacDualSenseCoreHaptics::Open(log.GetChiakiLog());
	else
		bt_haptics = MacDualSenseBluetooth::Open(log.GetChiakiLog());
	if(!bt_haptics)
	{
		CHIAKI_LOGI(log.GetChiakiLog(), "[haptics-bt] no DualSense for %s; haptics stay as rumble",
			mac_bt_haptics == 1 ? "Core Haptics" : "the raw track over Bluetooth");
		return;
	}
	bt_haptics_live.store(bt_haptics.get(), std::memory_order_release);
}
#endif

void StreamSession::ConnectHaptics()
{
	if (this->haptics_output > 0)
	{
		CHIAKI_LOGW(this->log.GetChiakiLog(), "Haptics already connected to an attached DualSense controller, ignoring additional controllers.");
		return;
	}
	if (haptics_connecting)
		return;
	if (!haptics_resampler_buf)
	{
		CHIAKI_LOGW(this->log.GetChiakiLog(), "Haptics resampler buf wasn't allocated, can't use haptics.");
		return;
	}
#ifdef Q_OS_MACOS
	CHIAKI_LOGI(this->log.GetChiakiLog(), "If haptics aren't working, please configure your DualSense audio device as quadrophonic in Applications/Utitilities/Audio Midi Setup on your Mac");
#endif
	// Opening the DualSense audio device blocks for about a second (CoreAudio
	// sets the device up synchronously), so do it off the GUI thread and hand
	// the result back. If the session is gone by then, close the device.
	haptics_connecting = true;
	QPointer<StreamSession> self(this);
	ChiakiLog *haptics_log = log.GetChiakiLog();
	const Uint16 samples = haptics_buffer_size;
	QThread *opener = QThread::create([self, haptics_log, samples]() {
		SDL_AudioSpec want, have;
		SDL_zero(want);
		want.freq = 48000;
		want.format = AUDIO_S16SYS;
		want.channels = 4;
		want.samples = samples;
		want.callback = NULL;

		SDL_AudioDeviceID device = 0;
		bool found = false;
		for (int i=0; i < SDL_GetNumAudioDevices(0); i++)
		{
			const char *device_name = SDL_GetAudioDeviceName(i, 0);
			if (!device_name || !strstr(device_name, DUALSENSE_AUDIO_DEVICE_NEEDLE))
				continue;
			found = true;
			device = SDL_OpenAudioDevice(device_name, 0, &want, &have, 0);
			if (device == 0)
			{
				CHIAKI_LOGE(haptics_log, "Could not open SDL Audio Device %s for haptics output: %s", device_name, SDL_GetError());
				continue;
			}
			SDL_PauseAudioDevice(device, 0);
			CHIAKI_LOGI(haptics_log, "Haptics Audio Device '%s' opened with %d channels @ %d Hz, buffer size %u (driver=%s)", device_name, have.channels, have.freq, have.size, SDL_GetCurrentAudioDriver());
			break;
		}
		if (!found)
			CHIAKI_LOGI(haptics_log, "No DualSense USB audio device found (expected over Bluetooth, where haptics go through report 0x32)");

		if(device > 0)
		{
			if(!self)
			{
				SDL_CloseAudioDevice(device);
				return;
			}
			QMutexLocker locker(&self->haptics_opener_mutex);
			self->haptics_opener_result = device;
		}

		QMetaObject::invokeMethod(qApp, [self]() {
			if (!self)
				return;
			SDL_AudioDeviceID device = 0;
			bool close_device = false;
			{
				QMutexLocker locker(&self->haptics_opener_mutex);
				device = self->haptics_opener_result;
				self->haptics_opener_result = 0;
				self->haptics_connecting = false;
#ifdef Q_OS_MACOS
				if(device == 0 && !self->shutting_down.load() && self->haptics_output == 0)
					self->StartBluetoothHaptics();
#endif
				if(self->shutting_down.load())
					close_device = device > 0;
				else if(device > 0 && self->haptics_output > 0)
					close_device = true;
				else if(device > 0)
				{
					self->haptics_output = device;
					const uint8_t clear_effect[10] = { 0 };
					for(auto controller : self->controllers)
					{
						if(controller->IsDualSense() || controller->IsDualSenseEdge())
							controller->SetTriggerEffects(0x05, clear_effect, 0x05, clear_effect);
					}
				}
				if(close_device)
					SDL_CloseAudioDevice(device);
			}
		});
	});
	QObject::connect(opener, &QThread::finished, opener, &QObject::deleteLater);
	haptics_opener_thread = opener;
	opener->start();
}

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
void StreamSession::ConnectSdeckHaptics()
{
	if(!enable_steamdeck_haptics || !sdeck || sdeck_haptics_thread)
		return;

	qRegisterMetaType<haptic_packet_t>();
	sdeck_haptics_thread = new QThread(this);
	sdeck_haptics_worker = new SdeckHapticsWorker(sdeck, &sdeck_mutex, log.GetChiakiLog());
	sdeck_haptics_worker->moveToThread(sdeck_haptics_thread);
	connect(sdeck_haptics_thread, &QThread::started, sdeck_haptics_worker, [this] {
		if (!sdeck_haptics_worker->Start()) {
			QMetaObject::invokeMethod(this, [this] {
				StopSdeckHaptics();
			}, Qt::QueuedConnection);
		}
	});
	connect(this,
	        &StreamSession::SdeckHapticPushed,
	        sdeck_haptics_worker,
	        [this](haptic_packet_t packetl, haptic_packet_t packetr) {
		        if(sdeck_haptics_worker)
			        sdeck_haptics_worker->EnqueueHaptics(packetl, packetr);
	        },
	        Qt::QueuedConnection);
	sdeck_haptics_thread->start();
}

void StreamSession::StopSdeckHaptics()
{
	if(!sdeck_haptics_thread)
		return;
	QThread *thread = sdeck_haptics_thread;
	SdeckHapticsWorker *worker = sdeck_haptics_worker;
	if (worker) {
		QMetaObject::invokeMethod(worker, [worker, thread] {
			worker->Stop();
			delete worker;
			thread->quit();
		}, Qt::QueuedConnection);
	} else {
		thread->quit();
	}
	thread->wait();
	sdeck_haptics_thread = nullptr;
	sdeck_haptics_worker = nullptr;
	delete thread;
}
#endif

void StreamSession::PushAudioFrame(int16_t *og_buf, size_t samples_count)
{
#ifdef Q_OS_MACOS
	if((mac_audio_output && mac_audio_output->needsReopen()) ||
		(!mac_audio_output && !audio_out && audio_out_sample_size && audio_out_channels <= 2))
	{
		const uint64_t now = chiaki_time_now_monotonic_us();
		if(now - mac_audio_reopen_us >= 1000000)
		{
			mac_audio_reopen_us = now;
			CHIAKI_LOGI(log.GetChiakiLog(), "Audio output changed or unavailable; retrying the playback route");
			InitAudio(audio_out_channels, audio_out_rate);
		}
	}
	const bool native_audio = mac_audio_output && mac_audio_output->isReady();
#else
	const bool native_audio = false;
#endif
	const int frame_volume = audio_volume.load(std::memory_order_relaxed);
	if((!audio_out && !native_audio) || !audio_out_rate || !audio_out_sample_size)
		return;
	if(!frame_volume)
	{
		// Silêncio escolhido pelo usuário não é uma falha da rede. Na volta,
		// reinicie a janela/grace period sem aumentar a reserva por esse intervalo.
		audio_last_frame_us = 0;
		return;
	}

	QByteArray buf((int)(samples_count * audio_out_sample_size), 0);

	{
		// P5M diary: how much sound waits in the output queue (that is the
		// delay of the sound after the picture) and how often it ran dry
		// (a gap you hear). One line every 10 s.
		const uint64_t now = chiaki_time_now_monotonic_us();
		const bool resumed = audio_last_frame_us && now - audio_last_frame_us > 1000000;
		if(!audio_last_frame_us || resumed)
		{
			// Ao retomar o som, comece uma janela nova. A primeira amostra da
			// fila fica fora do mínimo calculado abaixo.
			audio_window_start_us = now;
			audio_queued_sum_us = audio_queued_max_us = 0;
			audio_queued_min_us = UINT64_MAX;
			audio_window_frames = audio_window_dry = 0;
			audio_last_raise_us = 0;
			audio_first_frame_us = now;
			audio_window_stalls = 0;
			audio_window_max_gap_ms = 0;
			audio_last_frame_us = 0;
			audio_clean_windows = 0;
			audio_pcm_peak = 0;
			audio_full_scale_samples = audio_measured_samples = 0;
		}
		// Só níveis agregados, sem guardar o áudio ou seu conteúdo.
		const size_t pcm_samples = samples_count * audio_out_channels;
		for(size_t i = 0; i < pcm_samples; ++i)
		{
			const int value = og_buf[i];
			audio_pcm_peak = std::max(audio_pcm_peak, unsigned(value < 0 ? -value : value));
			if(value == INT16_MIN || value == INT16_MAX)
				++audio_full_scale_samples;
		}
		audio_measured_samples += pcm_samples;
		size_t queued = audio_out ? SDL_GetQueuedAudioSize(audio_out) : 0;
		uint64_t native_underruns = 0;
		double device_latency_ms = audio_out_sample_size ? audio_buffer_size / audio_out_sample_size * 1000.0 / audio_out_rate : 0.0;
#ifdef Q_OS_MACOS
		if(native_audio)
		{
			queued = mac_audio_output->queuedBytes();
			native_underruns = mac_audio_output->underruns();
			device_latency_ms = mac_audio_output->latencyMs();
		}
#endif
		const uint64_t queued_us = audio_out_sample_size ? uint64_t(queued) / audio_out_sample_size * 1000000ull / audio_out_rate : 0;
		audio_queued_sum_us += queued_us;
		audio_queued_max_us = std::max(audio_queued_max_us, queued_us);
		if(audio_window_frames > 0)
			audio_queued_min_us = std::min(audio_queued_min_us, queued_us);
		const double arrival_gap_ms = audio_last_frame_us ? (now - audio_last_frame_us) / 1000.0 : 0.0;
		audio_last_frame_us = now;
		audio_window_max_gap_ms = std::max(audio_window_max_gap_ms, arrival_gap_ms);
		// The queue starts empty: the first two seconds do not count.
		bool ran_dry = queued == 0;
#ifdef Q_OS_MACOS
		if(native_audio)
		{
			ran_dry = native_underruns > mac_audio_last_underruns;
			mac_audio_last_underruns = native_underruns;
		}
#endif
		if(ran_dry && audio_window_frames > 0 && now - audio_first_frame_us > 2000000)
		{
			// Ran dry (a gap you hear): queue more from now on. One raise per
			// stall: a single network hiccup empties it several frames in a row.
			audio_window_dry++;
			// A network stall far longer than the queue (Wi-Fi: 100+ ms) empties
			// any queue worth having; 5 ms more would only add latency for good.
			// Grow only for gaps a slightly longer queue would have covered.
			const bool stall = arrival_gap_ms > audio_target_ms.load() + 30.0;
			if(stall)
				audio_window_stalls++;
			else if(now - audio_last_raise_us > 1000000)
			{
				audio_target_ms = native_audio
					? p5m::audio::afterUnderrun(audio_target_ms.load(), arrival_gap_ms)
					: std::min(80.0, audio_target_ms.load() + 5.0);
				audio_last_raise_us = now;
			}
		}
		audio_window_frames++;
		if(now - audio_window_start_us >= 10000000)
		{
			CHIAKI_LOGI(log.GetChiakiLog(), "[audio] 10s: %u frames of %zu samples, queued min %.1f avg %.1f max %.1f ms (+%.0f ms device buffer), ran dry %u times (%u in network stalls), longest gap between packets %.1f ms, target %.1f ms",
				audio_window_frames, samples_count, audio_queued_min_us == UINT64_MAX ? 0.0 : audio_queued_min_us / 1000.0, audio_queued_sum_us / 1000.0 / audio_window_frames, audio_queued_max_us / 1000.0,
				device_latency_ms, audio_window_dry, audio_window_stalls, audio_window_max_gap_ms, audio_target_ms.load());
			const double window_gap_ms = audio_window_max_gap_ms;
			audio_window_max_gap_ms = 0;
			const unsigned window_stalls = audio_window_stalls;
			audio_window_stalls = 0;
			double trimmed_ms = 0;
#ifdef Q_OS_MACOS
			if(native_audio)
				trimmed_ms = mac_audio_output->trimmedFrames() * 1000.0 / audio_out_rate;
#endif
			CHIAKI_LOGI(log.GetChiakiLog(), "[audio-level] 10s: input peak %.1f dBFS, full-scale samples %llu/%llu (%.4f%%), volume %.0f%%, native trimmed total %.1f ms",
				audio_pcm_peak ? 20.0 * std::log10(audio_pcm_peak / 32768.0) : -120.0,
				(unsigned long long)audio_full_scale_samples, (unsigned long long)audio_measured_samples,
				audio_measured_samples ? audio_full_scale_samples * 100.0 / audio_measured_samples : 0.0,
				frame_volume * 100.0 / SDL_MIX_MAXVOLUME, trimmed_ms);
			audio_pcm_peak = 0;
			audio_full_scale_samples = audio_measured_samples = 0;
			const double block_ms = audio_out_sample_size ? audio_buffer_size / audio_out_sample_size * 1000.0 / audio_out_rate : 10.0;
			const bool spare = audio_window_dry == 0 && audio_queued_min_us != UINT64_MAX && audio_queued_min_us > 8000;
			if(native_audio)
			{
				// Uma janela boa não basta para retirar a reserva recém-aprendida.
				// Três janelas estáveis; redução gradual evita oscilação e cortes.
				// A window whose only gaps were long stalls says nothing about
				// the queue: neither reset nor count it.
				const bool only_stalls = audio_window_dry > 0 && window_stalls == audio_window_dry;
				if(!only_stalls)
					audio_target_ms = p5m::audio::afterWindow(audio_target_ms.load(), block_ms,
						window_gap_ms, spare, audio_clean_windows);
			}
			else if(spare)
				audio_target_ms = std::max(block_ms, audio_target_ms.load() - std::max(2.5, (audio_queued_min_us / 1000.0 - 8.0) / 2));
			audio_window_start_us = now;
			audio_queued_sum_us = audio_queued_max_us = 0;
			audio_queued_min_us = UINT64_MAX;
			audio_window_frames = audio_window_dry = 0;
		}
	}

	// qDebug() << "Audio queue" << (SDL_GetQueuedAudioSize(audio_out) / audio_out_sample_size / samples_count) * 10 << "ms";
	// If the SDL queue runs away, drop the stale backlog and resume from the latest frame.
	if(audio_out && SDL_GetQueuedAudioSize(audio_out) > size_t(audio_target_ms.load() * audio_out_rate / 1000.0 * audio_out_sample_size) + 2 * audio_buffer_size)
	{
		CHIAKI_LOGW(log.GetChiakiLog(), "Audio queue exceeded latency threshold, clearing queued audio");
		SDL_ClearQueuedAudio(audio_out);
		QMutexLocker locker(&audio_out_ring_mutex);
		audio_out_ring_read_pos = 0;
		audio_out_ring_write_pos = 0;
		audio_out_ring_fill = 0;
		audio_out_overflow_logged = false;
	}
	if(frame_volume < SDL_MIX_MAXVOLUME)
		SDL_MixAudioFormat((uint8_t *)buf.data(), (uint8_t *)og_buf, AUDIO_S16SYS, buf.size(), frame_volume);
	else
		memcpy(buf.data(), og_buf, (size_t)buf.size());
#if CHIAKI_GUI_ENABLE_SPEEX
	// change samples to mono for processing with SPEEX
	if(audio_out_channels == 2 && audio_out_rate == 48000 && echo_resampler_buf && speech_processing_enabled && !muted)
	{
		if(buf.size() != (int)(mic_buf.size_bytes * 2))
		{
			CHIAKI_LOGW(log.GetChiakiLog(),
				"Skipping echo reference frame with unexpected size %d, expected %u",
				buf.size(), mic_buf.size_bytes * 2);
			goto queue_audio;
		}
		SDL_AudioCVT cvt = echo_speex_cvt;
		cvt.len = mic_buf.size_bytes * 2;
		cvt.buf = echo_resampler_buf;
		memcpy(echo_resampler_buf, buf.constData(), mic_buf.size_bytes * 2);
		if(SDL_ConvertAudio(&cvt) != 0)
		{
			CHIAKI_LOGE(log.GetChiakiLog(), "Failed to resample echo audio: %s", SDL_GetError());
			return;
		}
		QByteArray echo_frame(reinterpret_cast<const char *>(echo_resampler_buf), cvt.len_cvt);
		QMutexLocker locker(&echo_to_cancel_mutex);
		if(echo_to_cancel.size() >= ECHO_QUEUE_MAX)
			echo_to_cancel.dequeue();
		echo_to_cancel.enqueue(echo_frame);
	}
#endif
queue_audio:
#ifdef Q_OS_MACOS
	if(native_audio)
	{
		mac_audio_output->setTargetMs(audio_target_ms.load());
		if(!mac_audio_output->queue(reinterpret_cast<const int16_t *>(buf.constData()), samples_count) && !audio_out_overflow_logged)
		{
			CHIAKI_LOGW(log.GetChiakiLog(), "CoreAudio queue rejected an audio frame; playback will retry with the next frame");
			audio_out_overflow_logged = true;
		}
		return;
	}
#endif
	QueueAudioOutData(buf);
}

void StreamSession::QueueAudioOutData(const QByteArray &audio_data)
{
	{
		QMutexLocker locker(&audio_out_ring_mutex);
		size_t capacity = (size_t)audio_out_ring_buf.size();
		size_t data_size = (size_t)audio_data.size();
		if(capacity == 0 || data_size == 0)
			return;

		const char *data = audio_data.constData();
		if(data_size >= capacity)
		{
			data += data_size - capacity;
			data_size = capacity;
			audio_out_ring_read_pos = 0;
			audio_out_ring_write_pos = 0;
			audio_out_ring_fill = 0;
		}
		else if(data_size > capacity - audio_out_ring_fill)
		{
			size_t bytes_to_drop = data_size - (capacity - audio_out_ring_fill);
			audio_out_ring_read_pos = (audio_out_ring_read_pos + bytes_to_drop) % capacity;
			audio_out_ring_fill -= bytes_to_drop;
			if(!audio_out_overflow_logged)
			{
				CHIAKI_LOGW(log.GetChiakiLog(), "Audio output ring overflow, dropping stale queued audio");
				audio_out_overflow_logged = true;
			}
		}

		size_t first_copy = qMin(data_size, capacity - audio_out_ring_write_pos);
		memcpy(audio_out_ring_buf.data() + audio_out_ring_write_pos, data, first_copy);
		if(data_size > first_copy)
			memcpy(audio_out_ring_buf.data(), data + first_copy, data_size - first_copy);
		audio_out_ring_write_pos = (audio_out_ring_write_pos + data_size) % capacity;
		audio_out_ring_fill += data_size;
	}

	{
		QMutexLocker lock(&audio_out_drain_mutex);
		audio_out_drain_requested = true;
	}
	audio_out_drain_wait.wakeOne();
}

void StreamSession::DrainAudioOutRingBuffer()
{
	// P5M: the target adapts to this network (see PushAudioFrame).
	const size_t target_queue_size = size_t(audio_target_ms.load() * audio_out_rate / 1000.0) * audio_out_sample_size;

	while(audio_out)
	{
		if(SDL_GetQueuedAudioSize(audio_out) > target_queue_size + 2 * audio_buffer_size)
		{
			CHIAKI_LOGW(log.GetChiakiLog(), "Audio queue exceeded latency threshold, clearing queued audio");
			SDL_ClearQueuedAudio(audio_out);
			QMutexLocker locker(&audio_out_ring_mutex);
			audio_out_ring_read_pos = 0;
			audio_out_ring_write_pos = 0;
			audio_out_ring_fill = 0;
			audio_out_overflow_logged = false;
		}

		if(SDL_GetQueuedAudioSize(audio_out) >= target_queue_size)
			break;

		QByteArray audio_chunk;
		{
			QMutexLocker locker(&audio_out_ring_mutex);
			if(audio_out_ring_fill == 0)
			{
				audio_out_overflow_logged = false;
				return;
			}

			size_t capacity = (size_t)audio_out_ring_buf.size();
			size_t remaining_target = target_queue_size - SDL_GetQueuedAudioSize(audio_out);
			size_t chunk_size = qMin(audio_out_ring_fill, qMin(remaining_target, capacity - audio_out_ring_read_pos));
			audio_chunk = QByteArray(audio_out_ring_buf.constData() + audio_out_ring_read_pos, (int)chunk_size);
			audio_out_ring_read_pos = (audio_out_ring_read_pos + chunk_size) % capacity;
			audio_out_ring_fill -= chunk_size;
		}

		if(SDL_QueueAudio(audio_out, audio_chunk.constData(), (Uint32)audio_chunk.size()) < 0)
		{
			CHIAKI_LOGE(log.GetChiakiLog(), "Failed to queue audio frame: %s", SDL_GetError());
			SDL_ClearQueuedAudio(audio_out);
			break;
		}
	}
}

void StreamSession::StartAudioOutDrainThread()
{
	QMutexLocker lock(&audio_out_drain_mutex);
	if(audio_out_drain_thread_running)
		return;
	audio_out_drain_thread_running = true;
	audio_out_drain_requested = false;
	audio_out_drain_thread = QThread::create([this]() { AudioOutDrainThreadMain(); });
	audio_out_drain_thread->start();
}

void StreamSession::StopAudioOutDrainThread()
{
	QThread *thread = nullptr;
	{
		QMutexLocker lock(&audio_out_drain_mutex);
		if(!audio_out_drain_thread_running)
			return;
		audio_out_drain_thread_running = false;
		audio_out_drain_requested = true;
		thread = audio_out_drain_thread;
		audio_out_drain_thread = nullptr;
	}
	audio_out_drain_wait.wakeOne();
	if(thread)
	{
		thread->wait();
		delete thread;
	}
}

void StreamSession::AudioOutDrainThreadMain()
{
	audio_out_drain_mutex.lock();
	while(audio_out_drain_thread_running)
	{
		while(audio_out_drain_thread_running && !audio_out_drain_requested)
			audio_out_drain_wait.wait(&audio_out_drain_mutex);
		if(!audio_out_drain_thread_running)
			break;

		audio_out_drain_requested = false;
		audio_out_drain_mutex.unlock();

		while(true)
		{
			DrainAudioOutRingBuffer();

			bool has_pending_audio = false;
			{
				QMutexLocker locker(&audio_out_ring_mutex);
				has_pending_audio = audio_out && audio_out_ring_fill > 0;
			}
			if(!has_pending_audio)
				break;

			audio_out_drain_mutex.lock();
			if(!audio_out_drain_thread_running)
			{
				audio_out_drain_mutex.unlock();
				return;
			}
			audio_out_drain_wait.wait(&audio_out_drain_mutex, 4);
			if(!audio_out_drain_thread_running)
			{
				audio_out_drain_mutex.unlock();
				return;
			}
			audio_out_drain_requested = false;
			audio_out_drain_mutex.unlock();
		}

		audio_out_drain_mutex.lock();
	}
	audio_out_drain_mutex.unlock();
}

#ifdef Q_OS_MACOS
void StreamSession::SetMicAuthorization(Authorization authorization)
{
	switch(authorization)
	{
		case AUTHORIZED:
			mic_authorization = true;
			ToggleMute();
			break;
		case DENIED:
			CHIAKI_LOGE(GetChiakiLog(), "You have denied mic access. Please manually enable mic access in your System Preferences.");
			break;
		case RESTRICTED:
			CHIAKI_LOGE(GetChiakiLog(), "Access to the microphone is restricted. Please change your parental controls to allow enabling mic access if desired.");
			break;
	}
}
#endif

// P5M: o app oficial escala a cor da barra pelo brilho pedido pelo console
// (0 = 100%, 1 = 50%, 2 = 25%) antes de mandar ao controle.
void StreamSession::ScaledLedColor(uint8_t out[3]) const
{
	unsigned shift = led_brightness <= 2 ? led_brightness : 0;
	for(int i = 0; i < 3; i++)
		out[i] = uint8_t(led_color[i] >> shift);
}

void StreamSession::PushHapticsFrame(uint8_t *buf, size_t buf_size)
{
	if(buf_size == 0)
	{
		CHIAKI_LOGW(log.GetChiakiLog(), "Received empty haptics frame");
		return;
	}

	if((buf_size % (2 * sizeof(int16_t))) != 0)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Haptics audio has invalid size: %zu", buf_size);
		return;
	}

#ifdef Q_OS_MACOS
	if(MacBluetoothHaptics *bt = bt_haptics_live.load(std::memory_order_acquire))
	{
		// The coil gets the track itself; no rumble envelope on top (the
		// motors would drown it, and SDL rumble turns the coil's audio off).
		if(ps5_rumble_intensity >= 0)
			bt->Push(buf, buf_size / (2 * sizeof(int16_t)), rumble_multiplier * haptic_override);
		return;
	}
#endif
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
	if(sdeck && haptics_handheld > 0 && enable_steamdeck_haptics)
	{
		if(ps5_rumble_intensity < 0 || haptic_override < 0.01)
			return;
		float intensity = haptic_override * rumble_multiplier;
		if(buf_size != 120)
		{
			CHIAKI_LOGE(log.GetChiakiLog(), "Haptic audio of incompatible size: %zu", buf_size);
			return;
		}
		int16_t amplitudel = 0, amplituder = 0;
		const size_t sample_size = 2 * sizeof(int16_t); // stereo samples
		haptic_packet_t packetl = {0}, packetr = {0};
		uint64_t timestamp = chiaki_time_now_monotonic_ms();
		packetl.timestamp = timestamp;
		packetr.timestamp = timestamp;
		size_t buf_count = buf_size / sample_size;
		for (size_t i = 0; i < buf_count; i++)
		{
			size_t cur = i * sample_size;
			memcpy(&amplitudel, buf + cur, sizeof(int16_t));
			int32_t adjustedl = (int32_t)amplitudel * intensity;
			adjustedl = (adjustedl > INT16_MAX) ? INT16_MAX : adjustedl;
			amplitudel = (adjustedl < INT16_MIN) ? INT16_MIN : adjustedl;
			packetl.haptic_packet[i] = amplitudel;
			memcpy(&amplituder, buf + cur + sizeof(int16_t), sizeof(int16_t));
			int32_t adjustedr = (int32_t)amplituder * intensity;
			adjustedr = (adjustedr > INT16_MAX) ? INT16_MAX : adjustedr;
			amplituder = (adjustedr < INT16_MIN) ? INT16_MIN : adjustedr;
			packetr.haptic_packet[i] = amplituder;
		}
		emit SdeckHapticPushed(packetl, packetr);
		return;
	}
#endif
	if((rumble_haptics_intensity != RumbleHapticsIntensity::Off) && haptics_output == 0)
	{
		int16_t amplitudel = 0, amplituder = 0;
		uint32_t suml = 0, sumr = 0;
		const size_t sample_size = 2 * sizeof(int16_t); // stereo samples

		size_t buf_count = buf_size / sample_size;
		for (size_t i = 0; i < buf_count; i++){
			size_t cur = i * sample_size;

			memcpy(&amplitudel, buf + cur, sizeof(int16_t));
			memcpy(&amplituder, buf + cur + sizeof(int16_t), sizeof(int16_t));
			suml += static_cast<uint32_t>(qFabs(amplitudel)) * 2;
			sumr += static_cast<uint32_t>(qFabs(amplituder)) * 2;
		}
		uint32_t temp_left = (suml / buf_count);
		uint32_t temp_right = (sumr / buf_count);
		uint16_t original_strength = (temp_left > temp_right) ? temp_left : temp_right;
		uint16_t left = 0;
		uint16_t right = 0;
		temp_left = (temp_left > HAPTIC_RUMBLE_MIN_STRENGTH) ? temp_left : 0;
		temp_right = (temp_right > HAPTIC_RUMBLE_MIN_STRENGTH) ? temp_right : 0;
		if(temp_left == 0 && temp_right == 0)
			return;
		switch(rumble_haptics_intensity)
		{
			case RumbleHapticsIntensity::VeryWeak:
				left = temp_left / 5;
				right = temp_right / 5;
				break;
			case RumbleHapticsIntensity::Weak:
				left = temp_left / 2;
				right = temp_right / 2;
				break;
			case RumbleHapticsIntensity::Normal:
				left = temp_left;
				right = temp_right;
				break;
			case RumbleHapticsIntensity::Strong:
				temp_left *= 2;
				temp_right *= 2;
				left = (temp_left > UINT16_MAX) ? UINT16_MAX : temp_left;
				right = (temp_right > UINT16_MAX) ? UINT16_MAX : temp_right;
				break;
			case RumbleHapticsIntensity::VeryStrong:
				temp_left *= 5;
				temp_right *= 5;
				left = (temp_left > UINT16_MAX) ? UINT16_MAX : temp_left;
				right = (temp_right > UINT16_MAX) ? UINT16_MAX : temp_right;
				break;
			default:
				left = temp_left;
				right = temp_right;
				break;
		}
		// Set minimum rumble value if above rumble min for controllers that shift up to 9 bits when rumbling
		left = ((left > 0 && left < (1 << 9)) ? (1 << 9) : left);
		right = ((right > 0 && right < (1 << 9)) ? (1 << 9) : right);
		uint16_t strength = (left > right) ? left : right;
		bool send_rumble_haptics = false;
		for(auto controller : controllers)
		{
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
			if(haptics_handheld < 1 && (controller->IsHandheld() || (sdeck && controller->IsSteamVirtualUnmasked())))
#else
			if(haptics_handheld < 1 && controller->IsHandheld())
#endif
				continue;
			send_rumble_haptics = true;
		}
		if(send_rumble_haptics)
			emit RumbleHapticPushed(strength);
		return;
	}
	if(haptics_output == 0)
		return;
	if(ps5_rumble_intensity < 0)
		return;
	if(!haptics_resampler_buf)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Haptics output is active without a resampler buffer");
		return;
	}
	SDL_AudioCVT cvt = haptics_cvt;
	cvt.len = buf_size * 2;
	cvt.buf = haptics_resampler_buf;
	// Remix to 4 channels
	if(haptic_override > 0.99 && haptic_override < 1.01)
	{
		for (int i=0; i < buf_size; i+=4)
		{
			SDL_memset(haptics_resampler_buf + i * 2, 0, 4);
			SDL_memcpy(haptics_resampler_buf + (i * 2) + 4, buf + i, 4);
		}
	}
	else
	{
		for (int i=0; i < buf_size; i+=4)
		{
			SDL_memset(haptics_resampler_buf + i * 2, 0, 4);
			SDL_memcpy(haptics_resampler_buf + (i * 2) + 4, buf + i, 4);
			int16_t amplitudel = (*reinterpret_cast<int16_t *>(haptics_resampler_buf + (i * 2) + 4));
			int32_t adjustedl = static_cast<int32_t>(amplitudel) * haptic_override;
			adjustedl = (adjustedl > INT16_MAX) ? INT16_MAX : adjustedl;
			amplitudel = (adjustedl < INT16_MIN) ? INT16_MIN : adjustedl;
			(*reinterpret_cast<int16_t *>(haptics_resampler_buf + (i * 2) + 4)) = amplitudel;
			int16_t amplituder = (*reinterpret_cast<int16_t *>(haptics_resampler_buf + (i * 2) + 6));
			int32_t adjustedr = static_cast<int32_t>(amplituder) * haptic_override;
			adjustedr = (adjustedr > INT16_MAX) ? INT16_MAX : adjustedr;
			amplituder = (adjustedr < INT16_MIN) ? INT16_MIN : adjustedr;
			(*reinterpret_cast<int16_t *>(haptics_resampler_buf + (i * 2) + 6)) = amplituder;
		}
	}
	// Resample to 48kHZ
	if (SDL_ConvertAudio(&cvt) != 0)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to resample haptics audio: %s", SDL_GetError());
		return;
	}

	if (SDL_QueueAudio(haptics_output, cvt.buf, cvt.len_cvt) < 0)
	{
		CHIAKI_LOGE(log.GetChiakiLog(), "Failed to submit haptics audio to device: %s", SDL_GetError());
		return;
	}
}

void StreamSession::Event(ChiakiEvent *event)
{
	switch(event->type)
	{
		case CHIAKI_EVENT_CONNECTED:
			connect_timer.invalidate();
			learn_timer.start();
			if(!learn_key.isEmpty())
				CHIAKI_LOGI(log.GetChiakiLog(), "[learn] bitrate %u kbps (lost packets at %u, 0 = not yet), sound queue %.1f ms",
					learn_used_kbps, learn_cap_kbps, audio_target_ms.load());
			connected = true;
			emit ConnectedChanged();
			break;
		case CHIAKI_EVENT_QUIT:
			if(!connected && !holepunch_session && chiaki_quit_reason_is_error(event->quit.reason) && connect_timer.elapsed() < SESSION_RETRY_SECONDS * 1000)
			{
				QTimer::singleShot(SESSION_RETRY_INTERVAL_MS, this, &StreamSession::Start);
				return;
			}
			connected = false;
			QMetaObject::invokeMethod(this, [this]() { LearnFromSession(); }, Qt::QueuedConnection);
			emit ConnectedChanged();
			emit SessionQuit(event->quit.reason, event->quit.reason_str ? QString::fromUtf8(event->quit.reason_str) : QString());
			break;
		case CHIAKI_EVENT_REGIST:
			emit AutoRegistSucceeded(event->host);
			break;
		case CHIAKI_EVENT_LOGIN_PIN_REQUEST:
			emit LoginPINRequested(event->login_pin_request.pin_incorrect);
			break;
		case CHIAKI_EVENT_HOLEPUNCH:
			emit DataHolepunchProgress(event->data_holepunch.finished);
			break;
		case CHIAKI_EVENT_NICKNAME_RECEIVED:
			emit NicknameReceived(event->server_nickname);
			break;
		case CHIAKI_EVENT_RUMBLE: {
			if(ps5_rumble_intensity < 0)
				return;
			uint8_t left = event->rumble.left;
			uint8_t right = event->rumble.right;
			uint8_t left_adj = left * rumble_multiplier;
			uint8_t right_adj = right * rumble_multiplier;
			QMetaObject::invokeMethod(this, [this, left, right, left_adj, right_adj]() {
				for(auto controller : controllers)
				{
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
					if(haptics_handheld < 1 && (controller->IsHandheld() || (sdeck && controller->IsSteamVirtualUnmasked())))
#else
					if(haptics_handheld < 1 && controller->IsHandheld())
#endif
						continue;
					if(controller->IsDualSense() || controller->IsDualSenseEdge())
					{
#ifdef Q_OS_MACOS
						// While the coil plays over Bluetooth, a non-zero SDL
						// rumble would switch its audio haptics off.
						if(MacBluetoothHaptics *bt = bt_haptics_live.load())
							if(chiaki_time_now_monotonic_ms() - bt->LastSignalMs() < 1000)
								continue;
#endif
						controller->SetRumble(left, right);
					}
					else
						controller->SetRumble(left_adj, right_adj);
				}
			});
			break;
		}
		case CHIAKI_EVENT_LED_COLOR: {
			memcpy(led_color, event->led_state, 3);
			uint8_t led_state[3];
			ScaledLedColor(led_state);
			QMetaObject::invokeMethod(this, [this, led_state]() {
				for(auto controller : controllers)
					controller->ChangeLEDColor(led_state);
			});
			break;
		}
		case CHIAKI_EVENT_LED_BRIGHTNESS: {
			led_brightness = event->led_brightness;
			uint8_t led_state[3];
			ScaledLedColor(led_state);
			uint8_t level = led_brightness;
			QMetaObject::invokeMethod(this, [this, led_state, level]() {
				for(auto controller : controllers)
				{
					controller->ChangeLEDColor(led_state);
					controller->SetDualSenseLedBrightness(level);
				}
			});
			break;
		}
		case CHIAKI_EVENT_PLAYER_INDEX: {
			player_index = event->player_index;
			QMetaObject::invokeMethod(this, [this]() {
				for(auto controller : controllers)
					controller->ChangePlayerIndex(player_index);
			});
			break;
		}
		case CHIAKI_EVENT_VIDEO_FEC_FAILURE: {
			if(event->video_fec_failure.idr_request_sent)
			{
				CHIAKI_LOGW(log.GetChiakiLog(), "Video FEC failure, waiting for requested IDR");
			}
			else
			{
				CHIAKI_LOGW(log.GetChiakiLog(), "Video FEC failure, retrying IDR request after send failure");
				RequestIDR();
			}
			emit FecFailure();
			break;
		}
		case CHIAKI_EVENT_MOTION_RESET: {
			QMetaObject::invokeMethod(this, [this]() {
				for(auto controller : controllers)
					controller->resetMotionControls();
			});
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
			if(sdeck)
			{
				chiaki_accel_new_zero_set_active(&sdeck_accel_zero, sdeck_real_accel.accel_x, sdeck_real_accel.accel_y, sdeck_real_accel.accel_z, false);
				chiaki_orientation_tracker_init(&sdeck_orient_tracker);
				chiaki_orientation_tracker_update(
					&sdeck_orient_tracker, sdeck_state.gyro_x, sdeck_state.gyro_y, sdeck_state.gyro_z,
					sdeck_real_accel.accel_x, sdeck_real_accel.accel_y, sdeck_real_accel.accel_z, &sdeck_accel_zero, false, chiaki_time_now_monotonic_us());
				chiaki_orientation_tracker_apply_to_controller_state(&sdeck_orient_tracker, &sdeck_state);
			}
#endif
#if CHIAKI_GUI_ENABLE_SETSU
			chiaki_accel_new_zero_set_active(&setsu_accel_zero, setsu_real_accel.accel_x, setsu_real_accel.accel_y, setsu_real_accel.accel_z, false);
			chiaki_orientation_tracker_init(&orient_tracker);
			chiaki_orientation_tracker_update(
				&orient_tracker, setsu_state.gyro_x, setsu_state.gyro_y, setsu_state.gyro_z,
				setsu_real_accel.accel_x, setsu_real_accel.accel_y, setsu_real_accel.accel_z, &setsu_accel_zero, false, chiaki_time_now_monotonic_us());
			chiaki_orientation_tracker_apply_to_controller_state(&orient_tracker, &setsu_state);
#endif
			break;
		}
		case CHIAKI_EVENT_HAPTIC_INTENSITY: {
			switch(event->intensity)
			{
				case Off: {
					ps5_rumble_intensity = -1;
					rumble_multiplier = 0;
					break;
				}
				case Strong: {
					ps5_rumble_intensity = 0x00;
					rumble_multiplier = 1.0;
					break;
				}
				case Weak: {
					ps5_rumble_intensity = 0x03;
					rumble_multiplier = 0.33;
					break;
				}
				case Medium: {
					ps5_rumble_intensity = 0x02;
					rumble_multiplier = 0.5;
					break;
				}
			}
			uint8_t trigger_intensity = (ps5_trigger_intensity < 0) ? 0xF0 : ps5_trigger_intensity;
			uint8_t rumble_intensity = (ps5_rumble_intensity < 0) ? 0x0F : ps5_rumble_intensity;
			emit DualSenseIntensityChanged(trigger_intensity | rumble_intensity);
			break;
		}
		case CHIAKI_EVENT_TRIGGER_INTENSITY: {
			switch(event->intensity)
			{
				case Off: {
					ps5_trigger_intensity = -1;
					break;
				}
				case Strong: {
					ps5_trigger_intensity = 0x00;
					break;
				}
				case Weak: {
					ps5_trigger_intensity = 0x90;
					break;
				}
				case Medium: {
					ps5_trigger_intensity = 0x60;
					break;
				}
			}
			uint8_t trigger_intensity = (ps5_trigger_intensity < 0) ? 0xF0 : ps5_trigger_intensity;
			uint8_t rumble_intensity = (ps5_rumble_intensity < 0) ? 0x0F : ps5_rumble_intensity;
			emit DualSenseIntensityChanged(trigger_intensity | rumble_intensity);
			break;
		}
		case CHIAKI_EVENT_TRIGGER_EFFECTS: {
			if(ps5_trigger_intensity < 0)
				return;
			uint8_t type_left = event->trigger_effects.type_left;
			uint8_t data_left[10];
			memcpy(data_left, event->trigger_effects.left, 10);
			uint8_t data_right[10];
			memcpy(data_right, event->trigger_effects.right, 10);
			uint8_t type_right = event->trigger_effects.type_right;
			QMetaObject::invokeMethod(this, [this, type_left, data_left, type_right, data_right]() {
				for(auto controller : controllers)
					controller->SetTriggerEffects(type_left, data_left, type_right, data_right);
			});
			break;
		}
		default:
			break;
	}
}

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
void StreamSession::HandleSDeckEvent(SDeckEvent *event)
{
	if(!sdeck)
	{
		CHIAKI_LOGI(GetChiakiLog(), "Steam Deck was disconnected! Skipping stale events...\n");
		return;
	}
	// right now only one event, use switch here for more in the future
	switch(event->type)
	{
		case SDECK_EVENT_MOTION:
			if(!vertical_sdeck)
			{
				chiaki_accel_new_zero_set_active(&sdeck_real_accel, event->motion.accel_x,
				event->motion.accel_y, event->motion.accel_z, true);
				chiaki_orientation_tracker_update(&sdeck_orient_tracker,
					event->motion.gyro_x, event->motion.gyro_y, event->motion.gyro_z,
					event->motion.accel_x, event->motion.accel_y, event->motion.accel_z,
					&sdeck_accel_zero, false, chiaki_time_now_monotonic_us());
			}
			else // swap y with z axis to use roll instead of yaw
			{
				// use calculated orient
				chiaki_accel_new_zero_set_active(&sdeck_real_accel, event->motion.accel_x,
				-event->motion.accel_z, event->motion.accel_y, true);
				chiaki_orientation_tracker_update(&sdeck_orient_tracker,
					event->motion.gyro_x, -event->motion.gyro_z, event->motion.gyro_y,
					event->motion.accel_x, -event->motion.accel_z, event->motion.accel_y,
					&sdeck_accel_zero, false, chiaki_time_now_monotonic_us());
			}
			sdeck_orient_dirty = true;
			break;
		case SDECK_EVENT_GYRO_ENABLE:
			if(event->enabled)
				CHIAKI_LOGI(GetChiakiLog(), "Gyro enabled for Steam Deck");
			else
				CHIAKI_LOGE(GetChiakiLog(), "Gyro could not be enabled for Steam Deck");
			break;
	}
}
#endif

void StreamSession::CantDisplayMessage(bool cant_display)
{
	this->cant_display = cant_display;
	emit CantDisplayChanged(cant_display);
}

#if CHIAKI_GUI_ENABLE_SETSU
void StreamSession::HandleSetsuEvent(SetsuEvent *event)
{
	if(!setsu)
		return;
	switch(event->type)
	{
		case SETSU_EVENT_DEVICE_ADDED:
			switch(event->dev_type)
			{
				case SETSU_DEVICE_TYPE_TOUCHPAD:
					// connect all the touchpads!
					if(setsu_connect(setsu, event->path, event->dev_type))
						CHIAKI_LOGI(GetChiakiLog(), "Connected Setsu Touchpad Device %s", event->path);
					else
						CHIAKI_LOGE(GetChiakiLog(), "Failed to connect to Setsu Touchpad Device %s", event->path);
					break;
				case SETSU_DEVICE_TYPE_MOTION:
					// connect only one motion since multiple make no sense
					if(setsu_motion_device)
					{
						CHIAKI_LOGI(GetChiakiLog(), "Setsu Motion Device %s detected there is already one connected",
								event->path);
						break;
					}
					setsu_motion_device = setsu_connect(setsu, event->path, event->dev_type);
					if(setsu_motion_device)
						CHIAKI_LOGI(GetChiakiLog(), "Connected Setsu Motion Device %s", event->path);
					else
						CHIAKI_LOGE(GetChiakiLog(), "Failed to connect to Setsu Motion Device %s", event->path);
					break;
			}
			break;
		case SETSU_EVENT_DEVICE_REMOVED:
			switch(event->dev_type)
			{
				case SETSU_DEVICE_TYPE_TOUCHPAD:
					CHIAKI_LOGI(GetChiakiLog(), "Setsu Touchpad Device %s disconnected", event->path);
					for(auto it=setsu_ids.begin(); it!=setsu_ids.end();)
					{
						if(it.key().first == event->path)
						{
							chiaki_controller_state_stop_touch(&setsu_state, it.value());
							setsu_ids.erase(it++);
						}
						else
							it++;
					}
					SendFeedbackState();
					break;
				case SETSU_DEVICE_TYPE_MOTION:
					if(!setsu_motion_device || strcmp(setsu_device_get_path(setsu_motion_device), event->path))
						break;
					CHIAKI_LOGI(GetChiakiLog(), "Setsu Motion Device %s disconnected", event->path);
					setsu_motion_device = nullptr;
					chiaki_orientation_tracker_init(&orient_tracker);
					orient_dirty = true;
					break;
			}
			break;
		case SETSU_EVENT_TOUCH_DOWN:
			break;
		case SETSU_EVENT_TOUCH_UP:
			for(auto it=setsu_ids.begin(); it!=setsu_ids.end(); it++)
			{
				if(it.key().first == setsu_device_get_path(event->dev) && it.key().second == event->touch.tracking_id)
				{
					chiaki_controller_state_stop_touch(&setsu_state, it.value());
					setsu_ids.erase(it);
					break;
				}
			}
			SendFeedbackState();
			break;
		case SETSU_EVENT_TOUCH_POSITION: {
			QPair<QString, SetsuTrackingId> k =  { setsu_device_get_path(event->dev), event->touch.tracking_id };
			auto it = setsu_ids.find(k);
			if(it == setsu_ids.end())
			{
				int8_t cid = chiaki_controller_state_start_touch(&setsu_state, event->touch.x, event->touch.y);
				if(cid >= 0)
					setsu_ids[k] = (uint8_t)cid;
				else
					break;
			}
			else
				chiaki_controller_state_set_touch_pos(&setsu_state, it.value(), event->touch.x, event->touch.y);
			SendFeedbackState();
			break;
		}
		case SETSU_EVENT_BUTTON_DOWN:
			setsu_state.buttons |= CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
			break;
		case SETSU_EVENT_BUTTON_UP:
			setsu_state.buttons &= ~CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
			break;
		case SETSU_EVENT_MOTION:
			chiaki_accel_new_zero_set_active(&sdeck_real_accel, event->motion.accel_x,
			event->motion.accel_y, event->motion.accel_z, true);
			chiaki_orientation_tracker_update(&orient_tracker,
					event->motion.gyro_x, event->motion.gyro_y, event->motion.gyro_z,
					event->motion.accel_x, event->motion.accel_y, event->motion.accel_z,
					&setsu_accel_zero, false, event->motion.timestamp);
			orient_dirty = true;
			break;
	}
}
#endif

ChiakiErrorCode StreamSession::InitiatePsnConnection(QString psn_token)
{
	ChiakiLog *log = GetChiakiLog();
	holepunch_session = chiaki_holepunch_session_init(psn_token.toUtf8().constData(), log);
	if(!holepunch_session)
	{
		CHIAKI_LOGE(log, "!! Failed to initialize session");
		return CHIAKI_ERR_MEMORY;
	}
	chiaki_holepunch_session_force_port_guessing(
			holepunch_session,
			port_guessing_enabled);
	chiaki_holepunch_session_set_port_guessing_ports(
				holepunch_session,
				port_guess_count);
	chiaki_holepunch_session_set_port_guessing_socks(
			holepunch_session,
			port_guess_socket_count);
	return CHIAKI_ERR_SUCCESS;
}

ChiakiErrorCode StreamSession::ConnectPsnConnection(QString duid, bool ps5)
{
	ChiakiLog *log = GetChiakiLog();
	if(ps5)
		CHIAKI_LOGI(log, "Duid: %s", duid.toUtf8().constData());
	size_t duid_len = duid.size();
	size_t duid_bytes_len = duid_len / 2;
	size_t duid_bytes_lenr = duid_bytes_len;
	uint8_t duid_bytes[duid_bytes_len];
	memset(duid_bytes, 0, duid_bytes_len);
	parse_hex(duid_bytes, &duid_bytes_lenr, duid.toUtf8().constData(), duid_len);
	if(duid_bytes_len != duid_bytes_lenr)
	{
		CHIAKI_LOGE(log, "Couldn't convert duid string to bytes got size mismatch");
		return CHIAKI_ERR_INVALID_DATA;
	}
	ChiakiHolepunchConsoleType console_type = ps5 ? CHIAKI_HOLEPUNCH_CONSOLE_TYPE_PS5 : CHIAKI_HOLEPUNCH_CONSOLE_TYPE_PS4;
	ChiakiErrorCode err = chiaki_holepunch_upnp_discover(holepunch_session);
	if(err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(log, "!! Failed to run upnp discover");
		return err;
	}
	err = chiaki_holepunch_session_create(holepunch_session);
	if (err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(log, "!! Failed to create session");
		return err;
	}
	CHIAKI_LOGI(log, ">> Created session");
	err = holepunch_session_create_offer(holepunch_session);
	if (err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(log, "!! Failed to create offer msg for ctrl connection");
		return err;
	}
	CHIAKI_LOGI(log, ">> Created offer msg for ctrl connection");
	err = chiaki_holepunch_session_start(holepunch_session, duid_bytes, console_type);
	if (err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(log, "!! Failed to start session");
		return err;
	}
	CHIAKI_LOGI(log, ">> Started session");

	err = chiaki_holepunch_session_punch_hole(holepunch_session, CHIAKI_HOLEPUNCH_PORT_TYPE_CTRL);
	if (err != CHIAKI_ERR_SUCCESS)
	{
		CHIAKI_LOGE(log, "!! Failed to punch hole for control connection.");
		return err;
	}
	CHIAKI_LOGI(log, ">> Punched hole for control connection!");
	return err;
}

void StreamSession::CancelPsnConnection(bool stop_thread)
{
	chiaki_holepunch_main_thread_cancel(holepunch_session, stop_thread);
}

void StreamSession::TriggerFfmpegFrameAvailable()
{
	emit FfmpegFrameAvailable();
	if(measured_bitrate != session.stream_connection.measured_bitrate)
	{
		measured_bitrate = session.stream_connection.measured_bitrate;
		emit MeasuredBitrateChanged();
	}
}

bool StreamSession::RequestIDR()
{
	ChiakiErrorCode err = chiaki_session_request_idr(&session);
	if(err == CHIAKI_ERR_SUCCESS)
	{
		if(session.stream_connection.video_receiver)
			chiaki_video_receiver_set_waiting_for_idr(session.stream_connection.video_receiver, true);
		return true;
	}
	CHIAKI_LOGW(log.GetChiakiLog(), "StreamSession failed to request IDR frame: %s", chiaki_error_string(err));
	return false;
}

class StreamSessionPrivate
{
	public:
		static void InitAudio(StreamSession *session, uint32_t channels, uint32_t rate)
		{
#ifdef Q_OS_MACOS
			// Chamadas de formato e PCM vêm do mesmo produtor; o encerramento o junta.
			session->InitAudio(channels, rate);
#else
			QMetaObject::invokeMethod(session, "InitAudio", Qt::ConnectionType::BlockingQueuedConnection, Q_ARG(unsigned int, channels), Q_ARG(unsigned int, rate));
#endif
		}

		static void InitMic(StreamSession *session, uint32_t channels, uint32_t rate)
		{
			QMetaObject::invokeMethod(session, "InitMic", Qt::ConnectionType::BlockingQueuedConnection, Q_ARG(unsigned int, channels), Q_ARG(unsigned int, rate));
		}

		static void PushAudioFrame(StreamSession *session, int16_t *buf, size_t samples_count)	{ session->PushAudioFrame(buf, samples_count); }
		static void PushHapticsFrame(StreamSession *session, uint8_t *buf, size_t buf_size)	{ session->PushHapticsFrame(buf, buf_size); }
#ifdef Q_OS_MACOS
		static void SetMicAuthorization(StreamSession *session, Authorization authorization)                 { session->SetMicAuthorization(authorization); }
#endif
		static void CantDisplayMessage(StreamSession *session, bool cant_display)	{session->CantDisplayMessage(cant_display); }
		static void Event(StreamSession *session, ChiakiEvent *event)							{ session->Event(event); }
#if CHIAKI_GUI_ENABLE_SETSU
		static void HandleSetsuEvent(StreamSession *session, SetsuEvent *event)					{ session->HandleSetsuEvent(event); }
#endif
#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
		static void HandleSDeckEvent(StreamSession *session, SDeckEvent *event)					{ session->HandleSDeckEvent(event); }
#endif
		static void TriggerFfmpegFrameAvailable(StreamSession *session)							{ session->TriggerFfmpegFrameAvailable(); }
};

static void AudioSettingsCb(uint32_t channels, uint32_t rate, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::InitAudio(session, channels, rate);
}

static void AudioFrameCb(int16_t *buf, size_t samples_count, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::PushAudioFrame(session, buf, samples_count);
}

#ifdef Q_OS_MACOS
static void MacMicRequestCb(Authorization authorization, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::SetMicAuthorization(session, authorization);
}
#endif

static void HapticsFrameCb(uint8_t *buf, size_t buf_size, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::PushHapticsFrame(session, buf, buf_size);
}

static void CantDisplayCb(void *user, bool cant_display)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::CantDisplayMessage(session, cant_display);
}

static void EventCb(ChiakiEvent *event, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::Event(session, event);
}

#if CHIAKI_GUI_ENABLE_SETSU
static void SessionSetsuCb(SetsuEvent *event, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::HandleSetsuEvent(session, event);
}
#endif

#if CHIAKI_GUI_ENABLE_STEAMDECK_NATIVE
static void SessionSDeckCb(SDeckEvent *event, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::HandleSDeckEvent(session, event);
}
#endif

static void FfmpegFrameCb(ChiakiFfmpegDecoder *decoder, void *user)
{
	auto session = reinterpret_cast<StreamSession *>(user);
	StreamSessionPrivate::TriggerFfmpegFrameAvailable(session);
}
