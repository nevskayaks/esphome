#include "velux_utils.h"
#include <sstream>
#include <vector>
#include <cstring>
#include "esphome/core/log.h"

#ifdef USE_ESP32
#define MBEDTLS_CONFIG_FILE "mbedtls/esp_config.h"
#include "mbedtls/aes.h"
#else
#include <CommonCrypto/CommonCrypto.h>
#include <CommonCrypto/CommonHMAC.h>
#include <CommonCrypto/CommonDigest.h>
#endif

namespace esphome {
namespace velux {

#define KEY "7CED5FD96EBA100C06F0B680867DC01A"
#define TRANSFER_KEY "34c3466ed88f4e8e16aa473949884373"

constexpr size_t HEADER_LEN = 9;
constexpr size_t P0X00_14_LEN = 14;
constexpr size_t P0X30_LEN = 20;  // 16 enc_key + 1 man_id + 1 data + 2 sequence

constexpr size_t CMD_OFFSET = 8;

address SRC_ADDRESS = {0x13, 0x50, 0xBB};
address DST_ADDRESS = {0x00, 0x00, 0x3F};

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

std::vector<uint8_t> sign(const std::vector<uint8_t> &frame, const uint8_t *seq) {
  std::vector<uint8_t> aes_key = hex_to_bytes(KEY);

  std::vector<uint8_t> frame_data(frame.begin() + CMD_OFFSET, frame.begin() + CMD_OFFSET + 7);
  std::vector<uint8_t> aes_iv = constructInitialValue(frame_data, seq);

#ifdef USE_ESP32
  std::vector<uint8_t> dataOut(16);
  mbedtls_aes_context aes_ctx;
  mbedtls_aes_init(&aes_ctx);
  mbedtls_aes_setkey_enc(&aes_ctx, aes_key.data(), 128);
  mbedtls_aes_crypt_ecb(&aes_ctx, MBEDTLS_AES_ENCRYPT, aes_iv.data(), dataOut.data());
  mbedtls_aes_free(&aes_ctx);
#else
  std::vector<uint8_t> dataOut(kCCBlockSizeAES128);
  size_t output_size = 0;
  CCCrypt(kCCEncrypt, kCCAlgorithmAES128, kCCOptionECBMode, aes_key.data(), aes_key.size(), nullptr, aes_iv.data(),
          aes_iv.size(), dataOut.data(), dataOut.size(), &output_size);
#endif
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

#ifdef USE_ESP32
  std::vector<uint8_t> dataOut(16);
  mbedtls_aes_context aes_ctx;
  mbedtls_aes_init(&aes_ctx);
  mbedtls_aes_setkey_enc(&aes_ctx, aes_key.data(), 128);
  size_t iv_offset = 0;
  mbedtls_aes_crypt_cfb128(&aes_ctx, MBEDTLS_AES_ENCRYPT, key.size(), &iv_offset, aes_iv.data(), key.data(),
                           dataOut.data());
  mbedtls_aes_free(&aes_ctx);
  return dataOut;
#else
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
#endif
}

std::vector<uint8_t> _move(uint8_t param, const uint8_t *seq, const uint32_t src) {
  std::vector<uint8_t> frame;
  frame.reserve(HEADER_LEN + P0X00_14_LEN);

  // Header
  frame.push_back(0xe0u | (HEADER_LEN + P0X00_14_LEN - 1));  // CtrlByte1
  frame.push_back(0x20u);                                    // CtrlByte2
  frame.insert(frame.end(), DST_ADDRESS, DST_ADDRESS + 3);
  frame.push_back(src >> 16 & 0xff);  // src address[2]
  frame.push_back(src >> 8 & 0xff);   // src address[1]
  frame.push_back(src & 0xff);        // src address[0]
  frame.push_back(0x00);              // cmd

  // Message
  frame.push_back(0x01);    // origin
  frame.push_back(0x43);    // acei
  frame.push_back(param);   // main[0]
  frame.push_back(0x00);    // main[1]
  frame.push_back(0x00);    // fp1
  frame.push_back(0x00);    // fp2
  frame.push_back(seq[0]);  // sequence[0]
  frame.push_back(seq[1]);  // sequence[1]

  auto hmac = sign(frame, seq);
  frame.insert(frame.end(), hmac.begin(), hmac.end());

  return frame;
}

std::vector<uint8_t> add(const uint8_t *seq, const uint32_t src) {
  std::vector<uint8_t> frame;
  frame.reserve(HEADER_LEN + P0X30_LEN);
  address src_address = {src >> 16 & 0xff, src >> 8 & 0xff, src & 0xff};

  // Header
  frame.push_back(0xe0u | (HEADER_LEN + P0X30_LEN - 1));  // CtrlByte1
  frame.push_back(0x20u);                                 // CtrlByte2
  frame.insert(frame.end(), DST_ADDRESS, DST_ADDRESS + 3);
  frame.insert(frame.end(), src_address, src_address + 3);
  frame.push_back(0x30);  // cmd

  // Message
  auto enc_key = sign_key(src_address);
  frame.insert(frame.end(), enc_key.begin(), enc_key.end());
  frame.push_back(0x01);    // man_id
  frame.push_back(0x01);    // data
  frame.push_back(seq[0]);  // sequence[0]
  frame.push_back(seq[1]);  // sequence[1]

  return frame;
}

std::vector<uint8_t> down(const uint8_t *seq, const uint32_t src) { return _move(0xc8, seq, src); }

std::vector<uint8_t> up(const uint8_t *seq, const uint32_t src) { return _move(0x00, seq, src); }

}  // namespace velux
}  // namespace esphome
