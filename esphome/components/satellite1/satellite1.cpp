#include "satellite1.h"
#include "esphome/core/application.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

#include <cmath>
#include <cstring>

namespace esphome::satellite1 {

static const char *const TAG = "Satellite1";

static constexpr uint32_t CONNECTION_RETRY_INTERVAL_MS = 1000;
static constexpr uint32_t XMOS_RESET_PULSE_MS = 100;
static constexpr uint32_t XMOS_RESET_TIMEOUT_ID = 0;
static constexpr size_t FW_VERSION_STR_MAX_LEN = 32;

// Indexed by pin / XMOS_GPIO_PINS_PER_PORT
static const char *const PORT_NAMES[] = {"INPUT_A", "INPUT_B", "OUTPUT_A"};

void Satellite1::setup() {
  // Taken over from the SPI delegate, see enable()
  this->select_pin_ = this->cs_;
  this->cs_ = nullptr;
  this->select_pin_->setup();
  this->select_pin_->digital_write(true);
  this->spi_setup();
  this->enable();
  this->transfer_byte(0);
  this->disable();

  if (this->xmos_rst_pin_ != nullptr) {
    this->xmos_rst_pin_->setup();
  }

  memset(this->xmos_fw_version_, 0, sizeof(this->xmos_fw_version_));
  this->dfu_get_fw_version_();
}

void Satellite1::enable() {
  SPIDevice::enable();
  this->transfer_byte(0);
  this->select_pin_->digital_write(false);
}

void Satellite1::disable() {
  this->select_pin_->digital_write(true);
  SPIDevice::disable();
}

void Satellite1::dump_config() {
  ESP_LOGCONFIG(TAG, "Satellite1:");
  LOG_PIN("  XMOS Reset Pin: ", this->xmos_rst_pin_);
  ESP_LOGCONFIG(TAG, "  XMOS Status: %s", this->status_string().c_str());
}

void Satellite1::loop() {
  // Only the detection phase needs the loop; it is re-enabled by restart_detection_().
  if (this->state_ != SAT_DETACHED_STATE) {
    this->disable_loop();
    return;
  }

  const uint32_t now = App.get_loop_component_start_time();
  if (now - this->last_attempt_timestamp_ <= CONNECTION_RETRY_INTERVAL_MS) {
    return;
  }
  this->last_attempt_timestamp_ = now;

  if (this->connection_attempts_ >= MAX_CONNECTION_ATTEMPTS) {
    // Give up. connection_attempts_ stays at MAX_CONNECTION_ATTEMPTS, which is what
    // the on_xmos_no_response filter checks for. Disable the loop before notifying so a callback
    // that restarts detection synchronously isn't overridden.
    ESP_LOGW(TAG, "XMOS not responding after %u attempts", MAX_CONNECTION_ATTEMPTS);
    this->disable_loop();
    this->notify_state_();
    this->finish_xmos_reset_();
    return;
  }

  this->connection_attempts_++;
  if (this->check_for_xmos_()) {
    this->state_ = SAT_XMOS_CONNECTED_STATE;
    this->connection_attempts_ = 0;
    this->disable_loop();
    this->notify_state_();
    this->finish_xmos_reset_();
  }
}

const char *xmos_fw_variant_to_str(XMOSFwVariant variant) {
  switch (variant) {
    case XMOS_FW_VARIANT_FIXED_DELAY:
      return "fixed_delay";
    case XMOS_FW_VARIANT_BYPASS:
      return "bypass";
    case XMOS_FW_VARIANT_AEC4:
      return "aec4";
    default:
      return "unknown";
  }
}

static const char *prerelease_str(uint8_t pre_idx) {
  switch (pre_idx) {
    case 1:
      return "alpha";
    case 2:
      return "beta";
    case 3:
      return "rc";
    case 4:
      return "dev";
    case 0:  // fallthrough
    default:
      return "";
  }
}

void Satellite1::format_fw_version_(char *buffer, size_t len) const {
  const uint8_t *v = this->xmos_fw_version_;
  size_t pos = buf_append_printf(buffer, len, 0, "v%u.%u.%u", v[0], v[1], v[2]);
  const char *pre_release = prerelease_str(v[3]);
  if (pre_release[0] != '\0') {
    pos = buf_append_printf(buffer, len, pos, "-%s", pre_release);
  }
  if (v[4]) {
    buf_append_printf(buffer, len, pos, ".%u", v[4]);
  }
}

std::string Satellite1::status_string() {
  switch (this->state_) {
    case SAT_XMOS_CONNECTED_STATE: {
      char buffer[FW_VERSION_STR_MAX_LEN];
      this->format_fw_version_(buffer, sizeof(buffer));
      std::string status(buffer);
      status += " (";
      status += xmos_fw_variant_to_str(this->xmos_fw_variant_);
      if (this->aec_mode_ == AEC_MODE_RAW_MICS) {
        status += ", AEC4";
      }
      status += ')';
      return status;
    }
    case SAT_FLASH_CONNECTED_STATE:
      return "Flashing Mode";
    case SAT_DETACHED_STATE:
    default:
      if (this->connection_attempts_ < MAX_CONNECTION_ATTEMPTS) {
        return "Detecting XMOS";
      }
      return "XMOS not responding";
  }
}

bool Satellite1::request_status_register_update() {
  bool ret = this->transfer(0, 0, nullptr, 0);
  return ret;
}

bool Satellite1::transfer(uint8_t resource_id, uint8_t command, uint8_t *payload, uint8_t payload_len) {
  if (this->spi_flash_direct_access_enabled_) {
    return false;
  }
  if (payload == nullptr && payload_len > 0) {
    return false;
  }

  // Use class member buffer instead of stack allocation
  uint8_t *send_recv_buf = this->spi_transfer_buffer_;
  memset(send_recv_buf, 0, sizeof(this->spi_transfer_buffer_));

  int status_report_dummies = std::max<int>(0, DC_STATUS_REGISTER::REGISTER_LEN - payload_len - 1);

  int attempts = 3;
  do {
    send_recv_buf[0] = resource_id;
    send_recv_buf[1] = command;
    send_recv_buf[2] = payload_len + !!(command & CONTROL_CMD_READ_BIT);
    if (payload_len > 0) {
      memcpy(&send_recv_buf[3], payload, payload_len);
    }
    this->enable();
    this->transfer_array(&send_recv_buf[0], payload_len + 3 + status_report_dummies);
    this->disable();
    vTaskDelay(1);
  } while (send_recv_buf[0] == CONTROL_COMMAND_IGNORED_IN_DEVICE && attempts-- > 0);

  if (send_recv_buf[0] == CONTROL_COMMAND_IGNORED_IN_DEVICE) {
    return false;
  }

  // XMOS not responding at all
  if ((send_recv_buf[0] + send_recv_buf[1] + send_recv_buf[2]) == 0) {
    return false;
  }

  // Got status register report
  if (send_recv_buf[0] == DC_RESOURCE::CNTRL_ID && send_recv_buf[1] != DC_RET_STATUS::PAYLOAD_AVAILABLE) {
    memcpy(this->dc_status_register_, &send_recv_buf[2], DC_STATUS_REGISTER::REGISTER_LEN);
  }

  if (command & CONTROL_CMD_READ_BIT) {
    attempts = 3;
    do {
      memset(send_recv_buf, 0, payload_len + 3);
      this->enable();
      this->transfer_array(&send_recv_buf[0], payload_len + 3);
      this->disable();
      vTaskDelay(1);
    } while (send_recv_buf[0] == CONTROL_COMMAND_IGNORED_IN_DEVICE && attempts-- > 0);

    if (send_recv_buf[0] == CONTROL_COMMAND_IGNORED_IN_DEVICE) {
      return false;
    }

    // Device control protocol 0x11 frames read responses as [PAYLOAD_AVAILABLE, status, data...],
    // older XMOS firmware as [status, data...]. A rejected read (e.g. an unknown resource) gets a
    // status-only frame.
    if (send_recv_buf[0] == DC_RET_STATUS::STATUS_ONLY_FRAME) {
      ESP_LOGV(TAG, "Read %u/0x%02X failed with status %u", resource_id, command, send_recv_buf[1]);
      return false;
    }
    const uint8_t *data = &send_recv_buf[1];
    if (send_recv_buf[0] == DC_RET_STATUS::PAYLOAD_AVAILABLE) {
      if (send_recv_buf[1] != DC_RET_STATUS::CMD_SUCCESS) {
        ESP_LOGV(TAG, "Read %u/0x%02X failed with status %u", resource_id, command, send_recv_buf[1]);
        return false;
      }
      data = &send_recv_buf[2];
    }

    if (payload_len > 0) {
      memcpy(payload, data, payload_len);
    }
  }

  return true;
}

bool Satellite1::digital_read_hw(uint8_t pin) {
  // A failed update keeps the last known port values, which digital_read_cache() returns. Reporting
  // a failure instead would read as low, i.e. as pressed for the inverted buttons.
  this->request_status_register_update();
  return true;
}

bool Satellite1::digital_read_cache(uint8_t pin) {
  // The GPIO_PORT_* status registers follow the pin banks: INPUT_A, INPUT_B, OUTPUT_A
  const uint8_t port_value =
      this->dc_status_register_[DC_STATUS_REGISTER::GPIO_PORT_IN_A + pin / XMOS_GPIO_PINS_PER_PORT];
  return (port_value & (1 << (pin % XMOS_GPIO_PINS_PER_PORT))) != 0;
}

void Satellite1::digital_write_hw(uint8_t pin, bool value) {
  if (pin < XMOS_GPIO_FIRST_OUTPUT_PIN) {
    ESP_LOGE(TAG, "Pin %u is on a read only port", pin);
    return;
  }
  uint8_t payload[2] = {static_cast<uint8_t>(pin % XMOS_GPIO_PINS_PER_PORT), value};
  this->transfer(DC_RESOURCE::GPIO_PORT_OUT_A, GPIO_SERVICER_CMD_SET_PIN, payload, sizeof(payload));
}

bool Satellite1::read_doa(DoaResult &result) {
  // Read command: the payload is only used as receive buffer, but it is clocked out first.
  uint8_t resp[AUDIO_DOA_PAYLOAD_LEN]{};
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::GET_DOA, resp, sizeof(resp))) {
    return false;
  }
  result.azimuth = encode_value_le<uint16_t>(&resp[0]);
  result.confidence = resp[2];
  result.valid = (resp[3] & AUDIO_DOA_FLAG_VALID) != 0;
  result.updated = (resp[3] & AUDIO_DOA_FLAG_UPDATED) != 0;
  if (result.azimuth >= 360) {
    // The transfer worked but the payload is garbage, treat it as no direction.
    ESP_LOGD(TAG, "Ignoring direction with invalid azimuth %u", result.azimuth);
    result.valid = false;
  }
  return true;
}

