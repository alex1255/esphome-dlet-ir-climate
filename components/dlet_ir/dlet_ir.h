#pragma once

#include "esphome/components/climate_ir/climate_ir.h"
#include "esphome/components/select/select.h"

namespace esphome {
namespace dlet_ir {

class DletIrClimate;

class DletIrVaneSelect : public select::Select {
 public:
  void set_parent(DletIrClimate *parent) { this->parent_ = parent; }

 protected:
  void control(const std::string &value) override;

  DletIrClimate *parent_{nullptr};
};

class DletIrClimate : public climate_ir::ClimateIR {
 public:
  DletIrClimate();

  climate::ClimateTraits traits() override;
  void dump_config() override;
  void set_default_vane(uint8_t wane) { this->default_vane_ = wane > 5 ? 2 : wane; }
  void set_vane_select(DletIrVaneSelect *select);
  void set_vane_from_select(const std::string &value);

 protected:
  void transmit_state() override;
  bool on_receive(remote_base::RemoteReceiveData data) override;

  uint8_t default_vane_{2};
  DletIrVaneSelect *vane_select_{nullptr};

  uint8_t mode_to_byte_() const;
  uint8_t fan_to_code_() const;
  uint8_t vane_index_() const;
  const char *vane_to_option_(uint8_t wane) const;
  void publish_vane_();
  void checksum_(uint8_t frame[14]) const;
  void send_frame_(const uint8_t frame[14]);
  bool parse_frame_(const uint8_t frame[14]);
};

}  // namespace dlet_ir
}  // namespace esphome
