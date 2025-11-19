#include "esphome/core/log.h"
#include "velux_cover.h"

namespace esphome {
namespace velux {

using namespace esphome::cover;

static const char *const TAG = "velux.cover";

void VeluxCover::setup() {}

void VeluxCover::control(const cover::CoverCall &call) { ESP_LOGE(TAG, "Velux control() called"); }

void VeluxCover::dump_config() { ESP_LOGCONFIG(TAG, "Velux Cover:"); }

cover::CoverTraits VeluxCover::get_traits() {
  auto traits = cover::CoverTraits();
  return traits;
}

void VeluxCover::pair() { ESP_LOGE(TAG, "Velux pair() called"); }

}  // namespace velux
}  // namespace esphome
