# 🚀 v2.0.6-beta2

The second beta of v2.0.6 adds experimental support for a **wired network** through the FutureProofHomes **PoE Shoe**, an upcoming add-on board. The same firmware runs with and without the board: without it, your device stays on Wi-Fi. Still built on ESPHome 2026.12.1, with XMOS firmware v2.1.0.

**Why test it:** wired networking hasn't been tested on the board yet. This beta also changes how **every** device talks to the XMOS, so feedback from devices without the board helps too. The speaker equalizer from beta1 still needs testing as well.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **From v2.0.6-beta1:** the XMOS isn't flashed
> - **From v2.0.5 or older:** the XMOS is flashed to v2.1.0 on the first boot (about a minute, no internet needed). **Don't unplug the device** while the LED ring shows the blue progress
>
> Your settings are kept.

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### 🔌 Wired network with the PoE Shoe (experimental)
The PoE Shoe is a FutureProofHomes board that plugs into the HAT and provides power and Ethernet over one cable ([#109](https://github.com/remcom/Satellite1-ESPHome/pull/109)):

- **Ethernet goes first.** With the board and a network cable connected, the device switches to Ethernet and turns Wi-Fi and Bluetooth off
- **Back to Wi-Fi by itself.** Unplug the cable and Wi-Fi comes back on. Bluetooth does too, so you can set up Wi-Fi if you hadn't yet. Neither switch needs a restart, but Home Assistant and Music Assistant have to reconnect
- **New Network Interface sensor** (under **Diagnostic**): *Ethernet* or *Wi-Fi*
- **The LED ring** no longer treats Wi-Fi being off as having no connection
- **No separate firmware.** All four variants support the board

**Without the board** little changes: the device checks for it every 2 seconds, starts about 0.3 s later, and the firmware is about 30 KB larger. Sendspin now reports the device's Ethernet MAC address, also on Wi-Fi. Your player should stay the same one in Music Assistant.

### 🎙️ XMOS communication
- The XMOS shares its connection to the ESP32 with the PoE Shoe, but the two need a different clock setting (SPI mode). Switching between them could corrupt messages to the XMOS, and writes to its flash in particular. The clock is now set before the XMOS starts listening
- This applies to every device, because the check for the board uses the same connection

### 🛠️ For people with their own YAML
- New package `common/ethernet.yaml`, included from `satellite1.base.yaml`. It uses ESPHome's own `ethernet` component on `spi_0`, with GPIO3 (CS), GPIO38 (interrupt) and GPIO2 (reset). **Those pins are no longer free**
- `network:` has the id `network_id` and `priority: [ethernet, wifi]`
- `wifi.connected` and `id(wifi_id).is_connected()` are false on Ethernet. Use `network::is_connected()` in lambdas instead
- The `satellite1` component controls its chip select pin itself (`Satellite1::enable()` / `disable()`)

---

## 🔄 Updating to this release

- **From v2.0.6-beta1:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.5, v2.0.4 or v2.0.4-beta3:** a normal OTA update, then the XMOS is flashed to v2.1.0 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Read the [v2.0.6-beta1 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta1) for the speaker equalizer
- **From v2.0.4-beta2 or beta1, v2.0.3 or older:** read the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) first. **Home Assistant 2026.9 or newer is required**
- **To get betas over the air:** turn on **Beta firmware**
- **Building yourself:** ESPHome **2026.12.0 or newer**; 2026.12.1 is what this release is built with. The build downloads the XMOS image from the [v2.1.0 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0), so it needs internet

---

## ↩️ Going back

- **To v2.0.6-beta1:** install it again. The XMOS isn't flashed and your settings are kept. **Ethernet stops working**, so make sure Wi-Fi is set up first. **Network Interface** shows as unavailable and can be removed
- **To v2.0.5:** the same, and the XMOS is flashed back to v2.0.3 on the first boot (about a minute; **don't unplug the device**). The equalizer, bass and treble entities show as unavailable too
- Older releases: see [Going back to v2.0.3](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) in the v2.0.4 release notes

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

**Compare versions:** [v2.0.6-beta1...v2.0.6-beta2](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.6-beta1...v2.0.6-beta2)

**ESPHome changelog:** [2026.12.1](https://esphome.io/blog/2026/12/16/esphome-2026-12/) (same as v2.0.6-beta1)

**XMOS firmware:** [Satellite1-XMOS v2.1.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0) (same as v2.0.6-beta1)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.6-beta2/docs/XMOS.md)

---

## 💬 Feedback

On any device:
- Do the buttons, microphone settings and equalizer still work?
- If the XMOS was flashed on the first boot, did that go through?
- Is it still the same player in Music Assistant, and in sync with the others?
- Does setting up Wi-Fi over Bluetooth still work on a new or reset device?

With a PoE Shoe:
- Does the device connect over Ethernet after a power cycle and after a restart, also without Wi-Fi set up?
- Does unplugging the cable bring Wi-Fi back, and does plugging it in switch to Ethernet again?
- Do voice and music work on Ethernet, without dropouts?

Everything from the [v2.0.6-beta1 list](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta1) still helps too, especially how the equalizer profiles sound.

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