bool Satellite1::read_audio_quality(AudioQuality &quality) {
  uint8_t resp[AUDIO_QUALITY_PAYLOAD_LEN]{};
  if (!this->transfer(DC_RESOURCE::STATS, DC_STATS_CMD::GET_AUDIO_QUALITY, resp, sizeof(resp))) {
    return false;
  }
  if (resp[0] != AUDIO_QUALITY_VERSION) {
    ESP_LOGV(TAG, "Unknown audio quality payload version %u", resp[0]);
    return false;
  }
  auto u32 = [&resp](size_t at) { return encode_value_le<uint32_t>(&resp[at]); };
  quality.aec_channels = std::min<uint8_t>(resp[1], AUDIO_QUALITY_MAX_AEC_CHANNELS);
  quality.output_channels = resp[2];
  quality.flags = resp[3];
  quality.sequence = u32(4);
  quality.ref_drops_oldest = u32(8);
  quality.ref_drops_newest = u32(12);
  for (size_t ch = 0; ch < AUDIO_QUALITY_MAX_AEC_CHANNELS; ch++) {
    quality.erle_cdb[ch] = encode_value_le<int16_t>(&resp[16 + 2 * ch]);
  }
  quality.clips[0] = u32(24);
  quality.clips[1] = u32(28);
  return true;
}

