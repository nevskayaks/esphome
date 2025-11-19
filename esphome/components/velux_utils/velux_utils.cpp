#include "velux_utils.h"
#include <sstream>
#include <cstring>
#include <CommonCrypto/CommonCrypto.h>
#include <CommonCrypto/CommonHMAC.h>
#include <CommonCrypto/CommonDigest.h>

namespace esphome {
namespace velux {

#define KEY "7ced5fd96eba100c06f0b680867dc01a"
#define TRANSFER_KEY "34c3466ed88f4e8e16aa473949884373"

std::vector<uint8_t> hex_to_bytes(const std::string &hex_string) {
  std::vector<uint8_t> bytes;
  bytes.reserve(hex_string.length() / 2);

  for (size_t i = 0; i < hex_string.length(); i += 2) {
    int byte_val;
    std::istringstream(hex_string.substr(i, 2)) >> std::hex >> byte_val;
    bytes.push_back(static_cast<uint8_t>(byte_val));
  }
  return bytes;
}

Payload create_packet() {
  Payload p = {.packet = {.header = {
                              .CtrlByte1 = 0xe0u | (sizeof(_header) - 1), .CtrlByte2 = 0x20u /* LPM=1 */
                          }}};
  return p;
}

std::tuple<uint8_t, uint8_t> computeChecksum(uint8_t frame_byte, uint8_t chksum1, uint8_t chksum2) {
  uint8_t tmpchksum = frame_byte ^ chksum2;
  chksum2 = ((chksum1 & 0x7f) << 1) & 0xffu;
  if (tmpchksum >= 0x80)
    chksum2 |= 1;

  if ((chksum1 & 0x80) == 0)
    return std::make_tuple(chksum2, (tmpchksum << 1) & 0xff);

  return std::make_tuple(chksum2 ^ 0x55, ((tmpchksum << 1) ^ 0x5b) & 0xff);
}

std::vector<uint8_t> constructInitialValue(const std::vector<uint8_t> &frame_data, const uint8_t *sequence_number) {
  std::vector<uint8_t> initial_value(16, 0x55);
  initial_value[8] = 0;
  initial_value[9] = 0;
  size_t i = 0;
  while (i < frame_data.size()) {
    std::tie(initial_value[8], initial_value[9]) = computeChecksum(frame_data[i], initial_value[8], initial_value[9]);
    if (i < 8)
      initial_value[i] = frame_data[i];
    i++;
  }
  initial_value[10] = sequence_number[0];
  initial_value[11] = sequence_number[1];
  return initial_value;
}

std::string bytes_to_hex(const uint8_t *bytes, size_t len) {
  std::string hex_str;
  hex_str.reserve(len * 2);
  char buf[3];
  for (size_t i = 0; i < len; ++i) {
    snprintf(buf, sizeof(buf), "%02x", bytes[i]);
    hex_str += buf;
  }
  return hex_str;
}

std::vector<uint8_t> sign(Payload &p, const uint8_t *seq) {
  std::vector<uint8_t> aes_key = hex_to_bytes(KEY);

  std::vector<uint8_t> frame_data = std::vector(&p.packet.header.cmd, &p.packet.header.cmd + 6 + 1);
  std::vector<uint8_t> aes_iv = constructInitialValue(frame_data, seq);
  printf("frame_data:\n%s\n%s\n%s\n", bytes_to_hex(frame_data.data(), frame_data.size()).c_str(),
         bytes_to_hex(aes_iv.data(), aes_iv.size()).c_str(), bytes_to_hex(aes_key.data(), aes_key.size()).c_str());

  std::vector<uint8_t> dataOut(kCCBlockSizeAES128);

  size_t output_size = 0;
  CCCrypt(kCCEncrypt, kCCAlgorithmAES128, kCCOptionECBMode, aes_key.data(), aes_key.size(), nullptr, aes_iv.data(),
          aes_iv.size(), dataOut.data(), dataOut.size(), &output_size);

  // CCHmac(kCCHmacAlgSHA1, aes_key.data(), aes_key.size(), aes_iv.data(), aes_iv.size(), dataOut.data());
  printf("hmac:%s\n", bytes_to_hex(dataOut.data(), dataOut.size()).c_str());

  return std::vector(dataOut.begin(), dataOut.begin() + 6);
}

std::vector<uint8_t> sign_key(const uint8_t *address) {
  std::vector<uint8_t> key = hex_to_bytes(KEY);
  std::vector<uint8_t> aes_key = hex_to_bytes(TRANSFER_KEY);

  std::vector<uint8_t> aes_iv = std::vector(16, (uint8_t) 0);
  for (int i = 0; i < 13; i += 3) {
    aes_iv[i] = address[0];
    aes_iv[i + 1] = address[1];
    aes_iv[i + 2] = address[2];
  }
  aes_iv[15] = address[0];

  std::vector<uint8_t> dataOut(16);
  size_t output_size = 0;

  CCCryptorRef cryptor_ref = nullptr;
  CCCryptorStatus status = CCCryptorCreateWithMode(kCCEncrypt,          // CCOperation: Encrypt
                                                   kCCModeCFB,          // CCMode: Explicitly set CFB mode
                                                   kCCAlgorithmAES128,  // CCAlgorithm: AES
                                                   ccNoPadding,         // CCBlockSize: CFB-128 equivalent (16 bytes)
                                                   aes_iv.data(),       // IV data
                                                   aes_key.data(),      // Key data
                                                   aes_key.size(),      // Key size
                                                   nullptr, 0, 0,
                                                   0,            // CCOptions: No padding needed for CFB (set to 0)
                                                   &cryptor_ref  // Pointer to the created cryptor object
  );

  status = CCCryptorUpdate(cryptor_ref, key.data(), key.size(), dataOut.data(), dataOut.size(), &output_size);

  CCCryptorRelease(cryptor_ref);

  return std::vector(dataOut.begin(), dataOut.begin() + output_size);
}

Payload _move(uint8_t param, const uint8_t *seq) {
  Payload p = create_packet();
  p.packet.header.CtrlByte1 += sizeof(_p0x00_14);
  p.packet.header.cmd = 0x00;
  address src = {0x13, 0x50, 0xBB};
  address dst = {0x00, 0x00, 0x3F};
  std::memcpy(p.packet.header.target, dst, sizeof(dst));
  std::memcpy(p.packet.header.source, src, sizeof(src));
  p.packet.msg.p0x00_14 = {/*origin = */ 0x01,
                           /* acei = */ 0x43,
                           //  /* acei = */ 0x61,
                           /* main = */ {param, 0x00},
                           /* fp1 = */ 0x00,
                           /* fp2 = */ 0x00,
                           /* sequence = */ {seq[0], seq[1]}};
  auto hmac = sign(p, seq);
  std::memcpy(p.packet.msg.p0x00_14.hmac, hmac.data(), sizeof(p.packet.msg.p0x00_14.hmac));
  return p;
}

Payload add(const uint8_t *seq) {
  Payload p = create_packet();
  p.packet.header.CtrlByte1 += sizeof(_p0x30);
  p.packet.header.cmd = 0x30;
  address src = {0x13, 0x50, 0xBB};
  address dst = {0x00, 0x00, 0x3F};
  // TODO: do we need it?
  std::memcpy(p.packet.header.target, dst, sizeof(dst));
  std::memcpy(p.packet.header.source, src, sizeof(src));
  p.packet.msg.p0x30 = {.man_id = 0x01, .data = 0x01, .sequence = {seq[0], seq[1]}};

  auto enc_key = sign_key(src);
  std::memcpy(p.packet.msg.p0x30.enc_key, enc_key.data(), sizeof(p.packet.msg.p0x30.enc_key));
  return p;
}

Payload down(const uint8_t *seq) { return _move(0xc8, seq); }

Payload up(const uint8_t *seq) { return _move(0x00, seq); }

std::vector<uint8_t> encode(const Payload &payload) {
  // Add 1 for CtrlByte1 which is not counted in the length.
  uint8_t len = (payload.packet.header.CtrlByte1 & 0x1F) + 1;
  // sizeof(_header) - 1 + sizeof(msg);
  return std::vector<uint8_t>(payload.buffer, payload.buffer + len);
}
}  // namespace velux
}  // namespace esphome
