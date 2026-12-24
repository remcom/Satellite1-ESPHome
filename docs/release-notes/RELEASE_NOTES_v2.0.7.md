# 🚀 v2.0.7 (same as 2.0.6 because of release issue)

This release adds a **speaker equalizer**, with a correction profile for the built-in speaker plus **bass and treble** for the speaker and the line-out separately. It also adds experimental support for a **wired network** through the FutureProofHomes PoE Shoe. Built on **ESPHome 2026.12.2** with **XMOS firmware v2.1.0**.

**Why update:** you can now adjust the sound of your Satellite1. The equalizer is **off by default**: pick your crossover under **Speaker Equalizer** to turn it on. This release also fixes a silent speaker after switching to it from Home Assistant with a cable in the line-out, and improves echo cancellation on the line-out.

> [!WARNING]
> ## ⚠️ Before you update
>
> **The XMOS is flashed to v2.1.0 on the first boot** (about a minute, no internet needed). **Don't unplug the device** while the LED ring shows the blue progress. Your settings are kept. If you already run a v2.0.6 beta, the XMOS isn't flashed again.

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### 🎚️ Speaker equalizer
All settings are on the device page under **Configuration** ([#108](https://github.com/remcom/Satellite1-ESPHome/pull/108)):

| Setting | Default | What it does |
| --- | --- | --- |
| **Speaker Equalizer** | Off | Corrects the built-in speaker. Pick the crossover inside your smart speaker: **Black** (after 9/26) or **Red** (before 9/26). The profiles are the ones FutureProofHomes made |
| **Speaker Bass**, **Speaker Treble** | 0 dB | ±6 dB, on top of the profile |
| **Line-Out Bass**, **Line-Out Treble** | 0 dB | ±6 dB for the line-out, which has no profile |

- **It works on everything the device plays:** music, replies and sounds
- **The settings follow the output.** The device switches between the speaker and line-out settings when the output changes
- **Boosting bass or treble lowers the overall level by the same amount**, so loud music doesn't distort. A limiter on the XMOS catches what's left
- **Echo cancellation takes the equalizer into account:** the echo canceller gets the equalized audio as its reference
- With the equalizer Off and bass and treble at 0 dB, the audio passes through unchanged

More in the [XMOS guide](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.7/docs/XMOS.md#speaker-equalizer).

### 🔌 Wired network with the PoE Shoe (experimental)
The PoE Shoe is a FutureProofHomes board that plugs into the HAT and provides power and Ethernet over one cable ([#109](https://github.com/remcom/Satellite1-ESPHome/pull/109)). **This hasn't been tested on the board yet**, so keep Wi-Fi set up as a fallback:

- **Ethernet goes first.** With the board and a network cable connected, the device switches to Ethernet and turns Wi-Fi and Bluetooth off
- **Back to Wi-Fi by itself.** Unplug the cable and Wi-Fi comes back on. Bluetooth does too, so you can set up Wi-Fi if you hadn't yet. Neither switch needs a restart, but Home Assistant and Music Assistant have to reconnect
- **New Network Interface sensor** (under **Diagnostic**): *Ethernet* or *Wi-Fi*
- **No separate firmware.** All four variants support the board

**Without the board** little changes: the device checks for it every 2 seconds, starts about 0.3 s later, and the firmware is about 30 KB larger. Sendspin now reports the device's Ethernet MAC address, also on Wi-Fi. Your player should stay the same one in Music Assistant.

### 🎙️ XMOS firmware v2.1.0
- Adds the equalizer and its limiter. See the [XMOS v2.1.0 release notes](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0)
- **Playback through the XMOS takes 6 ms longer**, also with the equalizer off. Sendspin plays 6 ms earlier to make up for it, so the delay you set in Music Assistant should stay valid
- **Communication with the XMOS changed on every device.** The XMOS shares its connection to the ESP32 with the PoE Shoe, but the two need a different clock setting (SPI mode). The clock is now set before the XMOS starts listening, so that switching between them can't corrupt messages or flash writes

### 🐛 Fixes
- **No more silent speaker after `switch_to_speaker` with a cable in the line-out.** The amplifier and the line-out DAC were woken and powered down based on the jack, not on the output in use. Once the amplifier had powered down, the next playback woke the line-out DAC instead
- **Better echo reference on the line-out.** The echo canceller followed **Speaker channel output**, which only applies to the built-in speaker. With *Left* or *Right Channel Only* selected, it missed the other channel on the line-out. It now always uses the mix of left and right there

### ⬆️ ESPHome 2026.12.2
A patch release on top of 2026.12.1 ([#110](https://github.com/remcom/Satellite1-ESPHome/pull/110)). What matters for the Satellite1:

- **Finding the device on the network:** the mDNS library goes from 1.15.0 to 1.16.1
- **Text handling:** invalid characters are replaced when text is written as JSON
- ESP-IDF stays at 6.1.1

### 🛠️ For people with their own YAML
- **Don't combine this release with older XMOS firmware** (`xmos_fw_version` is now `v2.1.0`): the equalizer does nothing there, and Sendspin plays 6 ms too early because `sendspin_media_source` sets `fixed_delay: 6ms`
- **If you switch outputs yourself** with `router.speaker.switch_output`, run the new `apply_output_audio_settings` script (`common/media_player.yaml`) afterwards. It sends the equalizer and the echo reference for that output
- **GPIO2, GPIO3 and GPIO38 are no longer free:** the new package `common/ethernet.yaml` uses them for the PoE Shoe
- **Use `network::is_connected()` in lambdas** instead of `id(wifi_id).is_connected()`. The latter and the `wifi.connected` condition are false on Ethernet
- **`improv_ble` moved** from `satellite1.common.yaml` and `satellite1-remote.yaml` to `common/wifi_improv.yaml`. If you have your own copy of either file, remove the `improv_ble` block from it, otherwise its actions run twice
- New package `common/speaker_eq.yaml`, and `set_speaker_eq()` and `read_speaker_eq_status()` in the `satellite1` component
- Removed because nothing used them: `get_dc_status()` (`satellite1`), `failed_after_erase()` and `get_requested_action()` (`memory_flasher`)

### 🧹 Project
- Releases no longer add the firmware files to git. The web installer gets them from the latest stable release instead; its address stays the same ([#98](https://github.com/remcom/Satellite1-ESPHome/pull/98))
- Every pull request now validates the config of all four firmware variants
- The README compares this fork with the current FutureProofHomes releases, and all release notes since v2.0.1 are in [`docs/release-notes/`](https://github.com/remcom/Satellite1-ESPHome/tree/v2.0.7/docs/release-notes) ([#111](https://github.com/remcom/Satellite1-ESPHome/pull/111))

---

## 🔄 Updating to this release

- **From v2.0.5, v2.0.4 or v2.0.4-beta3:** a normal OTA update, then the XMOS is flashed to v2.1.0 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Microphone Setup and your audio settings are kept
- **From a v2.0.6 beta:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.4-beta2 or beta1, v2.0.3 or older:** read the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) first. **Home Assistant 2026.9 or newer is required**
- **Building yourself:** ESPHome **2026.12.0 or newer**; 2026.12.2 is what this release is built with. The build downloads the XMOS image from the [v2.1.0 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0), so it needs internet

---

## ↩️ Going back to v2.0.5

Install v2.0.5 again. On the first boot the XMOS is flashed back to v2.0.3 (about a minute; **don't unplug the device**). **Ethernet stops working**, so make sure Wi-Fi is set up first. The equalizer, bass, treble and **Network Interface** entities show as unavailable and can be removed. Your other settings are kept.

Older releases: see [Going back to v2.0.3](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) in the v2.0.4 release notes.

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have Wi-Fi and Ethernet, the speaker equalizer, the four-mic front end, Microphone Setup with both echo cancellation modes, wake word verification and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.5...v2.0.7](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.5...v2.0.7)

**ESPHome changelog:** [2026.12.2](https://github.com/esphome/esphome/releases/tag/2026.12.2) (v2.0.5 used 2026.12.1)

**XMOS firmware:** [Satellite1-XMOS v2.1.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0) (v2.0.5 used v2.0.3)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.7/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Which crossover do you have, and how does its profile sound compared to Off? Any distortion at high volume?
- Is the device still in sync with your other Sendspin players, without changing the delay in Music Assistant?
- With a PoE Shoe: does Ethernet connect after a power cycle, does unplugging the cable bring Wi-Fi back, and do voice and music work without dropouts?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
