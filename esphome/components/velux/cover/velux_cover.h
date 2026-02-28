#pragma once

#include "esphome/core/component.h"
#include "esphome/components/velux/velux.h"
#include "esphome/core/preferences.h"
#include "esphome/components/cover/cover.h"

namespace esphome {
namespace velux {

class VeluxCover : public cover::Cover, public Component {
 public:
  void setup() override;
  void dump_config() override;
  void pair();
  void set_velux_parent(Velux *parent) { this->parent_ = parent; }
  void set_sequence(uint16_t sequence) { this->sequence_ = sequence; }
  void set_address(uint32_t address) { this->address_ = address; }

 protected:
  void control(const cover::CoverCall &call) override;
  cover::CoverTraits get_traits() override;

  Velux *parent_;
  optional<uint8_t> control_id_{};
  uint16_t sequence_{0};
  uint32_t address_{0};
  ESPPreferenceObject pref_;
};

}  // namespace velux
}  // namespace esphome
