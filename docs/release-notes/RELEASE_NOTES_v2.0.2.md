# 🚀 v2.0.2

Better wake words in real rooms. This release installs **XMOS firmware v2.0.2**: the echo canceller removes much more stereo music, the beam finds you when you say the wake word over a TV or a fan, and the wake word stays at a steady level whether you say it softly or loudly. ESPHome stays at **2026.11.1**.

**Why update:** in the XMOS simulator, echo reduction with stereo music rises from 11–18 dB to 27–31 dB. Over a TV, 8 of 9 wake words (over a fan, 9 of 9) now land within 45° of the talker; before, the beam turned to the noise almost every time. A wake word said 5 dB louder than usual no longer clips. It also adds hidden sensors that show how well the echo canceller works.

> [!IMPORTANT]
> ## 🔧 The XMOS is flashed on the first boot
>
> - After the update, the device flashes the XMOS to **v2.0.2** (about a minute; **don't unplug the device**). It keeps the variant you selected
> - **Standard** installs from the image built into the firmware. **AEC4** downloads its image, and falls back to Standard if that download fails
> - Your settings carry over. All new entities are hidden by default
> - **On v2.0.2-beta2?** This release is the same firmware; nothing is flashed again

📖 This is a short summary. For all changes, the new entities and how to go back, open the **Release notes** link.

## What's Changed

Everything from [v2.0.2-beta1](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2-beta1) and [v2.0.2-beta2](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.2-beta2), compared with v2.0.1.

### 🔊 Better echo cancellation with stereo music
- **Both XMOS variants now cancel echo against one (mono) reference**, which is what the single speaker actually plays. Before, the Standard firmware modelled the left and right channels separately. With stereo music on a mono speaker, that never settles on one solution
- **The ESP32 tells the XMOS what the speaker plays.** `Speaker channel output` (*Mono (Left + Right)*, *Left Channel Only* or *Right Channel Only*) is now also sent to the XMOS, when you change it and every time the XMOS (re)connects. Stereo music is cancelled in every setting. In simulation, a mismatched reference left most of the echo in place (~8 dB vs ~28 dB)
- **AEC4: voice direction keeps working while music plays.** It's now measured on the echo-cancelled mics, so a wake word spoken over music is located and the beam can turn to you. Standard still pauses voice direction during playback
- With the **3.5 mm line-out** and stereo speakers, the echo canceller still only partly removes stereo music. Spoken replies, announcements and timer sounds are mono and are always fully cancelled

### 🎯 Wake words are located past a TV or fan
- **Steady noise no longer pulls the beam away.** The direction finder now subtracts the steady noise of the room before it looks for speech. With a fan, 91% of the frames where you talk are now located (before: 10%)
- **A TV that talks all the time isn't picked.** A direction that held all the speech *before* the wake word now counts for nothing when the wake word steers the beam
- **The wake word is located from the right moment.** The XMOS now uses the ~0.75 s before the last ~300 ms (the time a wake word takes to be reported), instead of the last ~1.5 s, and reacts faster, so a TV isn't carried into the start of your wake word
- **Low rumble is ignored** (fans, HVAC, traffic): the speech detector for voice direction works on 100 Hz high-passed mics
- In simulation, the voice to noise ratio in **Beam** mode rises from 6.8 to 12.0 dB with noise and a fan, and from 3.4 to 4.2 dB with a TV

### 🎚️ Wake Word Level Control (hidden)
- **Wake Word Level Control** (under **Configuration**, disabled by default, **on**) lets the XMOS level the wake word channel. Soft speech is raised by up to 18 dB and loud speech lowered by up to 20 dB, and peaks are softly limited so they never clip
- Before, only about 15 dB of talker level worked: a wake word ~5 dB louder than usual (speaking up, or half the distance) clipped, and a soft one reached the wake word engine very quietly
- It adapts while you talk and holds its level in silence, so it doesn't boost background noise. Shared by both variants. Turn it off to compare with the old fixed gain

### 📊 Audio quality sensors (hidden)
New diagnostic sensors that read the XMOS telemetry every 10 s. Enable them on the device page under **Diagnostic**:

| Entity | What it shows |
| --- | --- |
| **XMOS Echo Reduction** | How much speaker sound the echo canceller removes (ERLE), in dB, averaged over its mics. Only meaningful **while something plays**. Roughly 20 dB and up is good |
| **XMOS Echo Reduction Worst Mic** | The same for the mic that removes the least echo |
| **XMOS Echo Reference Drops** | Speaker audio frames the echo canceller missed since the XMOS started. Should stay 0 |
| **XMOS Clipped Samples Voice Channel** | Full-scale output samples on the channel to Home Assistant |
| **XMOS Clipped Samples Wake Word Channel** | The same on the wake word channel. If it rises while you talk, lower **Mic Gain** |

The counters restart when the XMOS restarts.

### 💡 Switch to stop the voice assistant LED animations (hidden)
- **Voice Assistant LED Animations Off** (under **Configuration**, disabled by default) keeps the LED ring still while the voice assistant waits, listens, thinks and replies. The ring shows its idle state instead. Errors, timers and the other states still light it
- It's meant for testing: does the spinning ring couple into the mics? If you hear a faint tone in your voice recordings, try with this switch on and let me know

### ⏱️ Wake word timing in the log
- After each wake word, the log shows how long it took to reach the XMOS, e.g. `Wake timing #12: last located speech 285 ms (19 frames) before the report; the window skips 300 ms; ...`
- This checks the ~300 ms the XMOS leaves out (see above). How to measure it: [XMOS guide](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2/docs/XMOS.md#measuring-the-wake-word-timing)

### 🧠 Under the hood (XMOS)
- The XMOS moves from fwk_voice 0.8.0 to its successor **lib_voice 2.0.0**, which frees 27 KB of RAM on tile 0 and 40–86 KB on tile 1. The noise suppressor no longer over-suppresses by up to 6 dB

See the XMOS [v2.0.1](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.1) and [v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2) releases for all details.

### 🛠️ For people with their own YAML
- `sensor: platform: satellite1` has a new `type: audio_quality` (id `sat1_audio_quality` in `common/xmos_audio.yaml`). Without a `type` it stays the DoA sensor, so existing configs don't change
- New actions: `id(satellite1_id).set_ref_mix(satellite1::REF_MIX_DOWNMIX)` (`DOWNMIX`, `LEFT`, `RIGHT`), `id(satellite1_id).set_ch1_agc(bool)` (Wake Word Level Control) and `id(satellite1_id).log_wake_timing()`, plus `read_wake_timing(WakeTiming &)`. Older XMOS firmware ignores them
- The level control switch has id `xmos_ch1_agc` in `common/xmos_audio.yaml` and is re-sent in `apply_xmos_mic_settings`. `log_wake_timing()` runs in the wake word steering script
- The level control is built for `micro_wake_word_gain_factor: "4"`, which stays the default. With a different gain, turn the switch off
- `xmos_fw_version` is now `"v2.0.2"`

---

## 🔄 Updating to this release

- **From v2.0.2-beta2:** a normal OTA update; the firmware is the same, so the XMOS is not flashed again
- **From v2.0.2-beta1, v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.2 on the first boot (see above)
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.11.0 or newer**; 2026.11.1 is what this release is built with. The build downloads the XMOS images from the [v2.0.2 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2), so it needs internet

---

## ↩️ Going back to v2.0.1

Install v2.0.1 again. On the first boot it flashes the XMOS back to v2.0.0 (about a minute), in the variant you selected. Your settings carry over; the new sensors and switches show as unavailable and can be removed.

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

**Compare versions:** [v2.0.1...v2.0.2](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.1...v2.0.2)

**XMOS firmware:** [Satellite1-XMOS v2.0.2](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.2)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Does the wake word work better while music plays, or with a TV or fan on? Does the LED ring (with **Direction Indicator** on) point at you?
- Does the wake word work better when you say it softly, from further away, or loudly up close? Does it change with **Wake Word Level Control** off?
- What do **XMOS Echo Reduction** and **XMOS Echo Reduction Worst Mic** show during music? Do the drop or clipped-sample counters rise?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
