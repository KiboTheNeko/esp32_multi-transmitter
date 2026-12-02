#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_idf_version.h>
#include <esp_wifi.h>
#include <esp_bt.h>
#include <PubSubClient.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RF24.h>
#include <stdlib.h>
#include <BleGamepad.h>
#include "protocol.h"
#include "secrets.h"

BleGamepad bleGamepad("ESP32-MultiTX", "KiboElectronics", 100);

// === 30-Pin ESP32 Pinout ===
constexpr uint8_t PIN_J1_X      = 32; // ADC1_CH4
constexpr uint8_t PIN_J1_Y      = 33; // ADC1_CH5
constexpr uint8_t PIN_J2_X      = 34; // ADC1_CH6 (Input-Only)
constexpr uint8_t PIN_J2_Y      = 35; // ADC1_CH7 (Input-Only)
constexpr uint8_t PIN_POT       = 36; // VP / ADC1_CH0 (Input-Only)

constexpr uint8_t PIN_J1_SW     = 39; // VN (Input-Only, external 10k pull-up)
constexpr uint8_t PIN_J2_SW     = 15; // Internal pull-up

constexpr uint8_t PIN_ENC_CLK   = 25;
constexpr uint8_t PIN_ENC_DT    = 26;

constexpr uint8_t PIN_TOGGLE    = 13;

// 4-Way D-Pad Buttons (Menu Navigation at Boot -> Gamepad Action Buttons in TX)
constexpr uint8_t PIN_BTN_UP    = 14;
constexpr uint8_t PIN_BTN_DOWN  = 16;
constexpr uint8_t PIN_BTN_LEFT  = 17; // Cancel in Menu / Left Button in TX
constexpr uint8_t PIN_BTN_RIGHT = 27; // Confirm in Menu / Right Button in TX

// Status LEDs
constexpr uint8_t PIN_LED_CONN  = 2;  // Green: Link Connected
constexpr uint8_t PIN_LED_TX    = 12; // Red: Packet Sent Pulse (Active-HIGH)

// nRF24L01+ on Hardware VSPI (SCK=18, MISO=19, MOSI=23)
constexpr uint8_t PIN_NRF_CE    = 4;
constexpr uint8_t PIN_NRF_CSN   = 5;
constexpr uint8_t NRF_CHANNEL   = 76;
constexpr uint8_t NRF_ADDRESS_WIDTH = 5;

// === Network & Protocol Config ===
uint8_t espNowPeerMAC[]   = ESP_NOW_PEER_MAC;
const byte nrfPipeAddr[6] = "00001";

enum class TxMode : uint8_t {
  BLE_XINPUT = 0,
  WIFI_MQTT  = 1,
  ESP_NOW_TX = 2,
  NRF24_TX   = 3
};

enum class SystemState : uint8_t {
  MENU_SELECT  = 0, // Scrolling UP/DOWN through protocols
  MENU_CONFIRM = 1, // RIGHT=Confirm & Lock, LEFT=Cancel back to list
  ACTIVE_TX    = 2  // Locked into protocol until hardware RST
};

const char* modeNames[] = {"BLE XINPUT", "WIFI MQTT", "ESP-NOW", "NRF24L01"};

// === FreeRTOS Handles & Shared State ===
QueueHandle_t     telemetryQueue;
SemaphoreHandle_t stateMutex;
TaskHandle_t      radioTaskHandle = nullptr;
TimerHandle_t     txLedTimer;

SystemState sysState        = SystemState::MENU_SELECT;
uint8_t     menuCursor      = 1; // Default highlight on WIFI MQTT
TxMode      selectedMode    = TxMode::WIFI_MQTT;
bool        isLinkConnected = false;
bool        nrfHardwareOk   = false;

// Peripherals
Adafruit_SSD1306 display(128, 64, &Wire, -1);
RF24 radio(PIN_NRF_CE, PIN_NRF_CSN);
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
esp_now_peer_info_t peerInfo;

volatile int16_t isrEncVal = 0;
uint8_t lastEncCLK = HIGH;
volatile bool espNowSendSuccess = false;
bool espNowInitialized = false;
portMUX_TYPE spinlock = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR readEncISR() {
  portENTER_CRITICAL_ISR(&spinlock);
  uint8_t clk = digitalRead(PIN_ENC_CLK);
  if (clk != lastEncCLK && clk == LOW) {
    if (digitalRead(PIN_ENC_DT) != clk) isrEncVal = isrEncVal + 1;
    else isrEncVal = isrEncVal - 1;
  }
  lastEncCLK = clk;
  portEXIT_CRITICAL_ISR(&spinlock);
}

