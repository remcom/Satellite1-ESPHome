# 🚀 v2.0.4-beta2

The second beta of v2.0.4, now built with **ESPHome 2026.12.0b2** (still a beta) on **ESP-IDF 6.1.1**. It brings upstream fixes for audio output and firmware downloads, and the device's sensors no longer flood Home Assistant with tiny changes. Wake word verification from beta1 is unchanged. The XMOS firmware stays at **v2.0.2** and isn't flashed.

**Why test it:** if beta1 gave you audio dropouts or a failed update download, check whether this beta fixes them. Everything from beta1 still needs testing too.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **Home Assistant 2026.9 or newer is required** (as in beta1). Older versions remove and recreate every entity of the device
> - **Going back to v2.0.3 or older resets some settings** to their defaults: switches, numbers and selects saved while a v2.0.4 beta ran. WiFi stays. Check your settings after going back

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link. For wake word verification, see the [v2.0.4-beta1 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4-beta1).

## What's Changed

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

### ⬆️ ESPHome 2026.12.0b2
- **Audio output recovers after a hiccup:** after a buffer underrun, the I2S output resyncs, and each buffer is written in one call ([esphome#23812](https://github.com/esphome/esphome/pull/23812))
- **More reliable downloads:** when following a redirect, the HTTP client now closes the first connection before opening the next one. GitHub release downloads always redirect, so this covers firmware updates and the AEC4 XMOS image ([esphome#23921](https://github.com/esphome/esphome/pull/23921))
- **Download watchdog sized to the firmware:** the HTTP request watchdog follows the firmware's task watchdog setting instead of a fixed value ([esphome#23776](https://github.com/esphome/esphome/pull/23776))
- WiFi settings are read once at start-up instead of every time WiFi turns on ([esphome#23821](https://github.com/esphome/esphome/pull/23821))
- Callbacks are stored in one block of memory, which saves RAM ([esphome#23753](https://github.com/esphome/esphome/pull/23753))
- The ESP-IDF 6.1 component validation warnings are hidden from the build output ([esphome#23748](https://github.com/esphome/esphome/pull/23748))

### 🛠️ For people with their own YAML
- The sensors in `common/hat_sensors.yaml` and `common/core_board.yaml` have `delta` and `heartbeat` filters (`period: 5min`, `optimistic: true`, so a change isn't held back until the next interval) and matching `accuracy_decimals`. `ambient_light` uses the long form with a `name:` now
- `requirements.txt` pins `esphome==2026.12.0b2`; `min_version` stays `2026.12.0`

---

## 🔄 Updating to this release

- **From v2.0.4-beta1:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.3 or v2.0.2:** a normal OTA update. The XMOS isn't flashed. Read the [v2.0.4-beta1 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4-beta1) first (Home Assistant 2026.9 or newer, settings format)
- **From v2.0.2-beta2:** the same; the XMOS firmware is identical
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.2 on the first boot (about a minute, in your current variant; **don't unplug the device**). See the [v2.0.2 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2)
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.12.0b2 or newer** (in Home Assistant: the ESPHome Device Builder beta). The build downloads the XMOS images from the [v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2), so it needs internet

---

## ↩️ Going back

- **To v2.0.4-beta1:** install it again. Nothing is reset
- **To v2.0.3:** install it again. The XMOS isn't flashed. ESPHome 2026.12 stores small settings in a new format that v2.0.3 can't read, so **switches, numbers and selects saved while a v2.0.4 beta ran go back to their defaults** (for example volume, Microphone Setup, wake word sensitivity and the XMOS audio settings). Settings you didn't touch, and WiFi, are kept. Check **Microphone Setup** and your audio settings afterwards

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

**Compare versions:** [v2.0.4-beta1...v2.0.4-beta2](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.4-beta1...v2.0.4-beta2)

**ESPHome changelog:** [2026.12.0](https://beta.esphome.io/changelog/2026.12.0/)

**XMOS firmware:** [Satellite1-XMOS v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2)

---

## 💬 Feedback

Especially useful:
- Did audio dropouts or failed update downloads from beta1 go away?
- Do the sensor graphs in Home Assistant still follow real changes (a room warming up, lights turning on) quickly enough?
- Everything from the beta1 list: music and Sendspin, voice, wake word verification, timers, the LED ring, BLE setup, firmware and XMOS updates

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
