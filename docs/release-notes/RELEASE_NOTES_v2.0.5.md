# 🚀 v2.0.5

A small update on top of v2.0.4: built on **ESPHome 2026.12.1**, still with **XMOS firmware v2.0.3**. The XMOS isn't flashed and your settings are kept.

**Why update:** Music Assistant can now sync the **built-in speaker** with your other Sendspin players. Before, the delay could only be adjusted with a cable in the line-out, so the speaker showed as "Set by hand" and played about 45–50 ms late. ESPHome 2026.12.1 brings upstream fixes for the Home Assistant connection, WiFi and logging. Devices with **Beta firmware** turned on now get stable releases too.

> [!NOTE]
> Sendspin stores **one** delay for the device, not one per output. If you switch between the built-in speaker and the line-out, sync the speaker again in Music Assistant.

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### 🔊 Music Assistant sync on the built-in speaker
- **The Sendspin static delay can be adjusted on both outputs** ([#103](https://github.com/remcom/Satellite1-ESPHome/issues/103), [#104](https://github.com/remcom/Satellite1-ESPHome/pull/104)). Before, it could only be adjusted while a cable was in the line-out. On the built-in speaker the device reported a delay of 0 ms and ignored the delay Music Assistant sent, so Music Assistant 2.11's speaker sync couldn't correct the speaker's ~45–50 ms lag and showed it as "Set by hand"
- **One delay for both outputs.** Sendspin stores a single value for the device. After switching between the built-in speaker and the line-out, sync the speaker again in Music Assistant
- The official firmware does the same since v0.2.2 ([FutureProofHomes/Satellite1-ESPHome#589](https://github.com/FutureProofHomes/Satellite1-ESPHome/pull/589))

### ⬆️ ESPHome 2026.12.1
- Fixes in upstream ESPHome that apply to the Satellite1:
  - **WiFi:** ESP-IDF 6's WPA3 compatible mode is off by default again ([esphome#24421](https://github.com/esphome/esphome/pull/24421))
  - **Home Assistant connection:** a remembered link-local client is dialled on the current network interface ([esphome#24342](https://github.com/esphome/esphome/pull/24342)), and connections without an encryption key are closed when the provisioning window closes ([esphome#24430](https://github.com/esphome/esphome/pull/24430))
  - **Logger:** thread names are copied within the bounds of their buffer ([esphome#24407](https://github.com/esphome/esphome/pull/24407))
- No changes to the audio, voice or LED components

### 🧪 Beta channel follows stable releases
- **Devices with Beta firmware turned on are now offered stable releases** when the stable release is at least as new as the latest beta ([#105](https://github.com/remcom/Satellite1-ESPHome/pull/105)). Before, they stayed on the last beta (the beta channel still serves v2.0.4-beta3). When a newer beta is out, the beta channel keeps it, so beta users aren't offered a downgrade
- Old files on the release channels are now actually removed when a new release is published

### 🛠️ For people with their own YAML
- The `sendspin.media_source.enable_static_delay_adjustment` / `disable_static_delay_adjustment` actions are gone from the line-out jack hooks (`common/media_player.yaml`) and the WiFi `on_connect` hook (`common/startup_hooks.yaml`). `sendspin_media_source` sets `static_delay_adjustable: true` (the default)
- Lint tools: ruff 0.17.6, matching upstream ESPHome

---

## 🔄 Updating to this release

- **From v2.0.4:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.4-beta3:** the same
- **From v2.0.4-beta2 or beta1, v2.0.3 or older:** read the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) first. **Home Assistant 2026.9 or newer is required**, and the XMOS is flashed to v2.0.3 on the first boot (about a minute, no internet needed; **don't unplug the device**)
- **Building yourself:** ESPHome **2026.12.0 or newer**; 2026.12.1 is what this release is built with. The build downloads the XMOS image from the [v2.0.3 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3), so it needs internet

---

## ↩️ Going back to v2.0.4

Install v2.0.4 again. The XMOS isn't flashed and your settings are kept. The built-in speaker's delay goes back to 0 ms and can't be synced by Music Assistant; the line-out keeps the delay it has.

Older releases: see [Going back to v2.0.3](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) in the v2.0.4 release notes.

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

**Compare versions:** [v2.0.4...v2.0.5](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.4...v2.0.5)

**ESPHome changelog:** [2026.12.1](https://esphome.io/blog/2026/12/16/esphome-2026-12/)

**XMOS firmware:** [Satellite1-XMOS v2.0.3](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.3)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.5/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Does Music Assistant's speaker sync now set a delay for the built-in speaker, and does it stay in sync with your other players?
- After switching to the line-out and back, does syncing again work?
- With Beta firmware turned on: were you offered v2.0.5?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
