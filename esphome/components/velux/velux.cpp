#include "velux.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include "esphome/core/util.h"

namespace esphome {
namespace velux {

static const char *const TAG = "velux";

void Velux::setup() {}

void Velux::loop() {}

void Velux::dump_config() { ESP_LOGCONFIG(TAG, "Velux:"); }

void Velux::send(const std::vector<uint8_t> &data) {
  ESP_LOGD(TAG, "Sending Velux frame: %s", format_hex_pretty(data).c_str());
  // TODO: actually send data
}

void Velux::get_next_sequence_number(uint8_t *seq) {
  this->sequence_number_++;
  seq[0] = (this->sequence_number_ >> 8) & 0xFF;
  seq[1] = this->sequence_number_ & 0xFF;
}

}  // namespace velux
}  // namespace esphome
