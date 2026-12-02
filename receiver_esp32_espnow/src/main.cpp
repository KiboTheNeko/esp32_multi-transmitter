#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_idf_version.h>
#include "protocol.h"

constexpr uint32_t FAILSAFE_TIMEOUT_MS = 1000;

struct EspNowFrame {
  uint8_t srcMac[6];
  RCDataPacket pkt;
  bool checksumOk;
};

QueueHandle_t rxQueue = nullptr;
unsigned long lastSignalMs = 0;
unsigned long lastWarnMs   = 0;
bool linkActive = false;

void handleIncomingPacket(const uint8_t* mac, const uint8_t* data, int len) {
  if (len != sizeof(RCDataPacket) || rxQueue == nullptr) {
    return;
  }

  EspNowFrame frame = {};
  memcpy(frame.srcMac, mac, 6);
  memcpy(&frame.pkt, data, sizeof(RCDataPacket));
  frame.checksumOk = (computeChecksum(frame.pkt) == frame.pkt.checksum);

  xQueueOverwrite(rxQueue, &frame);
}

#if ESP_IDF_VERSION_MAJOR >= 5
void OnDataRecv(const esp_now_recv_info_t* recvInfo, const uint8_t* data, int len) {
  handleIncomingPacket(recvInfo->src_addr, data, len);
}
#else
void OnDataRecv(const uint8_t* mac, const uint8_t* data, int len) {
  handleIncomingPacket(mac, data, len);
}
#endif

void setup() {
  Serial.begin(115200);
  delay(200);

  rxQueue = xQueueCreate(1, sizeof(EspNowFrame));

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("\n==========================================");
  Serial.print("[ESP-NOW SLAVE] MAC Address: ");
  Serial.println(WiFi.macAddress());
  Serial.printf("[ESP-NOW SLAVE] Expected Payload: %u bytes\n", sizeof(RCDataPacket));
  Serial.println("==========================================");

  if (esp_now_init() != ESP_OK) {
    Serial.println("[ERROR] Failed to initialize ESP-NOW");
    while (true) { delay(1000); }
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  EspNowFrame frame;
  if (xQueueReceive(rxQueue, &frame, pdMS_TO_TICKS(50)) == pdTRUE) {
    if (frame.checksumOk) {
      lastSignalMs = millis();
      linkActive = true;
      const RCDataPacket& p = frame.pkt;

      Serial.printf(
        "[ESP-NOW] %02X:%02X:%02X:%02X:%02X:%02X | SEQ:%3u | J1:(%4u,%4u) J2:(%4u,%4u) | POT:%4u | ENC:%4d | BTN:0x%02X [T:%d U:%d D:%d L:%d R:%d]\n",
        frame.srcMac[0], frame.srcMac[1], frame.srcMac[2],
        frame.srcMac[3], frame.srcMac[4], frame.srcMac[5],
        p.seq_id, p.j1_x, p.j1_y, p.j2_x, p.j2_y, p.pot, p.enc_val, p.buttons,
        (p.buttons >> 0) & 1, (p.buttons >> 4) & 1, (p.buttons >> 5) & 1,
        (p.buttons >> 6) & 1, (p.buttons >> 7) & 1
      );
    } else {
      Serial.println("[ESP-NOW WARN] Checksum mismatch - packet dropped");
    }
  }

  unsigned long now = millis();
  if (linkActive && (now - lastSignalMs > FAILSAFE_TIMEOUT_MS)) {
    linkActive = false;
    Serial.println("[FAILSAFE] Signal lost (>1000ms)");
    lastWarnMs = now;
  } else if (!linkActive && (now - lastWarnMs > 2000)) {
    Serial.println("[ESP-NOW SLAVE] Waiting for transmitter...");
    lastWarnMs = now;
  }
}