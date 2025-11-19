#pragma once

#include "esphome/core/component.h"
#include <vector>

#define MAX_VELUX_FRAME_LEN 32

namespace esphome {
namespace velux {
typedef uint8_t address[3];

struct _header {
  uint8_t CtrlByte1;  // 1
  uint8_t CtrlByte2;  // 1
  address target;     // 3
  address source;     // 3
  uint8_t cmd;        // 1
};

struct _p0x00_14 {
  uint8_t origin;
  uint8_t acei;
  uint8_t main[2];
  uint8_t fp1;
  uint8_t fp2;
  uint8_t sequence[2];
  uint8_t hmac[6];
};

struct _p0x30 {
  uint8_t enc_key[16];
  uint8_t man_id;
  uint8_t data;
  uint8_t sequence[2];
};

union _msg {
  _p0x00_14 p0x00_14;
  _p0x30 p0x30;
};

struct _packet {
  _header header;
  _msg msg;
};

typedef union {
  uint8_t buffer[MAX_VELUX_FRAME_LEN];
  _packet packet;
} Payload;

Payload add(const uint8_t *seq);
std::vector<uint8_t> encode(const Payload &payload);
std::vector<uint8_t> sign(Payload &p, const uint8_t *seq);

Payload down(const uint8_t *seq);

Payload up(const uint8_t *seq);
}  // namespace velux
}  // namespace esphome
