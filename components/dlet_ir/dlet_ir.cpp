#include "dlet_ir.h"

#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

namespace esphome {
namespace dlet_ir {

static const char *const TAG = "dlet_ir.climate";

static constexpr uint8_t DLET_FRAME_SIZE = 14;

static constexpr uint16_t DLET_HEADER_MARK = 4200;
static constexpr uint16_t DLET_HEADER_SPACE = 1650;
static constexpr uint16_t DLET_BIT_MARK = 610;
static constexpr uint16_t DLET_ONE_SPACE = 1200;
static constexpr uint16_t DLET_ZERO_SPACE = 370;
static constexpr uint16_t DLET_FOOTER_SPACE = 10000;

static constexpr uint8_t DLET_TEMP_MIN = 16;
static constexpr uint8_t DLET_TEMP_MAX = 30;

static constexpr uint8_t DLET_MODE_FAN_ONLY = 0x01;
static constexpr uint8_t DLET_MODE_DRY = 0x02;
static constexpr uint8_t DLET_MODE_COOL = 0x03;
static constexpr uint8_t DLET_MODE_AUTO = 0x08;

static constexpr uint8_t DLET_FAN_AUTO = 0x00;
static constexpr uint8_t DLET_FAN_LOW = 0x02;
static constexpr uint8_t DLET_FAN_MEDIUM = 0x03;
static constexpr uint8_t DLET_FAN_HIGH = 0x05;

// This frame matches the user's previously working "Klima Aus" Pronto button.
static constexpr uint8_t DLET_OFF_FRAME[DLET_FRAME_SIZE] = {
    0x23, 0xCB, 0x26, 0x01, 0x00, 0x20, 0x01, 0x07, 0x3A, 0x00, 0x00, 0x00, 0x00, 0x77};

void DletIrVaneSelect::control(const std::string &value) {
  if (this->parent_ == nullptr)
    return;
  this->parent_->set_vane_from_select(value);
}

DletIrClimate::DletIrClimate()
    : climate_ir::ClimateIR(DLET_TEMP_MIN, DLET_TEMP_MAX, 1.0f, true, true,
                            {climate::CLIMATE_FAN_AUTO, climate::CLIMATE_FAN_LOW,
                             climate::CLIMATE_FAN_MEDIUM, climate::CLIMATE_FAN_HIGH},
                            {climate::CLIMATE_SWING_OFF, climate::CLIMATE_SWING_VERTICAL}) {}

climate::ClimateTraits DletIrClimate::traits() {
  auto traits = climate::ClimateTraits();
  if (this->sensor_ != nullptr)
    traits.add_feature_flags(climate::CLIMATE_SUPPORTS_CURRENT_TEMPERATURE);
  if (this->humidity_sensor_ != nullptr)
    traits.add_feature_flags(climate::CLIMATE_SUPPORTS_CURRENT_HUMIDITY);

  traits.set_supported_modes({climate::CLIMATE_MODE_OFF, climate::CLIMATE_MODE_COOL, climate::CLIMATE_MODE_DRY,
                              climate::CLIMATE_MODE_FAN_ONLY, climate::CLIMATE_MODE_AUTO});
  traits.set_visual_min_temperature(DLET_TEMP_MIN);
  traits.set_visual_max_temperature(DLET_TEMP_MAX);
  traits.set_visual_temperature_step(1.0f);
  traits.set_supported_fan_modes({climate::CLIMATE_FAN_AUTO, climate::CLIMATE_FAN_LOW,
                                  climate::CLIMATE_FAN_MEDIUM, climate::CLIMATE_FAN_HIGH});
  traits.set_supported_swing_modes({climate::CLIMATE_SWING_OFF, climate::CLIMATE_SWING_VERTICAL});
  return traits;
}

void DletIrClimate::dump_config() {
  LOG_CLIMATE("", "D-LET IR Climate", this);
  ESP_LOGCONFIG(TAG, "  Default vane: %u", this->default_vane_);
  LOG_SELECT("  ", "Vane Select", this->vane_select_);
}

void DletIrClimate::set_vane_select(DletIrVaneSelect *select) {
  this->vane_select_ = select;
  this->publish_vane_();
}

uint8_t DletIrClimate::mode_to_byte_() const {
  switch (this->mode) {
    case climate::CLIMATE_MODE_DRY:
      return DLET_MODE_DRY;
    case climate::CLIMATE_MODE_FAN_ONLY:
      return DLET_MODE_FAN_ONLY;
    case climate::CLIMATE_MODE_AUTO:
      return DLET_MODE_AUTO;
    case climate::CLIMATE_MODE_COOL:
    default:
      return DLET_MODE_COOL;
  }
}

uint8_t DletIrClimate::fan_to_code_() const {
  switch (this->fan_mode.value_or(climate::CLIMATE_FAN_LOW)) {
    case climate::CLIMATE_FAN_AUTO:
      return DLET_FAN_AUTO;
    case climate::CLIMATE_FAN_MEDIUM:
      return DLET_FAN_MEDIUM;
    case climate::CLIMATE_FAN_HIGH:
      return DLET_FAN_HIGH;
    case climate::CLIMATE_FAN_LOW:
    default:
      return DLET_FAN_LOW;
  }
}

uint8_t DletIrClimate::vane_index_() const {
  if (this->swing_mode == climate::CLIMATE_SWING_VERTICAL)
    return 0;
  return this->default_vane_;
}

const char *DletIrClimate::vane_to_option_(uint8_t wane) const {
  switch (wane) {
    case 0:
      return "Auto";
    case 1:
      return "Position 1";
    case 2:
      return "Position 2";
    case 3:
      return "Position 3";
    case 4:
      return "Position 4";
    case 5:
      return "Position 5";
    default:
      return "Position 2";
  }
}

void DletIrClimate::publish_vane_() {
  if (this->vane_select_ == nullptr)
    return;
  this->vane_select_->publish_state(this->vane_to_option_(this->vane_index_()));
}

void DletIrClimate::set_vane_from_select(const std::string &value) {
  if (value == "Auto") {
    this->swing_mode = climate::CLIMATE_SWING_VERTICAL;
  } else if (value == "Position 1") {
    this->default_vane_ = 1;
    this->swing_mode = climate::CLIMATE_SWING_OFF;
  } else if (value == "Position 2") {
    this->default_vane_ = 2;
    this->swing_mode = climate::CLIMATE_SWING_OFF;
  } else if (value == "Position 3") {
    this->default_vane_ = 3;
    this->swing_mode = climate::CLIMATE_SWING_OFF;
  } else if (value == "Position 4") {
    this->default_vane_ = 4;
    this->swing_mode = climate::CLIMATE_SWING_OFF;
  } else if (value == "Position 5") {
    this->default_vane_ = 5;
    this->swing_mode = climate::CLIMATE_SWING_OFF;
  } else {
    ESP_LOGW(TAG, "Unsupported vane option: %s", value.c_str());
    return;
  }

  this->publish_vane_();
  this->publish_state();
  if (this->mode != climate::CLIMATE_MODE_OFF)
    this->transmit_state();
}

void DletIrClimate::checksum_(uint8_t frame[14]) const {
  frame[13] = 0;
  for (uint8_t i = 0; i < 13; i++)
    frame[13] += frame[i];
}

void DletIrClimate::transmit_state() {
  if (this->mode == climate::CLIMATE_MODE_OFF) {
    this->send_frame_(DLET_OFF_FRAME);
    return;
  }

  uint8_t frame[DLET_FRAME_SIZE] = {0x23, 0xCB, 0x26, 0x01, 0x00, 0x24, 0x03,
                                    0x07, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00};

  frame[6] = this->mode_to_byte_();
  frame[7] = 31 - static_cast<uint8_t>(roundf(clamp<float>(this->target_temperature, DLET_TEMP_MIN, DLET_TEMP_MAX)));
  frame[8] = (this->vane_index_() * 0x08) + this->fan_to_code_();
  this->checksum_(frame);
  this->send_frame_(frame);
}

void DletIrClimate::send_frame_(const uint8_t frame[14]) {
  ESP_LOGD(TAG,
           "sending: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
           frame[0], frame[1], frame[2], frame[3], frame[4], frame[5], frame[6], frame[7], frame[8], frame[9],
           frame[10], frame[11], frame[12], frame[13]);

  auto transmit = this->transmitter_->transmit();
  auto *data = transmit.get_data();
  data->set_carrier_frequency(38000);

  data->mark(DLET_HEADER_MARK);
  data->space(DLET_HEADER_SPACE);

  for (uint8_t i = 0; i < DLET_FRAME_SIZE; i++) {
    uint8_t byte = frame[i];
    for (uint8_t bit = 0; bit < 8; bit++) {
      data->mark(DLET_BIT_MARK);
      data->space((byte & (1 << bit)) ? DLET_ONE_SPACE : DLET_ZERO_SPACE);
    }
  }

  data->mark(DLET_BIT_MARK);
  data->space(DLET_FOOTER_SPACE);
  transmit.perform();
}

bool DletIrClimate::parse_frame_(const uint8_t frame[14]) {
  if (frame[0] != 0x23 || frame[1] != 0xCB || frame[2] != 0x26 || frame[3] != 0x01 || frame[4] != 0x00)
    return false;

  bool is_off = true;
  for (uint8_t i = 0; i < DLET_FRAME_SIZE; i++)
    is_off &= frame[i] == DLET_OFF_FRAME[i];
  if (is_off) {
    this->mode = climate::CLIMATE_MODE_OFF;
    this->action = climate::CLIMATE_ACTION_OFF;
    this->publish_state();
    return true;
  }

  uint8_t sum = 0;
  for (uint8_t i = 0; i < 13; i++)
    sum += frame[i];
  if (sum != frame[13]) {
    ESP_LOGV(TAG, "Checksum fail: expected %02X, got %02X", sum, frame[13]);
    return false;
  }

  switch (frame[6]) {
    case DLET_MODE_FAN_ONLY:
      this->mode = climate::CLIMATE_MODE_FAN_ONLY;
      this->action = climate::CLIMATE_ACTION_FAN;
      break;
    case DLET_MODE_DRY:
      this->mode = climate::CLIMATE_MODE_DRY;
      this->action = climate::CLIMATE_ACTION_DRYING;
      break;
    case DLET_MODE_AUTO:
      this->mode = climate::CLIMATE_MODE_AUTO;
      this->action = climate::CLIMATE_ACTION_IDLE;
      break;
    case DLET_MODE_COOL:
    default:
      this->mode = climate::CLIMATE_MODE_COOL;
      this->action = climate::CLIMATE_ACTION_COOLING;
      break;
  }

  this->target_temperature = 31 - frame[7];

  uint8_t fan_code = frame[8] & 0x07;
  uint8_t vane_index = frame[8] >> 3;
  switch (fan_code) {
    case DLET_FAN_AUTO:
      this->fan_mode = climate::CLIMATE_FAN_AUTO;
      break;
    case DLET_FAN_MEDIUM:
      this->fan_mode = climate::CLIMATE_FAN_MEDIUM;
      break;
    case DLET_FAN_HIGH:
      this->fan_mode = climate::CLIMATE_FAN_HIGH;
      break;
    case DLET_FAN_LOW:
    default:
      this->fan_mode = climate::CLIMATE_FAN_LOW;
      break;
  }

  if (vane_index == 0) {
    this->swing_mode = climate::CLIMATE_SWING_VERTICAL;
  } else {
    this->swing_mode = climate::CLIMATE_SWING_OFF;
    if (vane_index <= 5)
      this->default_vane_ = vane_index;
  }

  this->publish_vane_();
  this->publish_state();
  return true;
}

bool DletIrClimate::on_receive(remote_base::RemoteReceiveData data) {
  uint8_t frame[DLET_FRAME_SIZE] = {};

  if (!data.expect_item(DLET_HEADER_MARK, DLET_HEADER_SPACE))
    return false;

  for (uint8_t pos = 0; pos < DLET_FRAME_SIZE; pos++) {
    uint8_t byte = 0;
    for (uint8_t bit = 0; bit < 8; bit++) {
      if (data.expect_item(DLET_BIT_MARK, DLET_ONE_SPACE)) {
        byte |= 1 << bit;
      } else if (!data.expect_item(DLET_BIT_MARK, DLET_ZERO_SPACE)) {
        return false;
      }
    }
    frame[pos] = byte;
  }

  return this->parse_frame_(frame);
}

}  // namespace dlet_ir
}  // namespace esphome
