#pragma once
#include <stdint.h>
#include <stddef.h>

// 16-byte binary-packed telemetry packet compatible with ESP32 (Xtensa) and Arduino Uno (AVR)
#pragma pack(push, 1)
struct RCDataPacket {
  uint16_t j1_x;     // 0 - 4095
  uint16_t j1_y;     // 0 - 4095
  uint16_t j2_x;     // 0 - 4095
  uint16_t j2_y;     // 0 - 4095
  uint16_t pot;      // 0 - 4095
  int16_t  enc_val;  // Signed rotary encoder accumulator
  uint16_t buttons;  // Bitmask: 0:Toggle, 1:J1_SW, 2:J2_SW, 3:Reserved (0), 4:UP, 5:DOWN, 6:LEFT, 7:RIGHT
  uint8_t  seq_id;   // Rolling sequence counter
  uint8_t  checksum; // XOR checksum of preceding bytes
};
#pragma pack(pop)

static_assert(sizeof(RCDataPacket) == 16, "RCDataPacket must be 16 bytes");

inline uint8_t computeChecksum(const RCDataPacket& pkt) {
  const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&pkt);
  uint8_t cs = 0;
  for (size_t i = 0; i < sizeof(RCDataPacket) - 1; i++) {
    cs ^= ptr[i];
  }
  return cs;
}