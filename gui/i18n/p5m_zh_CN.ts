<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
<context>
    <name>AutoConnectView</name>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="13"/>
        <source>your PS5</source>
        <translation>你的 PS5</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="25"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="39"/>
        <source>Wake up</source>
        <translation>唤醒</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="40"/>
        <source>Waking up %1</source>
        <translation>正在唤醒 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="41"/>
        <source>Waiting for it to answer. It connects on its own as soon as it is awake.</source>
        <translation>正在等待响应。主机唤醒后会自动连接。</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="43"/>
        <source>On the PS5, open Settings › System › Power Saving › Features Available in Rest Mode, and turn on &quot;Stay Connected to the Internet&quot; and &quot;Enable Turning On PS5 from Network&quot;.</source>
        <translation>请在 PS5 上打开“设置”›“系统”›“节能”›“休息模式下可用的功能”，然后开启“保持连接互联网”和“启用从网络开启 PS5”。</translation>
    </message>
    <message>
        <location filename="../src/qml/AutoConnectView.qml" line="67"/>
        <source>%1 didn&apos;t wake up</source>
        <translation>%1 未能唤醒</translation>
    </message>
</context>
<context>
    <name>BasicSettingsDialog</name>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="17"/>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="20"/>
        <source>Previous value</source>
        <translation>上一个值</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="21"/>
        <source>Category</source>
        <translation>类别</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="30"/>
        <source>Screen</source>
        <translation>屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="30"/>
        <source>Stream</source>
        <translation>串流</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="30"/>
        <source>Controller</source>
        <translation>手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="30"/>
        <source>General</source>
        <translation>通用</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="44"/>
        <source>Latency mode</source>
        <translation>延迟模式</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="45"/>
        <source>Smooth: vertical sync, no tearing, steadiest picture; best over Wi-Fi or the internet. Low latency: about one frame less, without vertical sync; P5M aims the tear at the blank moment between refreshes, but a horizontal tear line can still show in fast motion. For a good home network. Lowest: shows each frame at once, so tearing shows anywhere on screen, and waits least for late packets.</source>
        <translation>流畅：垂直同步，无画面撕裂，画面最稳定；适合 Wi-Fi 或互联网环境。低延迟：约少一帧延迟，不使用垂直同步；P5M 会把撕裂对准两次刷新之间的空白时刻，但快速运动时仍可能出现横向撕裂线。适合良好的家庭网络。最低：立即显示每一帧，因此撕裂可能出现在屏幕任何位置，并且等待延迟数据包的时间最短。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="46"/>
        <source>Smooth</source>
        <translation>流畅</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="46"/>
        <source>Low latency</source>
        <translation>低延迟</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="46"/>
        <source>Lowest</source>
        <translation>最低</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="55"/>
        <source>Screen tearing</source>
        <translation>画面撕裂</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="56"/>
        <source>Low latency and Lowest turn off vertical sync to show frames sooner. In fast motion you may see a horizontal tear line across the picture. Choose Smooth for a picture without tearing.</source>
        <translation>“低延迟”和“最低”会关闭垂直同步，以便更快显示画面。快速运动时，画面上可能出现一条横向撕裂线。若要无撕裂的画面，请选择“流畅”。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="61"/>
        <source>HDR (experimental)</source>
        <translation>HDR（实验性）</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="62"/>
        <source>Experimental, not tested yet. Uses the display&apos;s available extended brightness. Displays without extra headroom use SDR tone mapping. On also asks the PS5 for HDR (H265 HDR codec). Menus keep their look, so nothing switches between menu and game. Latency: while a scene uses the extra brightness, macOS composes the screen, adding 20 to 35 ms (measured on a MacBook Air). Leave it off for the lowest latency.</source>
        <translation>实验性功能，尚未测试。使用显示器可用的扩展亮度。没有额外亮度余量的显示器会使用 SDR 色调映射。开启后还会向 PS5 请求 HDR（H265 HDR 编解码器）。菜单保持原有外观，因此菜单与游戏之间不会切换。延迟：当场景使用额外亮度时，macOS 会合成屏幕画面，增加 20 到 35 ms（在 MacBook Air 上测得）。若要最低延迟，请保持关闭。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="64"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="89"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="95"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="122"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="128"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="134"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="152"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="174"/>
        <source>Off</source>
        <translation>关</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="64"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="89"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="95"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="128"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="134"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="152"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="174"/>
        <source>On</source>
        <translation>开</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="80"/>
        <source>Upscaling</source>
        <translation>放大方式</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="81"/>
        <source>How the video is enlarged to the screen. Sharp is a fast built-in filter. MetalFX is Apple&apos;s upscaler: a little crisper on large screens, costs about 5 ms of GPU each frame (adds latency). Not used with HDR.</source>
        <translation>视频放大到屏幕的方式。“锐化”是内置的快速滤镜。MetalFX 是 Apple 的放大技术：在大屏幕上画面稍清晰，每帧约占用 5 ms GPU 时间（会增加延迟）。HDR 下不使用。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="83"/>
        <source>Sharp</source>
        <translation>锐化</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="86"/>
        <source>Frame generation</source>
        <translation>插帧</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="87"/>
        <source>Predicts motion between frames when a 30 fps game repeats each picture consistently. While on, P5M asks the PS5 for 60 fps so those repeats arrive. Fast motion may blur edges. For experimental 60 to 120 fps, also enable High refresh and Smooth on a 120 Hz ProMotion display.</source>
        <translation>当 30 fps 游戏规律地重复每一帧时，预测帧间运动。开启时，P5M 会向 PS5 请求 60 fps，以便收到这些重复画面。快速移动时边缘可能模糊。要试用 60 转 120 fps，请在 120 Hz ProMotion 显示屏上同时启用高刷新率和流畅模式。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="92"/>
        <source>High refresh (ProMotion)</source>
        <translation>高刷新率（ProMotion）</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="93"/>
        <source>In Smooth mode, requests the highest refresh rate on a variable refresh display. Actual refresh depends on macOS. May use more power. No effect on 60 Hz displays.</source>
        <translation>在流畅模式下，请求可变刷新率显示屏使用最高刷新率。实际刷新率由 macOS 决定。可能增加耗电量。对 60 Hz 显示屏无效。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="98"/>
        <source>Stream stats</source>
        <translation>串流统计</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="99"/>
        <source>Shows bitrate, latency and lost frames over the game.</source>
        <translation>在游戏画面上显示码率、延迟和丢帧数。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="100"/>
        <source>Hidden</source>
        <translation>隐藏</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="100"/>
        <source>Shown</source>
        <translation>显示</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="105"/>
        <source>Resolution at home</source>
        <translation>在家时的分辨率</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="106"/>
        <source>PS5 on the same network. The bitrate is learned for each network on its own.</source>
        <translation>PS5 与 Mac 在同一网络。每个网络会各自学习码率。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="110"/>
        <source>Resolution away</source>
        <translation>外出时的分辨率</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="111"/>
        <source>PS5 over the internet (PSN).</source>
        <translation>通过互联网（PSN）连接 PS5。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="115"/>
        <source>Bitrate</source>
        <translation>码率</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="116"/>
        <source>What is asked of the PS5, at home and away. Automatic uses the resolution&apos;s default. The PS5 encodes with a variable rate: in calm scenes it sends less than asked, and the stats show what it aims at and what arrives. Above 100 Mbps is for a strong home network. The PS5 takes up to 250 Mbps at 60 fps and 120 Mbps at 30 fps; P5M lowers a higher choice to that.</source>
        <translation>向 PS5 请求的码率，在家和外出时均适用。“自动”使用该分辨率的默认值。PS5 使用可变码率编码：在平静的场景中发送的数据少于请求值，统计信息会显示目标码率和实际到达的码率。 超过 100 Mbps 仅适用于强大的家庭网络。PS5 在 60 fps 时最高接受 250 Mbps，在 30 fps 时最高 120 Mbps；更高的选择会被 P5M 降到该值。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="117"/>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="160"/>
        <source>Automatic</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="120"/>
        <source>Bitrate learning</source>
        <translation>码率学习</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="121"/>
        <source>Learned per network between sessions, from packet loss. Up and down: the bitrate above is where a new network starts and clean sessions climb up to 100 Mbps. Only lowers: the bitrate above is the ceiling. Off: always the bitrate above.</source>
        <translation>根据丢包情况，在会话之间按网络学习。上下调整：上面的码率是新网络的起点，连接稳定的会话会逐步提高到 100 Mbps。仅降低：上面的码率是上限。关：始终使用上面的码率。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="122"/>
        <source>Only lowers</source>
        <translation>仅降低</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="122"/>
        <source>Up and down</source>
        <translation>上下调整</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="125"/>
        <source>Spatial audio</source>
        <translation>空间音频</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="126"/>
        <source>Ready for surround streams with a verified channel layout. Current PS5 streams support mono or stereo and play directly; surround reception is not verified yet. With compatible surround input, headphones and built-in speakers use Apple&apos;s spatial processing while HDMI keeps multichannel output. Changes apply to the next session.</source>
        <translation>为声道布局已验证的环绕声串流做好准备。当前 PS5 串流支持单声道或立体声并直接播放；环绕声接收尚未验证。使用兼容的环绕声输入时，耳机和内置扬声器会使用 Apple 的空间音频处理，HDMI 则保持多声道输出。更改将在下次会话生效。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="131"/>
        <source>Head tracking</source>
        <translation>头部追踪</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="132"/>
        <source>Optional for compatible surround input, spatial audio and supported headphones. Current mono and stereo streams play directly without head tracking. If tracking is unavailable, surround playback stays fixed. Changes apply to the next session.</source>
        <translation>可选，适用于兼容的环绕声输入、空间音频和受支持的耳机。当前的单声道和立体声串流直接播放，不使用头部追踪。如果追踪不可用，环绕声播放将保持固定。更改将在下次会话生效。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="139"/>
        <source>Haptics over Bluetooth</source>
        <translation>蓝牙触感反馈</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="140"/>
        <source>Raw track: the console&apos;s real haptics, delayed by how slowly macOS sends them. Apple Core Haptics: instant, only strength and tone. Over USB the real haptics are always used.</source>
        <translation>原始音轨：主机的真实触感反馈，会因 macOS 发送较慢而有延迟。Apple Core Haptics：即时，但只有强度和音调。通过 USB 连接时始终使用真实触感反馈。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="142"/>
        <source>Raw track</source>
        <translation>原始音轨</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="142"/>
        <source>Apple Core Haptics</source>
        <translation>Apple Core Haptics</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="142"/>
        <source>Rumble only</source>
        <translation>仅震动</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="145"/>
        <source>PS button opens the Game Overlay</source>
        <translation>PS 键打开游戏浮层</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="147"/>
        <source>macOS can keep the PS button for itself. Open the setting and let apps handle it, so the press only goes to the PS5.</source>
        <translation>macOS 可能会占用 PS 键。请打开该设置并让 App 处理它，这样按键只会发送到 PS5。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="148"/>
        <source>PS button</source>
        <translation>PS 键</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="148"/>
        <source>Open System Settings &gt; Game Controllers and set the Home button to let apps handle it. A controller must be connected.</source>
        <translation>打开“系统设置”&gt;“游戏控制器”，将主页按钮设为由 App 处理。需要先连接手柄。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="149"/>
        <source>Turn off the controller after playing</source>
        <translation>游戏后关闭手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="151"/>
        <source>When a session ends, a DualSense on Bluetooth turns off after a minute without use, to save battery. Press the PS button to turn it back on.</source>
        <translation>会话结束后，通过蓝牙连接的 DualSense 在闲置一分钟后会关闭，以节省电量。按 PS 键可重新开启。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="157"/>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="158"/>
        <source>Automatic follows the Mac&apos;s language when it is one of these, and English otherwise. Changes right away.</source>
        <translation>“自动”会使用 Mac 的语言（如果是以下语言之一），否则使用英语。更改立即生效。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="172"/>
        <source>Check for updates</source>
        <translation>检查更新</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="173"/>
        <source>When P5M opens, look for a newer version on GitHub.</source>
        <translation>打开 P5M 时，在 GitHub 上查找新版本。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="177"/>
        <source>When the stream ends</source>
        <translation>串流结束时</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="178"/>
        <source>What happens to the PS5 when you leave the stream.</source>
        <translation>退出串流时 PS5 的处理方式。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="179"/>
        <source>Leave it on</source>
        <translation>保持开机</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="179"/>
        <source>Rest mode</source>
        <translation>休息模式</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="179"/>
        <source>Ask</source>
        <translation>询问</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="182"/>
        <source>Consoles</source>
        <translation>主机</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="183"/>
        <source>Register a PS5 or manage the registered ones.</source>
        <translation>注册 PS5 或管理已注册的主机。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="185"/>
        <source>Remote play (PSN)</source>
        <translation>远程游玩（PSN）</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="186"/>
        <source>Sign in to PSN to play away from home.</source>
        <translation>登录 PSN 以在外出时游玩。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="188"/>
        <source>Session diagnostics &amp; Shortcuts</source>
        <translation>会话诊断与快捷指令</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="190"/>
        <source>Review the last session, request a local explanation and learn about Siri and Shortcuts actions.</source>
        <translation>查看上一次会话，请求本地说明，并了解 Siri 和快捷指令操作。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="192"/>
        <source>Report a problem</source>
        <translation>报告问题</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="193"/>
        <source>Saves the last session diary, without your addresses, accounts or keys, to the Desktop and opens a form to tell us what happened.</source>
        <translation>将上一次会话日志（不含你的地址、账户或密钥）保存到桌面，并打开表单以告诉我们发生了什么。</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="195"/>
        <source>Advanced options</source>
        <translation>高级选项</translation>
    </message>
    <message>
        <location filename="../src/qml/BasicSettingsDialog.qml" line="196"/>
        <source>Every option, for tinkering: frame rate, codec and HDR, bitrate, window, renderer, audio, keyboard, profiles...</source>
        <translation>所有选项，供调校使用：帧率、编解码器和 HDR、码率、窗口、渲染器、音频、键盘、配置文件…</translation>
    </message>
