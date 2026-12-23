# 🚀 v2.0.4-beta3

The third beta of v2.0.4, now built with **ESPHome 2026.12.0b3** (still a beta) and **XMOS firmware v2.0.3**. The XMOS now runs both echo cancellation modes from one firmware, so switching **Microphone Setup** between Cover on and Cover off is instant: no reflash, no download, no internet. There's also a new **Ambient Light Calibration Factor**.

**Why test it:** the XMOS is flashed once on the first boot. Check that your Microphone Setup is kept, and try switching between Cover on and Cover off. Everything from beta1 and beta2 still needs testing too.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **The XMOS is flashed to v2.0.3 on the first boot** (about a minute). **Don't unplug the device** while the LED ring shows the blue progress
> - **Home Assistant 2026.9 or newer is required** (as in beta1). Older versions remove and recreate every entity of the device
> - **Going back to v2.0.3 or older resets some settings** to their defaults: switches, numbers and selects saved while a v2.0.4 beta ran. WiFi stays. Check your settings after going back

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### 🎙️ One XMOS firmware for both echo cancellation modes
- **XMOS firmware v2.0.3** runs Standard and Beamforming (AEC4) echo cancellation from one image, switched over SPI. Up to v2.0.2 they were two firmware variants, and the AEC4 one was downloaded from GitHub when you picked **Cover off**
- **Picking a Microphone Setup preset only changes settings.** It never reflashes the XMOS and needs no internet. Switching resets the echo canceller, so for a few seconds afterwards the speaker's echo comes through until it has adapted again
- **New Echo Cancellation setting** (hidden by default, part of the presets): *Mic front end channels* (Cover on) or *All four mics* (Cover off). Changing it by hand makes Microphone Setup **Custom**, like the other preset settings
- **Your choice is kept when updating:** on the first boot, Echo Cancellation is set from your Microphone Setup, or with Custom from the variant the XMOS ran. If you ran AEC4, you stay on AEC4, now in the new firmware
- **XMOS Firmware** shows the mode: `, AEC4` is added while the echo canceller runs on all four mics, e.g. `v2.0.3 (fixed_delay, AEC4)`. The variant always reads `fixed_delay` now, since there is only one image
- **XMOS Firmware Update** always installs the image embedded in the ESP firmware. The download of the AEC4 image and its fallback to the embedded image are gone
- Also in XMOS v2.0.3: the **Mic High-Pass Filter** now filters the four raw mics in both modes, so the voice direction gets filtered audio too, and lib_sw_pll 2.6.0 fixes two bugs in the clock recovery. See the [XMOS v2.0.3 release notes](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3)

### 💡 Ambient Light Calibration Factor
- A new **Ambient Light Calibration Factor** (under **Configuration**, 0.1–5, default 1) scales **Ambient Light**, e.g. to match a lux meter: set it to the meter's reading divided by the device's. FutureProofHomes v0.2.2-beta.1 has the same setting
- A new factor applies to the last reading right away, without compounding. It shows at once when it moves the reading by 10 % or more (the change filter from beta2); smaller changes show with the next change in light

