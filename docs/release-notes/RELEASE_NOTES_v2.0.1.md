# 🚀 v2.0.1

A small maintenance release on top of v2.0.0. It moves to **ESPHome 2026.11.1**, makes the firmware update check more robust, and turns off the diagnostic entities that v2.0.0 enabled by accident. The XMOS firmware stays at **v2.0.0**, so this update **does not reflash the XMOS**.

**Why update:** the update dialog in Home Assistant now shows a short summary instead of the full release notes. With the full v2.0.0 notes, some devices rebooted while checking for updates. You also get ESPHome's fixes for voice assistant responses and HTTPS downloads.

After the update, **13 debug entities show as unavailable** in Home Assistant: the heap and loop-time sensors, Device Info, Reset Reason, the XMOS flash/erase/reset buttons and Restart (Safe Mode). You can remove them. The normal Restart button and the XMOS Firmware Update entity stay.

## What's Changed

### 🔁 Update check
- **Shorter release summary in the OTA manifest.** Devices download the manifest on every update check, and v2.0.0's 23 KB release notes made some of them reboot while fetching it. CI now puts only the short summary at the top of the release notes into the manifest (4 KB at most). The full notes stay behind the **Release notes** link in the update dialog

### 🧹 Debug package off by default
- `common/debug.yaml` was enabled in every build by mistake. It's opt-in again, like the other optional packages. This removes these entities:
  - Sensors: `Heap Free`, `Heap Max Block`, `Heap Min Free`, `Heap Fragmentation`, `Loop Time`, `Free PSRAM`
  - Text sensors: `Device Info`, `Reset Reason`
  - Buttons: `Restart Sat1 (Safe Mode)`, `XMOS Hardware Reset`, `XMOS Flash v2.0.0`, `XMOS Flash Embedded FW`, `XMOS Erase Chip`
- The normal **Restart** button and the **XMOS Firmware Update** entity stay. Safe mode itself is still enabled (the device enters it after repeated failed boots)
- To get the entities back in your own build, uncomment `debug: !include common/debug.yaml` under `packages:` in `satellite1.base.yaml`
- Saves about 650 bytes of RAM and 6 KB of flash

### ⬆️ ESPHome 2026.11.1
Relevant fixes for the Satellite1 from the [ESPHome 2026.11.1 release](https://github.com/esphome/esphome/releases/tag/2026.11.1):
- **Voice assistant:** a response that's stopped before playback starts now finishes properly instead of leaving the pipeline hanging ([esphome#22848](https://github.com/esphome/esphome/pull/22848))
- **HTTPS downloads:** the watchdog is extended during the TLS handshake, which helps the update check and the AEC4 XMOS image download on slow connections ([esphome#23047](https://github.com/esphome/esphome/pull/23047))
- **Sendspin:** only one copy of libsodium is linked when several components need it ([esphome#22897](https://github.com/esphome/esphome/pull/22897), [esphome#22799](https://github.com/esphome/esphome/pull/22799))
- **Logger:** `boot_log_level` follows the global log level by default ([esphome#22786](https://github.com/esphome/esphome/pull/22786))

### 📝 Docs and tooling
- README: v2.0.0 is the stable release; the early-beta warning was replaced with an upgrade note
- yamllint bumped to v1.38.0 to match upstream ESPHome

---

## 🔄 Updating to this release

- **From v2.0.0:** a normal OTA update. The XMOS is not touched, and all your settings carry over. Remove the 13 debug entities in Home Assistant if you like
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. The XMOS is flashed to v2.0.0 on the first boot (about a minute; don't unplug the device). See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0) for details
- **Building yourself:** ESPHome **2026.11.0 or newer** still works; 2026.11.1 is recommended

---

## ↩️ Going back to v2.0.0

Install v2.0.0 again; nothing else changes. The debug entities come back. Going back to v1.4.1 works as described in the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0).

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have the four-mic front end, the XMOS firmware variant choice and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.0...v2.0.1](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.0...v2.0.1)

**XMOS firmware:** [Satellite1-XMOS v2.0.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.0) (unchanged)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.1/docs/XMOS.md)

---

## 💬 Feedback

Especially useful: does the update dialog in Home Assistant now show the short summary, and does the update check run without reboots? If you saw voice responses get stuck after being interrupted, is that fixed?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
