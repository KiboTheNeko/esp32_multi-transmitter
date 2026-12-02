# Transmitter ESP32 Netlist

## Power and common ground

- Power the ESP32 DOIT DevKit V1 through its USB connector or regulated board input.
- Use the board's `3V3` rail for the OLED, joystick modules, potentiometer, encoder module, and nRF24L01+. Connect every module ground to ESP32 `GND`.
- Place a `10uF-100uF` electrolytic capacitor directly across nRF24L01+ `VCC` (3.3 V) and `GND`, close to the radio. Observe capacitor polarity.
- Do not connect nRF24L01+ `VCC` to 5 V.

## Signal wiring

| ESP32 pin | Connect to | Notes |
|---|---|---|
| GPIO 32 | J1 joystick X output | ADC1 |
| GPIO 33 | J1 joystick Y output | ADC1 |
| GPIO 34 | J2 joystick X output | Input-only ADC1 |
| GPIO 35 | J2 joystick Y output | Input-only ADC1 |
| GPIO 36 / VP | Potentiometer wiper | ADC1; other pot terminals to 3V3 and GND |
| GPIO 39 / VN | J1 switch output | Input-only; external 10k pull-up to 3V3; switch closes to GND |
| GPIO 15 | J2 switch output | Active-low switch to GND; internal pull-up |
| GPIO 25 | Encoder CLK output | Internal pull-up |
| GPIO 26 | Encoder DT output | Internal pull-up |
| GPIO 27 | RIGHT button | Active-low momentary switch to GND; this replaces the encoder switch |
| GPIO 13 | Toggle switch | Active-low switch to GND; internal pull-up |
| GPIO 14 | UP button | Active-low momentary switch to GND; internal pull-up |
| GPIO 16 | DOWN button | Active-low momentary switch to GND; internal pull-up |
| GPIO 17 | LEFT button | Active-low momentary switch to GND; internal pull-up |
| GPIO 2 | Green connection LED anode through 330 ohm resistor | LED cathode to GND; active-high |
| GPIO 12 | Red transmit LED anode through 330 ohm resistor | LED cathode to GND; active-high |
| GPIO 21 | OLED SDA | I2C, 3.3 V logic |
| GPIO 22 | OLED SCL | I2C, 3.3 V logic |
| GPIO 4 | nRF24L01+ CE | |
| GPIO 5 | nRF24L01+ CSN | |
| GPIO 18 | nRF24L01+ SCK | VSPI |
| GPIO 19 | nRF24L01+ MISO | VSPI |
| GPIO 23 | nRF24L01+ MOSI | VSPI |

The encoder switch is intentionally not connected. GPIO 0 is unused. Ensure buttons on strapping pins, particularly GPIO 15, are not held in a state that interferes with reset behavior.
