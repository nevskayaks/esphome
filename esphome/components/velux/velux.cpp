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
  if (this->sx127x_ == nullptr) {
    ESP_LOGE(TAG, "sx127x component not configured!");
    return;
  }
  this->sx127x_->set_mode_tx();
  this->sx127x_->transmit_packet(data);
}

}  // namespace velux
}  // namespace esphome