</context>
<context>
    <name>ConfirmDialog</name>
    <message>
        <location filename="../src/qml/ConfirmDialog.qml" line="75"/>
        <location filename="../src/qml/ConfirmDialog.qml" line="84"/>
        <source>Yes</source>
        <translation>是</translation>
    </message>
    <message>
        <location filename="../src/qml/ConfirmDialog.qml" line="93"/>
        <source>No</source>
        <translation>否</translation>
    </message>
</context>
<context>
    <name>ConnectingScreen</name>
    <message>
        <location filename="../src/qml/p5m/ConnectingScreen.qml" line="13"/>
        <source>Connecting</source>
        <translation>正在连接</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/ConnectingScreen.qml" line="88"/>
        <source> · %1 s</source>
        <translation> · %1 秒</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/ConnectingScreen.qml" line="134"/>
        <source>Try again</source>
        <translation>重试</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/ConnectingScreen.qml" line="141"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/ConnectingScreen.qml" line="149"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
</context>
<context>
    <name>ConsolePinDialog</name>
    <message>
        <location filename="../src/qml/ConsolePinDialog.qml" line="12"/>
        <source>Set console pin</source>
        <translation>设置主机 PIN</translation>
    </message>
    <message>
        <location filename="../src/qml/ConsolePinDialog.qml" line="13"/>
        <source>Set</source>
        <translation>设置</translation>
    </message>
    <message>
        <location filename="../src/qml/ConsolePinDialog.qml" line="31"/>
        <source>Remote Play PIN (4 digits):</source>
        <translation>Remote Play PIN（4 位数字）：</translation>
    </message>
</context>
<context>
    <name>ControllerMappingDialog</name>
    <message>
        <location filename="../src/qml/ControllerMappingDialog.qml" line="15"/>
        <source>Update Controller Mapping</source>
        <translation>更新手柄映射</translation>
    </message>
    <message>
        <location filename="../src/qml/ControllerMappingDialog.qml" line="46"/>
        <source>Allow mapping analog sticks and L2/R2</source>
        <translation>允许映射模拟摇杆和 L2/R2</translation>
    </message>
    <message>
        <location filename="../src/qml/ControllerMappingDialog.qml" line="289"/>
        <source>Button Capture</source>
        <translation>按键捕获</translation>
    </message>
    <message>
        <location filename="../src/qml/ControllerMappingDialog.qml" line="329"/>
        <source>Press any </source>
        <translation>请按任意 </translation>
    </message>
    <message>
        <location filename="../src/qml/ControllerMappingDialog.qml" line="329"/>
        <source> button to map to DualSense controller button or click close</source>
        <translation> 按键以映射到 DualSense 手柄按键，或点击关闭</translation>
    </message>
</context>
<context>
    <name>DialogView</name>
    <message>
        <location filename="../src/qml/DialogView.qml" line="135"/>
        <source>Select</source>
        <translation>选择</translation>
    </message>
    <message>
        <location filename="../src/qml/DialogView.qml" line="136"/>
        <source>Back</source>
        <translation>返回</translation>
    </message>
</context>
<context>
    <name>DisplaySettingsDialog</name>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="15"/>
        <source>Display Settings</source>
        <translation>显示设置</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="16"/>
        <source>* Defaults in () to right of value or marked with (Default)</source>
        <translation>* 默认值显示在数值右侧括号中，或标有（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="34"/>
        <source>Target Primaries:</source>
        <translation>目标原色：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="75"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="136"/>
        <source>Auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ITU-R Rec. BT.601 NTSC (Standard Gamut)</source>
        <translation>ITU-R Rec. BT.601 NTSC（标准色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ITU-R Rec. BT.601 PAL (Standard Gamut)</source>
        <translation>ITU-R Rec. BT.601 PAL（标准色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ITU-R Rec. BT.709 (Standard Gamut)</source>
        <translation>ITU-R Rec. BT.709（标准色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ITU-R Rec. BT.470 M (Standard Gamut)</source>
        <translation>ITU-R Rec. BT.470 M（标准色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>EBU Tech. 3213-E (Standard Gamut)</source>
        <translation>EBU Tech. 3213-E（标准色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ITU-R Rec. BT.2020 (Wide Gamut)</source>
        <translation>ITU-R Rec. BT.2020（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>Apple RGB (Wide Gamut)</source>
        <translation>Apple RGB（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>Adobe RGB (Wide Gamut)</source>
        <translation>Adobe RGB（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ProPhoto RGB (Wide Gamut)</source>
        <translation>ProPhoto RGB（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>CIE 1931 RGB primaries (Wide Gamut)</source>
        <translation>CIE 1931 RGB 原色（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>DCI-P3 (Wide Gamut)</source>
        <translation>DCI-P3（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>DCI-P3 with D65 white point (Wide Gamut)</source>
        <translation>DCI-P3，D65 白点（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>Panasonic V-Gamut (Wide Gamut)</source>
        <translation>Panasonic V-Gamut（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>Sony S-Gamut (Wide Gamut)</source>
        <translation>Sony S-Gamut（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>Traditional film primaries with Illuminant C (Wide Gamut)</source>
        <translation>传统胶片原色，Illuminant C（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ACES Primaries #0 (Wide Gamut)</source>
        <translation>ACES 原色 #0（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="40"/>
        <source>ACES Primaries #1 (Wide Gamut)</source>
        <translation>ACES 原色 #1（广色域）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="47"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="64"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="92"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="157"/>
        <source>(Auto)</source>
        <translation>（自动）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="52"/>
        <source>Target Transfer Characteristics:</source>
        <translation>目标传输特性：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>ITU-R Rec. BT.1886 (SDR)</source>
        <translation>ITU-R Rec. BT.1886（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>IEC 61966-2-4 sRGB (SDR)</source>
        <translation>IEC 61966-2-4 sRGB（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Linear light content (SDR)</source>
        <translation>线性光内容（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>IPure power gamma 1.8 (SDR)</source>
        <translation>纯幂函数 gamma 1.8（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Pure power gamma 2.0 (SDR)</source>
        <translation>纯幂函数 gamma 2.0（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Pure power gamma 2.2 (SDR)</source>
        <translation>纯幂函数 gamma 2.2（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Pure power gamma 2.4 (SDR)</source>
        <translation>纯幂函数 gamma 2.4（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Pure power gamma 2.6 (SDR)</source>
        <translation>纯幂函数 gamma 2.6（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Pure power gamma 2.8 (SDR)</source>
        <translation>纯幂函数 gamma 2.8（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>ProPhoto RGB (SDR)</source>
        <translation>ProPhoto RGB（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Digital Cinema Distribution Master (SDR)</source>
        <translation>Digital Cinema Distribution Master（SDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>ITU-R BT.2100 PQ / SMPTE ST2048 (HDR)</source>
        <translation>ITU-R BT.2100 PQ / SMPTE ST2048（HDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>ITU-R BT.2100 HLG / ARIB STD-B67 (HDR)</source>
        <translation>ITU-R BT.2100 HLG / ARIB STD-B67（HDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Panasonic V-Log (HDR)</source>
        <translation>Panasonic V-Log（HDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Sony S-Log1 (HDR)</source>
        <translation>Sony S-Log1（HDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="57"/>
        <source>Sony S-Log2 (HDR)</source>
        <translation>Sony S-Log2（HDR）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="69"/>
        <source>Target Peak:</source>
        <translation>目标峰值：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="75"/>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="136"/>
        <source>Numeric Value</source>
        <translation>数值</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="97"/>
        <source>Target Peak Value:</source>
        <translation>目标峰值数值：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="116"/>
        <source> nits</source>
        <translation> 尼特</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="123"/>
        <source>(1000 nits)</source>
        <translation>（1000 尼特）</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="129"/>
        <source>Target Contrast:</source>
        <translation>目标对比度：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="136"/>
        <source>Infinity</source>
        <translation>无限</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="162"/>
        <source>Target Contrast Value:</source>
        <translation>目标对比度数值：</translation>
    </message>
    <message>
        <location filename="../src/qml/DisplaySettingsDialog.qml" line="190"/>
        <source>(1000)</source>
        <translation>（1000）</translation>
    </message>
</context>
<context>
    <name>Main</name>
    <message>
        <location filename="../src/qml/Main.qml" line="170"/>
        <source>Report a problem</source>
        <translation>报告问题</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="186"/>
        <source>Renderer Fallback</source>
        <translation>渲染器回退</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="187"/>
        <source>Vulkan renderer is unavailable and chiaki-ng switched to OpenGL.

Reason: %1</source>
        <translation>Vulkan 渲染器不可用，chiaki-ng 已切换为 OpenGL。

原因：%1</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="524"/>
        <source>OK</source>
        <translation>好</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="559"/>
        <source>Update available</source>
        <translation>有可用更新</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="606"/>
        <source>The update didn&apos;t install: %1</source>
        <translation>更新未安装：%1</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="607"/>
        <source>Installing P5M %1. It reopens by itself in a moment.</source>
        <translation>正在安装 P5M %1。稍后会自动重新打开。</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="608"/>
        <source>Downloading P5M %1... %2%</source>
        <translation>正在下载 P5M %1... %2%</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="609"/>
        <source>P5M %1 is available. You have %2.</source>
        <translation>P5M %1 已推出。你当前使用的是 %2。</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="640"/>
        <source>Try again</source>
        <translation>重试</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="640"/>
        <source>Update</source>
        <translation>更新</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="660"/>
        <source>Later</source>
        <translation>稍后</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="680"/>
        <source>Skip this version</source>
        <translation>跳过此版本</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="769"/>
        <location filename="../src/qml/Main.qml" line="771"/>
        <source>Registration Type</source>
        <translation>注册方式</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="769"/>
        <source>Would you like to use automatic registration?</source>
        <translation>要使用自动注册吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/Main.qml" line="771"/>
        <source>Would you like to use automatic registration (must be main PS4 console registered to your PSN)?</source>
        <translation>要使用自动注册吗？（必须是已在你的 PSN 账户下注册的主 PS4 主机）</translation>
    </message>
</context>
<context>
    <name>MainView</name>
    <message>
        <location filename="../src/qml/MainView.qml" line="60"/>
        <source>Official Steam artwork + controller layout</source>
        <translation>Steam 官方图片和手柄布局</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="60"/>
        <source>Would you like to either create a new non-Steam game for chiaki-ng
or update an existing non-Steam game with the official artwork and controller layout?</source>
        <translation>要为 chiaki-ng 创建新的非 Steam 游戏，
还是用官方图片和手柄布局更新现有的非 Steam 游戏？</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="60"/>
        <source>(Note: If you select no now and want to do this later, click the button or press R3 from the main menu.)</source>
        <translation>（注意：如果现在选择“否”，之后想再设置，请点击该按钮，或在主菜单中按 R3。）</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="64"/>
        <source>Remote Play via PSN</source>
        <translation>通过 PSN 远程游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="64"/>
        <source>Would you like to connect to PSN?