bool Satellite1::read_wake_timing(WakeTiming &timing) {
  uint8_t resp[AUDIO_WAKE_TIMING_PAYLOAD_LEN]{};
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::GET_WAKE_TIMING, resp, sizeof(resp))) {
    return false;
  }
  if (resp[0] != AUDIO_WAKE_TIMING_VERSION) {
    ESP_LOGV(TAG, "Unknown wake timing payload version %u", resp[0]);
    return false;
  }
  timing.handled = (resp[1] & AUDIO_WAKE_TIMING_FLAG_HANDLED) != 0;
  timing.located = (resp[1] & AUDIO_WAKE_TIMING_FLAG_LOCATED) != 0;
  timing.sequence = encode_value_le<uint16_t>(&resp[2]);
  timing.newest_age = encode_value_le<uint16_t>(&resp[4]);
  timing.window_results = resp[6];
  timing.latency_frames = resp[7];
  return true;
}

void Satellite1::log_wake_timing() {
  WakeTiming timing{};
  if (!this->read_wake_timing(timing)) {
    if (!this->wake_timing_unsupported_logged_) {
      ESP_LOGD(TAG, "The XMOS firmware doesn't report the wake word timing");
      this->wake_timing_unsupported_logged_ = true;
    }
    return;
  }
  if (!timing.handled || (this->wake_timing_seen_ && timing.sequence == this->wake_timing_sequence_)) {
    ESP_LOGD(TAG, "The XMOS hasn't handled the wake word yet");
    return;
  }
  this->wake_timing_seen_ = true;
  this->wake_timing_sequence_ = timing.sequence;
  if (timing.newest_age == AUDIO_WAKE_TIMING_NO_AGE) {
    ESP_LOGI(TAG, "Wake timing #%u: no located speech before the wake word", timing.sequence);
    return;
  }
  // In a quiet room the newest located speech is the end of the wake word
  ESP_LOGI(TAG,
           "Wake timing #%u: last located speech %u ms (%u frames) before the report; the window skips %u ms; "
           "%u DOA results in the window, %s",
           timing.sequence, timing.newest_age * XMOS_FRAME_MS, timing.newest_age, timing.latency_frames * XMOS_FRAME_MS,
           timing.window_results, timing.located ? "located" : "not located");
}

