# Pinout & Net Table (Authoritative)

> Source: `PCBdesign.md` Section 4. This table is the single source of truth for all GPIO assignments. **Do not change without owner approval.**

---

## ESP32 DevKit V1 — 30-Pin Pinout

| Pin | GPIO | Net Name | Function | Notes |
|-----|------|----------|----------|-------|
| 1 | EN | EN | Chip enable | Active-high, 10k pull-up on DevKit. |
| 2 | GPIO36 / VP | J1_VRX | Joystick 1 X (ADC1_CH0) | Input only. |
| 3 | GPIO39 / VN | J1_VRY | Joystick 1 Y (ADC1_CH3) | Input only. |
| 4 | GPIO34 | J1_SW | Joystick 1 SW (ADC1_CH6) | Input only, needs ext. pull-up (R3 10k to 3V3). |
| 5 | GPIO35 | J2_VRX | Joystick 2 X (ADC1_CH7) | Input only. |
| 6 | GPIO32 | J2_VRY | Joystick 2 Y (ADC1_CH4) | Input only. |
| 7 | GPIO33 | J2_SW | Joystick 2 SW (ADC1_CH5) | Input only. |
| 8 | GPIO25 | NRF_CE | nRF24L01+ CE | Output. |
| 9 | GPIO26 | NRF_CSN | nRF24L01+ CSN | Output. |
| 10 | GPIO27 | NRF_IRQ | nRF24L01+ IRQ | **NC on carrier** (not routed to header). |
| 11 | GPIO14 | NRF_MOSI | nRF24L01+ MOSI | SPI MOSI (shared with LED_TX). |
| 12 | GPIO12 | SW_LEFT | Button LEFT | **Strapping pin** — low at boot = SDIO sampling. 10k pull-up on carrier. |
| 13 | GPIO13 | SW_UP | Button UP | ADC2_CH4. |
| 14 | GND | GND | Ground | — |
| 15 | VIN | VIN | 5 V input | From USB. |
| 16 | 3V3 | 3V3 | 3.3 V output | From onboard LDO. |
| 17 | GND | GND | Ground | — |
| 18 | GPIO15 | SW_TOGGLE | Toggle switch | **Strapping pin** — high at boot = SDIO 3.3V. 10k pull-down on carrier. |
| 19 | GPIO2 | SW_RIGHT | Button RIGHT | **Strapping pin** — low at boot. 10k pull-up on carrier. |
| 20 | GPIO4 | POT_WIPER | Potentiometer wiper | ADC2_CH0. |
| 21 | GPIO16 | ENC_CLK | Encoder CLK | Output. |
| 22 | GPIO17 | ENC_DT | Encoder DT | Output. |
| 23 | GPIO5 | ENC_SW | Encoder SW (button) | **Strapping pin** — high at boot. 10k pull-up on carrier. |
| 24 | GPIO18 | NRF_SCK | nRF24L01+ SCK | SPI SCK. |
| 25 | GPIO19 | NRF_MISO | nRF24L01+ MISO | SPI MISO (shared with LED_TX). |
| 26 | GPIO21 | OLED_SDA | OLED I2C SDA | I2C. |
| 27 | GPIO3 / RX0 | — | UART0 RX | NC on carrier. |
| 28 | GPIO1 / TX0 | — | UART0 TX | NC on carrier. |
| 29 | GPIO22 | OLED_SCL | OLED I2C SCL | I2C. |
| 30 | GPIO23 | NRF_CE_ALT? | (see note) | **Actually NRF_CE on pin 8**. Pin 30 = GPIO23 is **LED_LINK** (green). |

> **Correction**: Per Section 4, GPIO23 (pin 30) is LED_LINK. NRF_CE is on GPIO25 (pin 8). The table above reflects the authoritative mapping.

---

## Net List (All Named Nets in Design)

### Power / Ground
| Net | Description |
|-----|-------------|
| `3V3` | 3.3 V rail (from ESP32 onboard LDO) |
| `GND` | Ground |
| `VIN` | 5 V from USB (not distributed on carrier) |
| `EN` | ESP32 enable |

### nRF24L01+ (SPI + Control)
| Net | ESP32 GPIO | Direction | Notes |
|-----|------------|-----------|-------|
| `NRF_SCK` | 18 | Out | SPI clock |
| `NRF_MOSI` | 23 | Out | SPI MOSI (shared with LED_TX) |
| `NRF_MISO` | 19 | In | SPI MISO |
| `NRF_CE` | 25 | Out | Chip enable |
| `NRF_CSN` | 26 | Out | Chip select |
| `NRF_IRQ` | 27 | In | **Not connected on carrier** |

### OLED 0.96" I2C
| Net | ESP32 GPIO | Direction |
|-----|------------|-----------|
| `OLED_SCL` | 22 | Out (open-drain) |
| `OLED_SDA` | 21 | I/O (open-drain) |