void txLedTimerCallback(TimerHandle_t xTimer) {
  digitalWrite(PIN_LED_TX, LOW);
}

inline void pulseTxLed() {
  digitalWrite(PIN_LED_TX, HIGH);
  xTimerStart(txLedTimer, 0);
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void OnEspNowDataSent(const esp_now_send_info_t*, esp_now_send_status_t status) {
#else
void OnEspNowDataSent(const uint8_t*, esp_now_send_status_t status) {
#endif
  espNowSendSuccess = (status == ESP_NOW_SEND_SUCCESS);
}

[[noreturn]] void haltOnStartupError(const char* resource) {
  Serial.printf("[FATAL] Failed to create %s\n", resource);
  Serial.flush();
  abort();
}

// === One-Time Radio Initialization After Menu Confirmation ===
void initSelectedRadio(TxMode mode) {
  Serial.printf("\n[LOCKED PROTOCOL] Initializing %s (Reset ESP32 to change mode)\n",
                modeNames[static_cast<uint8_t>(mode)]);

  switch (mode) {
    case TxMode::BLE_XINPUT: {
      if (WiFi.getMode() != WIFI_OFF) {
        esp_wifi_stop();
      }
      BleGamepadConfiguration config;
      config.setGamepadMode(GamepadMode::XInputSeriesX);
      config.setAutoReport(false);
      bleGamepad.begin(&config);
      break;
    }

    case TxMode::WIFI_MQTT: {
      esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);
      WiFi.mode(WIFI_STA);
      WiFi.begin(WIFI_SSID, WIFI_PASS);
      mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
      mqttClient.setSocketTimeout(1);
      break;
    }

    case TxMode::ESP_NOW_TX: {
      esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);
      WiFi.mode(WIFI_STA);
      esp_err_t err = esp_now_init();
      if (err != ESP_OK) {
        Serial.printf("[ERROR] esp_now_init failed: %d\n", static_cast<int>(err));
        break;
      }
      espNowInitialized = true;

      err = esp_now_register_send_cb(OnEspNowDataSent);
      if (err != ESP_OK) {
        Serial.printf("[ERROR] esp_now_register_send_cb failed: %d\n", static_cast<int>(err));
        espNowInitialized = false;
        break;
      }

      memcpy(peerInfo.peer_addr, espNowPeerMAC, 6);
      peerInfo.channel = 0;
      peerInfo.encrypt = false;
      err = esp_now_add_peer(&peerInfo);
      if (err != ESP_OK) {
        Serial.printf("[ERROR] esp_now_add_peer failed: %d\n", static_cast<int>(err));
        espNowInitialized = false;
      }
      break;
    }

    case TxMode::NRF24_TX: {
      if (WiFi.getMode() != WIFI_OFF) {
        esp_wifi_stop();
      }
      esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);
      nrfHardwareOk = radio.begin();
      if (nrfHardwareOk) {
        radio.setChannel(NRF_CHANNEL);
        radio.setAddressWidth(NRF_ADDRESS_WIDTH);
        radio.setCRCLength(RF24_CRC_16);
        radio.setAutoAck(true);
        radio.setRetries(3, 5);
        radio.setDataRate(RF24_250KBPS);
        radio.setPALevel(RF24_PA_MAX);
        radio.setPayloadSize(sizeof(RCDataPacket));
        radio.openWritingPipe(nrfPipeAddr);
        radio.stopListening();
      }
      break;
    }
  }
}

