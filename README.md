# Satellite1 ESPHome Firmware — Sendspin Multi-Room Audio

**Actively maintained ESPHome firmware for the FutureProofHomes Satellite1 voice assistant: local voice control, synchronized 24-bit multi-room audio, a four-mic XMOS beamforming front end, and presence detection — tracking upstream ESPHome closely.**

[![Stable](https://img.shields.io/badge/Stable-v2.0.7-brightgreen)](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.7)
[![ESPHome](https://img.shields.io/badge/ESPHome-2026.12.2-blue)](https://esphome.io)
[![XMOS](https://img.shields.io/badge/XMOS-v2.1.0-purple)](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0)
[![Home Assistant](https://img.shields.io/badge/Home%20Assistant-Compatible-green)](https://www.home-assistant.io/)
[![License](https://img.shields.io/badge/License-Same%20as%20upstream-lightgrey)](LICENSE)

---

## What is This?

This is an actively maintained ESPHome firmware fork for the [FutureProofHomes Satellite1](https://futureproofhomes.net/) (Core Board + HAT) voice assistant hardware, built around **Sendspin** — ESPHome's native, in-tree audio synchronization protocol — for synchronized multi-room music playback alongside full local voice assistant support.

> [!NOTE]
> **Updating from v2.0.5 or older?** The XMOS is flashed to v2.1.0 on the first boot (about a minute, no internet needed, don't unplug it); your settings are kept. There is no v2.0.6 release: v2.0.7 replaces it. See the [v2.0.7 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.7).
>
> **Updating from v1.4.x?** v2.0.0 and newer reflash the XMOS chip automatically on the first boot (about a minute, don't unplug it). The direction-based mic features (Beam, Follow talker, Beam Steering, Direction Indicator) still need the top cover removed; the default settings work with the cover on. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0).
>
> **Updating from v2.0.0–v2.0.2?** **Microphone Setup** replaces the **XMOS Firmware Variant** select and the **Reset XMOS Audio Settings** button; update automations that use them. See the [v2.0.3 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.3).
>
> **Updating from v2.0.3 or older?** v2.0.4 and newer need **Home Assistant 2026.9 or newer**. See the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4).

### Highlights

- 🎶 **Sendspin multi-room audio** — synchronized playback across Satellite1s and other Sendspin players, streamed in **24-bit** FLAC or PCM from Music Assistant
- 🎙️ **Local voice assistant** — on-device wake words, Home Assistant Assist, timers, announcements
- 🎯 **XMOS four-mic front end** — echo cancellation, noise suppression, beamforming, direction of arrival and wake word beam steering, set up with one **Microphone Setup** choice: *Cover on* or *Cover off* ([guide](docs/XMOS.md))
- 🎚️ **Speaker equalizer** — correction for the built-in speaker, plus bass and treble for the speaker and the line-out separately
- 📡 **Presence detection** — optional LD2410 or LD2450 mmWave radar builds
- 🔊 **Speaker and line-out** — TAS2780 amplifier and PCM5122 line-out DAC, auto power-down when idle
- 🔁 **OTA updates** — stable and beta channels, XMOS updates as a Home Assistant update entity
- 🔐 **Secure build** — encrypted credential storage and signature-verified OTA

---

## Quick Install

Install firmware directly from your browser (Chrome or Edge required, over USB):

### [→ Install Firmware Now](https://remcom.github.io/Satellite1-ESPHome/site/)

| Variant | Best For | Features |
|---------|----------|----------|
| **Standard** (`satellite1`) | Voice assistant + music | Base firmware without radar |
| **LD2410** (`satellite1.ld2410`) | Room presence detection | + HLK-LD2410 presence sensor |
| **LD2450** (`satellite1.ld2450`) | Zone and target tracking | + HLK-LD2450 multi-target radar |
| **Secure** (`satellite1.secure`) | Hardened installs | Encrypted credential storage + signature-verified OTA |

After installing, the device starts a **BLE Improv** session so you can set up WiFi from the Home Assistant app, then it's discovered by Home Assistant and the ESPHome Dashboard.

---

## Features

### 🎶 Music and Sendspin multi-room audio

- **Sendspin media source** — the Satellite1 is a Sendspin player: group it with other Satellite1s and Sendspin players (e.g. from Music Assistant) for sample-accurate synchronized playback, no separate sync server needed
- **24-bit streaming** — FLAC (preferred) or PCM at 24 bits, through a 32-bit mixer to the speaker and the line-out. Set `media_bits_per_sample: "16"` to save memory
- **Line-out latency compensation** — Sendspin's static delay adjustment switches on automatically when a 3.5 mm jack is plugged in
- **Now-playing info** — **Title**, **Artist**, **Track Progress**, **Track Duration**, **Track Number** and **Year** sensors, plus the **Sendspin Pairing Code**
- **Media player entity** — play any URL or Home Assistant media, with separate **Announcement Volume** so TTS and alerts stay audible on a quiet device
- **Speaker channel output** — *Mono (Left + Right)*, *Left Channel Only* or *Right Channel Only*, to build stereo pairs from two devices
- **Speaker Equalizer** — correction for the built-in speaker (black or red crossover), with **Bass** and **Treble** for the speaker and the line-out separately. Runs on the XMOS with a limiter; needs XMOS firmware v2.1.0 or newer
- **Line-out jack detection** — **Line-Out Connected** sensor; the device switches between the TAS2780 speaker and the PCM5122 line-out automatically, with a sound and LED animation
- **Ducking** — music lowers during announcements and voice assistant replies

### 🎙️ Voice assistant

- **On-device wake words** with microWakeWord: **Okay Nabu**, **Hey Jarvis**, **Hey Mycroft**, plus **Stop** to end a timer or a reply
- **Wake word sensitivity** — *Slightly*, *Moderately* or *Very sensitive*
- **Wake word verification** — Home Assistant can check the wake word before it responds. Opt-in Home Assistant Labs feature, needs Home Assistant 2026.12 or newer with the Voice app
- **Wake word runs during music** — full-duplex I2S keeps the mics live while the speaker plays, and the XMOS removes the device's own audio
- **Both XMOS channels to Home Assistant** — HA 2026.6+ picks the better one per pipeline stage
- **Timers** — voice timers with LED countdown, a ringing sound and auto-stop
- **Wake sound** switch, **Mute Microphones** switch (follows the hardware mute switch), configurable **TTS start timeout**

### 🎯 XMOS audio front end

The XMOS chip on the HAT processes all four microphones: high-pass filter, echo cancellation, beamforming, interference cancellation, noise suppression, AGC and direction of arrival.

| Feature | Entity |
|---------|--------|
| One choice for the echo cancellation mode and its audio settings | **Microphone Setup** — Cover on (Standard), Cover off (Beamforming, AEC4), Custom |
| Choose the mics or a beam | **Mic Mode** — East/West pair, North/South pair, Average, Follow talker, Beam |
| Turn the beam towards a wake word, and hold it there | **Beam Steering** — Wake word only, Follow speech, Fixed |
| Mic level | **Mic Gain** (0–30 dB) |
| LED pointing at where it listens | **Direction Indicator** |
| Voice direction for automations | **Voice Direction**, **Voice Direction Confidence** |
| Fine tuning | **Echo Cancellation**, **Wake Word Channel**, **Fast Speech Hold**, **Mic High-Pass Filter**, **Wake Word Level Control** |
| XMOS firmware install and progress | **XMOS Firmware Update** |

**Two echo cancellation modes, one XMOS firmware:**

| Mode | Summary |
|---------|---------|
| **Standard** | The default. Echo cancellation on the selected mic pair |
| **Beamforming (AEC4)** | Echo cancellation on all four mics before the beamformer, so steering the beam doesn't make echo cancellation start over. Recommended with the top cover removed |

The XMOS firmware is embedded in the ESP firmware and runs both. Pick **Microphone Setup** *Cover on* or *Cover off*: it loads the recommended audio settings and switches the mode right away, without reflashing. Mic Mode, Beam Steering and the fine tuning settings are hidden by default; changing one makes Microphone Setup *Custom*.

> [!IMPORTANT]
> Beam, Follow talker, Beam Steering and the Direction Indicator need the **top cover removed** for now; with the cover on, use a fixed mic pair or Average.

📖 **Full guide: [docs/XMOS.md](docs/XMOS.md)** — how each setting works, the two echo cancellation modes, recommended setups, recovery and troubleshooting.

### 💡 LED ring

- **24-LED ring** with animations for every voice assistant phase (waiting, listening, thinking, replying), errors, mute, volume, timers, jack plug/unplug, XMOS flashing and factory reset
- **LED Ring** light entity for your own use when the device is idle
- **Voice Assistant LED Animations Off** switch (hidden by default) keeps the ring still while the voice assistant listens, thinks and replies; errors and timers still show
- **Current limit** — the ring is dimmed just enough to stay under 1000 mA (`led_ring_max_current_ma`), with an **LED Ring Current** diagnostic sensor

### 🔘 Buttons

| Button | Action |
|--------|--------|
| **Up / Down** | Volume up / down, shown on the LED ring |
| **Left (hardware switch)** | Mute the microphones |
| **Action — single press** | Stops, in order: a ringing timer, the voice assistant, an announcement, music. Otherwise starts the voice assistant |
| **Action — double / triple / long press** | Exposed as the **Action Button Press** event entity for your own automations |
| **Action — hold 10 s** | Factory reset warning (sound + LEDs); release to cancel |
| **Action — hold 22 s** | Factory reset (also erases the XMOS, which is reinstalled on the next boot) |

### 📡 Presence detection (radar variants)

**LD2410** — presence, moving/still target, distances and energies, per-gate thresholds, light sensor, and **background noise correction** (needs LD2410 firmware V2.44+).

**LD2450** — up to three tracked targets with X/Y, speed, angle, distance and direction; three rectangle zones; three **polygon zones** (3–23 points, checked on the device) with presence sensors; **LD2450 Connected** watchdog.

### 🌡️ Sensors and diagnostics

- **Temperature** and **Humidity** (AHT20), with humidity recomputed for the board's self-heating (Magnus formula); **Offset Temperature** / **Offset Humidity** sliders for calibration
- **Ambient Light** (LTR-303) with an **Ambient Light Calibration Factor** (0.1–5×, e.g. to match a lux meter), **Wi-Fi Signal RSSI**, **Internal Temperature**, **Uptime**
- **USB-C Power Contract** — the USB-PD contract negotiated by the FUSB302B
- **XMOS Firmware** version, plus `, AEC4` while Echo Cancellation runs on all four mics
- **XMOS audio quality** (hidden by default): **Echo Reduction**, **Echo Reduction Worst Mic**, **Echo Reference Drops** and clipped samples per channel, to check the echo canceller while music plays
- Debug entities (hidden by default): heap, PSRAM, loop time, reset reason, XMOS reset/flash/erase buttons, safe-mode restart

### ⚙️ System

- **OTA updates** from GitHub releases, with a **Beta firmware** switch to follow the beta channel; a failed update check is retried every 15 minutes
- **XMOS firmware updates** as a regular Home Assistant update with progress, automatic fallback to the embedded image, and failure reasons
- **ESPHome Dashboard adoption** and remote compile (`satellite1-dashboard.yaml`, `satellite1-remote.yaml`)
- **Fast WiFi reconnect** after a reboot (DHCP lease cache)
- **Wired network (experimental)** — with the FutureProofHomes **PoE Shoe** (W5500) and a cable, the device uses Ethernet and turns WiFi and BLE off; unplug the cable and it goes back to WiFi. The same firmware runs with and without the board. **Network Interface** shows which one is in use. Not tested on the board yet
- **Power management** — TAS2780 and PCM5122 power down when idle
- **Opt-in: share the microphone with Sendspin** — stream the XMOS-processed mic to a Sendspin server (intercom, room audio). Build-it-yourself only, off by default, see `common/sendspin_source.yaml`

---

## Why This Fork

This project tracks upstream ESPHome closely (currently **2026.12.2**), ships fixes for LED/timer/button logic and DAC power management as they're found, and runs `clang-tidy` and pre-commit linting on every change. It's a smaller, focused codebase maintained specifically for the Satellite1 hardware, with a release cadence built around getting fixes and upstream ESPHome improvements out quickly.

Both this fork and the official [FutureProofHomes firmware](https://github.com/FutureProofHomes/Satellite1-ESPHome) target the same hardware and both build on Sendspin. The main differences are the release cadence and the XMOS firmware: this fork runs its own [XMOS firmware](https://github.com/remcom/Satellite1-XMOS) with direction of arrival, beamforming and the AEC4 echo cancellation mode.

### Compared with the official firmware

Latest releases, as of December 2026: this fork **v2.0.7**, FutureProofHomes [**v0.3.0**](https://github.com/FutureProofHomes/Satellite1-ESPHome/releases/tag/v0.3.0) (stable) and the release before it, [**v0.2.2**](https://github.com/FutureProofHomes/Satellite1-ESPHome/releases/tag/v0.2.2).

**ESP firmware**

| | This fork v2.0.7 | FPH v0.2.2 | FPH v0.3.0 |
| --- | --- | --- | --- |
| ESPHome | 2026.12.2 (ESP-IDF 6.1.1) | 2026.10.2 | 2026.10.2 |
| XMOS firmware it installs | v2.1.0 (this fork's) | v1.1.0 | v1.2.0 |
| Drivers kept locally | `satellite1`, `memory_flasher`; everything else from ESPHome core | + `i2s_audio`, `fusb302b`, `tas2780`, `satellite1_radar`, `ltr_als_ps`, `speaker_source` | + `ethernet`, `w5500_link_monitor` |
| Music bit depth | 24-bit (32-bit mixer) | 16-bit | 16-bit |
| Mic settings in Home Assistant | Microphone Setup, Mic Mode, Beam Steering, Mic Gain, Wake Word Channel and more | — | — |
| Direction of arrival | Voice Direction sensors, Direction Indicator on the LED ring | — | — |
| Echo cancellation modes | Standard or Beamforming (AEC4), switched instantly with Microphone Setup | Standard only | Standard only |
| XMOS update | Automatic at boot, plus an update entity with progress and failure reasons | Automatic at boot, plus flash buttons; resumes an interrupted recovery | Automatic at boot, plus flash buttons; resumes an interrupted recovery |
| Speaker and line-out | One at a time, switches on jack detection | Both at once, volume kept per output | Both at once, volume kept per output |
| Power saving when idle | Speaker amplifier (TAS2780) and line-out DAC (PCM5122) powered down after about a minute without playback (idle or paused); the output not in use stays powered down | — (both stay on; the amplifier is only switched off while the XMOS is flashed) | — (both stay on; the amplifier is only switched off while the XMOS is flashed) |
| Radar | Separate LD2410 and LD2450 builds | One build that detects the radar | One build that detects the radar |
| Wake words | Okay Nabu, Hey Jarvis, Hey Mycroft, Stop | Okay Nabu, Hey Jarvis, Stop | Okay Nabu, Hey Jarvis, Stop |
| Speaker EQ | Equalizer select for the black (after 9/26) and red (before 9/26) crossover boards, plus bass and treble for the speaker and the line-out separately, applied in the XMOS | — | EQ profile select for the red (before 9/26) and black (after 9/26) crossover boards, applied in the XMOS |
| Ethernet | PoE Shoe (W5500), experimental; switches to and from Wi-Fi without a restart | — | PoE Shoe (W5500), falls back to Wi-Fi |
| Wake word verification by Home Assistant | Yes, opt-in (Home Assistant 2026.12 or newer) | — | — |
| Ambient light calibration | Calibration factor in Home Assistant | Calibration factor in Home Assistant | Calibration factor in Home Assistant |
| Secure build (encrypted NVS, signed OTA) | Yes | — | — |
| XMOS audio quality sensors | Yes (hidden) | — | — |

**XMOS firmware**

| | This fork [v2.1.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0) | FPH [v1.1.0](https://github.com/FutureProofHomes/Satellite1-XMOS/releases/tag/v1.1.0) | FPH [v1.2.0](https://github.com/FutureProofHomes/Satellite1-XMOS/releases/tag/v1.2.0) |
| --- | --- | --- | --- |
| Microphones | All four | All four, AEC residuals averaged | All four, AEC residuals averaged |
| Voice library | lib_voice 2.0.0 | fwk_voice 0.9.0 | fwk_voice 0.9.0 |
| Echo cancellation modes | One image with two modes, switched at runtime: on the front end channels, or on all four mics before the beamformer (the former `aec4` variant) | One (`fixed_delay`) | One (`fixed_delay`) |
| Direction of arrival | GCC-PHAT on both mic pairs, with steady noise (TV, fan) removed | — | — |
| Beamforming | Beam at the talker plus a blocking beam, steered to the wake word | — | — |
| Echo reference | Mono, matched to the speaker channel the TAS2780 plays (L+R, left or right) | Mono, always L+R | Mono, always L+R |
| Mic gain | 0–30 dB, after echo cancellation | Fixed 10x | Fixed 10x |
| Wake word channel | Own AGC; choice of AEC+IC+NS, AEC+IC or AEC only | No AGC of its own | No AGC of its own |
| Speaker EQ | On everything the device plays, up to 8 filters with a limiter, sent by the ESP firmware | — | On the speaker output, profile picked by the ESP firmware |
| Telemetry | Echo reduction, reference drops, clipping, wake word timing | — | — |
| SPI protocol / USB | `0x11`, SPI only | `0x11`, SPI only | `0x11`, SPI only |

The two XMOS firmwares are not interchangeable: each ESP firmware installs its own XMOS release on the first boot.

### Upstreaming to ESPHome

A long-term goal of this fork is to get the Satellite1 hardware drivers merged into ESPHome core, so the broader community can use them without a fork:

- ✅ **PCM5122 DAC** — merged upstream; used directly from ESPHome core
- ✅ **TAS2780 amplifier** — merged upstream ([esphome#15708](https://github.com/esphome/esphome/pull/15708))
- ✅ **Full-duplex I2S** — merged upstream ([esphome#19959](https://github.com/esphome/esphome/pull/19959)), ESPHome 2026.11
- ✅ **Microphone resampler** — merged upstream, ESPHome 2026.10
- ✅ **FUSB302B USB-PD** — merged upstream, ESPHome 2026.11

What's left locally is the `satellite1` component (SPI link to the XMOS, its settings, DoA sensor and update entity) and the `memory_flasher` that flashes the XMOS.

---

## System Requirements

### Hardware

- **FutureProofHomes Satellite1** (Core Board + HAT)
- **Optional:** LD2410 or LD2450 radar sensor
- **Optional:** PoE Shoe for a wired network (experimental)

### Software

- **Home Assistant 2026.9 or newer** with a voice assistant pipeline configured (2026.12 or newer for wake word verification)
- **Music Assistant** with Sendspin for multi-room music (optional)
- **Chrome or Edge** for the web installer
- **To build yourself: ESPHome 2026.12.0 or newer** (also in the Home Assistant ESPHome add-on). ESPHome 2026.11 and older refuse to build this firmware. The build downloads the XMOS image, so it needs internet

### Recommended Setup

- Stable 2.4 GHz Wi-Fi
- Home Assistant OS or Supervised installation

---

## Building from Source

```bash
# Clone the repository
git clone https://github.com/remcom/Satellite1-ESPHome.git
cd Satellite1-ESPHome

# Set up the build environment (creates .venv, installs the pinned ESPHome)
source scripts/setup_build_env.sh

# Compile firmware
esphome compile config/satellite1.yaml

# Upload to device
esphome upload config/satellite1.yaml

# View live logs
esphome logs config/satellite1.yaml
```

### Firmware Configuration Files

| File | Purpose |
| ---- | ------- |
| `config/satellite1.yaml` | Standard variant (no radar) |
| `config/satellite1.ld2410.yaml` | LD2410 radar variant |
| `config/satellite1.ld2450.yaml` | LD2450 radar variant |
| `config/satellite1.secure.yaml` | Secure variant (NVS encryption, signed OTA; needs your own signing key) |
| `config/satellite1.common.yaml` | Shared by the local builds: OTA, beta switch, boot-time XMOS update |
| `config/satellite1.base.yaml` | Base configuration: substitutions, `satellite1` component, XMOS flasher, packages |
| `config/satellite1-dashboard.yaml` | ESPHome Dashboard adoption |
| `config/satellite1-remote.yaml` | Remote compile from GitHub |

### Packages (`config/common/`)

| Package | Contents |
| ------- | -------- |
| `core_board.yaml` | ESP32-S3, I2S bus, microphones, core sensors |
| `wifi_improv.yaml` | WiFi and BLE Improv |
| `ethernet.yaml` | Ethernet through the PoE Shoe (W5500), switching between Ethernet and WiFi, Network Interface sensor |
| `hat_sensors.yaml` | Temperature, humidity, illuminance |
| `buttons.yaml` | Buttons, action button events, factory reset |
| `home_assistant.yaml` | Restart/reset, wake sound, mute, XMOS Firmware sensor |
| `media_player.yaml` | Media player, Sendspin, mixer, DACs, now-playing sensors |
| `speaker_eq.yaml` | Speaker equalizer, bass and treble for the speaker and the line-out |
| `startup_hooks.yaml` | Boot and reconnect steps, boot-time XMOS update |
| `voice_assistant.yaml` | Voice assistant and microWakeWord |
| `timer.yaml` | Voice timers |
| `led_ring.yaml` | LED ring and effects |
| `xmos_audio.yaml` | XMOS audio settings, DoA, beam steering |
| `xmos_firmware.yaml` | Microphone Setup presets, XMOS update entity, firmware install scripts |
| `debug.yaml` | Diagnostic sensors and XMOS debug buttons (optional) |
| `mmwave_ld2410.yaml` / `mmwave_ld2450.yaml` | Radar (optional) |
| `sendspin_source.yaml` | Share the mic with Sendspin (optional) |
| `developer.yaml` | Amplifier level and volume range tuning (optional) |

### Useful substitutions

| Substitution | Default | What it does |
| ------------ | ------- | ------------ |
| `friendly_name` | `Satellite1` | Device name |
| `temp_offset` / `humidity_offset` | `-3` / `0` | Sensor calibration |
| `media_bits_per_sample` | `"24"` | Sendspin stream bit depth (`"16"` saves memory) |
| `led_ring_max_current_ma` | `"1000"` | LED ring current limit |
| `micro_wake_word_task_core` | `"1"` | CPU core for wake word inference |
| `micro_wake_word_ring_buffer_duration` | `250ms` | How far the wake word engine may fall behind |
| `tts_playback_start_timeout` | `5s` | How long a spoken reply may take to start |
| `xmos_fw_version` | `"v2.1.0"` | XMOS release to install |
| `doa_led_offset` / `doa_led_clockwise` | `"0"` / `"true"` | Direction Indicator calibration |
| `update_base_url` | this repo's releases | Where firmware updates come from (`<url>/latest/`, `<url>/beta/`); local builds only |

More XMOS-related options are in the [XMOS guide](docs/XMOS.md#for-people-with-their-own-yaml).

---

## FAQ

**Is this ready for daily use?**
Yes, v2.0.7 is the current stable release and works for daily use with the default settings. Betas are for testers; each release has detailed notes on what changed and how to go back.

**Is this affiliated with FutureProofHomes?**
No. It's an independent, community-maintained fork of their open-source firmware. Hardware design and the original firmware are FutureProofHomes' work.

**Can I switch back to the official firmware later?**
Yes. Both target the same hardware; reflash over USB or OTA at any time. The XMOS is reflashed by whichever firmware you install.

**Which Microphone Setup should I use?**
Set **Microphone Setup** to match your device: *Cover on (Standard)*, or *Cover off (Beamforming, AEC4)* once you've removed the top cover. See [docs/XMOS.md](docs/XMOS.md).

**Does it work without internet?**
Voice control works fully locally with a local Home Assistant pipeline. OTA updates need internet; the XMOS firmware is embedded in the ESP firmware, so both Microphone Setup presets work offline.

---

## Contributing

- 🐛 **Report bugs** — [open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)
- 💡 **Suggest features** — share ideas for improvements
- 🧪 **Test betas** — each release note lists what feedback is most useful
- 📝 **Improve documentation** — help others get started

---

## Documentation & Resources

- 📖 **XMOS guide** — [docs/XMOS.md](docs/XMOS.md)
- 🌐 **Web Installer** — [remcom.github.io/Satellite1-ESPHome](https://remcom.github.io/Satellite1-ESPHome/)
- 🎛️ **XMOS firmware** — [remcom/Satellite1-XMOS](https://github.com/remcom/Satellite1-XMOS)
- 📦 **Releases and release notes** — [GitHub releases](https://github.com/remcom/Satellite1-ESPHome/releases)
- 📘 **Official FPH firmware** — [FutureProofHomes/Satellite1-ESPHome](https://github.com/FutureProofHomes/Satellite1-ESPHome) · [docs.futureproofhomes.net](https://docs.futureproofhomes.net)
- 🏠 [Home Assistant](https://www.home-assistant.io/) · ⚡ [ESPHome](https://esphome.io) · 🎙️ [Voice PE](https://github.com/esphome/home-assistant-voice-pe)

---

## Credits

- **[FutureProofHomes](https://futureproofhomes.net/)** — Satellite1 hardware design and original firmware
- **[Nabu Casa](https://nabucasa.com/)** — Home Assistant and ESPHome development
- **ESPHome Community** — Sendspin protocol and media player improvements
- **Contributors** — everyone who has tested, reported issues, and contributed code

---

## License

This project uses the same license as the original FutureProofHomes/Satellite1-ESPHome project. See [LICENSE](LICENSE) for details.

---

## Keywords

ESPHome firmware, Satellite1, voice assistant, multi-room audio, synchronized audio, Sendspin, Music Assistant, Home Assistant, ESP32-S3, XMOS, beamforming, echo cancellation, direction of arrival, local voice control, presence detection, LD2410, LD2450, TAS2780, PCM5122, FUSB302B, FutureProofHomes alternative firmware
