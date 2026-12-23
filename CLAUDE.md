# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an experimental ESPHome fork for the FutureProofHomes Satellite1 hardware (Core Board + HAT). It replaces Snapcast with Sendspin for synchronized multi-room audio.

**Key difference from official firmware:** Uses Sendspin (not Snapcast) for multi-room audio sync.

## Build Commands

```bash
# Set up build environment (creates .venv, installs ESPHome)
source scripts/setup_build_env.sh

# Build firmware
esphome compile config/satellite1.yaml

# Upload to device
esphome upload config/satellite1.yaml

# View logs
esphome logs config/satellite1.yaml

# Lint (same tool versions as upstream ESPHome)
pre-commit run --all-files
pre-commit run --hook-stage manual clang-tidy             # slow, regenerates compile_commands.json
python3 scripts/run_clang_tidy.py --skip-regen <files>   # fast once compile_commands.json is fresh
```

**Firmware variants:**
- `config/satellite1.yaml` - Default (no radar)
- `config/satellite1.ld2410.yaml` - With LD2410 radar
- `config/satellite1.ld2450.yaml` - With LD2450 radar
- `config/satellite1.secure.yaml` - NVS encryption + signed OTA (needs `secure_boot_signing_key.pem`)

## Code Architecture

### Custom Components (local)

