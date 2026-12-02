#include <Arduino.h>
#include <SPI.h>
#include <stdio.h>
#include <U8x8lib.h>
#include <RF24.h>
#include "protocol.h"

constexpr uint8_t PIN_CE  = 9;
constexpr uint8_t PIN_CSN = 10;
constexpr uint8_t DISPLAY_I2C_ADDRESS = 0x3C; // use 0x3D for the alternate 7-bit address
constexpr uint8_t NRF_CHANNEL = 76;
constexpr uint8_t NRF_ADDRESS_WIDTH = 5;
constexpr uint32_t FAILSAFE_TIMEOUT_MS = 1000;
constexpr uint32_t DISPLAY_REFRESH_MS = 100;

RF24 radio(PIN_CE, PIN_CSN);
U8X8_SH1106_128X64_NONAME_HW_I2C display(U8X8_PIN_NONE);
const byte pipeAddr[6] = "00001";

RCDataPacket rxData = {};
unsigned long lastSignalMs = 0;
unsigned long lastWarnMs   = 0;
unsigned long lastDrawMs   = 0;
bool linkActive = false;
bool hasReceivedPacket = false;
bool displayDirty = false;

void drawDisplayLine(uint8_t row, const char* text) {
  char padded[17];
  uint8_t i = 0;
  while (i < 16 && text[i] != '\0') {
    padded[i] = text[i];
    ++i;
  }
  while (i < 16) {
    padded[i++] = ' ';
  }
  padded[16] = '\0';
  display.drawString(0, row, padded);
}

void renderDisplay() {
  char line[17];

  const char* status = linkActive ? "RX: ACTIVE" :
                       hasReceivedPacket ? "RX: LOST" : "RX: WAITING";
  snprintf(line, sizeof(line), "%-16s", status);
  drawDisplayLine(0, line);

  if (!hasReceivedPacket) {
    drawDisplayLine(1, "SEQ:---");
    drawDisplayLine(2, "J1 X:---- Y:----");
    drawDisplayLine(3, "J2 X:---- Y:----");
    drawDisplayLine(4, "P:---- E:------");
    drawDisplayLine(5, "BTN:----");
    drawDisplayLine(6, "T:- S1:- S2:-");
    drawDisplayLine(7, "U:- D:- L:- R:-");
    return;
  }

  snprintf(line, sizeof(line), "SEQ:%03u", static_cast<unsigned int>(rxData.seq_id));
  drawDisplayLine(1, line);
  snprintf(line, sizeof(line), "J1 X:%4u Y:%4u", rxData.j1_x, rxData.j1_y);
  drawDisplayLine(2, line);
  snprintf(line, sizeof(line), "J2 X:%4u Y:%4u", rxData.j2_x, rxData.j2_y);
  drawDisplayLine(3, line);
  snprintf(line, sizeof(line), "P:%4u E:%6d", rxData.pot, rxData.enc_val);
  drawDisplayLine(4, line);
  snprintf(line, sizeof(line), "BTN:0x%04X", rxData.buttons);
  drawDisplayLine(5, line);
  snprintf(line, sizeof(line), "T:%u S1:%u S2:%u",
           (rxData.buttons >> 0) & 1,
           (rxData.buttons >> 1) & 1,
           (rxData.buttons >> 2) & 1);
  drawDisplayLine(6, line);
  snprintf(line, sizeof(line), "U:%u D:%u L:%u R:%u",
           (rxData.buttons >> 4) & 1,
           (rxData.buttons >> 5) & 1,
           (rxData.buttons >> 6) & 1,
           (rxData.buttons >> 7) & 1);
  drawDisplayLine(7, line);
}

