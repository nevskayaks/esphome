#pragma once

#include "esphome/core/component.h"
#include <cstdint>
#include <vector>

namespace esphome {
namespace velux {
typedef uint8_t address[3];

std::vector<uint8_t> add(const uint8_t *seq);
std::vector<uint8_t> down(const uint8_t *seq);
std::vector<uint8_t> up(const uint8_t *seq);
}  // namespace velux
}  // namespace esphome
