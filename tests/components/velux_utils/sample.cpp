#pragma once
#include <vector>
#include <cstdint>
#include <format>
#include <cstring>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "esphome/components/velux_utils/velux_utils.h"

namespace esphome::uart::testing {

std::string bytes_to_hex(std::vector<uint8_t> data) {
  std::string hex_string;
  hex_string.reserve(data.size() * 3);  // Reserve space for 2 characters per byte

  for (const auto &byte_val : data) {
    hex_string += std::format("{:02X} ", byte_val);
  }

  if (data.size() == 0) {
    return "";
  }
  return hex_string.erase(hex_string.size() - 1);
}

TEST(VeluxComponentTest, EncodeDown) {
  uint8_t seq[] = {0x03, 0xD4};
  auto res = esphome::velux::down(seq);
  EXPECT_EQ(bytes_to_hex(res), "F6 20 00 00 3F 13 50 BB 00 01 43 C8 00 00 00 03 D4 4E 41 2B 43 11 B8");
}

TEST(VeluxComponentTest, EncodeAdd) {
  uint8_t seq[] = {0x03, 0xD7};
  auto res = esphome::velux::add(seq);
  EXPECT_EQ(bytes_to_hex(res),
            "FC 20 00 00 3F 13 50 BB 30 F8 14 1C 7C 66 79 A8 86 7E C2 8C 91 AF BD 75 30 01 01 03 D7");
}

TEST(VeluxComponentTest, EncodeUp) {
  uint8_t seq[] = {0x03, 0xD5};
  auto res = esphome::velux::up(seq);
  EXPECT_EQ(bytes_to_hex(res), "F6 20 00 00 3F 13 50 BB 00 01 43 00 00 00 00 03 D5 09 46 22 61 50 C5");
}

// TODO
// frame assembler
// mac sinature
// command encoder
// full encoder?

}  // namespace esphome::uart::testing
