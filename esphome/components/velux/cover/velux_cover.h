#pragma once

#include "esphome/core/component.h"
#include "esphome/components/velux/velux.h"
#include "esphome/components/cover/cover.h"

namespace esphome {
namespace velux {

class VeluxCover : public cover::Cover, public Component {
 public:
  void setup() override;
  void dump_config() override;
  void pair();
  void set_velux_parent(Velux *parent) { this->parent_ = parent; }

 protected:
  void control(const cover::CoverCall &call) override;
  cover::CoverTraits get_traits() override;

  Velux *parent_;
  optional<uint8_t> control_id_{};
};

}  // namespace velux
}  // namespace esphome