// === RTOS Task 1: Input Polling & Menu Navigation (100 Hz) ===
void Task_InputPoll(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(10); // 100 Hz
  RCDataPacket localPkt = {};
  uint32_t lastMenuBtnMillis = millis();
  bool prevUp    = !digitalRead(PIN_BTN_UP);
  bool prevDown  = !digitalRead(PIN_BTN_DOWN);
  bool prevLeft  = !digitalRead(PIN_BTN_LEFT);
  bool prevRight = !digitalRead(PIN_BTN_RIGHT);

  for (;;) {
    bool upPressed    = !digitalRead(PIN_BTN_UP);
    bool downPressed  = !digitalRead(PIN_BTN_DOWN);
    bool leftPressed  = !digitalRead(PIN_BTN_LEFT);
    bool rightPressed = !digitalRead(PIN_BTN_RIGHT);

    xSemaphoreTake(stateMutex, portMAX_DELAY);
    SystemState curState = sysState;
    xSemaphoreGive(stateMutex);

    // 1. Handle Boot Menu Navigation before locking protocol
    if (curState != SystemState::ACTIVE_TX) {
      const bool upEdge = upPressed && !prevUp;
      const bool downEdge = downPressed && !prevDown;
      const bool leftEdge = leftPressed && !prevLeft;
      const bool rightEdge = rightPressed && !prevRight;
      prevUp = upPressed;
      prevDown = downPressed;
      prevLeft = leftPressed;
      prevRight = rightPressed;

      if (millis() - lastMenuBtnMillis >= 150) {
        if (curState == SystemState::MENU_SELECT) {
          if (upEdge) {
            xSemaphoreTake(stateMutex, portMAX_DELAY);
            menuCursor = (menuCursor == 0) ? 3 : (menuCursor - 1);
            xSemaphoreGive(stateMutex);
            lastMenuBtnMillis = millis();
          } else if (downEdge) {
            xSemaphoreTake(stateMutex, portMAX_DELAY);
            menuCursor = (menuCursor + 1) % 4;
            xSemaphoreGive(stateMutex);
            lastMenuBtnMillis = millis();
          } else if (rightEdge) {
            xSemaphoreTake(stateMutex, portMAX_DELAY);
            selectedMode = static_cast<TxMode>(menuCursor);
            sysState = SystemState::MENU_CONFIRM;
            xSemaphoreGive(stateMutex);
            lastMenuBtnMillis = millis();
          }
        } else if (curState == SystemState::MENU_CONFIRM) {
          if (leftEdge) {
            // Cancel and go back to mode list
            xSemaphoreTake(stateMutex, portMAX_DELAY);
            sysState = SystemState::MENU_SELECT;
            xSemaphoreGive(stateMutex);
            lastMenuBtnMillis = millis();
          } else if (rightEdge) {
            // Lock in protocol and wake up Radio Task
            xSemaphoreTake(stateMutex, portMAX_DELAY);
            sysState = SystemState::ACTIVE_TX;
            xSemaphoreGive(stateMutex);
            lastMenuBtnMillis = millis();
            if (radioTaskHandle != nullptr) {
              xTaskNotifyGive(radioTaskHandle);
            }
          }
        }
      }
    } else {
      // 2. Active TX Mode: All buttons (including LEFT/RIGHT) are continuous payload inputs
      localPkt.j1_x = analogRead(PIN_J1_X);
      localPkt.j1_y = analogRead(PIN_J1_Y);
      localPkt.j2_x = analogRead(PIN_J2_X);
      localPkt.j2_y = analogRead(PIN_J2_Y);
      localPkt.pot  = analogRead(PIN_POT);

      portENTER_CRITICAL(&spinlock);
      localPkt.enc_val = isrEncVal;
      portEXIT_CRITICAL(&spinlock);

      uint16_t btns = 0;
      btns |= (!digitalRead(PIN_TOGGLE)) << 0;
      btns |= (!digitalRead(PIN_J1_SW))  << 1;
      btns |= (!digitalRead(PIN_J2_SW))  << 2;
      btns |= (upPressed)                << 4;
      btns |= (downPressed)              << 5;
      btns |= (leftPressed)              << 6;
      btns |= (rightPressed)             << 7;
      localPkt.buttons = btns;

      xQueueOverwrite(telemetryQueue, &localPkt);
    }

    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// === RTOS Task 2: Radio Transmission Task (50 Hz) ===
void Task_RadioTx(void *pvParameters) {
  // Block indefinitely until user confirms a protocol in the Boot Menu
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

  xSemaphoreTake(stateMutex, portMAX_DELAY);
  TxMode lockedMode = selectedMode;
  xSemaphoreGive(stateMutex);

  initSelectedRadio(lockedMode);

  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(20); // 50 Hz
  RCDataPacket txPkt = {};
  uint8_t seqCounter = 0;
  uint32_t lastMqttConnectAttempt = 0;
  bool mqttConnectAttempted = false;

  for (;;) {
    if (xQueuePeek(telemetryQueue, &txPkt, 0) == pdTRUE) {
      txPkt.seq_id = ++seqCounter;
      txPkt.checksum = computeChecksum(txPkt);

      bool connState  = false;
      bool packetSent = false;

      switch (lockedMode) {
        case TxMode::BLE_XINPUT: {
          connState = bleGamepad.isConnected();
          if (connState) {
            bleGamepad.setLeftThumb(
              map(txPkt.j1_x, 0, 4095, -32767, 32767),
              map(txPkt.j1_y, 0, 4095, -32767, 32767)
            );
            bleGamepad.setRightThumb(
              map(txPkt.j2_x, 0, 4095, -32767, 32767),
              map(txPkt.j2_y, 0, 4095, -32767, 32767)
            );
            bleGamepad.setLeftTrigger(map(txPkt.pot, 0, 4095, 0, 32767));
            bleGamepad.setRightTrigger(0);

            // Map 4 buttons + Joystick switches to XInput buttons
            (txPkt.buttons & (1 << 4)) ? bleGamepad.press(BUTTON_1)  : bleGamepad.release(BUTTON_1);  // UP
            (txPkt.buttons & (1 << 5)) ? bleGamepad.press(BUTTON_2)  : bleGamepad.release(BUTTON_2);  // DOWN
            (txPkt.buttons & (1 << 6)) ? bleGamepad.press(BUTTON_3)  : bleGamepad.release(BUTTON_3);  // LEFT
            (txPkt.buttons & (1 << 7)) ? bleGamepad.press(BUTTON_4)  : bleGamepad.release(BUTTON_4);  // RIGHT
            (txPkt.buttons & (1 << 1)) ? bleGamepad.press(BUTTON_9)  : bleGamepad.release(BUTTON_9);  // L3
            (txPkt.buttons & (1 << 2)) ? bleGamepad.press(BUTTON_10) : bleGamepad.release(BUTTON_10); // R3
            bleGamepad.sendReport();
            packetSent = true;
          }
          break;
        }

        case TxMode::WIFI_MQTT: {
          if (WiFi.status() == WL_CONNECTED) {
            if (!mqttClient.connected() &&
                (!mqttConnectAttempted || millis() - lastMqttConnectAttempt >= 3000)) {
              String cid = "ESP32-TX-" + String(random(0xffff), HEX);
              mqttClient.connect(cid.c_str());
              lastMqttConnectAttempt = millis();
              mqttConnectAttempted = true;
            }
            connState = mqttClient.connected();
            if (connState) {
              mqttClient.loop();
              char json[200];
              snprintf(json, sizeof(json),
                "{\"seq\":%u,\"j1x\":%u,\"j1y\":%u,\"j2x\":%u,\"j2y\":%u,\"pot\":%u,\"enc\":%d,\"btn\":%u}",
                static_cast<unsigned>(txPkt.seq_id),
                static_cast<unsigned>(txPkt.j1_x), static_cast<unsigned>(txPkt.j1_y),
                static_cast<unsigned>(txPkt.j2_x), static_cast<unsigned>(txPkt.j2_y),
                static_cast<unsigned>(txPkt.pot), static_cast<int>(txPkt.enc_val),
                static_cast<unsigned>(txPkt.buttons));
              packetSent = mqttClient.publish(MQTT_TOPIC, json);
            }
          }
          break;
        }

        case TxMode::ESP_NOW_TX: {
          if (espNowInitialized) {
            esp_err_t res = esp_now_send(
              espNowPeerMAC, reinterpret_cast<uint8_t*>(&txPkt), sizeof(RCDataPacket));
            connState = espNowSendSuccess;
            packetSent = (res == ESP_OK);
          }
          break;
        }

        case TxMode::NRF24_TX: {
          if (nrfHardwareOk) {
            bool ok = radio.write(&txPkt, sizeof(RCDataPacket));
            connState = ok;
            packetSent = ok;
          }
          break;
        }
      }

      digitalWrite(PIN_LED_CONN, connState ? HIGH : LOW);
      if (packetSent) {
        pulseTxLed();
      }

      xSemaphoreTake(stateMutex, portMAX_DELAY);
      isLinkConnected = connState;
      xSemaphoreGive(stateMutex);
    }

    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// === RTOS Task 3: OLED Display UI (10 Hz) ===
void Task_DisplayUI(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(100); // 10 Hz
  RCDataPacket uiPkt = {};

  for (;;) {
    xSemaphoreTake(stateMutex, portMAX_DELAY);
    SystemState curState = sysState;
    uint8_t     cursor   = menuCursor;
    TxMode      modeCopy = selectedMode;
    bool        connCopy = isLinkConnected;
    xSemaphoreGive(stateMutex);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    if (curState == SystemState::MENU_SELECT) {
      display.setCursor(0, 0);
      display.print("SELECT TX PROTOCOL:");
      display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

      for (uint8_t i = 0; i < 4; i++) {
        display.setCursor(0, 14 + (i * 10));
        display.printf("%s %u. %s", (cursor == i) ? ">" : " ",
                       static_cast<unsigned>(i + 1), modeNames[i]);
      }
      display.setCursor(0, 56);
      display.print("UP/DN:Move  RIGHT:Sel");
    }
    else if (curState == SystemState::MENU_CONFIRM) {
      display.setCursor(0, 0);
      display.print("CONFIRM PROTOCOL:");
      display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

      display.setCursor(10, 24);
      display.printf("[%s]", modeNames[static_cast<uint8_t>(modeCopy)]);
      display.setCursor(0, 44);
      display.print("RIGHT : Confirm/Lock");
      display.setCursor(0, 54);
      display.print("LEFT  : Back to Menu");
    }
    else {
      // STATE_ACTIVE_TX Telemetry Screen
      xQueuePeek(telemetryQueue, &uiPkt, 0);
      display.setCursor(0, 0);
      display.printf("%s [%s]", modeNames[static_cast<uint8_t>(modeCopy)], connCopy ? "LNK" : "---");
      display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

      display.setCursor(0, 14);
      display.printf("J1:%4u,%4u J2:%4u",
        static_cast<unsigned>(uiPkt.j1_x), static_cast<unsigned>(uiPkt.j1_y),
        static_cast<unsigned>(uiPkt.j2_x));
      display.setCursor(0, 24);
      display.printf("J2Y:%4u   POT:%4u",
        static_cast<unsigned>(uiPkt.j2_y), static_cast<unsigned>(uiPkt.pot));
      display.setCursor(0, 34);
      display.printf("ENC:%4d   BTN:0x%02X",
        static_cast<int>(uiPkt.enc_val), static_cast<unsigned>(uiPkt.buttons));
      display.setCursor(0, 44);
      display.printf("U:%d D:%d L:%d R:%d T:%d",
        (uiPkt.buttons >> 4) & 1, (uiPkt.buttons >> 5) & 1,
        (uiPkt.buttons >> 6) & 1, (uiPkt.buttons >> 7) & 1,
        (uiPkt.buttons >> 0) & 1);
      display.setCursor(0, 54);
      display.print("[RST] Change Protocol");
    }

    display.display();
    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(PIN_J1_SW,     INPUT); // External 10k pull-up on GPIO 39
  pinMode(PIN_J2_SW,     INPUT_PULLUP);
  pinMode(PIN_ENC_CLK,   INPUT_PULLUP);
  pinMode(PIN_ENC_DT,    INPUT_PULLUP);
  pinMode(PIN_TOGGLE,    INPUT_PULLUP);
  pinMode(PIN_BTN_UP,    INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN,  INPUT_PULLUP);
  pinMode(PIN_BTN_LEFT,  INPUT_PULLUP);
  pinMode(PIN_BTN_RIGHT, INPUT_PULLUP);

  pinMode(PIN_LED_CONN, OUTPUT);
  pinMode(PIN_LED_TX,   OUTPUT);
  digitalWrite(PIN_LED_CONN, LOW);
  digitalWrite(PIN_LED_TX,   LOW);

  attachInterrupt(digitalPinToInterrupt(PIN_ENC_CLK), readEncISR, CHANGE);

  Wire.begin(21, 22);
  Wire.setClock(100000);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  SPI.begin(18, 19, 23, 5);

  telemetryQueue = xQueueCreate(1, sizeof(RCDataPacket));
  if (telemetryQueue == nullptr) haltOnStartupError("telemetryQueue");
  stateMutex     = xSemaphoreCreateMutex();
  if (stateMutex == nullptr) haltOnStartupError("stateMutex");
  txLedTimer     = xTimerCreate("TxLedTimer", pdMS_TO_TICKS(15), pdFALSE, nullptr, txLedTimerCallback);
  if (txLedTimer == nullptr) haltOnStartupError("txLedTimer");

  if (xTaskCreatePinnedToCore(
        Task_InputPoll, "InputPoll", 4096, nullptr, 3, nullptr, 1) != pdPASS) {
    haltOnStartupError("Task_InputPoll");
  }
  if (xTaskCreatePinnedToCore(
        Task_RadioTx, "RadioTx", 12288, nullptr, 2, &radioTaskHandle, 1) != pdPASS) {
    haltOnStartupError("Task_RadioTx");
  }
  if (xTaskCreatePinnedToCore(
        Task_DisplayUI, "DisplayUI", 4096, nullptr, 1, nullptr, 1) != pdPASS) {
    haltOnStartupError("Task_DisplayUI");
  }
}

void loop() {
  vTaskDelete(nullptr);
}