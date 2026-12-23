# 🚀 v2.0.4

Built on **ESPHome 2026.12.0** (ESP-IDF 6.1.1) with **XMOS firmware v2.0.3**. It supports **wake word verification**, an opt-in Home Assistant Labs feature, makes switching **Microphone Setup** between Cover on and Cover off instant (no reflash, no download), and stops the sensors from flooding Home Assistant with tiny changes.

**Why update:** with verification turned on in Home Assistant, near misses no longer start a conversation, and you can say the command right after the wake word. Echo cancellation modes switch in a second, and the move to ESP-IDF 6 brings upstream fixes for audio output, downloads and OTA updates.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **Home Assistant 2026.9 or newer is required.** Older versions remove and recreate every entity of the device
> - **The XMOS is flashed to v2.0.3 on the first boot** (about a minute, no internet needed). **Don't unplug the device** while the LED ring shows the blue progress. Your Microphone Setup is kept
> - **Going back to v2.0.3 or older resets some settings** to their defaults: switches, numbers and selects saved while v2.0.4 ran. WiFi stays

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### ✅ Wake word verification (opt-in, Home Assistant Labs)
- **This is an opt-in Home Assistant Labs feature: it is off until you turn it on in Home Assistant** (Settings → System → Labs, Home Assistant 2026.12 or newer with the Voice app). Nothing changes on the device until you do; without it the device works exactly as in v2.0.3
- Once it's on, Home Assistant asks the device for wake word audio, but only when it can verify every wake word the device uses. The log then shows `Wake word audio requested`
- **The device then sends the last 1.5 s before each wake word to Home Assistant**, which verifies it before the conversation goes on. A rejected wake word turns the LEDs off again and nothing else happens
- While Home Assistant verifies:
  - **microWakeWord only proposes**, with lower cutoffs (0.50 / 0.40 / 0.30 for Slightly / Moderately / Very sensitive), since Home Assistant makes the final call. Stopping a ringing timer by wake word isn't verified and keeps the normal cutoffs
  - **No wake sound** (the Wake sound switch is skipped), so the command can follow the wake word directly. The LEDs light up on detection
  - **Music is ducked only once Home Assistant accepts** the wake word
  - If Home Assistant doesn't answer within 2 s, the LEDs show the error briefly