bool Satellite1::set_mic_gain(uint8_t gain_db) {
  if (gain_db > XMOS_MIC_GAIN_DB_MAX) {
    ESP_LOGE(TAG, "Mic gain %u dB out of range (max %u dB)", gain_db, XMOS_MIC_GAIN_DB_MAX);
    return false;
  }
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_MIC_GAIN, &gain_db, 1);
}

bool Satellite1::set_mic_mode(XMOSMicMode mode) {
  if (mode > MIC_MODE_LAST) {
    ESP_LOGE(TAG, "Unknown mic mode %u", mode);
    return false;
  }
  uint8_t payload = mode;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_MIC_MODE, &payload, 1);
}

bool Satellite1::read_beam_azimuth(uint16_t &azimuth) {
  // Read command: the payload is only used as receive buffer, but it is clocked out first.
  uint8_t resp[AUDIO_BEAM_PAYLOAD_LEN]{};
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::GET_BEAM, resp, sizeof(resp))) {
    return false;
  }
  azimuth = encode_value_le<uint16_t>(&resp[0]);
  if (azimuth >= 360 && azimuth != XMOS_NO_BEAM) {
    ESP_LOGD(TAG, "Ignoring beam with invalid azimuth %u", azimuth);
    return false;
  }
  return true;
}

bool Satellite1::set_ch1_tap(XMOSCh1Tap tap) {
  if (tap > CH1_TAP_LAST) {
    ESP_LOGE(TAG, "Unknown channel 1 tap %u", tap);
    return false;
  }
  uint8_t payload = tap;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_CH1_TAP, &payload, 1);
}

bool Satellite1::set_ic_fast_hold(bool enable) {
  uint8_t payload = enable;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_IC_FAST_HOLD, &payload, 1);
}

bool Satellite1::set_hpf(bool enable) {
  uint8_t payload = enable;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_HPF, &payload, 1);
}

bool Satellite1::set_ch1_agc(bool enable) {
  uint8_t payload = enable;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_CH1_AGC, &payload, 1);
}

bool Satellite1::set_steer_policy(XMOSSteerPolicy policy) {
  if (policy > STEER_POLICY_LAST) {
    ESP_LOGE(TAG, "Unknown steering policy %u", policy);
    return false;
  }
  uint8_t payload = policy;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_STEER_POLICY, &payload, 1);
}

bool Satellite1::set_ref_mix(XMOSRefMix mix) {
  if (mix > REF_MIX_LAST) {
    ESP_LOGE(TAG, "Unknown echo reference mix %u", mix);
    return false;
  }
  uint8_t payload = mix;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_REF_MIX, &payload, 1);
}

bool Satellite1::set_aec_mode(XMOSAecMode mode) {
  if (mode > AEC_MODE_LAST) {
    ESP_LOGE(TAG, "Unknown echo canceller mode %u", mode);
    return false;
  }
  uint8_t payload = mode;
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_AEC_MODE, &payload, 1)) {
    return false;
  }
  this->aec_mode_ = mode;
  return true;
}