void printPacket(const RCDataPacket& p) {
  Serial.print(F("[NRF24] SEQ:")); Serial.print(p.seq_id);
  Serial.print(F(" | J1:(")); Serial.print(p.j1_x); Serial.print(','); Serial.print(p.j1_y);
  Serial.print(F(") J2:(")); Serial.print(p.j2_x); Serial.print(','); Serial.print(p.j2_y);
  Serial.print(F(") | POT:")); Serial.print(p.pot);
  Serial.print(F(" | ENC:")); Serial.print(p.enc_val);
  Serial.print(F(" | BTN:0x"));
  if (p.buttons < 0x10) Serial.print('0');
  Serial.print(p.buttons, HEX);

  Serial.print(F(" [T:")); Serial.print((p.buttons >> 0) & 1);
  Serial.print(F(" J1:")); Serial.print((p.buttons >> 1) & 1);
  Serial.print(F(" J2:")); Serial.print((p.buttons >> 2) & 1);
  Serial.print(F(" Reserved:")); Serial.print((p.buttons >> 3) & 1);
  Serial.print(F(" U:"));  Serial.print((p.buttons >> 4) & 1);
  Serial.print(F(" D:"));  Serial.print((p.buttons >> 5) & 1);
  Serial.print(F(" L:"));  Serial.print((p.buttons >> 6) & 1);
  Serial.print(F(" Right:")); Serial.print((p.buttons >> 7) & 1);
  Serial.println(']');
}

bool initializeRadio() {
  if (!radio.begin()) {
    return false;
  }

  radio.setChannel(NRF_CHANNEL);
  radio.setAddressWidth(NRF_ADDRESS_WIDTH);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(true);
  radio.setRetries(3, 5);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_MAX);
  radio.setPayloadSize(sizeof(RCDataPacket));
  radio.openReadingPipe(0, pipeAddr);
  radio.startListening();

  return radio.isChipConnected();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  Serial.println(F("[UNO NRF24 RX] Serial monitor ready at 115200 baud"));

  display.setI2CAddress(DISPLAY_I2C_ADDRESS << 1);
  display.begin();
  display.setPowerSave(0);
  display.setBusClock(400000);
  display.setFont(u8x8_font_chroma48medium8_r);
  display.clear();
  renderDisplay();
  lastDrawMs = millis();

  while (!initializeRadio()) {
    Serial.println(F("[ERROR] nRF24 SPI init failed; check 3.3V, GND, CE/CSN and Uno SPI pins D11-D13."));
    drawDisplayLine(0, "NRF24 SPI ERROR");
    delay(2000);
  }

  renderDisplay();
  lastDrawMs = millis();

  Serial.print(F("[UNO NRF24 RX] Listening on Pipe 00001, channel "));
  Serial.print(NRF_CHANNEL);
  Serial.print(F(", 250 kbps (Payload: "));
  Serial.print(sizeof(RCDataPacket));
  Serial.println(F(" bytes)"));
}

void loop() {
  if (radio.available()) {
    RCDataPacket tmp = {};
    radio.read(&tmp, sizeof(tmp));

    if (computeChecksum(tmp) == tmp.checksum) {
      rxData = tmp;
      lastSignalMs = millis();
      linkActive = true;
      hasReceivedPacket = true;
      displayDirty = true;
      printPacket(rxData);
    } else {
      Serial.println(F("[NRF24 WARN] Checksum mismatch - packet dropped"));
    }
  }

  unsigned long now = millis();
  if (linkActive && (now - lastSignalMs > FAILSAFE_TIMEOUT_MS)) {
    linkActive = false;
    displayDirty = true;
    Serial.println(F("[FAILSAFE] Signal lost (>1000ms)"));
    lastWarnMs = now;
  } else if (!linkActive && (now - lastWarnMs > 2000)) {
    Serial.println(F("[UNO NRF24 RX] Waiting for transmitter..."));
    lastWarnMs = now;
  }

  if (displayDirty && (now - lastDrawMs >= DISPLAY_REFRESH_MS)) {
    renderDisplay();
    displayDirty = false;
    lastDrawMs = now;
  }
}