- Same approach as the Home Assistant Voice PE ([home-assistant-voice-pe#653](https://github.com/esphome/home-assistant-voice-pe/pull/653))

### 🎙️ One XMOS firmware for both echo cancellation modes
- **XMOS firmware v2.0.3** runs Standard and Beamforming (AEC4) echo cancellation from one image, switched over SPI. Up to v2.0.2 they were two firmware variants, and the AEC4 one was downloaded from GitHub when you picked **Cover off**
- **Picking a Microphone Setup preset only changes settings.** It never reflashes the XMOS and needs no internet. Switching resets the echo canceller, so for a few seconds afterwards the speaker's echo comes through until it has adapted again
- **New Echo Cancellation setting** (hidden by default, part of the presets): *Mic front end channels* (Cover on) or *All four mics* (Cover off). Changing it by hand makes Microphone Setup **Custom**, like the other preset settings
- **Your choice is kept when updating:** on the first boot, Echo Cancellation is set from your Microphone Setup, or with Custom from the variant the XMOS ran. If you ran AEC4, you stay on AEC4, now in the new firmware
- **XMOS Firmware** shows the mode: `, AEC4` is added while the echo canceller runs on all four mics, e.g. `v2.0.3 (fixed_delay, AEC4)`. The variant always reads `fixed_delay` now, since there is only one image
- **XMOS Firmware Update** always installs the image embedded in the ESP firmware. The download of the AEC4 image and its fallback to the embedded image are gone
- Also in XMOS v2.0.3: the **Mic High-Pass Filter** now filters the four raw mics in both modes, so the voice direction gets filtered audio too, and lib_sw_pll 2.6.0 fixes two bugs in the clock recovery. See the [XMOS v2.0.3 release notes](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3)

### 🎙️ Clearer second microphone channel for Home Assistant
- The voice assistant sends two XMOS channels to Home Assistant, which picks the better one per stage (2026.6 and newer). The second channel has no automatic gain and reached Home Assistant very quietly, at the cost of resolution. It now gets the same gain as the wake word engine (×4, `micro_wake_word_gain_factor`)
- This applies with and without verification. Speech-to-text may pick this channel more often

### 📉 Less sensor noise in Home Assistant
- **Temperature, humidity, ambient light, Wi-Fi signal and internal temperature** jittered in the last decimal, so Home Assistant stored a new state on nearly every update. Each sensor now reports only real changes, plus one value every 5 minutes so graphs and statistics keep getting points:

  | Sensor | Reports a change of | Decimals |
  | --- | --- | --- |
  | Temperature | 0.1 ° | 1 |
  | Humidity | 0.5 % | 0 |
  | Ambient Light | 10 % of the value | 1 |
  | Wi-Fi Signal RSSI | 2 dBm | unchanged |
  | Internal Temperature | 0.5 ° | 1 |

- Real changes still come through right away; only the noise is dropped. The temperature and humidity offsets work as before

### 💡 Ambient Light Calibration Factor
- A new **Ambient Light Calibration Factor** (under **Configuration**, 0.1–5, default 1) scales **Ambient Light**, e.g. to match a lux meter: set it to the meter's reading divided by the device's. FutureProofHomes v0.2.2-beta.1 has the same setting
- A new factor applies to the last reading right away, without compounding. It shows at once when it moves the reading by 10 % or more; smaller changes show with the next change in light

### 🔧 Fixes
- **Offset Temperature is always in °C.** It had the temperature device class, so Home Assistant set to °F converted it as if it were an absolute temperature (an offset of 0 °C showed as 32 °F). It now has a plain °C unit. Home Assistant 2027.5 would also have stopped accepting it the old way
- **The boot animation no longer ends when a log viewer connects.** The device ended its start-up phase on any API connection, including `esphome logs`. It now waits until Home Assistant has received every entity and state

### ⬆️ ESPHome 2026.12.0
- **ESP-IDF 6.1.1** instead of 5.x. The firmware is about the same size and uses about the same RAM
- **Sendspin** (sendspin-cpp 0.10.0): keeps playing when only the stream format changes, and stores only the metadata the device shows (title, artist)
- **Smoother track ends:** the speaker chain (I2S, mixer, resampler, router) now reports when everything has played, so a track plays out fully before the next one opens
- **Audio output recovers after a hiccup:** after a buffer underrun, the I2S output resyncs, and each buffer is written in one call ([esphome#23812](https://github.com/esphome/esphome/pull/23812))
- **Fewer streaming dropouts:** WiFi roaming scans pause while an internet radio or HTTP stream is open, and media downloads offer TLS 1.3
- **More reliable downloads:** when following a redirect, the HTTP client closes the first connection before opening the next one. GitHub release downloads always redirect, so this covers firmware updates ([esphome#23921](https://github.com/esphome/esphome/pull/23921)). The download watchdog follows the firmware's task watchdog setting ([esphome#23776](https://github.com/esphome/esphome/pull/23776))
- **Faster OTA updates:** compressed updates unpack about 5 times faster
- **Stored settings are wiped less often:** at start-up, the NVS partition is only erased for the errors that an erase actually fixes ([esphome#24045](https://github.com/esphome/esphome/pull/24045))
- **microWakeWord** resets its state when a model reloads, and the last start or stop request wins. **Voice assistant** `on_end` fires once per conversation
- **Logger:** a race in the task log buffer is fixed, and each loop drains a bounded number of messages ([esphome#24245](https://github.com/esphome/esphome/pull/24245))
- **BLE:** the stack handles a bounded number of events per loop and keeps queue slots for non-scan events ([esphome#24246](https://github.com/esphome/esphome/pull/24246)); scanning resumes after an OTA error that arrives after the scan stopped ([esphome#24311](https://github.com/esphome/esphome/pull/24311))
- **WiFi:** the configured BSSID is kept on hidden network retries ([esphome#24280](https://github.com/esphome/esphome/pull/24280)), and the settings are read once at start-up ([esphome#23821](https://github.com/esphome/esphome/pull/23821))
- Crash backtraces keep the ROM frames, component teardown uses less stack, and many automations are compiled to plain functions and callbacks are stored in one block, which saves RAM
- **Security:** the ESPHome Device Builder (1.30.2 in the Docker image) replaces orjson, which has unpatched critical vulnerabilities. If you build yourself, update the Device Builder too

### 📝 Logging
- The audio pipeline (Sendspin, media player, I2S speaker, mixer, router, TAS2780, PCM5122) logs at **INFO** again. It was raised to DEBUG during the driver migration and logged every stream start, stop and format change. Raise it back to DEBUG in `satellite1.common.yaml` when tracing audio

### 📚 Documentation
- [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.4/docs/XMOS.md) and the README describe the two echo cancellation modes of one firmware instead of two variants
- The README comparison is updated to FutureProofHomes v0.2.1 and v0.2.2-beta.1, with rows for wake word verification, ambient light calibration, XMOS recovery, the runtime echo cancellation modes and idle power saving of the DACs

### 🛠️ For people with their own YAML
- **ESPHome 2026.12.0 or newer** is required (`min_version: 2026.12.0`). The framework stays `version: recommended`, which is ESP-IDF 6.1.1 now. `requirements.txt` pins `esphome==2026.12.0`
- `voice_assistant` has a `wake_word_audio:` block (`buffer_duration: 1500ms`, `timeout: 2s`) and `on_wake_word_rejected`. `on_wake_word_detected` means Home Assistant accepted the wake word. Use `id(va).is_wake_word_audio_active()` to tell the two modes apart
- The sensitivity cutoffs moved to the script `apply_wake_word_sensitivity` in `common/voice_assistant.yaml`. It runs when the select changes, when Home Assistant connects, and when a timer starts or stops ringing (`common/timer.yaml`)
- The second voice assistant microphone has `gain_factor: ${micro_wake_word_gain_factor}`
- `init_in_progress` is now cleared in `api: on_client_synced` instead of `on_client_connected`
- TLS 1.3 is set with `esp32: framework: advanced: enable_mbedtls_tls13: true` instead of the raw sdkconfig option
- `xmos_fw_version` is `v2.0.3`. The build downloads only `satellite1_xmos-v2.0.3.factory.bin`; the `aec4` image no longer exists
- New `xmos_aec_mode` select in `common/xmos_audio.yaml`. The preset tuples `xmos_preset_cover_on/off` have a 7th value, the Echo Cancellation index
- Removed: the `xmos_update_target_variant` and `xmos_install_selected_firmware` scripts (the latter is now `xmos_install_firmware`, without parameters) and the `xmos_remote_flash_fallback` global
- The sensors in `common/hat_sensors.yaml` and `common/core_board.yaml` have `delta` and `heartbeat` filters (`period: 5min`, `optimistic: true`, so a change isn't held back until the next interval) and matching `accuracy_decimals`. `ambient_light` uses the long form with a `name:`
- New `ambient_light_calibration_factor` number in `common/hat_sensors.yaml`; the ambient light sensor has the id `ambient_light_sensor`. `temp_offset_ui` has `unit_of_measurement: "°C"` instead of `device_class: temperature`
- New `update_base_url` substitution in `satellite1.common.yaml`: the update source and the Beta firmware switch build their manifest URLs from it, so a fork changes one line
- `memory_flasher` uses `std::string::starts_with` instead of the deprecated `str_startswith`. `scripts/run_clang_tidy.py` skips the `-specs=` and precompiled header flags of ESP-IDF 6 builds
- CI: clang-tidy only runs when C++ or toolchain files change, and the PR label check is gone

---

## 🔄 Updating to this release

- **Update Home Assistant to 2026.9 or newer first** (2026.12 or newer with the Voice app, and the Labs feature turned on, for wake word verification)
- **From v2.0.4-beta3:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.4-beta2 or beta1, v2.0.3 or v2.0.2:** a normal OTA update, then the XMOS is flashed to v2.0.3 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Microphone Setup and your audio settings are kept
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** the same. See also the [v2.0.3 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.3) for Microphone Setup
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.12.0 or newer**. The build downloads the XMOS image from the [v2.0.3 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3), so it needs internet

---

## ↩️ Going back to v2.0.3

Install v2.0.3 again. On the first boot the XMOS is flashed back to the Standard v2.0.2 variant. With **Cover off** selected, **XMOS Firmware Update** then offers the AEC4 variant (downloaded); press Install there. **Echo Cancellation** and **Ambient Light Calibration Factor** show as unavailable and can be removed.

ESPHome 2026.12 stores small settings in a new format that v2.0.3 can't read, so **switches, numbers and selects saved while v2.0.4 ran go back to their defaults** (for example volume, Microphone Setup, wake word sensitivity and the XMOS audio settings). Settings you didn't touch, and WiFi, are kept. Check **Microphone Setup** and your audio settings afterwards.

Older releases: see [Going back to older ESP firmware](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.4/docs/XMOS.md#going-back-to-older-esp-firmware) in docs/XMOS.md.

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have the four-mic front end, Microphone Setup with both echo cancellation modes, wake word verification and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.3...v2.0.4](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.3...v2.0.4)

**ESPHome changelog:** [2026.12.0](https://esphome.io/changelog/2026.12.0/)

**XMOS firmware:** [Satellite1-XMOS v2.0.3](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.4/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Did the XMOS update on the first boot go through, and was your Microphone Setup kept (especially if you ran Cover off / AEC4)?
- With wake word verification turned on in Home Assistant Labs: are real wake words accepted and near misses rejected? Does the command right after the wake word come through?
- Does switching between Cover on and Cover off work, and does the echo settle within a few seconds while music plays?
- Do the sensor graphs still follow real changes (a room warming up, lights turning on) quickly enough?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
