#include "esphome/core/log.h"
#include "velux_cover.h"
#include "esphome/components/velux_utils/velux_utils.h"

namespace esphome {
namespace velux {

using namespace esphome::cover;

static const char *const TAG = "velux.cover";

void VeluxCover::setup() {
  this->pref_ = global_preferences->make_preference<uint16_t>(this->get_object_id_hash());
  uint16_t loaded_sequence;
  if (this->pref_.load(&loaded_sequence)) {
    this->sequence_ = loaded_sequence;
  }
}

void VeluxCover::control(const cover::CoverCall &call) {
  uint8_t seq[] = {this->sequence_ >> 8, this->sequence_ & 0xff};

  if (call.get_position().has_value()) {
    if (*call.get_position() == COVER_OPEN) {
      ESP_LOGD(TAG, "Sending OPEN command");
      auto data = up(seq, this->address_);
      this->parent_->send(data);
    } else if (*call.get_position() == COVER_CLOSED) {
      ESP_LOGD(TAG, "Sending CLOSE command");
      auto data = down(seq, this->address_);
      this->parent_->send(data);
    }
  }
  this->sequence_++;
  this->pref_.save(&this->sequence_);
}

void VeluxCover::dump_config() { ESP_LOGCONFIG(TAG, "Velux Cover:"); }

cover::CoverTraits VeluxCover::get_traits() {
  auto traits = cover::CoverTraits();
  return traits;
}

void VeluxCover::pair() {
  ESP_LOGD(TAG, "Velux pair() called");
  uint8_t seq[] = {this->sequence_ >> 8, this->sequence_ & 0xff};
  auto data = add(seq, this->address_);
  this->parent_->send(data);
  this->sequence_++;
  this->pref_.save(&this->sequence_);
}

}  // namespace velux
}  // namespace esphome