bool Satellite1::set_speaker_eq(float preamp_db, float ceiling_db, const SpeakerEqFilter *filters, size_t count) {
  if (count > AUDIO_SPEAKER_EQ_MAX_FILTERS) {
    ESP_LOGE(TAG, "Speaker equalizer has %zu filters (max %u)", count, AUDIO_SPEAKER_EQ_MAX_FILTERS);
    return false;
  }
  auto put_u16 = [](uint8_t *at, uint16_t value) {
    at[0] = value & 0xFF;
    at[1] = value >> 8;
  };
  uint8_t payload[AUDIO_SPEAKER_EQ_PAYLOAD_LEN]{};
  payload[0] = AUDIO_SPEAKER_EQ_VERSION;
  payload[1] = static_cast<uint8_t>(static_cast<int8_t>(lroundf(clamp(preamp_db, -24.0f, 12.0f) * 2.0f)));
  payload[2] = static_cast<uint8_t>(lroundf(clamp(-ceiling_db, 0.0f, 12.0f) * 2.0f));
  for (size_t i = 0; i < count; i++) {
    uint8_t *record = &payload[AUDIO_SPEAKER_EQ_HEADER_LEN + i * AUDIO_SPEAKER_EQ_FILTER_LEN];
    record[0] = filters[i].type;
    put_u16(&record[1], filters[i].frequency);
    put_u16(&record[3], static_cast<uint16_t>(static_cast<int16_t>(lroundf(filters[i].gain_db * 100.0f))));
    put_u16(&record[5], static_cast<uint16_t>(lroundf(filters[i].q * 100.0f)));
  }
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_SPEAKER_EQ, payload, sizeof(payload))) {
    return false;
  }
  // Writes don't return their result, so ask for it
  SpeakerEqStatus status{};
  if (!this->read_speaker_eq_status(status)) {
    ESP_LOGD(TAG, "The XMOS firmware has no speaker equalizer");
    return false;
  }
  if (status.result != 0) {
    ESP_LOGW(TAG, "The XMOS rejected the speaker equalizer settings: %s",
             status.result == 2 ? "too much boost" : "invalid value");
    return false;
  }
  return true;
}

bool Satellite1::read_speaker_eq_status(SpeakerEqStatus &status) {
  uint8_t resp[AUDIO_SPEAKER_EQ_STATUS_PAYLOAD_LEN]{};
  if (!this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::GET_SPEAKER_EQ_STATUS, resp, sizeof(resp))) {
    return false;
  }
  if (resp[0] != AUDIO_SPEAKER_EQ_STATUS_VERSION) {
    ESP_LOGV(TAG, "Unknown speaker equalizer status version %u", resp[0]);
    return false;
  }
  status.state = static_cast<SpeakerEqState>(resp[1]);
  status.result = resp[2];
  status.limited_db = encode_value_le<uint16_t>(&resp[4]) / 100.0f;
  status.time_us = encode_value_le<uint16_t>(&resp[6]);
  status.max_time_us = encode_value_le<uint16_t>(&resp[8]);
  return true;
}

bool Satellite1::notify_wake_word(bool detected) {
  uint8_t payload = detected;
  return this->transfer(DC_RESOURCE::AUDIO, DC_AUDIO_CMD::SET_WAKE_EVENT, &payload, 1);
}

void Satellite1::set_spi_flash_direct_access_mode(bool enable) {
  if (this->xmos_rst_pin_ == nullptr) {
    ESP_LOGE(TAG, "XMOS reset pin not set, can't switch flash access mode");
    return;
  }
  // Holding the XMOS in reset hands the SPI flash over to the ESP32.
  this->cancel_timeout(XMOS_RESET_TIMEOUT_ID);
  this->xmos_rst_pin_->digital_write(enable);
  const bool was_enabled = this->spi_flash_direct_access_enabled_;
  this->spi_flash_direct_access_enabled_ = enable;
  if (enable) {
    this->state_ = SAT_FLASH_CONNECTED_STATE;
    this->notify_state_();
    // The XMOS is held in reset for flash access, a pending reset won't be followed by a detection.
    this->finish_xmos_reset_();
  } else if (was_enabled) {
    this->restart_detection_();
  }
}

void Satellite1::restart_detection_() {
  this->state_ = SAT_DETACHED_STATE;
  this->connection_attempts_ = 0;
  // Give the XMOS time to boot before the first probe.
  this->last_attempt_timestamp_ = millis();
  this->enable_loop();
  this->notify_state_();
}