This enables:
- Automatic registration
- Playing outside of your home network without port forwarding?</source>
        <translation>要连接到 PSN 吗？
这将启用：
- 自动注册
- 无需端口转发即可在家庭网络之外游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="64"/>
        <source>(Note: If you select no now and want to do this later, go to the Config section of the settings.)</source>
        <translation>（注意：如果现在选择“否”，之后想再设置，请前往设置中的“配置”部分。）</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="72"/>
        <location filename="../src/qml/MainView.qml" line="200"/>
        <location filename="../src/qml/MainView.qml" line="498"/>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="72"/>
        <source>Are you sure you want to quit?</source>
        <translation>确定要退出吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="120"/>
        <location filename="../src/qml/MainView.qml" line="144"/>
        <location filename="../src/qml/MainView.qml" line="428"/>
        <source>Play</source>
        <translation>游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="153"/>
        <source>Screen</source>
        <translation>屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="162"/>
        <source>Stream</source>
        <translation>串流</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="171"/>
        <source>Controller</source>
        <translation>手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="180"/>
        <source>General</source>
        <translation>通用</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="191"/>
        <source>Report a problem</source>
        <translation>报告问题</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="214"/>
        <source>Let&apos;s play</source>
        <translation>开始游戏</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="224"/>
        <source>Pick a console and press ✕. A PS5 in rest mode wakes up on its own.</source>
        <translation>选择一台主机并按叉键。处于休息模式的 PS5 会自动唤醒。</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="225"/>
        <source>Looking for consoles on your network… Your PS5 must be on or in rest mode, on the same network as this Mac.</source>
        <translation>正在你的网络中查找主机… 你的 PS5 必须开机或处于休息模式，并且与这台 Mac 在同一网络。</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="304"/>
        <source>Delete Console</source>
        <translation>删除主机</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="304"/>
        <source>Are you sure you want to delete this console?</source>
        <translation>确定要删除这台主机吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="306"/>
        <source>Hide Console</source>
        <translation>隐藏主机</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="306"/>
        <source>Are you sure you want to hide this console?</source>
        <translation>确定要隐藏这台主机吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="306"/>
        <source>Note: You can unhide from the Consoles section of the Settings under Hidden Consoles</source>
        <translation>注意：你可以在设置的“主机”部分的“已隐藏主机”中取消隐藏</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="373"/>
        <source>Remote, through PSN</source>
        <translation>远程，通过 PSN</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="375"/>
        <source>Not registered yet: press ✕ to register automatically</source>
        <translation>尚未注册：按叉键自动注册</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="376"/>
        <source>Not registered yet: press ✕ to register</source>
        <translation>尚未注册：按叉键注册</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="378"/>
        <source>Ready</source>
        <translation>就绪</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="380"/>
        <source>Rest mode</source>
        <translation>休息模式</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="381"/>
        <source>Not found on the network</source>
        <translation>在网络中未找到</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="399"/>
        <source>Playing %1</source>
        <translation>正在玩 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="409"/>
        <source>address hidden</source>
        <translation>地址已隐藏</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="412"/>
        <source>added by hand</source>
        <translation>手动添加</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="428"/>
        <source>Register</source>
        <translation>注册</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="434"/>
        <source>Wake up</source>
        <translation>唤醒</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="440"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="440"/>
        <source>Hide</source>
        <translation>隐藏</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="446"/>
        <source>Console PIN</source>
        <translation>主机 PIN</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="463"/>
        <source>Add console by address</source>
        <translation>通过地址添加主机</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="473"/>
        <source>Refresh PSN consoles</source>
        <translation>刷新 PSN 主机</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="482"/>
        <source>Search the network</source>
        <translation>搜索网络</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="483"/>
        <source>On</source>
        <translation>开</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="483"/>
        <source>Off</source>
        <translation>关</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="497"/>
        <source>Select</source>
        <translation>选择</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="499"/>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <location filename="../src/qml/MainView.qml" line="500"/>
        <source>Menu while playing</source>
        <translation>游戏中菜单</translation>
    </message>
</context>
<context>
    <name>ManualHostDialog</name>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="11"/>
        <source>Add Manual Console</source>
        <translation>手动添加主机</translation>
    </message>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="12"/>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="32"/>
        <source>Host:</source>
        <translation>主机：</translation>
    </message>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="44"/>
        <source>Registered Consoles:</source>
        <translation>已注册的主机：</translation>
    </message>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="57"/>
        <source>Select an Option</source>
        <translation>选择一个选项</translation>
    </message>
    <message>
        <location filename="../src/qml/ManualHostDialog.qml" line="70"/>
        <source>Register on first Connection</source>
        <translation>首次连接时注册</translation>
    </message>
</context>
<context>
    <name>PSNLoginDialog</name>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="17"/>
        <source>PSN Login</source>
        <translation>PSN 登录</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="19"/>
        <source>Get Account ID</source>
        <translation>获取账户 ID</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="301"/>
        <source>Open Web Browser with copied URL</source>
        <translation>用已复制的 URL 打开网页浏览器</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="315"/>
        <source>Click to Re-Copy URL</source>
        <translation>点击重新复制 URL</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="327"/>
        <source>Redirect URL from Web Browser</source>
        <translation>来自网页浏览器的重定向 URL</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="350"/>
        <source>Click to Paste URL</source>
        <translation>点击粘贴 URL</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="384"/>
        <source>This requires your PSN privacy settings to allow anyone to find you in your search</source>
        <translation>这需要你的 PSN 隐私设置允许任何人在搜索中找到你</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="393"/>
        <source>Username</source>
        <translation>用户名</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="402"/>
        <source>Submit</source>
        <translation>提交</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNLoginDialog.qml" line="417"/>
        <source>Error: %1!</source>
        <translation>错误：%1！</translation>
    </message>
</context>
<context>
    <name>PSNTokenDialog</name>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="24"/>
        <source>Reconnect to PSN</source>
        <translation>重新连接 PSN</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="24"/>
        <source>Play away from home</source>
        <translation>外出游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="44"/>
        <source>Sign-in link copied: paste it into any browser.</source>
        <translation>登录链接已复制：请粘贴到任意浏览器中。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="63"/>
        <source>Connecting to PlayStation Network…</source>
        <translation>正在连接 PlayStation Network…</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="90"/>
        <source>Found the address you copied.</source>
        <translation>已找到你复制的地址。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="121"/>
        <source>Connect your PlayStation account once and play your PS5 from anywhere. At home, leave the PS5 in rest mode with &quot;Stay connected to the internet&quot; turned on.</source>
        <translation>只需连接一次你的 PlayStation 账户，即可随时随地游玩你的 PS5。在家时，请让 PS5 保持休息模式，并开启“保持连接互联网”。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="138"/>
        <source>Step 1</source>
        <translation>第 1 步</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="140"/>
        <source>Sign in to PlayStation</source>
        <translation>登录 PlayStation</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="150"/>
        <source>Sony&apos;s sign-in page opens in your browser. Use the account that owns the PS5.</source>
        <translation>Sony 的登录页面会在浏览器中打开。请使用拥有该 PS5 的账户。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="157"/>
        <source>Open again</source>
        <translation>重新打开</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="157"/>
        <source>Open sign-in page</source>
        <translation>打开登录页面</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="164"/>
        <source>Copy the link instead</source>
        <translation>改为复制链接</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="187"/>
        <source>Step 2</source>
        <translation>第 2 步</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="189"/>
        <source>Copy the address of the last page</source>
        <translation>复制最后一个页面的地址</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="199"/>
        <source>After you sign in, the browser lands on a page that may look blank or show an error. That is expected. Copy the whole address from the address bar: ⌘L, then ⌘C.</source>
        <translation>登录后，浏览器会跳转到一个可能显示空白或错误的页面，这是正常的。请复制地址栏中的完整地址：⌘L，然后 ⌘C。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="218"/>
        <source>Step 3</source>
        <translation>第 3 步</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="220"/>
        <source>Come back to P5M</source>
        <translation>返回 P5M</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="230"/>
        <source>P5M picks up the copied address by itself. If it does not, paste it here.</source>
        <translation>P5M 会自动获取已复制的地址。如果没有，请在此粘贴。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="239"/>
        <source>https://remoteplay.dl.playstation.net/…</source>
        <translation>https://remoteplay.dl.playstation.net/…</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="247"/>
        <source>Paste</source>
        <translation>粘贴</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="262"/>
        <source>Connect</source>
        <translation>连接</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="307"/>
        <source>All set! Your PS5 now shows on the home screen as &quot;Remote, through PSN&quot;.</source>
        <translation>一切就绪！你的 PS5 现在会在主屏幕上显示为“远程，通过 PSN”。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="308"/>
        <source>That did not work</source>
        <translation>未能成功</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="318"/>
        <source>Open the sign-in page again and copy the address right after signing in: it is only valid for a few minutes.</source>
        <translation>请重新打开登录页面，并在登录后立即复制地址：它只在几分钟内有效。</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="323"/>
        <source>Back to consoles</source>
        <translation>返回主机列表</translation>
    </message>
    <message>
        <location filename="../src/qml/PSNTokenDialog.qml" line="329"/>
        <source>Start again</source>
        <translation>重新开始</translation>
    </message>
</context>
<context>
    <name>PadKeyboard</name>
    <message>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="22"/>
        <source>Space</source>
        <translation>空格</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="24"/>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="216"/>
        <source>Done</source>
        <translation>完成</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="213"/>
        <source>Type</source>
        <translation>输入</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="214"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/qml/p5m/PadKeyboard.qml" line="215"/>
        <source>Shift</source>
        <translation>Shift</translation>
    </message>