### Joystick 1 (KY-023, J1)
| Net | ESP32 GPIO | ADC Channel | Notes |
|-----|------------|-------------|-------|
| `J1_VRX` | 36 (VP) | ADC1_CH0 | Input only |
| `J1_VRY` | 39 (VN) | ADC1_CH3 | Input only |
| `J1_SW` | 34 | ADC1_CH6 | Input only, **needs 10k pull-up to 3V3 (R3)** |

### Joystick 2 (KY-023, J2)
| Net | ESP32 GPIO | ADC Channel | Notes |
|-----|------------|-------------|-------|
| `J2_VRX` | 35 | ADC1_CH7 | Input only |
| `J2_VRY` | 32 | ADC1_CH4 | Input only |
| `J2_SW` | 33 | ADC1_CH5 | Input only |

### Encoder (KY-040, J_ENC)
| Net | ESP32 GPIO | Notes |
|-----|------------|-------|
| `ENC_CLK` | 16 | Quadrature A |
| `ENC_DT` | 17 | Quadrature B |
| `ENC_SW` | 5 | Push-button, **strapping pin** |

### Potentiometer (J_POT)
| Net | ESP32 GPIO | ADC Channel |
|-----|------------|-------------|
| `POT_WIPER` | 4 | ADC2_CH0 |

### Tactile Buttons
| Net | ESP32 GPIO | Notes |
|-----|------------|-------|
| `SW_UP` | 13 | ADC2_CH4 |
| `SW_DOWN` | 14 | — |
| `SW_LEFT` | 12 | **Strapping** |
| `SW_RIGHT` | 2 | **Strapping** |

### Toggle Switch
| Net | ESP32 GPIO | Notes |
|-----|------------|-------|
| `SW_TOGGLE` | 15 | **Strapping** |

### LEDs
| Net | ESP32 GPIO | LED | Resistor | Notes |
|-----|------------|-----|----------|-------|
| `LED_LINK` | 23 | Green (D_LINK) | 330 Ω (R_LINK) | Shared with NRF_MOSI |
| `LED_TX` | 19 | Red (D_TX) | 330 Ω (R_TX) | Shared with NRF_MISO |

---

## Component-to-Net Map (from `data.py`)

| Ref | Symbol | Pad → Net |
|-----|--------|-----------|
| U1 | ESP32_DevKit_V1_30P | Per table above (30 pins) |
| J_RADIO | NRF24L01_Module | 1→GND, 2→3V3, 3→NRF_CE, 4→NRF_CSN, 5→NRF_SCK, 6→NRF_MOSI, 7→NRF_MISO, 8→NC |
| J_OLED | OLED_096_I2C | 1→GND, 2→3V3, 3→OLED_SCL, 4→OLED_SDA |
| J1 | Joystick_KY023 | 1→GND, 2→3V3, 3→J1_VRX, 4→J1_VRY, 5→J1_SW |
| J2 | Joystick_KY023 | 1→GND, 2→3V3, 3→J2_VRX, 4→J2_VRY, 5→J2_SW |
| J_ENC | Encoder_KY040 | 1→ENC_CLK, 2→ENC_DT, 3→NC, 4→3V3, 5→GND |
| J_POT | Potentiometer_Module | 1→GND, 2→POT_WIPER, 3→3V3 |
| SW_UP | SW_Push | 1→SW_UP, 2→GND |
| SW_DOWN | SW_Push | 1→SW_DOWN, 2→GND |
| SW_LEFT | SW_Push | 1→SW_LEFT, 2→GND |
| SW_RIGHT | SW_Push | 1→SW_RIGHT, 2→GND |
| SW_TOGGLE | SW_Toggle_SPDT | 1→GND, 2→SW_TOGGLE, 3→NC |
| D_LINK | LED | 1→LED_LINK, 2→GND |
| D_TX | LED | 1→LED_TX, 2→GND |
| R_LINK | R | 1→LED_LINK, 2→3V3 |
| R_TX | R | 1→LED_TX, 2→3V3 |
| R_J1SW | R | 1→3V3, 2→J1_SW |
| C_RADIO | C_Polarized | 1→3V3, 2→GND |
| C_RADIO_HF | C | 1→3V3, 2→GND |
| TP1–TP9 | TestPoint_1.5mm | 1→3V3/GND/NRF_*/OLED_*/J1_*/J2_*/ENC_*/POT_*/SW_* |

---

## Test Points (Bottom Edge, 6 mm Pitch)

| TP | Net | X (mm) |
|----|-----|--------|
| TP1 | 3V3 | 40 |
| TP2 | GND | 46 |
| TP3 | NRF_SCK | 52 |
| TP4 | NRF_MISO | 58 |
| TP5 | NRF_MOSI | 64 |
| TP6 | NRF_CE | 70 |
| TP7 | NRF_CSN | 76 |
| TP8 | OLED_SCL | 82 |
| TP9 | OLED_SDA | 88 |

---

## Version
`PINOUT_AND_NETS.md` — Rev A — 2026-11-30 — **Authoritative per PCBdesign.md Section 4**