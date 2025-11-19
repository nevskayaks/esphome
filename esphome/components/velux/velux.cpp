#include "velux.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include "esphome/core/util.h"

namespace esphome {
namespace velux {

static const char *const TAG = "tuya";

void Velux::setup() {}

void Velux::loop() {}

void Velux::dump_config() { ESP_LOGCONFIG(TAG, "Tuya:"); }

}  // namespace velux
}  // namespace esphome
