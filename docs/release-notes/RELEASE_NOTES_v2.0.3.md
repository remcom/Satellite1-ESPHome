# 🚀 v2.0.3

One setting for your microphones. **Microphone Setup** replaces the XMOS firmware variant choice: pick *Cover on* or *Cover off*, and the device installs the matching XMOS firmware with its recommended audio settings. The XMOS firmware stays at **v2.0.2** and ESPHome at **2026.11.1**.

**Why update:** switching between the Standard and Beamforming (AEC4) firmware is now one choice instead of three steps, and AEC4 is no longer experimental. Firmware update checks that fail are retried after 15 minutes instead of 6 hours, and the device keeps spare network sockets so the update check and XMOS download don't fail on a busy device.

> [!IMPORTANT]
> ## 🎙️ Microphone Setup replaces two entities
>
> - **XMOS Firmware Variant** and **Reset XMOS Audio Settings** are gone. They show as unavailable in Home Assistant and can be removed. Update any automations that use them
> - Updating changes nothing: Microphone Setup shows the preset that matches your installed variant and settings, or *Custom* if you changed any of them. The XMOS isn't flashed
> - **Picking Cover on or Cover off reflashes the XMOS right away** when it needs the other variant (about a minute; **don't unplug the device**)

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### 🎙️ Microphone Setup
- **Microphone Setup** (under **Configuration**) picks the XMOS firmware variant and its recommended audio settings in one go:

| Option | Firmware | Mic Mode | Beam Steering | Wake Word Channel | Fast Speech Hold, High-Pass Filter, Wake Word Level Control |
| --- | --- | --- | --- | --- | --- |
| **Cover on (Standard)** *(default)* | Standard | East/West pair | Wake word only | Noise suppressed | On |
| **Cover off (Beamforming, AEC4)** | AEC4 | Beam | Wake word only | Noise suppressed | On |
| **Custom** | Stays as installed | Stay as they are | | | |

- **Picking a preset loads its settings and reflashes the XMOS straight away** if it runs the other variant. **XMOS Firmware Update** shows the progress, and the reason if it fails; press **Install** there to retry. Cover off downloads the AEC4 image, so it needs internet; Cover on never does
- **Changing one of the preset's settings by hand switches Microphone Setup to Custom.** Custom keeps the installed firmware and your settings, and never reflashes. Pick a preset again to go back to its recommended settings
- **Mic Mode** and **Beam Steering** are now hidden by default, like the other tuning settings (only on devices Home Assistant adds from now on). **Mic Gain** and **Direction Indicator** aren't part of the presets and stay visible
- **AEC4 has been tested on hardware** and is no longer marked experimental
- On the first boot after an ESP update that brings a new XMOS release, the XMOS is updated in the variant of your Microphone Setup. With Custom, it keeps the installed variant

### 🌐 More reliable update checks
- **A failed firmware update check is retried every 15 minutes** until it succeeds. Before, Home Assistant kept showing the previous result for 6 hours
- **Spare network sockets for downloads.** ESPHome reserved exactly as many sockets as the API, Sendspin, mDNS and OTA need, and none for the update check, the OTA download or the XMOS image download. Those could fail when every socket was in use. The device now keeps a few spare

### 🧠 Under the hood
- The XMOS flasher uses ESPHome's memory helpers for its page buffers, and the XMOS replies are decoded with the core little-endian helper. No change in behaviour

### 🛠️ For people with their own YAML
- The select `xmos_fw_variant`, the button `xmos_audio_settings_reset`, the globals `xmos_last_variant`, `xmos_settings_standard` and `xmos_settings_aec4`, and the scripts `xmos_set_audio_settings` and `xmos_sync_variant_settings` are removed
- New: the select `xmos_mic_setup` and the scripts `xmos_apply_mic_setup`, `xmos_mic_setup_check` and `xmos_update_target_variant` in `common/xmos_firmware.yaml`. The preset values are the substitutions `xmos_preset_cover_on` and `xmos_preset_cover_off`
- **Adding a setting to the presets:** add it to both preset tuples, to `xmos_apply_mic_setup` and `xmos_mic_setup_check`, and add `- script.execute: xmos_mic_setup_check` to its `on_value`
- The startup hooks of the local and dashboard builds (voice assistant wait, WiFi hooks, boot-time XMOS update) moved to `common/startup_hooks.yaml`. It must stay the first package
- `CONFIG_LWIP_MAX_SOCKETS` is set to `16` in `common/core_board.yaml`

---

## 🔄 Updating to this release

- **From v2.0.2:** a normal OTA update. The XMOS is not flashed; Microphone Setup picks up your current variant and settings
- **From v2.0.2-beta2:** the same; the XMOS firmware is identical
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.2 on the first boot (about a minute, in your current variant). See the [v2.0.2 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2) for what that brings
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.11.0 or newer**; 2026.11.1 is what this release is built with. The build downloads the XMOS images from the [v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2), so it needs internet

---

## ↩️ Going back to v2.0.2

Install v2.0.2 again. The XMOS isn't flashed. **XMOS Firmware Variant** and **Reset XMOS Audio Settings** come back with the values they had before you updated: if that variant isn't the one that runs, **XMOS Firmware Update** offers to switch, and pressing Install there does. Microphone Setup shows as unavailable and can be removed.

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have the four-mic front end, Microphone Setup and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.2...v2.0.3](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.2...v2.0.3)

**XMOS firmware:** [Satellite1-XMOS v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.3/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Did Microphone Setup show the right preset after updating?
- Does switching between Cover on and Cover off work, also when the AEC4 download fails?
- Does the firmware update entity still show updates reliably?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
