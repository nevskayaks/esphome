#pragma once

#include <cinttypes>
#include <vector>

#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/helpers.h"

namespace esphome {
namespace velux {

class Velux : public Component {
 public:
  float get_setup_priority() const override { return setup_priority::LATE; }
  void setup() override;
  void loop() override;
  void dump_config() override;

  void send(const std::vector<uint8_t> &data);
  void get_next_sequence_number(uint8_t *seq);

 private:
  uint16_t sequence_number_{0};
};

}  // namespace velux
}  // namespace esphome
