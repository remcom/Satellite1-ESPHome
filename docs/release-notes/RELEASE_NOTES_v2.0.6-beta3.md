# 🚀 v2.0.6-beta3

The third beta of v2.0.6 is a small one: it moves to **ESPHome 2026.12.2** and cleans up the project. There are no new features or settings. The speaker equalizer from beta1 and the experimental wired network (PoE Shoe) from beta2 are unchanged, and so is XMOS firmware v2.1.0.

**Why test it:** ESPHome 2026.12.2 has a newer version of the library that lets Home Assistant and Music Assistant find your device on the network (mDNS). Please check that both still find it. The equalizer and wired network from the earlier betas still need testing too.

> [!WARNING]
> ## ⚠️ Before you update
>
> - **From v2.0.6-beta1 or beta2:** the XMOS isn't flashed
> - **From v2.0.5 or older:** the XMOS is flashed to v2.1.0 on the first boot (about a minute, no internet needed). **Don't unplug the device** while the LED ring shows the blue progress
>
> Your settings are kept.

📖 This is a short summary. For all changes and how to go back, open the **Release notes** link.

## What's Changed

### ⬆️ ESPHome 2026.12.2
A patch release on top of 2026.12.1 ([#110](https://github.com/remcom/Satellite1-ESPHome/pull/110)). What matters for the Satellite1:

- **Finding the device on the network:** the mDNS library goes from 1.15.0 to 1.16.1
- **Text handling:** invalid characters are replaced when text is written as JSON
- ESP-IDF stays at 6.1.1

### 🧹 Cleanup
None of this should change how your device works ([#111](https://github.com/remcom/Satellite1-ESPHome/pull/111), [#98](https://github.com/remcom/Satellite1-ESPHome/pull/98)):

- Removed three unused functions from the `satellite1` and `memory_flasher` components
- The README compares this fork with the current FutureProofHomes releases
- All release notes since v2.0.1 are now in [`docs/release-notes/`](https://github.com/remcom/Satellite1-ESPHome/tree/v2.0.6-beta3/docs/release-notes)
- Releases no longer add the firmware files to git. The web installer will get them from the latest stable release instead, starting with the final v2.0.6. Its address stays the same

### 🛠️ For people with their own YAML
- `improv_ble` moved from `satellite1.common.yaml` and `satellite1-remote.yaml` to `common/wifi_improv.yaml`, which both already include. If you have your own copy of either file, remove the `improv_ble` block from it, otherwise its actions run twice
- `get_dc_status()` (`satellite1`), `failed_after_erase()` and `get_requested_action()` (`memory_flasher`) are gone. This only matters if your own lambdas call them

---

## 🔄 Updating to this release

- **From v2.0.6-beta2:** a normal OTA update. The XMOS isn't flashed and your settings are kept
- **From v2.0.6-beta1:** the same. Read the [v2.0.6-beta2 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta2) for the wired network and the XMOS communication fix
- **From v2.0.5, v2.0.4 or v2.0.4-beta3:** a normal OTA update, then the XMOS is flashed to v2.1.0 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Read the [v2.0.6-beta1 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta1) for the speaker equalizer as well
- **From v2.0.4-beta2 or beta1, v2.0.3 or older:** read the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) first. **Home Assistant 2026.9 or newer is required**
- **To get betas over the air:** turn on **Beta firmware**
- **Building yourself:** ESPHome **2026.12.0 or newer**; 2026.12.2 is what this release is built with. The build downloads the XMOS image from the [v2.1.0 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0), so it needs internet

---

## ↩️ Going back

- **To v2.0.6-beta2:** install it again. The XMOS isn't flashed and your settings are kept
- **To v2.0.6-beta1:** the same, but **Ethernet stops working**, so make sure Wi-Fi is set up first. **Network Interface** shows as unavailable and can be removed
- **To v2.0.5:** as for beta1, and the XMOS is flashed back to v2.0.3 on the first boot (about a minute; **don't unplug the device**). The equalizer, bass and treble entities show as unavailable too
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

**Compare versions:** [v2.0.6-beta2...v2.0.6-beta3](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.6-beta2...v2.0.6-beta3)

**ESPHome changelog:** [2026.12.2](https://github.com/esphome/esphome/releases/tag/2026.12.2) (v2.0.6-beta2 used 2026.12.1)

**XMOS firmware:** [Satellite1-XMOS v2.1.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0) (same as v2.0.6-beta2)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.6-beta3/docs/XMOS.md)

---

## 💬 Feedback

New in this beta:
- Does Home Assistant still find the device after the update, and after a restart?
- Does Music Assistant still see it as the same player?
- Does setting up Wi-Fi over Bluetooth still work on a new or reset device?

Still open from the earlier betas:
- How do the equalizer profiles, bass and treble sound? See the [v2.0.6-beta1 list](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta1)
- With a PoE Shoe: does Ethernet work, and does it switch to and from Wi-Fi? See the [v2.0.6-beta2 list](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.6-beta2)

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
