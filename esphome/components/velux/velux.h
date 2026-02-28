#pragma once

#include <cinttypes>
#include <vector>

#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/helpers.h"
#include "esphome/components/sx127x/sx127x.h"

namespace esphome {
namespace velux {

class Velux : public Component {
 public:
  float get_setup_priority() const override { return setup_priority::LATE; }
  void setup() override;
  void loop() override;
  void dump_config() override;

  void send(const std::vector<uint8_t> &data);
  void set_sx127x(sx127x::SX127x *sx127x) { this->sx127x_ = sx127x; }

 private:
  sx127x::SX127x *sx127x_{nullptr};
};

}  // namespace velux
}  // namespace esphome
