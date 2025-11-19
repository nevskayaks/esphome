#include "esphome/core/log.h"
#include "velux_cover.h"
#include "esphome/components/velux_utils/velux_utils.h"

namespace esphome {
namespace velux {

using namespace esphome::cover;

static const char *const TAG = "velux.cover";

void VeluxCover::setup() {}

void VeluxCover::control(const cover::CoverCall &call) {
  uint8_t seq[2];
  this->parent_->get_next_sequence_number(seq);

  if (call.get_position().has_value()) {
    if (*call.get_position() == COVER_OPEN) {
      ESP_LOGD(TAG, "Sending OPEN command");
      auto data = up(seq);
      this->parent_->send(data);
    } else if (*call.get_position() == COVER_CLOSED) {
      ESP_LOGD(TAG, "Sending CLOSE command");
      auto data = down(seq);
      this->parent_->send(data);
    }
  }
}

void VeluxCover::dump_config() { ESP_LOGCONFIG(TAG, "Velux Cover:"); }

cover::CoverTraits VeluxCover::get_traits() {
  auto traits = cover::CoverTraits();
  return traits;
}

void VeluxCover::pair() {
  ESP_LOGD(TAG, "Velux pair() called");
  uint8_t seq[2];
  this->parent_->get_next_sequence_number(seq);
  auto data = add(seq);
  this->parent_->send(data);
}

}  // namespace velux
}  // namespace esphome
