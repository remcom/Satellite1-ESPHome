# 🚀 v2.0.6-beta1

The first beta of v2.0.6 adds a **speaker equalizer**: a correction profile for the built-in speaker, plus **bass and treble** for the speaker and the line-out separately. It runs on the XMOS, with the new **XMOS firmware v2.1.0**. Still built on ESPHome 2026.12.1.

**Why test it:** the equalizer is new and still needs testing on real devices. It is **off by default**: pick your crossover under **Speaker Equalizer** to hear the difference. This beta also fixes a silent speaker after switching to it from Home Assistant with a cable in the line-out.

> [!WARNING]
> ## ⚠️ Before you update
>
> **The XMOS is flashed to v2.1.0 on the first boot** (about a minute, no internet needed). **Don't unplug the device** while the LED ring shows the blue progress. Your settings are kept.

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

### 🎙️ XMOS firmware v2.1.0
- Adds the equalizer and its limiter. See the [XMOS v2.1.0 release notes](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0)
- **Playback through the XMOS takes 6 ms longer**, also with the equalizer off. Sendspin plays 6 ms earlier to make up for it, so the delay you set in Music Assistant should stay valid

### 🐛 Fixes
- **No more silent speaker after `switch_to_speaker` with a cable in the line-out.** The amplifier and the line-out DAC were woken and powered down based on the jack, not on the output in use. Once the amplifier had powered down, the next playback woke the line-out DAC instead
- **Better echo reference on the line-out.** The echo canceller followed **Speaker channel output**, which only applies to the built-in speaker. With *Left* or *Right Channel Only* selected, it missed the other channel on the line-out. It now always uses the mix of left and right there

### 🛠️ For people with their own YAML
- `xmos_fw_version` is `v2.1.0`. **Don't combine this release with older XMOS firmware:** the equalizer does nothing there, and Sendspin plays 6 ms too early
- New package `common/speaker_eq.yaml`, included from `satellite1.base.yaml`, with the `apply_speaker_eq` script
- New scripts `apply_output_audio_settings` and `apply_echo_reference` in `common/media_player.yaml`. If you switch outputs yourself with `router.speaker.switch_output`, run `apply_output_audio_settings` afterwards
- `sendspin_media_source` sets `fixed_delay: 6ms`
- New in the `satellite1` component: `set_speaker_eq()` and `read_speaker_eq_status()`
- CI: every pull request now validates the config of all four firmware variants

### 📚 Documentation
- [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.6-beta1/docs/XMOS.md#speaker-equalizer) has a new section on the speaker equalizer

---

## 🔄 Updating to this release

- **From v2.0.5, v2.0.4 or v2.0.4-beta3:** a normal OTA update, then the XMOS is flashed to v2.1.0 on the first boot from the image in the ESP firmware (about a minute, no internet needed; **don't unplug the device**). Microphone Setup and your audio settings are kept
- **From v2.0.4-beta2 or beta1, v2.0.3 or older:** read the [v2.0.4 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) first. **Home Assistant 2026.9 or newer is required**
- **To get betas over the air:** turn on **Beta firmware**
- **Building yourself:** ESPHome **2026.12.0 or newer**; 2026.12.1 is what this release is built with. The build downloads the XMOS image from the [v2.1.0 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0), so it needs internet

---

## ↩️ Going back to v2.0.5

Install v2.0.5 again. On the first boot the XMOS is flashed back to v2.0.3 (about a minute; **don't unplug the device**). The equalizer, bass and treble entities show as unavailable and can be removed. Your other settings are kept.

Older releases: see [Going back to v2.0.3](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.4) in the v2.0.4 release notes.

---

## 📦 Firmware variants

| Variant | Description |
| --- | --- |
| `satellite1` | Default build, no radar |
| `satellite1.ld2410` | With LD2410 radar |
| `satellite1.ld2450` | With LD2450 radar |
| `satellite1.secure` | Encrypted credential storage + signature-verified OTA |

All variants have the speaker equalizer, the four-mic front end, Microphone Setup with both echo cancellation modes, wake word verification and 24-bit music.

---

## 🔗 Full Changelog

**Compare versions:** [v2.0.5...v2.0.6-beta1](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.5...v2.0.6-beta1)

**ESPHome changelog:** [2026.12.1](https://esphome.io/blog/2026/12/16/esphome-2026-12/) (same as v2.0.5)

**XMOS firmware:** [Satellite1-XMOS v2.1.0](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.1.0)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.6-beta1/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Did the XMOS update on the first boot go through, and were your settings kept?
- Which crossover do you have, and how does its profile sound compared to Off? Any distortion at high volume?
- Do the bass and treble settings change when you plug in and unplug the line-out, and are they back after a reboot?
- Is the device still in sync with your other Sendspin players, without changing the delay in Music Assistant?
- Does the wake word still work while music plays with the equalizer on?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
