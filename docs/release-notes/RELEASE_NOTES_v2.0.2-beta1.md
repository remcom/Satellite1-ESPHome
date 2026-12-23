# 🚀 v2.0.2-beta1

The first beta on top of v2.0.1. It installs **XMOS firmware v2.0.1**, which removes much more echo when stereo music plays on the speaker. It also adds hidden sensors that show how well the echo canceller works. ESPHome stays at **2026.11.1**.

**Why test it:** in the XMOS simulator, echo reduction with stereo music rises from 11–18 dB to 27–31 dB, so the wake word should work better while music plays. On the AEC4 variant, voice direction now keeps working during playback too. These numbers come from simulation, so real-world reports are very welcome.

> [!IMPORTANT]
> ## 🔧 The XMOS is flashed on the first boot
>
> - After the update, the device flashes the XMOS to **v2.0.1** (about a minute; **don't unplug the device**). It keeps the variant you selected
> - **Standard** installs from the image built into the firmware. **AEC4** downloads its image, and falls back to Standard if that download fails
> - Your settings carry over. The new entities are all hidden by default

## What's Changed

### 🔊 Better echo cancellation with stereo music (XMOS v2.0.1)
- **Both XMOS variants now cancel echo against one (mono) reference**, which is what the single speaker actually plays. Before this, the Standard firmware modelled the left and right channels separately. With stereo music on a mono speaker, that never settles on one solution
- **The ESP32 tells the XMOS what the speaker plays.** `Speaker channel output` (*Mono (Left + Right)*, *Left Channel Only* or *Right Channel Only*) is now also sent to the XMOS, when you change it and every time the XMOS (re)connects. Stereo music is cancelled in every setting. In simulation, a mismatched reference left most of the echo in place (~8 dB vs ~28 dB)
- **AEC4: voice direction keeps working while music plays.** It's now measured on the echo-cancelled mics, so a wake word spoken over music is located and the beam can turn to you. Standard still pauses voice direction during playback
- **Voice direction ignores low rumble** (fans, HVAC, traffic): its speech detector now works on 100 Hz high-passed mics
- With the **3.5 mm line-out** and stereo speakers, the echo canceller still only partly removes stereo music. Spoken replies, announcements and timer sounds are mono and are always fully cancelled

See the [XMOS v2.0.1 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.1) for all details.

### 📊 Audio quality sensors (hidden)
New diagnostic sensors that read the XMOS telemetry every 10 s. Enable them on the device page under **Diagnostic**:

| Entity | What it shows |
| --- | --- |
| **XMOS Echo Reduction** | How much speaker sound the echo canceller removes (ERLE), in dB, averaged over its mics. Only meaningful **while something plays**. Roughly 20 dB and up is good |
| **XMOS Echo Reduction Worst Mic** | The same for the mic that removes the least echo |
| **XMOS Echo Reference Drops** | Speaker audio frames the echo canceller missed since the XMOS started. Should stay 0 |
| **XMOS Clipped Samples Voice Channel** | Full-scale output samples on the channel to Home Assistant |
| **XMOS Clipped Samples Wake Word Channel** | The same on the wake word channel. If it rises while you talk, lower **Mic Gain** |

The counters restart when the XMOS restarts. With older XMOS firmware the sensors stay unknown (one warning in the log).

### 💡 Switch to stop the voice assistant LED animations (hidden)
- **Voice Assistant LED Animations Off** (under **Configuration**, disabled by default) keeps the LED ring still while the voice assistant waits, listens, thinks and replies. The ring shows its idle state instead. Errors, timers and the other states still light it
- It's meant for testing: does the spinning ring couple into the mics? If you hear a faint tone in your voice recordings, try with this switch on and let me know

### 🛠️ For people with their own YAML
- `sensor: platform: satellite1` has a new `type: audio_quality` (id `sat1_audio_quality` in `common/xmos_audio.yaml`). Without a `type` it stays the DoA sensor, so existing configs don't change
- New action: `id(satellite1_id).set_ref_mix(satellite1::REF_MIX_DOWNMIX)` (`DOWNMIX`, `LEFT`, `RIGHT`). It needs XMOS v2.0.1; older firmware ignores it
- `xmos_fw_version` is now `"v2.0.1"`

---

## 🔄 Updating to this release

- **From v2.0.1 or v2.0.0:** a normal OTA update, then the XMOS is flashed to v2.0.1 on the first boot (see above)
- **From v1.4.1 or a 2.0 beta:** the same as updating to v2.0.0. See the [v2.0.0 release notes](https://github.com/remcom/Satellite1-ESPHome/releases/tag/v2.0.0)
- **Building yourself:** ESPHome **2026.11.0 or newer**; 2026.11.1 is what this beta is built with. The build downloads the XMOS images from the [v2.0.1 release](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.1), so it needs internet

---

## ↩️ Going back to v2.0.1

Install v2.0.1 again. On the first boot it flashes the XMOS back to v2.0.0 (about a minute), in the variant you selected. Your settings carry over; the new sensors and the LED switch show as unavailable and can be removed.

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

**Compare versions:** [v2.0.1...v2.0.2-beta1](https://github.com/remcom/Satellite1-ESPHome/compare/v2.0.1...v2.0.2-beta1)

**XMOS firmware:** [Satellite1-XMOS v2.0.1](https://github.com/remcom/Satellite1-XMOS/releases/tag/v2.0.1)

**XMOS guide:** [docs/XMOS.md](https://github.com/remcom/Satellite1-ESPHome/blob/v2.0.2-beta1/docs/XMOS.md)

---

## 💬 Feedback

Especially useful:
- Does the wake word work better while music plays? What do **XMOS Echo Reduction** and **XMOS Echo Reduction Worst Mic** show during music, with the cover on or off?
- With **Left Channel Only** or **Right Channel Only**: is music still cancelled?
- **AEC4 users:** does the LED ring point at you when you say the wake word over music?
- Do **XMOS Echo Reference Drops** or the clipped-sample counters rise?

Found a bug or have a feature request? [Open an issue](https://github.com/remcom/Satellite1-ESPHome/issues)!
