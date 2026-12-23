# 🚀 v2.0.2-beta2

The second beta of v2.0.2. It installs **XMOS firmware v2.0.2**, which finds your direction when you say the wake word over a TV or a fan, and keeps the wake word at a steady level whether you say it softly or loudly. ESPHome stays at **2026.11.1**.

**Why test it:** in simulated rooms, the beam used to turn to the TV or fan for almost every wake word. Now 8 of 9 wake words over a TV and 9 of 9 over a fan land within 45° of the talker. A wake word said 5 dB louder than usual no longer clips. These numbers come from simulation, so real-world reports are very welcome.

> [!IMPORTANT]
> ## 🔧 The XMOS is flashed on the first boot
>
> - After the update, the device flashes the XMOS to **v2.0.2** (about a minute; **don't unplug the device**). It keeps the variant you selected
> - **Standard** installs from the image built into the firmware. **AEC4** downloads its image, and falls back to Standard if that download fails
> - Your settings carry over. The new switch is hidden and on by default

## What's Changed

Everything in [v2.0.2-beta1](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2-beta1) is still in this beta. New since beta1:

### 🎯 Wake words are located past a TV or fan (XMOS v2.0.2)
- **Steady noise no longer pulls the beam away.** The direction finder now subtracts the steady noise of the room before it looks for speech. With a fan, 91% of the frames where you talk are now located (before: 10%)
- **A TV that talks all the time isn't picked.** A direction that held all the speech *before* the wake word now counts for nothing when the wake word steers the beam
- **The wake word is located from the right moment.** The XMOS now uses the ~0.75 s before the last ~300 ms (the time a wake word takes to be reported), instead of the last ~1.5 s, and reacts faster, so a TV isn't carried into the start of your wake word
- In simulation, the voice to noise ratio in **Beam** mode rises from 6.8 to 12.0 dB with noise and a fan, and from 3.4 to 4.2 dB with a TV

### 🎚️ Wake Word Level Control (hidden)
- **Wake Word Level Control** (under **Configuration**, disabled by default, **on**) lets the XMOS level the wake word channel. Soft speech is raised by up to 18 dB and loud speech lowered by up to 20 dB, and peaks are softly limited so they never clip
- Before, only about 15 dB of talker level worked: a wake word ~5 dB louder than usual (speaking up, or half the distance) clipped, and a soft one reached the wake word engine very quietly
- It adapts while you talk and holds its level in silence, so it doesn't boost background noise. Shared by both variants. Turn it off to compare with the old fixed gain

### ⏱️ Wake word timing in the log
- After each wake word, the log shows how long it took to reach the XMOS, e.g. `Wake timing #12: last located speech 285 ms (19 frames) before the report; the window skips 300 ms; ...`
- This checks the ~300 ms the XMOS leaves out (see above). How to measure it: [XMOS guide](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2-beta2/docs/XMOS.md#measuring-the-wake-word-timing)

### 🧠 Under the hood (XMOS v2.0.2)
- The XMOS moves from fwk_voice 0.8.0 to its successor **lib_voice 2.0.0**, which frees 27 KB of RAM on tile 0 and 40–86 KB on tile 1. The noise suppressor no longer over-suppresses by up to 6 dB
- In simulation the new echo canceller is a few tenths of a dB weaker on average; let me know if you notice a difference while music plays

See the [XMOS v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2) for all details.

### 🛠️ For people with their own YAML
- New actions: `id(satellite1_id).set_ch1_agc(bool)` (Wake Word Level Control) and `id(satellite1_id).log_wake_timing()`, plus `read_wake_timing(WakeTiming &)`. They need XMOS v2.0.2; older firmware ignores them (the timing is noted once at DEBUG level)
- The new switch has id `xmos_ch1_agc` in `common/xmos_audio.yaml` and is re-sent in `apply_xmos_mic_settings`. `log_wake_timing()` runs in the wake word steering script
- The level control is built for `micro_wake_word_gain_factor: "4"`, which stays the default. With a different gain, turn the switch off
- `xmos_fw_version` is now `"v2.0.2"`

---

## 🔄 Updating to this release

- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.2 on the first boot (see above)
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.11.0 or newer**; 2026.11.1 is what this beta is built with. The build downloads the XMOS images from the [v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2), so it needs internet

---

## ↩️ Going back

- **To v2.0.2-beta1:** install it again. On the first boot it flashes the XMOS back to v2.0.1. The Wake Word Level Control switch shows as unavailable and can be removed
- **To v2.0.1:** install it again. On the first boot it flashes the XMOS back to v2.0.0. The beta's new entities show as unavailable and can be removed

The XMOS keeps the variant you selected, and your settings carry over.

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

**Compare versions:** [v2.0.2-beta1...v2.0.2-beta2](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.2-beta1...v2.0.2-beta2)

**XMOS firmware:** [Satellite1-XMOS v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2-beta2/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- With a TV or fan on: does the LED ring (with **Direction Indicator** on) point at you when you say the wake word? Is the wake word picked up better than with beta1?
- Does the wake word work better when you say it softly, from further away, or loudly up close? Does it change with **Wake Word Level Control** off?
- Your **Wake timing** values: the median and the highest of ~20 wake words in a quiet room (see the [XMOS guide](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2-beta2/docs/XMOS.md#measuring-the-wake-word-timing))
- Do **XMOS Echo Reduction** values while music plays differ from beta1?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