</context>
<context>
    <name>PlaceboColorMappingDialog</name>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="40"/>
        <source>Color Mapping Settings</source>
        <translation>色彩映射设置</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="41"/>
        <source>* Defaults in () to right of value or marked with (Default)</source>
        <translation>* 默认值显示在数值右侧括号中，或标有（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="69"/>
        <source>Gamut Mapping 1</source>
        <translation>色域映射 1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="74"/>
        <source>Gamut Mapping 2</source>
        <translation>色域映射 2</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="79"/>
        <source>Tone-mapping 1</source>
        <translation>色调映射 1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="84"/>
        <source>Tone-mapping 2</source>
        <translation>色调映射 2</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="89"/>
        <source>Tone-mapping 3</source>
        <translation>色调映射 3</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="118"/>
        <source>Gamut Mapping Function:</source>
        <translation>色域映射函数：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Clip</source>
        <translation>裁切</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Perceptual</source>
        <translation>感知</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Soft Clip</source>
        <translation>软裁切</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Relative</source>
        <translation>相对</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Saturation</source>
        <translation>饱和度</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Absolute</source>
        <translation>绝对</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Desaturate</source>
        <translation>去饱和</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Darken</source>
        <translation>变暗</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <source>Highlight</source>
        <translation>高光</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="124"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Linear</source>
        <translation>线性</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="131"/>
        <source>(Perceptual)</source>
        <translation>（感知）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="136"/>
        <source>Perceptual Deadzone:</source>
        <translation>感知死区：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="161"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="907"/>
        <source>(0.30)</source>
        <translation>(0.30)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="167"/>
        <source>Perceptual Strength:</source>
        <translation>感知强度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="193"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="542"/>
        <source>(0.80)</source>
        <translation>(0.80)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="199"/>
        <source>Colorimetric Gamma:</source>
        <translation>色度 Gamma：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="224"/>
        <source>(1.80)</source>
        <translation>(1.80)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="230"/>
        <source>Soft Clip Knee:</source>
        <translation>软裁切拐点：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="255"/>
        <source>(0.70)</source>
        <translation>(0.70)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="261"/>
        <source>Soft Clip Desaturation:</source>
        <translation>软裁切去饱和：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="286"/>
        <source>(0.35)</source>
        <translation>(0.35)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="306"/>
        <source>LUT 3D Size I:</source>
        <translation>LUT 3D 大小 I：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="323"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="351"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="379"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="873"/>
        <source>%1</source>
        <translation>%1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="329"/>
        <source>(48)</source>
        <translation>(48)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="334"/>
        <source>LUT 3D Size C:</source>
        <translation>LUT 3D 大小 C：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="357"/>
        <source>(32)</source>
        <translation>(32)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="362"/>
        <source>LUT 3D Size h:</source>
        <translation>LUT 3D 大小 h：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="385"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="879"/>
        <source>(256)</source>
        <translation>(256)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="390"/>
        <source>LUT 3D Tricubic Enabled:</source>
        <translation>LUT 3D 三次插值已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="394"/>
        <source>Enable Tricubic Interpolation for 3DLUTs</source>
        <translation>为 3DLUT 启用三次插值</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="401"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="417"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="833"/>
        <source>(Unchecked)</source>
        <translation>（未勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="406"/>
        <source>Gamut Expansion Enabled:</source>
        <translation>色域扩展已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="410"/>
        <source>Enable Gamut Expansion</source>
        <translation>启用色域扩展</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="436"/>
        <source>Tone-mapping Function:</source>
        <translation>色调映射函数：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Spline</source>
        <translation>Spline</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>St2094-40</source>
        <translation>St2094-40</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>St-2094-10</source>
        <translation>St-2094-10</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Bt2390</source>
        <translation>Bt2390</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Bt2446a</source>
        <translation>Bt2446a</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Reinhard</source>
        <translation>Reinhard</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Mobius</source>
        <translation>Mobius</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Hable</source>
        <translation>Hable</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Gamma</source>
        <translation>Gamma</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="442"/>
        <source>Linear Light</source>
        <translation>线性光</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="449"/>
        <source>(Spline)</source>
        <translation>(Spline)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="454"/>
        <source>Knee Adaptation:</source>
        <translation>拐点自适应：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="480"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="571"/>
        <source>(0.40)</source>
        <translation>(0.40)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="486"/>
        <source>Knee Minimum:</source>
        <translation>拐点最小值：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="511"/>
        <source>(0.10)</source>
        <translation>(0.10)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="517"/>
        <source>Knee Maximum:</source>
        <translation>拐点最大值：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="548"/>
        <source>Knee Default:</source>
        <translation>拐点默认值：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="576"/>
        <source>Knee Offset:</source>
        <translation>拐点偏移：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="601"/>
        <source>(1.00)</source>
        <translation>(1.00)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="621"/>
        <source>Slope Tuning:</source>
        <translation>斜率调节：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="647"/>
        <source>(1.5)</source>
        <translation>(1.5)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="653"/>
        <source>Slope Offset:</source>
        <translation>斜率偏移：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="678"/>
        <source>(0.20)</source>
        <translation>(0.20)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="684"/>
        <source>Spline Contrast:</source>
        <translation>Spline 对比度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="709"/>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="740"/>
        <source>(0.50)</source>
        <translation>(0.50)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="715"/>
        <source>Reinhard Contrast:</source>
        <translation>Reinhard 对比度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="746"/>
        <source>Linear Knee:</source>
        <translation>线性拐点：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="771"/>
        <source>(0.3)</source>
        <translation>(0.3)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="777"/>
        <source>Exposure:</source>
        <translation>曝光：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="802"/>
        <source>(1.0)</source>
        <translation>(1.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="822"/>
        <source>Inverse Tone-mapping Enabled:</source>
        <translation>逆色调映射已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="826"/>
        <source>Enable Inverse Tone-mapping</source>
        <translation>启用逆色调映射</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="838"/>
        <source>Tone-mapping Metadata:</source>
        <translation>色调映射元数据：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="844"/>
        <source>Any</source>
        <translation>任意</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="844"/>
        <source>None</source>
        <translation>无</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="844"/>
        <source>HDR10</source>
        <translation>HDR10</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="844"/>
        <source>HDR10 Plus</source>
        <translation>HDR10 Plus</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="844"/>
        <source>Cie_y</source>
        <translation>Cie_y</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="851"/>
        <source>(Any)</source>
        <translation>（任意）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="856"/>
        <source>Tone LUT Size:</source>
        <translation>色调 LUT 大小：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="884"/>
        <source>Contrast Recovery:</source>
        <translation>对比度恢复：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="912"/>
        <source>Contrast Smoothness:</source>
        <translation>对比度平滑度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboColorMappingDialog.qml" line="935"/>
        <source>(3.5)</source>
        <translation>(3.5)</translation>
    </message>
</context>
<context>
    <name>PlaceboSettingsDialog</name>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="15"/>
        <source>Placebo Renderer Settings</source>
        <translation>Placebo 渲染器设置</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="16"/>
        <source>* Defaults in () to right of value or marked with (Default)</source>
        <translation>* 默认值显示在数值右侧括号中，或标有（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="44"/>
        <source>Config</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="49"/>
        <source>Scaling</source>
        <translation>缩放</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="54"/>
        <source>Deinterlace</source>
        <translation>反交错</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="59"/>
        <source>Debanding</source>
        <translation>去色带</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="64"/>
        <source>Sigmoidization</source>
        <translation>Sigmoid 化</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="69"/>
        <source>Color</source>
        <translation>颜色</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="74"/>
        <source>Peak Detection</source>
        <translation>峰值检测</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="79"/>
        <source>Color Mapping</source>
        <translation>色彩映射</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="107"/>
        <source>Libplacebo Renderer Options Details</source>
        <translation>Libplacebo 渲染器选项详情</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="113"/>
        <source>Open Documentation</source>
        <translation>打开文档</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="121"/>
        <source>Open Documentation in Web Browser with copied URL</source>
        <translation>用已复制的 URL 在网页浏览器中打开文档</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="135"/>
        <source>Click to Re-Copy URL</source>
        <translation>点击重新复制 URL</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="144"/>
        <source>Export Render Settings to File</source>
        <translation>将渲染设置导出到文件</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="149"/>
        <source>Export</source>
        <translation>导出</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="159"/>
        <source>Import Render Settings from File</source>
        <translation>从文件导入渲染设置</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="165"/>
        <source>Import</source>
        <translation>导入</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="190"/>
        <source>Upscaler:</source>
        <translation>放大器：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="418"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="592"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="704"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="940"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1164"/>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>Nearest</source>
        <translation>最近邻</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Bilinear</source>
        <translation>双线性</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>Oversample</source>
        <translation>过采样</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Bicubic</source>
        <translation>双三次</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Gaussian</source>
        <translation>高斯</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Catmull Rom</source>
        <translation>Catmull Rom</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Lanczos</source>
        <translation>Lanczos</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>EwaLanczos</source>
        <translation>EwaLanczos</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>EwaLanczosSharp</source>
        <translation>EwaLanczosSharp</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>EwaLanczosSharpest</source>
        <translation>EwaLanczosSharpest</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <source>FSR</source>
        <translation>FSR</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <source>FSRCNNX x2 8-0-4-1</source>
        <translation>FSRCNNX x2 8-0-4-1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="196"/>
        <source>FSRCNNX x2 16-0-4-1</source>
        <translation>FSRCNNX x2 16-0-4-1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="203"/>
        <source>(EwaLanczos)</source>
        <translation>(EwaLanczos)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="208"/>
        <source>Plane Upscaler:</source>
        <translation>平面放大器：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="214"/>
        <source>Chosen Upscaler</source>
        <translation>所选放大器</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="221"/>
        <source>(Chosen Upscaler)</source>
        <translation>（所选放大器）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="226"/>
        <source>Downscaler:</source>
        <translation>缩小器：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Box</source>
        <translation>Box</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Hermite</source>
        <translation>Hermite</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="232"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Mitchell</source>
        <translation>Mitchell</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="239"/>
        <source>(Hermite)</source>
        <translation>(Hermite)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="244"/>
        <source>Plane Downscaler:</source>
        <translation>平面缩小器：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="250"/>
        <source>Chosen Downscaler</source>
        <translation>所选缩小器</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="257"/>
        <source>(Chosen Downscaler)</source>
        <translation>（所选缩小器）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="262"/>
        <source>Anti-ringing Strength:</source>
        <translation>抗振铃强度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="285"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="743"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="836"/>
        <source>(0.00)</source>
        <translation>(0.00)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="304"/>
        <source>Enable Deinterlace:</source>
        <translation>启用反交错：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="314"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="375"/>
        <source>(no)</source>
        <translation>（否）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="319"/>
        <source>Preset:</source>
        <translation>预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="325"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="418"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="592"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="940"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1164"/>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="334"/>
        <source>(Default)</source>
        <translation>（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="340"/>
        <source>Algorithm:</source>
        <translation>算法：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="346"/>
        <source>Weave</source>
        <translation>Weave</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="346"/>
        <source>Bob</source>
        <translation>Bob</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="346"/>
        <source>Yadif</source>
        <translation>Yadif</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="346"/>
        <source>Bwdif</source>
        <translation>Bwdif</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="355"/>
        <source>(Yadif)</source>
        <translation>(Yadif)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="361"/>
        <source>Skip spatial check:</source>
        <translation>跳过空间检查：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="395"/>
        <source>Deband Enabled:</source>
        <translation>去色带已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="399"/>
        <source>Enable Debanding</source>
        <translation>启用去色带</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="407"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="581"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="693"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="929"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1153"/>
        <source>(Checked)</source>
        <translation>（已勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="412"/>
        <source>Deband Preset:</source>
        <translation>去色带预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="426"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="600"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="712"/>
        <source>(Custom)</source>
        <translation>（自定义）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="432"/>
        <source>Deband Iterations:</source>
        <translation>去色带迭代次数：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="451"/>
        <source>%1</source>
        <translation>%1</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="457"/>
        <source>(1)</source>
        <translation>(1)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="463"/>
        <source>Deband Threshold:</source>
        <translation>去色带阈值：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="488"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1041"/>
        <source>(3.0)</source>
        <translation>(3.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="494"/>
        <source>Deband Radius:</source>
        <translation>去色带半径：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="519"/>
        <source>(16.0)</source>
        <translation>(16.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="525"/>
        <source>Deband Grain:</source>
        <translation>去色带颗粒：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="550"/>
        <source>(4.0)</source>
        <translation>(4.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="570"/>
        <source>Sigmoidization Enabled:</source>
        <translation>Sigmoid 化已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="574"/>
        <source>Enable Sigmoidization</source>
        <translation>启用 Sigmoid 化</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="586"/>
        <source>Sigmoid Preset:</source>
        <translation>Sigmoid 预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="606"/>
        <source>Sigmoid Center:</source>
        <translation>Sigmoid 中心：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="631"/>
        <source>(0.75)</source>
        <translation>(0.75)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="637"/>
        <source>Sigmoid Slope:</source>
        <translation>Sigmoid 斜率：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="662"/>
        <source>(6.5)</source>
        <translation>(6.5)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="682"/>
        <source>Color Adjustment Enabled:</source>
        <translation>色彩调整已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="686"/>
        <source>Enable Color Adjustment</source>
        <translation>启用色彩调整</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="698"/>
        <source>Color Adjustment Preset:</source>
        <translation>色彩调整预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="704"/>
        <source>Neutral</source>
        <translation>中性</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="718"/>
        <source>Brightness:</source>
        <translation>亮度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="749"/>
        <source>Contrast:</source>
        <translation>对比度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="774"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="805"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="867"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1010"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1103"/>
        <source>(1.0)</source>
        <translation>(1.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="780"/>
        <source>Saturation:</source>
        <translation>饱和度：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="811"/>
        <source>Hue:</source>
        <translation>色相：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="842"/>
        <source>Gamma:</source>
        <translation>Gamma：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="873"/>
        <source>Temperature:</source>
        <translation>色温：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="898"/>
        <source>(0.000)</source>
        <translation>(0.000)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="918"/>
        <source>HDR Peak Detection Enabled:</source>
        <translation>HDR 峰值检测已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="922"/>
        <source>Enable HDR Peak Detection</source>
        <translation>启用 HDR 峰值检测</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="934"/>
        <source>Peak Detection Preset:</source>
        <translation>峰值检测预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="940"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1164"/>
        <source>High Quality</source>
        <translation>高质量</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="948"/>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1172"/>
        <source>(High Quality)</source>
        <translation>（高质量）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="954"/>
        <source>Peak Smoothing Period:</source>
        <translation>峰值平滑周期：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="979"/>
        <source>(20.0)</source>
        <translation>(20.0)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="985"/>
        <source>Scene Threshold Low:</source>
        <translation>场景阈值下限：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1016"/>
        <source>Scene Threshold High:</source>
        <translation>场景阈值上限：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1047"/>
        <source>Peak Percentile:</source>
        <translation>峰值百分位：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1072"/>
        <source>(99.995)</source>
        <translation>(99.995)</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1078"/>
        <source>Black Cutoff:</source>
        <translation>黑电平截止：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1109"/>
        <source>Allow Delayed Peak:</source>
        <translation>允许延迟峰值：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1114"/>
        <source>Enable 1-Frame Delayed Peak</source>
        <translation>启用延迟 1 帧的峰值</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1122"/>
        <source>(Unchecked)</source>
        <translation>（未勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1142"/>
        <source>Color Mapping Enabled:</source>
        <translation>色彩映射已启用：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1146"/>
        <source>Use Color Mapping Settings</source>
        <translation>使用色彩映射设置</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1158"/>
        <source>Color Mapping Preset:</source>
        <translation>色彩映射预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1178"/>
        <source>Color Mapping Settings:</source>
        <translation>色彩映射设置：</translation>
    </message>
    <message>
        <location filename="../src/qml/PlaceboSettingsDialog.qml" line="1183"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
</context>
<context>
    <name>ProfileDialog</name>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="14"/>
        <source>Delete Profile</source>
        <translation>删除配置文件</translation>
    </message>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="16"/>
        <source>Create Profile</source>
        <translation>创建配置文件</translation>
    </message>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="18"/>
        <source>Switch Profile</source>
        <translation>切换配置文件</translation>
    </message>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="52"/>
        <source>User Profile:</source>
        <translation>用户配置文件：</translation>
    </message>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="65"/>
        <source>New Profile Name</source>
        <translation>新配置文件名称</translation>
    </message>
    <message>
        <location filename="../src/qml/ProfileDialog.qml" line="77"/>
        <source>Delete selected profile</source>
        <translation>删除所选配置文件</translation>
    </message>
</context>
<context>
    <name>PsnView</name>
    <message>
        <location filename="../src/qml/PsnView.qml" line="17"/>
        <source>your PS5</source>
        <translation>你的 PS5</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="25"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="59"/>
        <source>Register</source>
        <translation>注册</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="59"/>
        <source>Remote play</source>
        <translation>远程游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="60"/>
        <source>Registering %1</source>
        <translation>正在注册 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="61"/>
        <source>Connecting to %1</source>
        <translation>正在连接 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="62"/>
        <location filename="../src/qml/PsnView.qml" line="140"/>
        <source>Reaching PlayStation Network…</source>
        <translation>正在连接 PlayStation Network…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="91"/>
        <source>Console login PIN</source>
        <translation>主机登录 PIN</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="136"/>
        <source>Waiting for an internet connection…</source>
        <translation>正在等待网络连接…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="144"/>
        <source>Registering this Mac with the PS5…</source>
        <translation>正在将这台 Mac 注册到 PS5…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="145"/>
        <source>Linking with %1 through PSN…</source>
        <translation>正在通过 PSN 连接 %1…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="154"/>
        <source>Registered. You can play now.</source>
        <translation>已注册，现在可以游玩了。</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="159"/>
        <source>Opening the video connection. Away from home this can take a few seconds.</source>
        <translation>正在建立视频连接。外出时这可能需要几秒钟。</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="165"/>
        <source>Starting the picture…</source>
        <translation>正在启动画面…</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="172"/>
        <source>Couldn&apos;t connect to %1</source>
        <translation>无法连接到 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="173"/>
        <source>The connection over PSN dropped. Check the internet here and try again.</source>
        <translation>通过 PSN 的连接已中断。请检查这里的网络后重试。</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="179"/>
        <source>Couldn&apos;t reach %1</source>
        <translation>无法连接到 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="180"/>
        <source>PlayStation Network couldn&apos;t reach the PS5. It must be in rest mode with &quot;Stay Connected to the Internet&quot; turned on (Settings › System › Power Saving › Features Available in Rest Mode).</source>
        <translation>PlayStation Network 无法连接到该 PS5。它必须处于休息模式，并开启“保持连接互联网”（设置 › 系统 › 节能 › 休息模式下可用的功能）。</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="186"/>
        <source>This network blocks the connection</source>
        <translation>此网络阻止了连接</translation>
    </message>
    <message>
        <location filename="../src/qml/PsnView.qml" line="187"/>
        <source>The PS5 answered through PSN, but this network doesn&apos;t let the direct connection through (common on hotel or work Wi-Fi). Try another network, or your phone&apos;s hotspot.</source>
        <translation>PS5 已通过 PSN 响应，但此网络不允许直接连接通过（酒店或办公室 Wi-Fi 上很常见）。请尝试其他网络，或使用手机热点。</translation>
    </message>
</context>
<context>
    <name>QmlBackend</name>
    <message>
        <location filename="../src/qmlbackend.cpp" line="455"/>
        <location filename="../src/qmlbackend.cpp" line="995"/>
        <source>Remote Play session</source>
        <translation>Remote Play 会话</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="510"/>
        <source>The diagnostic summary will be available when this session ends.</source>
        <translation>会话结束后将提供诊断摘要。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="664"/>
        <source>Couldn&apos;t make a temporary folder.</source>
        <translation>无法创建临时文件夹。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="693"/>
        <source>The download failed: %1</source>
        <translation>下载失败：%1</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="695"/>
        <source>The download doesn&apos;t match GitHub&apos;s checksum. Nothing was changed.</source>
        <translation>下载内容与 GitHub 的校验和不符。未做任何更改。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="701"/>
        <source>Couldn&apos;t unpack the update.</source>
        <translation>无法解压更新。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="704"/>
        <source>The update has no app inside.</source>
        <translation>更新中没有应用。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="709"/>
        <source>The update&apos;s signature doesn&apos;t verify. Nothing was changed.</source>
        <translation>更新的签名验证失败。未做任何更改。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="712"/>
        <source>The update isn&apos;t P5M. Nothing was changed.</source>
        <translation>该更新不是 P5M。未做任何更改。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="720"/>
        <source>Couldn&apos;t prepare the update.</source>
        <translation>无法准备更新。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="744"/>
        <source>Couldn&apos;t start the update.</source>
        <translation>无法开始更新。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1037"/>
        <source>PS4 Console Unregistered</source>
        <translation>PS4 主机未注册</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1037"/>
        <source>Can&apos;t proceed...please register your PS4 console locally</source>
        <translation>无法继续…请先在本地注册你的 PS4 主机</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1256"/>
        <location filename="../src/qmlbackend.cpp" line="1429"/>
        <source>Stream failed</source>
        <translation>串流失败</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1256"/>
        <source>Failed to start Stream Session: %1</source>
        <translation>无法启动串流会话：%1</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1429"/>
        <source>Failed to initialize Stream Session: %1</source>
        <translation>无法初始化串流会话：%1</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1505"/>
        <source>Chiaki Session has quit</source>
        <translation>Chiaki 会话已退出</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1507"/>
        <source>Reason</source>
        <translation>原因</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1508"/>
        <source>Session has quit</source>
        <translation>会话已退出</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1752"/>
        <source>Invalid Account-ID</source>
        <translation>无效的账户 ID</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1752"/>
        <source>The PSN Account-ID must be exactly %1 bytes encoded as base64.</source>
        <translation>PSN 账户 ID 必须是以 base64 编码的 %1 字节。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1840"/>
        <source>PS4 Console Not Main</source>
        <translation>PS4 主机不是主主机</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1840"/>
        <source>Can&apos;t proceed...%1 is not your main PS4 console in PSN</source>
        <translation>无法继续…%1 不是你在 PSN 中的主 PS4 主机</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1892"/>
        <source>Local explanation in progress</source>
        <translation>本地说明正在进行</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="1892"/>
        <source>Wait for the local explanation to finish before starting another session.</source>
        <translation>请等待本地说明完成后再开始新的会话。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="2207"/>
        <source>Wakeup failed</source>
        <translation>唤醒失败</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="2207"/>
        <source>Failed to send Wakeup packet:
%1</source>
        <translation>无法发送唤醒数据包：
%1</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="3053"/>
        <source>Duration: %1 min
Lost frames: %2
Final bitrate sample: %3 Mbps
Final packet loss sample: %4%</source>
        <translation>时长：%1 分钟
丢帧数：%2
最终码率采样：%3 Mbps
最终丢包率采样：%4%</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="3198"/>
        <source>Local Apple Intelligence is available on supported Macs only.</source>
        <translation>本地 Apple 智能仅在受支持的 Mac 上可用。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="3209"/>
        <source>Preparing a local explanation...</source>
        <translation>正在准备本地说明...</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="3306"/>
        <location filename="../src/qmlbackend.cpp" line="3330"/>
        <source>Could not create the report.</source>
        <translation>无法创建报告。</translation>
    </message>
    <message>
        <location filename="../src/qmlbackend.cpp" line="3343"/>
        <source>The report %1 is on your Desktop. Your browser opened a new issue: describe what happened and drag the file onto it.

The diary inside has addresses, accounts and keys removed. You need a free GitHub account to send it.</source>
        <translation>报告 %1 已保存在你的桌面。浏览器已打开一个新的 issue：请描述发生的情况，并把该文件拖到上面。

其中的日志已移除地址、账户和密钥。发送它需要一个免费的 GitHub 账户。</translation>
    </message>
</context>
<context>
    <name>QmlMainWindow</name>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6193"/>
        <location filename="../src/qmlmainwindow.cpp" line="7188"/>
        <source>Vulkan renderer stalled</source>
        <translation>Vulkan 渲染器停滞</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6194"/>
        <source>The Vulkan surface could not recover. Chiaki-ng will relaunch with OpenGL for this run only.</source>
        <translation>Vulkan 表面无法恢复。Chiaki-ng 将仅在本次运行中改用 OpenGL 重新启动。</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6195"/>
        <source>Vulkan surface creation failed repeatedly while the window was visible. OpenGL is being used for this launch only.</source>
        <translation>窗口可见时，Vulkan 表面多次创建失败。仅本次启动使用 OpenGL。</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6611"/>
        <source>Vulkan device lost</source>
        <translation>Vulkan 设备丢失</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6612"/>
        <source>The Vulkan renderer stopped responding. Chiaki-ng will relaunch with OpenGL for this run only.

Reason: %1</source>
        <translation>Vulkan 渲染器已停止响应。Chiaki-ng 将仅在本次运行中改用 OpenGL 重新启动。

原因：%1</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="6613"/>
        <source>Vulkan device was lost. OpenGL is being used for this launch only. Reason: %1</source>
        <translation>Vulkan 设备已丢失。仅本次启动使用 OpenGL。原因：%1</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="7189"/>
        <source>The Vulkan swapchain could not recover. Chiaki-ng will relaunch with OpenGL for this run only.</source>
        <translation>Vulkan 交换链无法恢复。Chiaki-ng 将仅在本次运行中改用 OpenGL 重新启动。</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="7190"/>
        <source>Vulkan swapchain failed repeatedly while the window was visible. OpenGL is being used for this launch only.</source>
        <translation>窗口可见时，Vulkan 交换链多次失败。仅本次启动使用 OpenGL。</translation>
    </message>
</context>
<context>
    <name>QmlSettings</name>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2205"/>
        <source>Export %1 Profile To File</source>
        <translation>将 %1 配置文件导出到文件</translation>
    </message>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2207"/>
        <location filename="../src/qmlsettings.cpp" line="2219"/>
        <location filename="../src/qmlsettings.cpp" line="2241"/>
        <location filename="../src/qmlsettings.cpp" line="2253"/>
        <source>Settings files (*.ini)</source>
        <translation>设置文件 (*.ini)</translation>
    </message>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2217"/>
        <source>Import Profile From File</source>
        <translation>从文件导入配置文件</translation>
    </message>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2230"/>
        <source>Choose Steam Base Path</source>
        <translation>选择 Steam 基础路径</translation>
    </message>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2239"/>
        <source>Export Placebo Renderer Settings To File</source>
        <translation>将 Placebo 渲染器设置导出到文件</translation>
    </message>
    <message>
        <location filename="../src/qmlsettings.cpp" line="2251"/>
        <source>Import Placebo Renderer Settings From File</source>
        <translation>从文件导入 Placebo 渲染器设置</translation>
    </message>
</context>
<context>
    <name>RegistDialog</name>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="13"/>
        <location filename="../src/qml/RegistDialog.qml" line="212"/>
        <source>Register Console</source>
        <translation>注册主机</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="14"/>
        <source>Register</source>
        <translation>注册</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="47"/>
        <source>Host:</source>
        <translation>主机：</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="59"/>
        <source>PSN Online-ID:</source>
        <translation>PSN 在线 ID：</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="67"/>
        <source>username, case-sensitive</source>
        <translation>用户名，区分大小写</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="73"/>
        <source>PSN Account-ID:</source>
        <translation>PSN 账户 ID：</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="81"/>
        <source>base64</source>
        <translation>base64</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="102"/>
        <source>PSN Login</source>
        <translation>PSN 登录</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="121"/>
        <source>Public Lookup</source>
        <translation>公开查找</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="135"/>
        <source>Remote Play PIN:</source>
        <translation>Remote Play PIN：</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="154"/>
        <source>Console Pin [Optional]</source>
        <translation>主机 PIN [可选]</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="166"/>
        <source>Console:</source>
        <translation>主机：</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="175"/>
        <source>PS4 Firmware &lt; 7.0</source>
        <translation>PS4 固件 &lt; 7.0</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="181"/>
        <source>PS4 Firmware &gt;= 7.0, &lt; 8.0</source>
        <translation>PS4 固件 &gt;= 7.0，&lt; 8.0</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="187"/>
        <source>PS4 Firmware &gt;= 8.0</source>
        <translation>PS4 固件 &gt;= 8.0</translation>
    </message>
    <message>
        <location filename="../src/qml/RegistDialog.qml" line="195"/>
        <source>PS5</source>
        <translation>PS5</translation>
    </message>
</context>
<context>
    <name>RemindDialog</name>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="43"/>
        <source>Remote Play via PSN</source>
        <translation>通过 PSN 远程游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="43"/>
        <source>Would you like to connect to PSN?
This enables:
- Automatic registration
- Playing outside of your home network without port forwarding?</source>
        <translation>要连接到 PSN 吗？
这将启用：
- 自动注册
- 无需端口转发即可在家庭网络之外游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="43"/>
        <source>(Note: If you select no now and want to do this later, go to the Config section of the settings.)</source>
        <translation>（注意：如果现在选择“否”，之后想再设置，请前往设置中的“配置”部分。）</translation>
    </message>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="107"/>
        <source>Yes</source>
        <translation>是</translation>
    </message>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="131"/>
        <source>No</source>
        <translation>否</translation>
    </message>
    <message>
        <location filename="../src/qml/RemindDialog.qml" line="154"/>
        <source>Remind Me Later</source>
        <translation>稍后提醒我</translation>
    </message>
</context>
<context>
    <name>Settings</name>
    <message>
        <location filename="../src/settings.cpp" line="2423"/>
        <source>Cross</source>
        <translation>叉键</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2424"/>
        <source>Moon</source>
        <translation>〇键</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2425"/>
        <source>Box</source>
        <translation>Box</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2426"/>
        <source>Pyramid</source>
        <translation>三角键</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2427"/>
        <source>D-Pad Left</source>
        <translation>方向键左</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2428"/>
        <source>D-Pad Right</source>
        <translation>方向键右</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2429"/>
        <source>D-Pad Up</source>
        <translation>方向键上</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2430"/>
        <source>D-Pad Down</source>
        <translation>方向键下</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2431"/>
        <source>L1</source>
        <translation>L1</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2432"/>
        <source>R1</source>
        <translation>R1</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2433"/>
        <source>L3</source>
        <translation>L3</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2434"/>
        <source>R3</source>
        <translation>R3</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2435"/>
        <source>Options</source>
        <translation>OPTIONS 按钮</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2436"/>
        <source>Share</source>
        <translation>CREATE 按钮</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2437"/>
        <source>Touchpad</source>
        <translation>触摸板</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2438"/>
        <source>PS</source>
        <translation>PS</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2439"/>
        <source>L2</source>
        <translation>L2</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2440"/>
        <source>R2</source>
        <translation>R2</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2441"/>
        <source>Left Stick Right</source>
        <translation>左摇杆向右</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2442"/>
        <source>Left Stick Up</source>
        <translation>左摇杆向上</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2443"/>
        <source>Right Stick Right</source>
        <translation>右摇杆向右</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2444"/>
        <source>Right Stick Up</source>
        <translation>右摇杆向上</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2445"/>
        <source>Left Stick Left</source>
        <translation>左摇杆向左</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2446"/>
        <source>Left Stick Down</source>
        <translation>左摇杆向下</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2447"/>
        <source>Right Stick Left</source>
        <translation>右摇杆向左</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2448"/>
        <source>Right Stick Down</source>
        <translation>右摇杆向下</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2449"/>
        <source>Left Stick X</source>
        <translation>左摇杆 X</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2450"/>
        <source>Left Stick Y</source>
        <translation>左摇杆 Y</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2451"/>
        <source>Right Stick X</source>
        <translation>右摇杆 X</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2452"/>
        <source>Right Stick Y</source>
        <translation>右摇杆 Y</translation>
    </message>
    <message>
        <location filename="../src/settings.cpp" line="2453"/>
        <source>MIC</source>
        <translation>麦克风</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="25"/>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="26"/>
        <source>* Defaults in () to right of value or marked with (Default)</source>
        <translation>* 默认值显示在数值右侧括号中，或标有（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="29"/>
        <source>Category</source>
        <translation>类别</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="40"/>
        <location filename="../src/qml/SettingsDialog.qml" line="41"/>
        <source>Play</source>
        <translation>游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="40"/>
        <location filename="../src/qml/SettingsDialog.qml" line="375"/>
        <source>Consoles</source>
        <translation>主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="41"/>
        <source>Remote play (PSN)</source>
        <translation>远程游玩（PSN）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="42"/>
        <source>Screen</source>
        <translation>屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="42"/>
        <location filename="../src/qml/SettingsDialog.qml" line="286"/>
        <source>Video</source>
        <translation>视频</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="43"/>
        <location filename="../src/qml/SettingsDialog.qml" line="44"/>
        <location filename="../src/qml/SettingsDialog.qml" line="316"/>
        <source>Stream</source>
        <translation>串流</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="43"/>
        <source>Stream quality</source>
        <translation>串流质量</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="44"/>
        <source>Audio and Wi-Fi</source>
        <translation>音频与 Wi-Fi</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="45"/>
        <location filename="../src/qml/SettingsDialog.qml" line="46"/>
        <source>Controller</source>
        <translation>手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="45"/>
        <location filename="../src/qml/SettingsDialog.qml" line="435"/>
        <source>Controllers</source>
        <translation>手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="46"/>
        <source>Keyboard</source>
        <translation>键盘</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="47"/>
        <location filename="../src/qml/SettingsDialog.qml" line="47"/>
        <location filename="../src/qml/SettingsDialog.qml" line="48"/>
        <location filename="../src/qml/SettingsDialog.qml" line="268"/>
        <source>General</source>
        <translation>通用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="48"/>
        <source>Profiles and backup</source>
        <translation>配置文件与备份</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="345"/>
        <source>Audio/Wifi</source>
        <translation>音频/Wi-Fi</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="405"/>
        <source>Keys</source>
        <translation>按键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="465"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1260"/>
        <source>Remote</source>
        <translation>远程</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="495"/>
        <source>Config</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="556"/>
        <source>Action On Disconnect:</source>
        <translation>断开连接时的操作：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="563"/>
        <location filename="../src/qml/SettingsDialog.qml" line="580"/>
        <source>Do Nothing</source>
        <translation>不执行任何操作</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="563"/>
        <location filename="../src/qml/SettingsDialog.qml" line="580"/>
        <source>Enter Sleep Mode</source>
        <translation>进入睡眠模式</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="563"/>
        <source>Ask</source>
        <translation>询问</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="570"/>
        <source>(Ask)</source>
        <translation>（询问）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="575"/>
        <source>Action On Suspend:</source>
        <translation>挂起时的操作：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="587"/>
        <source>(Do Nothing)</source>
        <translation>（不执行任何操作）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="592"/>
        <source>Steam Deck Haptics:</source>
        <translation>Steam Deck 触感反馈：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="597"/>
        <source>True haptics for SteamDeck, better quality but noisier</source>
        <translation>为 SteamDeck 提供真实触感反馈，质量更好但噪音更大</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="610"/>
        <location filename="../src/qml/SettingsDialog.qml" line="634"/>
        <location filename="../src/qml/SettingsDialog.qml" line="694"/>
        <location filename="../src/qml/SettingsDialog.qml" line="979"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1012"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1131"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1779"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1797"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1931"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1947"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2877"/>
        <location filename="../src/qml/SettingsDialog.qml" line="3006"/>
        <source>(Unchecked)</source>
        <translation>（未勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="616"/>
        <source>Steam Deck Vertical:</source>
        <translation>Steam Deck 竖屏：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="621"/>
        <source>Use Steam Deck in vertical orientation (motion controls)</source>
        <translation>竖向使用 Steam Deck（体感控制）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="640"/>
        <source>Audio/Video:</source>
        <translation>音频/视频：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="645"/>
        <source>Audio and Video Enabled</source>
        <translation>音频和视频已启用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="645"/>
        <source>Audio Disabled</source>
        <translation>音频已禁用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="645"/>
        <source>Video Disabled</source>
        <translation>视频已禁用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="645"/>
        <source>Audio and Video Disabled</source>
        <translation>音频和视频已禁用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="652"/>
        <source>(Audio and Video Enabled)</source>
        <translation>（音频和视频已启用）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="657"/>
        <source>Log Directory:</source>
        <translation>日志目录：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="674"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1143"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1159"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="684"/>
        <source>Streamer Mode (Hides Info)</source>
        <translation>直播模式（隐藏信息）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="699"/>
        <source>Stream Menu Shortcut Enabled</source>
        <translation>启用串流菜单快捷键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="719"/>
        <location filename="../src/qml/SettingsDialog.qml" line="993"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2685"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2713"/>
        <source>(Checked)</source>
        <translation>（已勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="728"/>
        <source>Stream Menu Combo:</source>
        <translation>串流菜单组合键：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Not Used</source>
        <translation>不使用</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Cross</source>
        <translation>叉键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Moon</source>
        <translation>〇键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Box</source>
        <translation>Box</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Pyramid</source>
        <translation>三角键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Dpad Left</source>
        <translation>方向键左</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Dpad Right</source>
        <translation>方向键右</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Dpad Up</source>
        <translation>方向键上</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Dpad Down</source>
        <translation>方向键下</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>L1</source>
        <translation>L1</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>R1</source>
        <translation>R1</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>L3</source>
        <translation>L3</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>R3</source>
        <translation>R3</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Options</source>
        <translation>OPTIONS 按钮</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Share</source>
        <translation>CREATE 按钮</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>Touchpad</source>
        <translation>触摸板</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="735"/>
        <location filename="../src/qml/SettingsDialog.qml" line="754"/>
        <location filename="../src/qml/SettingsDialog.qml" line="773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2773"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2792"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2811"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2830"/>
        <source>PS</source>
        <translation>PS</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="809"/>
        <source>(R1+L3+R3)</source>
        <translation>(R1+L3+R3)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="845"/>
        <source>Hardware Decoder:</source>
        <translation>硬件解码器：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="865"/>
        <source>Zero-Copy</source>
        <translation>零拷贝</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="881"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1678"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1702"/>
        <source>(Auto)</source>
        <translation>（自动）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="886"/>
        <source>Window Type:</source>
        <translation>窗口类型：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Stream Resolution</source>
        <translation>串流分辨率</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Custom Resolution</source>
        <translation>自定义分辨率</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Adjust Resolution Manually</source>
        <translation>手动调整分辨率</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Fullscreen</source>
        <translation>全屏</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Zoom [adjust zoom using slider in stream menu]</source>
        <translation>缩放 [使用串流菜单中的滑块调整缩放]</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="893"/>
        <source>Stretch</source>
        <translation>拉伸</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="900"/>
        <source>(Fullscreen)</source>
        <translation>（全屏）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="905"/>
        <source>Custom Resolution Width</source>
        <translation>自定义分辨率宽度</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="931"/>
        <source>(1920)</source>
        <translation>(1920)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="937"/>
        <source>Custom Resolution Height</source>
        <translation>自定义分辨率高度</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="963"/>
        <source>(1080)</source>
        <translation>(1080)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="969"/>
        <source>Toggle Fullscreen on Double-click:</source>
        <translation>双击切换全屏：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="984"/>
        <source>Hide Cursor during Stream</source>
        <translation>串流期间隐藏光标</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="998"/>
        <source>Vertical Sync:</source>
        <translation>垂直同步：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1017"/>
        <source>Render Preset:</source>
        <translation>渲染预设：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>Fast</source>
        <translation>快速</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>High Quality</source>
        <translation>高质量</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>High Quality + Spatial Upscaling</source>
        <translation>高质量 + 空间放大</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>High Quality + Advanced Spatial Upscaling</source>
        <translation>高质量 + 高级空间放大</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1024"/>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1041"/>
        <source>(High Quality)</source>
        <translation>（高质量）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1047"/>
        <source>Frame Delivery:</source>
        <translation>帧传送：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1054"/>
        <source>Direct Mapping</source>
        <translation>直接映射</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1054"/>
        <source>Frame Queue</source>
        <translation>帧队列</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1068"/>
        <source>(Direct Mapping)</source>
        <translation>（直接映射）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1074"/>
        <source>Frame Mixer:</source>
        <translation>帧混合器：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1081"/>
        <source>None</source>
        <translation>无</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1081"/>
        <source>Oversample</source>
        <translation>过采样</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1081"/>
        <source>Hermite</source>
        <translation>Hermite</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1081"/>
        <source>Linear</source>
        <translation>线性</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1081"/>
        <source>Cubic</source>
        <translation>三次</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1089"/>
        <source>(None)</source>
        <translation>（无）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1095"/>
        <source>Renderer Backend:</source>
        <translation>渲染器后端：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1100"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1100"/>
        <source>Vulkan</source>
        <translation>Vulkan</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1100"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1100"/>
        <source>OpenGL</source>
        <translation>OpenGL</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1100"/>
        <source>Metal</source>
        <translation>Metal</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1114"/>
        <source>(Metal)</source>
        <translation>(Metal)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1114"/>
        <source>(Vulkan)</source>
        <translation>(Vulkan)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1119"/>
        <source>Vulkan Deferred Swap:</source>
        <translation>Vulkan 延迟交换：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1137"/>
        <source>Custom Renderer Settings</source>
        <translation>自定义渲染器设置</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1153"/>
        <source>Display Settings</source>
        <translation>显示设置</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1200"/>
        <source>Settings for:</source>
        <translation>设置对象：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1208"/>
        <source>PS4</source>
        <translation>PS4</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1208"/>
        <source>PS5</source>
        <translation>PS5</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1230"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1235"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1240"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1245"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1250"/>
        <source></source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1255"/>
        <source>Local</source>
        <translation>本地</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1265"/>
        <source>Resolution:</source>
        <translation>分辨率：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1271"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1292"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1313"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1334"/>
        <source>360p</source>
        <translation>360p</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1271"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1292"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1313"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1334"/>
        <source>540p</source>
        <translation>540p</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1271"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1292"/>
        <source>720p (Default)</source>
        <translation>720p（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1271"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1292"/>
        <source>1080p (PS5 and PS4 Pro)</source>
        <translation>1080p（PS5 和 PS4 Pro）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1313"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1334"/>
        <source>720p</source>
        <translation>720p</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1313"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1334"/>
        <source>1080p (Default)</source>
        <translation>1080p（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1354"/>
        <source>FPS:</source>
        <translation>帧率：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1360"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1378"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1396"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1414"/>
        <source>30 fps</source>
        <translation>30 fps</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1360"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1378"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1396"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1414"/>
        <source>60 fps (Default)</source>
        <translation>60 fps（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1431"/>
        <source>Bitrate:</source>
        <translation>码率：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1462"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1496"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1529"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1563"/>
        <source> Mbps</source>
        <translation> Mbps</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1462"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1496"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1529"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1563"/>
        <source> (%1 Mbps)</source>
        <translation>（%1 Mbps）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1569"/>
        <source>Codec:</source>
        <translation>编解码器：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1577"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1577"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1603"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1603"/>
        <source>H264</source>
        <translation>H264</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1577"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1577"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1603"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1603"/>
        <source>H265 (Default)</source>
        <translation>H265（默认）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1577"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1603"/>
        <source>H265 HDR</source>
        <translation>H265 HDR</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1659"/>
        <source>Output Device:</source>
        <translation>输出设备：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1669"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1692"/>
        <source>Auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1683"/>
        <source>Input Device:</source>
        <translation>输入设备：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1707"/>
        <source>Audio Buffer Size:</source>
        <translation>音频缓冲区大小：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1727"/>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1734"/>
        <source>(50 ms)</source>
        <translation>(50 ms)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1739"/>
        <source>Audio Volume:</source>
        <translation>音频音量：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1757"/>
        <source>% volume</source>
        <translation>% 音量</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1764"/>
        <source>(100%)</source>
        <translation>(100%)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1769"/>
        <source>Start Mic Unmuted:</source>
        <translation>启动时麦克风不静音：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1784"/>
        <source>Speech Processing:</source>
        <translation>语音处理：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1789"/>
        <source>Noise suppression + echo cancellation</source>
        <translation>降噪 + 回声消除</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1803"/>
        <source>Noise To Suppress:</source>
        <translation>降噪量：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1822"/>
        <location filename="../src/qml/SettingsDialog.qml" line="1853"/>
        <source>%1 dB</source>
        <translation>%1 dB</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1828"/>
        <source>(6 dB)</source>
        <translation>(6 dB)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1834"/>
        <source>Echo To Suppress:</source>
        <translation>回声消除量：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1859"/>
        <source>(30 dB)</source>
        <translation>(30 dB)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1865"/>
        <source>Weak Wifi Notification:</source>
        <translation>Wi-Fi 信号弱通知：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1882"/>
        <source>&gt;= %1% dropped packets</source>
        <translation>&gt;= %1% 丢包</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1888"/>
        <source>(3%)</source>
        <translation>(3%)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1893"/>
        <source>Packet Loss Reported Max:</source>
        <translation>上报的最大丢包率：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1910"/>
        <source>%1% packet loss</source>
        <translation>%1% 丢包</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1916"/>
        <source>(5%)</source>
        <translation>(5%)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1921"/>
        <source>Request IDR Frame on FEC Failure</source>
        <translation>FEC 失败时请求 IDR 帧</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1936"/>
        <source>Show Stream Stats During Gameplay</source>
        <translation>游戏过程中显示串流统计</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="1995"/>
        <source>Register New</source>
        <translation>注册新主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2003"/>
        <source>Registered Consoles</source>
        <translation>已注册的主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2040"/>
        <source>Auto-Connect</source>
        <translation>自动连接</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2185"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2186"/>
        <source>Delete Console</source>
        <translation>删除主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2186"/>
        <source>Are you sure you want to delete this console?</source>
        <translation>确定要删除这台主机吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2196"/>
        <source>Hidden Consoles</source>
        <translation>已隐藏的主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2268"/>
        <source>Unhide</source>
        <translation>取消隐藏</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2269"/>
        <source>Unhide Console</source>
        <translation>取消隐藏主机</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2269"/>
        <source>Are you sure you want to unhide this console?</source>
        <translation>确定要取消隐藏这台主机吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2319"/>
        <location filename="../src/qml/SettingsDialog.qml" line="2323"/>
        <source>Reset All Keys</source>
        <translation>重置所有按键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2323"/>
        <source>Put every key back to its default?</source>
        <translation>要将所有按键恢复为默认设置吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2378"/>
        <source>Keyboard as controller</source>
        <translation>键盘作为手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2450"/>
        <source>Enable Mouse Touchpad</source>
        <translation>启用鼠标触摸板</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2653"/>
        <source>Change Controller Mapping</source>
        <translation>更改手柄映射</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2661"/>
        <source>Reset Controller Mapping</source>
        <translation>重置手柄映射</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2672"/>
        <source>Background Controller Events:</source>
        <translation>后台手柄事件：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2676"/>
        <source>Process controller input when application is in background</source>
        <translation>应用在后台时处理手柄输入</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2693"/>
        <source>Dpad Touchpad Emulation</source>
        <translation>方向键触摸板模拟</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2724"/>
        <source>Dpad Touch Increment:</source>
        <translation>方向键触摸增量：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2742"/>
        <source>%1 mm</source>
        <translation>%1 mm</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2757"/>
        <source>(0.3 mm)</source>
        <translation>(0.3 mm)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2766"/>
        <source>Dpad Regular/Touch Combo:</source>
        <translation>方向键常规/触摸组合键：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2847"/>
        <source>(L1+R1+dpad Up)</source>
        <translation>(L1+R1+方向键上)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2855"/>
        <source>Buttons By Position:</source>
        <translation>按位置映射按键：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2860"/>
        <source>Use buttons by position instead of by label</source>
        <translation>按位置而不是按标签使用按键</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2885"/>
        <source>Rumble Haptics:</source>
        <translation>震动触感：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Off</source>
        <translation>关</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Very Weak</source>
        <translation>非常弱</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Weak</source>
        <translation>弱</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Normal</source>
        <translation>正常</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Strong</source>
        <translation>强</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2891"/>
        <source>Very Strong</source>
        <translation>非常强</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2898"/>
        <source>(Normal)</source>
        <translation>（正常）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2907"/>
        <source>DualSense Bluetooth Haptics:</source>
        <translation>DualSense 蓝牙触感反馈：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2913"/>
        <source>Raw track (HID report)</source>
        <translation>原始音轨（HID 报告）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2913"/>
        <source>Apple Core Haptics</source>
        <translation>Apple Core Haptics</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2913"/>
        <source>Rumble only</source>
        <translation>仅震动</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2921"/>
        <source>(Raw track)</source>
        <translation>（原始音轨）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2962"/>
        <source>Login to PSN</source>
        <translation>登录 PSN</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2976"/>
        <source>Clear PSN Token</source>
        <translation>清除 PSN 令牌</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2994"/>
        <source>Hole Punching Port Guessing:</source>
        <translation>打洞端口猜测：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="2999"/>
        <source>Force STUN port guessing</source>
        <translation>强制 STUN 端口猜测</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3011"/>
        <source>Port Guess Count:</source>
        <translation>端口猜测次数：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3029"/>
        <source> guesses</source>
        <translation> 次猜测</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3036"/>
        <source>(75)</source>
        <translation>(75)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3041"/>
        <source>Port Guess Socket Count:</source>
        <translation>端口猜测套接字数量：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3060"/>
        <source> sockets</source>
        <translation> 个套接字</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3066"/>
        <source>(250)</source>
        <translation>(250)</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3104"/>
        <source>Current Profile: </source>
        <translation>当前配置文件：</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3106"/>
        <source>Current Profile: default</source>
        <translation>当前配置文件：default</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3113"/>
        <source>Manage Profiles</source>
        <translation>管理配置文件</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3122"/>
        <source>Export settings to file</source>
        <translation>将设置导出到文件</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3131"/>
        <source>Import settings from file</source>
        <translation>从文件导入设置</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3140"/>
        <location filename="../src/qml/SettingsDialog.qml" line="3201"/>
        <source>About %1-ng</source>
        <translation>关于 %1-ng</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3146"/>
        <source>Sanitize Logs (checked)</source>
        <translation>清理日志（已勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3152"/>
        <source>Verbose Logging (unchecked)</source>
        <translation>详细日志（未勾选）</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3248"/>
        <source>Key Capture</source>
        <translation>按键捕获</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3276"/>
        <source>Press any key to configure button or click close</source>
        <translation>请按任意键以配置按钮，或点击关闭</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3292"/>
        <source>Controller Capture</source>
        <translation>手柄捕获</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3327"/>
        <source>Choose the controller by pressing any button on the controller</source>
        <translation>请按手柄上的任意按钮来选择手柄</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3337"/>
        <source>Controller Managed by Steam</source>
        <translation>手柄由 Steam 管理</translation>
    </message>
    <message>
        <location filename="../src/qml/SettingsDialog.qml" line="3356"/>
        <source>This controller is managed by Steam.
Please use Steam to map controller or disable Steam Input for the controller before mapping here.</source>
        <translation>此手柄由 Steam 管理。
请使用 Steam 映射手柄，或在此处映射之前先为该手柄禁用 Steam 输入。</translation>
    </message>
</context>
<context>
    <name>StatsOverlayWidget</name>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="180"/>
        <source>Mbps</source>
        <translation>Mbps</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="182"/>
        <source>console / asked</source>
        <translation>主机 / 请求</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="183"/>
        <source>RTT · jitter</source>
        <translation>RTT · 抖动</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="184"/>
        <source>fps in → shown</source>
        <translation>输入 fps → 显示</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="185"/>
        <source>frame pacing</source>
        <translation>帧节奏</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="186"/>
        <source>frame on network</source>
        <translation>网络上的帧</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="187"/>
        <source>decode</source>
        <translation>解码</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="188"/>
        <source>render (GPU)</source>
        <translation>渲染（GPU）</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="189"/>
        <source>decoded → screen</source>
        <translation>解码 → 屏幕</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="190"/>
        <source>receive → screen</source>
        <translation>接收 → 屏幕</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="191"/>
        <source>packet loss</source>
        <translation>丢包</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="192"/>
        <source>repeated · dropped · lost</source>
        <translation>重复 · 丢弃 · 丢失</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="194"/>
        <source>queue depth avg</source>
        <translation>平均队列深度</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="195"/>
        <source>pending frame age</source>
        <translation>待处理帧时长</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="196"/>
        <source>dropped frames</source>
        <translation>丢弃的帧</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="197"/>
        <source>lost frames</source>
        <translation>丢失的帧</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="308"/>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="309"/>
        <source>— / %1</source>
        <translation>— / %1</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="314"/>
        <source>%1 · %2 ms</source>
        <translation>%1 · %2 ms</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="319"/>
        <source>%1 → %2</source>
        <translation>%1 → %2</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="322"/>
        <source> (%1 predicted)</source>
        <translation>（预测 %1）</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="327"/>
        <source>%1 ± %2 ms (max %3)</source>
        <translation>%1 ± %2 ms（最大 %3）</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="334"/>
        <source>%1 ms (max %2)</source>
        <translation>%1 ms（最大 %2）</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="347"/>
        <location filename="../src/qmlmainwindow.cpp" line="358"/>
        <source>%1 ms</source>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location filename="../src/qmlmainwindow.cpp" line="351"/>
        <source>%1 · %2 · %3</source>
        <translation>%1 · %2 · %3</translation>
    </message>
</context>
<context>
    <name>SteamShortcutDialog</name>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="15"/>
        <source>Create Non-Steam Game</source>
        <translation>创建非 Steam 游戏</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="16"/>
        <source>Create</source>
        <translation>创建</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="23"/>
        <source>Remote Play via PSN</source>
        <translation>通过 PSN 远程游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="23"/>
        <source>Would you like to connect to PSN?
This enables:
- Automatic registration
- Playing outside of your home network without port forwarding?</source>
        <translation>要连接到 PSN 吗？
这将启用：
- 自动注册
- 无需端口转发即可在家庭网络之外游玩</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="23"/>
        <source>(Note: If you select no now and want to do this later, go to the Config section of the settings.)</source>
        <translation>（注意：如果现在选择“否”，之后想再设置，请前往设置中的“配置”部分。）</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="63"/>
        <source>Steam Game Name</source>
        <translation>Steam 游戏名称</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="69"/>
        <source>chiaki-ng </source>
        <translation>chiaki-ng </translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="69"/>
        <source>chiaki-ng</source>
        <translation>chiaki-ng</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="75"/>
        <source>Launch Options [Optional]</source>
        <translation>启动选项 [可选]</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="80"/>
        <source>--profile=</source>
        <translation>--profile=</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="86"/>
        <source>Custom Steam Base Path (Optional)</source>
        <translation>自定义 Steam 基础路径（可选）</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="100"/>
        <source>Choose new steam base path</source>
        <translation>选择新的 Steam 基础路径</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="114"/>
        <source>Create non-Steam game</source>
        <translation>创建非 Steam 游戏</translation>
    </message>
    <message>
        <location filename="../src/qml/SteamShortcutDialog.qml" line="167"/>
        <source>Please Restart Steam</source>
        <translation>请重启 Steam</translation>
    </message>
</context>
<context>
    <name>StreamMenuWindow</name>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="140"/>
        <source>% Volume</source>
        <translation>% 音量</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="152"/>
        <source>Mic</source>
        <translation>麦克风</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="166"/>
        <source>Zoom</source>
        <translation>缩放</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="199"/>
        <source>No Black Bars</source>
        <translation>无黑边</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="201"/>
        <location filename="../src/qml/StreamMenuWindow.qml" line="202"/>
        <source> x</source>
        <translation> x</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="215"/>
        <source>Stretch</source>
        <translation>拉伸</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="228"/>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="249"/>
        <source>High Quality</source>
        <translation>高质量</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="265"/>
        <source>HQ + Spatial</source>
        <translation>高质量 + 空间</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="281"/>
        <source>HQ + Adv Spatial</source>
        <translation>高质量 + 高级空间</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="302"/>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="319"/>
        <source>Display</source>
        <translation>显示</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="332"/>
        <source>Placebo</source>
        <translation>Placebo</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="378"/>
        <source>Connected to &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>已连接到 &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="379"/>
        <source>Connecting to &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>正在连接到 &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="390"/>
        <source>packet loss</source>
        <translation>丢包</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamMenuWindow.qml" line="412"/>
        <source>dropped frames</source>
        <translation>丢弃的帧</translation>
    </message>
</context>
<context>
    <name>StreamSession</name>
    <message>
        <location filename="../src/streamsession.cpp" line="641"/>
        <source>Invalid Account-ID</source>
        <translation>无效的账户 ID</translation>
    </message>
    <message>
        <location filename="../src/streamsession.cpp" line="641"/>
        <source>The PSN Account-ID must be exactly %1 bytes encoded as base64.</source>
        <translation>PSN 账户 ID 必须是以 base64 编码的 %1 字节。</translation>
    </message>
</context>
<context>
    <name>StreamView</name>
    <message>
        <location filename="../src/qml/StreamView.qml" line="176"/>
        <source>Audio and Video Disabled</source>
        <translation>音频和视频已禁用</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="176"/>
        <source>Video Disabled</source>
        <translation>视频已禁用</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="190"/>
        <source>You have disabled audio and video in your settings.
To re-enable change Audio/Video to Audio and Video Enabled in the General tab of the settings.</source>
        <translation>你已在设置中禁用了音频和视频。
如需重新启用，请在设置的“通用”标签页中将“音频/视频”改为“音频和视频已启用”。</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="190"/>
        <source>You have disabled video in your settings.
To re-enable change Audio/Video to Audio and Video Enabled in the General tab of the settings.</source>
        <translation>你已在设置中禁用了视频。
如需重新启用，请在设置的“通用”标签页中将“音频/视频”改为“音频和视频已启用”。</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="226"/>
        <location filename="../src/qml/StreamView.qml" line="613"/>
        <source>Stream</source>
        <translation>串流</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="226"/>
        <source>Starting</source>
        <translation>正在启动</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="227"/>
        <source>The stream stopped</source>
        <translation>串流已停止</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="228"/>
        <location filename="../src/qml/StreamView.qml" line="624"/>
        <source>Connecting to %1</source>
        <translation>正在连接 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="228"/>
        <source>your PS5</source>
        <translation>你的 PS5</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="229"/>
        <source>Connecting</source>
        <translation>正在连接</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="230"/>
        <source>Starting the stream. While playing, %1 opens the menu.</source>
        <translation>正在启动串流。游戏过程中，%1 可打开菜单。</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="260"/>
        <source>The screen contains content that can&apos;t be displayed using Remote Play.</source>
        <translation>屏幕上包含无法通过 Remote Play 显示的内容。</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="267"/>
        <source>Go to Home Screen</source>
        <translation>前往主屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="354"/>
        <source>queue depth avg</source>
        <translation>平均队列深度</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="376"/>
        <source>pending frame age</source>
        <translation>待处理帧时长</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="389"/>
        <source>%1 ms</source>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="399"/>
        <source>packet loss</source>
        <translation>丢包</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="421"/>
        <source>dropped frames</source>
        <translation>丢弃的帧</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="444"/>
        <source>lost frames</source>
        <translation>丢失的帧</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="615"/>
        <source>The game gets no input while this is open</source>
        <translation>此菜单打开时，游戏不会收到任何输入</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="622"/>
        <source>Connected</source>
        <translation>已连接</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="623"/>
        <source>Connected to %1</source>
        <translation>已连接到 %1</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="639"/>
        <source>Screen</source>
        <translation>屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="644"/>
        <source>Picture</source>
        <translation>画面</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="646"/>
        <source>Fit</source>
        <translation>适应</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="646"/>
        <location filename="../src/qml/StreamView.qml" line="657"/>
        <source>Zoom</source>
        <translation>缩放</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="646"/>
        <source>Stretch</source>
        <translation>拉伸</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="662"/>
        <source>Fill screen</source>
        <translation>填满屏幕</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="662"/>
        <location filename="../src/qml/StreamView.qml" line="730"/>
        <location filename="../src/qml/StreamView.qml" line="792"/>
        <source>%1%</source>
        <translation>%1%</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="675"/>
        <source>Full screen</source>
        <translation>全屏</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="677"/>
        <location filename="../src/qml/StreamView.qml" line="741"/>
        <source>On</source>
        <translation>开</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="677"/>
        <location filename="../src/qml/StreamView.qml" line="741"/>
        <source>Off</source>
        <translation>关</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="690"/>
        <source>Around the camera</source>
        <translation>摄像头周围</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="691"/>
        <source>Fill (slower)</source>
        <translation>填充（较慢）</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="691"/>
        <source>Black (fastest)</source>
        <translation>黑色（最快）</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="701"/>
        <source>Picture quality</source>
        <translation>画质</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="703"/>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="703"/>
        <source>High</source>
        <translation>高</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="703"/>
        <source>High + upscaling</source>
        <translation>高 + 放大</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="703"/>
        <source>High + advanced upscaling</source>
        <translation>高 + 高级放大</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="722"/>
        <source>Sound</source>
        <translation>声音</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="727"/>
        <source>Volume</source>
        <translation>音量</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="738"/>
        <source>Microphone</source>
        <translation>麦克风</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="748"/>
        <source>Session</source>
        <translation>会话</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="752"/>
        <source>End session</source>
        <translation>结束会话</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="752"/>
        <source>Back to consoles</source>
        <translation>返回主机列表</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="778"/>
        <source>Live</source>
        <translation>实时</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="783"/>
        <source>Bitrate</source>
        <translation>码率</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="784"/>
        <source>%1 Mbps</source>
        <translation>%1 Mbps</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="791"/>
        <source>Packet loss</source>
        <translation>丢包</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="797"/>
        <source>Dropped frames</source>
        <translation>丢弃的帧</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="805"/>
        <source>Lost frames</source>
        <translation>丢失的帧</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="815"/>
        <source>Select</source>
        <translation>选择</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="816"/>
        <source>Change</source>
        <translation>更改</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="817"/>
        <source>Resume</source>
        <translation>继续</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="818"/>
        <source>Hold: end session</source>
        <translation>按住：结束会话</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="923"/>
        <location filename="../src/qml/StreamView.qml" line="1022"/>
        <source>Disconnect Session</source>
        <translation>断开会话</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="931"/>
        <location filename="../src/qml/StreamView.qml" line="1030"/>
        <source>Do you want the Console to go into sleep mode?</source>
        <translation>要让主机进入睡眠模式吗？</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="945"/>
        <location filename="../src/qml/StreamView.qml" line="1044"/>
        <source>Sleep</source>
        <translation>睡眠</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="964"/>
        <location filename="../src/qml/StreamView.qml" line="1062"/>
        <source>No</source>
        <translation>否</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="1083"/>
        <location filename="../src/qml/StreamView.qml" line="1158"/>
        <source>Console Login PIN</source>
        <translation>主机登录 PIN</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="1179"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/qml/StreamView.qml" line="1189"/>
        <source>OK</source>
        <translation>好</translation>
    </message>
</context>
<context>
    <name>SystemDiagnosticsDialog</name>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="8"/>
        <source>Session diagnostics</source>
        <translation>会话诊断</translation>
    </message>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="33"/>
        <source>Apple Intelligence explains only the measured summary, on this Mac and after the session. Your account, console identifiers and diary are not sent to the model.</source>
        <translation>Apple 智能只会在这台 Mac 上、会话结束后，解释已测得的摘要。你的账户、主机标识符和日志不会发送给模型。</translation>
    </message>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="41"/>
        <source>Check availability</source>
        <translation>检查可用性</translation>
    </message>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="45"/>
        <source>Explaining...</source>
        <translation>正在解释...</translation>
    </message>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="45"/>
        <source>Explain last session</source>
        <translation>解释上一次会话</translation>
    </message>
    <message>
        <location filename="../src/qml/SystemDiagnosticsDialog.qml" line="63"/>
        <source>In Shortcuts, add a P5M action: Wake Console, Connect to Console, Open Session Diagnostics or Mute Microphone. Give the shortcut a name to run it with Siri. Wake requires the console to be reachable on your local network.</source>
        <translation>在“快捷指令”中添加 P5M 操作：唤醒主机、连接到主机、打开会话诊断或麦克风静音。为快捷指令命名后，即可通过 Siri 运行。唤醒需要主机在你的本地网络中可达。</translation>
    </message>
</context>
</TS>