void Satellite1::finish_xmos_reset_() {
  this->xmos_reset_in_progress_ = false;
  if (this->xmos_reset_done_callback_) {
    auto on_done = std::move(this->xmos_reset_done_callback_);
    this->xmos_reset_done_callback_ = nullptr;
    on_done();
  }
}

bool Satellite1::dfu_get_fw_version_() {
  // Read command: the payload is only used as receive buffer, but it is clocked out
  // first, so don't send uninitialized stack memory.
  uint8_t version_resp[XMOS_FW_VERSION_LEN]{};
  if (!this->transfer(DC_RESOURCE::DFU_CONTROLLER, DC_DFU_CMD::GET_VERSION, version_resp, sizeof(version_resp))) {
    ESP_LOGW(TAG, "Requesting XMOS version failed");
    return false;
  }

  memcpy(this->xmos_fw_version_, version_resp, sizeof(this->xmos_fw_version_));
  this->dfu_get_fw_variant_();
  // The XMOS starts in its default mode, until set_aec_mode() changes it
  this->aec_mode_ = AEC_MODE_FRONTEND_FIRST;
  char buffer[FW_VERSION_STR_MAX_LEN];
  this->format_fw_version_(buffer, sizeof(buffer));
  ESP_LOGI(TAG, "XMOS Firmware Version: %s (%s)", buffer, xmos_fw_variant_to_str(this->xmos_fw_variant_));

  return true;
}

void Satellite1::dfu_get_fw_variant_() {
  uint8_t variant_resp[1]{};
  if (!this->transfer(DC_RESOURCE::DFU_CONTROLLER, DC_DFU_CMD::GET_VARIANT, variant_resp, sizeof(variant_resp))) {
    // CONTROL_BAD_COMMAND from firmware older than v2.0.0-beta.2, which only came as fixed_delay
    ESP_LOGD(TAG, "XMOS firmware doesn't report its variant, assuming fixed_delay");
    this->xmos_fw_variant_ = XMOS_FW_VARIANT_FIXED_DELAY;
    return;
  }
  this->xmos_fw_variant_ = static_cast<XMOSFwVariant>(variant_resp[0]);
}

bool Satellite1::check_for_xmos_() {
  if (!this->dfu_get_fw_version_()) {
    return false;
  }
  const uint8_t compare_zeros[XMOS_FW_VERSION_LEN] = {0};
  return (memcmp(this->xmos_fw_version_, compare_zeros, sizeof(compare_zeros)) != 0);
}

void Satellite1::xmos_hardware_reset(std::function<void()> &&on_done) {
  if (this->xmos_rst_pin_ == nullptr) {
    ESP_LOGE(TAG, "XMOS reset pin not set, can't reset XMOS");
  } else if (this->spi_flash_direct_access_enabled_) {
    ESP_LOGW(TAG, "XMOS flash is being accessed, refusing to reset XMOS");
  } else if (this->xmos_reset_in_progress_) {
    ESP_LOGW(TAG, "XMOS reset already in progress");
  } else {
    ESP_LOGI(TAG, "Resetting XMOS");
    this->xmos_reset_in_progress_ = true;
    this->xmos_reset_done_callback_ = std::move(on_done);
    this->xmos_rst_pin_->digital_write(true);
    // Report the XMOS as detached right away. The first probe is only sent
    // CONNECTION_RETRY_INTERVAL_MS after the reset line was released.
    this->restart_detection_();
    this->set_timeout(XMOS_RESET_TIMEOUT_ID, XMOS_RESET_PULSE_MS, [this]() {
      this->xmos_rst_pin_->digital_write(false);
      this->last_attempt_timestamp_ = millis();
    });
    return;
  }
  if (on_done) {
    on_done();
  }
}

}  // namespace esphome::satellite1

// Defined by hand instead of with ESPHOME_EXPANDER_PIN_SUMMARY, which only prints the pin number
ESPHOME_EXPANDER_PIN_SUMMARY_DECL(esphome::satellite1::Satellite1) {
  using namespace esphome::satellite1;
  return buf_append_printf(buffer, len, 0, "%s pin %u via XMOS", PORT_NAMES[this->pin_ / XMOS_GPIO_PINS_PER_PORT],
                           this->pin_ % XMOS_GPIO_PINS_PER_PORT);
}