**esphome/components/** - the only non-core components:
- `satellite1/` - SPI link to the XMOS (audio settings, DoA, wake word steering, GPIO expander); platforms `sensor` (DoA), `update` (XMOS update entity), `memory_flasher`
- `memory_flasher/` - XMOS flash writer (embedded or downloaded image, md5-checked)

Everything else (i2s_audio full duplex bus, fusb302b, tas2780, pcm5122, resampler microphone, mixer, sendspin, media sources) comes from ESPHome core; the full duplex i2s_audio and fusb302b are new in 2026.11, and voice_assistant `wake_word_audio`, api `on_client_synced` and esp32 `enable_mbedtls_tls13` in 2026.12, hence `min_version: 2026.12.0`. ESP-IDF comes from `version: recommended` (6.1.1 since 2026.12). fusb302b exposes the PD contract and voltage through `text_sensor`/`sensor` platforms, not inline keys.

### Configuration Structure

**config/** - Device YAML configurations:
- `satellite1.yaml` - Standard build: includes `satellite1.common.yaml` + `dashboard_import`
- `satellite1.common.yaml` - Shared by local builds: external_components, OTA/beta channel, boot-time XMOS update (`on_xmos_connected`)
- `satellite1-dashboard.yaml` / `satellite1-remote.yaml` - dashboard adoption / remote compile
- `satellite1.base.yaml` - Base configuration included by all variants
- `common/` - Modular YAML includes (voice_assistant, media_player, led_ring, buttons, etc.)

**YAML pattern:** Uses `!include` for modular configs. The `packages:` key in base config includes components from `common/`.

### XMOS firmware variants

- One XMOS image (`fixed_delay`, embedded in the ESP build) runs both echo cancellation modes, switched over SPI with Echo Cancellation (`xmos_aec_mode`, `set_aec_mode`). Up to XMOS v2.0.2 they were two variants (`fixed_delay`, `aec4`); `xmos_mic_setup_check` migrates from the running variant once. User-facing explanation in `docs/XMOS.md`.
- `common/xmos_firmware.yaml`: Microphone Setup select (`xmos_mic_setup`: Cover on = Standard, Cover off = AEC4, Custom), `xmos_update` entity, preset tuples, install script; `common/xmos_audio.yaml`: mic settings, DoA, beam steering. Picking a preset applies its settings, never reflashes; changing a preset setting by hand flips it to Custom (`xmos_mic_setup_check`).
- The image is fetched by a tag-carrying name (`satellite1_xmos-${xmos_fw_version}.factory.bin`) from `xmos_fw_release_url`, so the build needs internet.
- The XMOS persists nothing: every setting is re-sent from `on_xmos_connected` (`apply_xmos_mic_settings`). New settings must be added there and, if a preset sets them, to the 7-value preset tuples (`xmos_preset_cover_on/off`), `xmos_apply_mic_setup` and `xmos_mic_setup_check`, plus `- script.execute: xmos_mic_setup_check` in the setting's on_value.

### Speaker equalizer

`common/speaker_eq.yaml` builds the filters (profile + bass + treble, max 8) and sends them with `set_speaker_eq` in one message. `apply_output_audio_settings` (`common/media_player.yaml`) must run after every output switch (`router.speaker.switch_output`): it sends the equalizer and the echo reference, which both differ between speaker and line-out. Protocol: `docs/device-control-spi-protocol.md` in Satellite1-XMOS.

### Ethernet (PoE Shoe)

`common/ethernet.yaml` is in every build; there is no PoE variant. ESPHome core probes for a W5500 with a link (`on_link_detected`) and only then starts the driver. Ethernet connecting turns WiFi and BLE off, disconnecting turns them on again. Use `network::is_connected()` instead of WiFi checks in lambdas and scripts.

The W5500 shares `spi_0` with the XMOS, but core runs it in SPI mode 0 and the XMOS needs mode 3. `Satellite1::enable()` therefore owns the chip select and sends one byte before asserting it, so the clock is at its mode 3 idle level. Don't replace it with the plain `SPIDevice::enable()`: XMOS flash writes then fail after any W5500 traffic, including the probe.

## Key Component IDs

Important IDs used across YAML configs:
- `external_media_player` — main media player entity
- `sat1_mics_raw` — raw I2S microphone (48kHz stereo 32-bit)
- `led_ring` — user-facing LED ring (24 LEDs, partition)
- `voice_assistant_leds` — internal partition used for all VA LED effects
- `speaker_dac_tas2780` — TAS2780 amplifier
- `control_leds` — master LED dispatcher script (call whenever state changes)

## Key Conventions

- ESPHome coding standards, C++ style, component patterns, and embedded-systems guidelines: see `.ai/instructions.md` (a copy of upstream ESPHome's `AGENTS.md` — repo-layout specifics there may not apply here)
- ESPHome version pinned in `requirements.txt` (the single source of truth; CI's build workflow passes that version to build-action as the image tag. A dev commit SHA also works if its trailing comment names the matching nightly image tag, e.g. `2026.11.0-dev20261101`; `min_version` in `satellite1.base.yaml` is the floor for dashboard builds. After changing the pin, reinstall with `pip install --force-reinstall --no-deps`)
- Python 3.12-3.14 required (ESPHome constraint: `requires-python = ">=3.12.0,<3.15"`)
- XMOS firmware version defined in `satellite1.base.yaml` (`xmos_fw_version` substitution)
- User docs: `README.md` (feature overview), `docs/XMOS.md` (XMOS settings/variants). Release notes are drafted as `docs/release-notes/RELEASE_NOTES_vX.Y.Z-betaN.md` and follow the previous release's structure

## Release notes structure

The release body is split by CI (`Extract release summary` step in `.github/workflows/build.yaml`): everything **above the first line starting with `## `** (minus the `# ` title line) becomes the manifest `summary` that devices download on every update check and HA shows in the update dialog. The rest is only reachable via the "Release notes" link (`release_url`). A 23 KB summary in v2.0.0 made devices reboot while fetching the manifest, so:

```markdown
# 🚀 vX.Y.Z                      <- title, dropped from the summary

Intro: 1-3 short paragraphs, what this release is and why to update.

> [!WARNING]                     <- optional: only what users MUST know before
> ## ...                         <- updating (reflash, breaking change). Headings
                                    inside `>` callouts are fine
## What's Changed                <- summary ends here; all details below
### ...
## 🔄 Updating / ↩️ Going back / 📦 Firmware variants / 🔗 Full Changelog / 💬 Feedback
```

- Keep the summary part **under ~3 KB** (CI warns and truncates at 4 KB). Check with `awk 'NR==1 && /^# /{next} /^## /{exit} {print}' docs/release-notes/RELEASE_NOTES_vX.Y.Z.md | wc -c`
- The summary must make sense on its own: no in-page anchor links (`#-updating-...`), they don't work in HA. Use absolute URLs
- Never put a line starting with `## ` in the intro; that ends the summary early

## Gotchas

- **`@automation.register_action()` requires `synchronous=`** — use `synchronous=True` when `play()` completes inline (GPIO, I2C); use `synchronous=False` when work is deferred to a FreeRTOS task. Missing this produces a WARNING and disables StringRef optimization.
- **`status_set_error()` takes `LOG_STR()`** — wrap string literals: `status_set_error(LOG_STR("msg"))`. Plain `const char*` is deprecated as of 2026.3 and breaks in 2026.6.
- **`audio_dac` platform pattern** — TAS2780/PCM5122 schemas live in `audio_dac.py`; `__init__.py` is intentionally empty. Action classes must use `cg.Parented.template(...)` and `await cg.register_parented(...)`.
- **XMOS is I2S primary (clock source)** — ESP32 runs as secondary: `i2s_mode: secondary` is set on the microphone and on each i2s speaker (not on the bus), and the `i2s_shared` bus uses `full_duplex: true`. The full duplex TX channel is fixed at 32-bit, so the mixer and router run at `bits_per_sample: 32`. The `add_data_callback()` on `sat1_mics_raw` delivers 48kHz stereo 32-bit, not the 16kHz mono resampler output.
- **Web installer** — `site/` is deployed to GitHub Pages by `.github/workflows/pages.yaml` after each release build (or by hand), with the latest stable bins downloaded from the `latest` release at deploy time; bins are not committed. The browser installer can't fetch release assets directly (no CORS)
- **Dashboard remote compile** — `config/satellite1-remote.yaml` uses `type: git` for local component paths (ESPHome resolves `type: local` relative to user config dir, breaking GitHub-fetched packages). Local builds use `satellite1.yaml` unchanged.