### ⬆️ ESPHome 2026.12.0b3
- **Stored settings are wiped less often:** at start-up, the NVS partition is only erased for the errors that an erase actually fixes ([esphome#24045](https://github.com/esphome/esphome/pull/24045))
- The HTTP client sends a request body without copying it ([esphome#24050](https://github.com/esphome/esphome/pull/24050))
- **Security:** the ESPHome Device Builder 1.30.1 in the Docker image replaces orjson, which has unpatched critical vulnerabilities. If you build yourself, update the Device Builder too

### 📝 Logging
- The audio pipeline (Sendspin, media player, I2S speaker, mixer, router, TAS2780, PCM5122) logs at **INFO** again. It was raised to DEBUG during the driver migration and logged every stream start, stop and format change. Raise it back to DEBUG in `satellite1.common.yaml` when tracing audio

### 📚 Documentation
- [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/develop/docs/XMOS.md) and the README describe the two echo cancellation modes of one firmware instead of two variants
- The README comparison is updated to FutureProofHomes v0.2.1 and v0.2.2-beta.1, with new rows for wake word verification, ambient light calibration, XMOS recovery, the runtime echo cancellation modes and idle power saving of the DACs

### 🛠️ For people with their own YAML
- `xmos_fw_version` is `v2.0.3`. The build downloads only `satellite1_xmos-v2.0.3.factory.bin`; the `aec4` image no longer exists
- New `xmos_aec_mode` select in `common/xmos_audio.yaml`. The preset tuples `xmos_preset_cover_on/off` have a 7th value, the Echo Cancellation index
- Removed: the `xmos_update_target_variant` and `xmos_install_selected_firmware` scripts (the latter is now `xmos_install_firmware`, without parameters) and the `xmos_remote_flash_fallback` global
- New `ambient_light_calibration_factor` number in `common/hat_sensors.yaml`; the ambient light sensor has the id `ambient_light_sensor`
- New `update_base_url` substitution in `satellite1.common.yaml`: the update source and the Beta firmware switch build their manifest URLs from it, so a fork changes one line
- `requirements.txt` pins `esphome==2026.12.0b3`; `min_version` stays `2026.12.0`
- CI: clang-tidy only runs when C++ or toolchain files change, the ESP-IDF cache is saved on pushes only, and the PR label check is gone

---

## 🔄 Updating to this release

- **From v2.0.4-beta2 or beta1, v2.0.3 or v2.0.2:** a normal OTA update, then the XMOS is flashed to v2.0.3 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Microphone Setup and your audio settings are kept. From v2.0.3 or older, read the [v2.0.4-beta1 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4-beta1) first (Home Assistant 2026.9 or newer, settings format)
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** the same. See also the [v2.0.2 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2) for Microphone Setup
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.12.0b3 or newer** (in Home Assistant: the ESPHome Device Builder beta). The build downloads the XMOS image from the [v2.0.3 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3), so it needs internet

---

## ↩️ Going back

- **To v2.0.4-beta2 or beta1:** install it again. On the first boot the XMOS is flashed back to the Standard v2.0.2 variant. With **Cover off** selected, **XMOS Firmware Update** then offers the AEC4 variant (downloaded); press Install there. **Echo Cancellation** shows as unavailable and can be removed. Nothing is reset
- **To v2.0.3:** the same for the XMOS. ESPHome 2026.12 stores small settings in a new format that v2.0.3 can't read, so **switches, numbers and selects saved while a v2.0.4 beta ran go back to their defaults** (for example volume, Microphone Setup, wake word sensitivity and the XMOS audio settings). Settings you didn't touch, and WiFi, are kept. Check **Microphone Setup** and your audio settings afterwards
- Older releases: see [Going back to older ESP firmware](https://github.com/remcom/Satellite1-ESPHome/blob/develop/docs/XMOS.md#going-back-to-older-esp-firmware) in docs/XMOS.md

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

**Compare versions:** [v2.0.4-beta2...v2.0.4-beta3](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.4-beta2...v2.0.4-beta3)

**ESPHome changelog:** [2026.12.0](https://beta.esphome.io/changelog/2026.12.0/)

**XMOS firmware:** [Satellite1-XMOS v2.0.3](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3)

---

## 💬 Feedback

Especially useful:
- Did the XMOS update on the first boot go through, and was your Microphone Setup kept (especially if you ran Cover off / AEC4)?
- Does switching between Cover on and Cover off work, and does the echo settle within a few seconds while music plays?
- Does **XMOS Firmware** show `, AEC4` with Cover off?
- Does the Ambient Light Calibration Factor bring the reading in line with a lux meter?
- Everything from the beta1 and beta2 lists: music and Sendspin, voice, wake word verification, timers, the LED ring, BLE setup, sensor graphs, firmware updates

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
