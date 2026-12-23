# 🚀 v2.0.4-beta1

The first beta of v2.0.4, built with **ESPHome 2026.12.0b1** (a beta itself) on **ESP-IDF 6.1.1**. It adds **wake word verification**: when Home Assistant can check the wake word, the device hands it the audio from before the wake word and lets Home Assistant decide. The XMOS firmware stays at **v2.0.2** and isn't flashed.

**Why test it:** with verification, a near miss no longer starts a conversation, and you can say the command right after the wake word, without waiting for the wake sound. Without verification the device works as before. The move to ESP-IDF 6 touches everything (audio, WiFi, BLE, updates), so reports of anything that worked in v2.0.3 and doesn't now are very welcome.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **Home Assistant 2026.9 or newer is required.** ESPHome 2026.12 changed how entities are identified, and older Home Assistant versions remove and recreate every entity of the device
> - **Going back to v2.0.3 or older resets some settings** to their defaults: switches, numbers and selects that were saved while this beta ran (volume, Microphone Setup, wake word sensitivity, ...). WiFi stays. Check your settings after going back

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### ✅ Wake word verification
- **The device sends the last 1.5 s before each wake word to Home Assistant**, which verifies it before the conversation goes on. A rejected wake word turns the LEDs off again and nothing else happens
- **Home Assistant turns it on**, and only when it can verify every wake word the device uses (Home Assistant 2026.12 or newer with the Voice app). The log then shows `Wake word audio requested`. Otherwise nothing changes
- While Home Assistant verifies:
  - **microWakeWord only proposes**, with lower cutoffs (0.50 / 0.40 / 0.30 for Slightly / Moderately / Very sensitive), since Home Assistant makes the final call. Stopping a ringing timer by wake word isn't verified and keeps the normal cutoffs
  - **No wake sound** (the Wake sound switch is skipped), so the command can follow the wake word directly. The LEDs light up on detection
  - **Music is ducked only once Home Assistant accepts** the wake word
  - If Home Assistant doesn't answer within 2 s, the LEDs show the error briefly
- Same approach as the Home Assistant Voice PE ([home-assistant-voice-pe#653](https://github.com/esphome/home-assistant-voice-pe/pull/653))

### 🎙️ Clearer second microphone channel for Home Assistant
- The voice assistant sends two XMOS channels to Home Assistant, which picks the better one per stage (2026.6 and newer). The second channel has no automatic gain and reached Home Assistant very quietly, at the cost of resolution. It now gets the same gain as the wake word engine (×4, `micro_wake_word_gain_factor`)
- This applies with and without verification. Speech-to-text may pick this channel more often; let me know if recognition changes

### ⬆️ ESPHome 2026.12.0b1
- **ESP-IDF 6.1.1** instead of 5.x. The firmware is about the same size and uses about the same RAM
- **Sendspin** (sendspin-cpp 0.10.0): keeps playing when only the stream format changes, and stores only the metadata the device shows (title, artist)
- **Smoother track ends:** the speaker chain (I2S, mixer, resampler, router) now reports when everything has played, so a track plays out fully before the next one opens
- **Fewer streaming dropouts:** WiFi roaming scans pause while an internet radio or HTTP stream is open, and media downloads offer TLS 1.3
- **microWakeWord:** resets its state when a model reloads, and the last start or stop request wins
- **Voice assistant:** `on_end` fires once per conversation
- **Faster OTA updates:** compressed updates unpack about 5 times faster
- Many automations are now compiled to plain functions, which saves RAM

### 🔧 Fixes
- **The boot animation no longer ends when a log viewer connects.** The device ended its start-up phase on any API connection, including `esphome logs`. It now waits until Home Assistant has received every entity and state

### 🛠️ For people with their own YAML
- `voice_assistant` has a `wake_word_audio:` block (`buffer_duration: 1500ms`, `timeout: 2s`) and `on_wake_word_rejected`. `on_wake_word_detected` means Home Assistant accepted the wake word. Use `id(va).is_wake_word_audio_active()` to tell the two modes apart
- The sensitivity cutoffs moved to the script `apply_wake_word_sensitivity` in `common/voice_assistant.yaml`. It runs when the select changes, when Home Assistant connects, and when a timer starts or stops ringing (`common/timer.yaml`)
- The second voice assistant microphone has `gain_factor: ${micro_wake_word_gain_factor}`
- `init_in_progress` is now cleared in `api: on_client_synced` instead of `on_client_connected`
- TLS 1.3 is set with `esp32: framework: advanced: enable_mbedtls_tls13: true` instead of the raw sdkconfig option
- `min_version` is `2026.12.0`. The framework stays `version: recommended`, which is ESP-IDF 6.1.1 now
- `memory_flasher` uses `std::string::starts_with` instead of the deprecated `str_startswith`. `scripts/run_clang_tidy.py` skips the `-specs=` and precompiled header flags of ESP-IDF 6 builds

---

## 🔄 Updating to this release

- **Update Home Assistant to 2026.9 or newer first** (2026.12 or newer for wake word verification)
- **From v2.0.3 or v2.0.2:** a normal OTA update. The XMOS isn't flashed
- **From v2.0.2-beta2:** the same; the XMOS firmware is identical
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.2 on the first boot (about a minute, in your current variant; **don't unplug the device**). See the [v2.0.2 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2)
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.12.0b1 or newer** (in Home Assistant: the ESPHome Device Builder beta). The build downloads the XMOS images from the [v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2), so it needs internet

---

## ↩️ Going back to v2.0.3

Install v2.0.3 again. The XMOS isn't flashed. ESPHome 2026.12 stores small settings in a new format that v2.0.3 can't read, so **switches, numbers and selects saved while this beta ran go back to their defaults** (for example volume, Microphone Setup, wake word sensitivity and the XMOS audio settings). Settings you didn't touch, and WiFi, are kept. Check **Microphone Setup** and your audio settings afterwards.

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have the four-mic front end, Microphone Setup, wake word verification and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.3...v2.0.4-beta1](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.3...v2.0.4-beta1)

**ESPHome changelog:** [2026.12.0](https://beta.esphome.io/changelog/2026.12.0/)

**XMOS firmware:** [Satellite1-XMOS v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2)

---

## 💬 Feedback

Especially useful:
- Does everything that worked in v2.0.3 still work: music and Sendspin, voice, timers, the LED ring, BLE setup, firmware and XMOS updates?
- With Home Assistant 2026.12 and the Voice app: does the log show `Wake word audio requested`? Are real wake words accepted and near misses rejected? Does the command right after the wake word come through?
- Without verification: is speech recognition as good as or better than in v2.0.3?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
