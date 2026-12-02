6# Arduino Uno nRF24 Receiver Netlist

## Power and common ground

- Power the Uno through USB or its normal regulated input.
- Connect nRF24L01+ `VCC` to the Uno `3.3V` rail and nRF24L01+ `GND` to Uno `GND`. Do not use the Uno 5 V rail for the radio.
- Add a `10uF-100uF` capacitor directly across the nRF24L01+ `VCC` (3.3 V) and `GND` pins, close to the radio. Observe capacitor polarity.
- If the radio module draws more current than the Uno 3.3 V regulator can provide, use a separate regulated 3.3 V supply and connect its ground to Uno `GND`.
- The Uno uses 5 V logic, while nRF24L01+ signal pins are not 5 V tolerant. Level-shift Uno outputs D9, D10, D11, and D13 to 3.3 V before connecting them to the radio.
- Connect the 1.3-inch 128x64 SH1106 I2C OLED to a supply voltage supported by its breakout board. If it is 3.3 V-only, use an I2C level shifter between the display and the Uno's 5 V logic.

## Signal wiring

| Arduino Uno pin | Connect to | Notes |
|---|---|---|
| D9 | nRF24L01+ CE | |
| D10 | nRF24L01+ CSN | |
| D13 / SCK | nRF24L01+ SCK | Hardware SPI |
| D12 / MISO | nRF24L01+ MISO | Hardware SPI |
| D11 / MOSI | nRF24L01+ MOSI | Hardware SPI |
| A4 / SDA | OLED SDA | I2C; default address `0x3C` |
| A5 / SCL | OLED SCL | I2C |

Connect the OLED `GND` to Uno `GND` and its `VCC` to the supported supply noted above. The display uses the SH1106 128x64 controller and I2C address `0x3C`; adjust the display constructor or address in `src/main.cpp` if the module differs. The receiver and transmitter must both use channel 76, 250 kbps, 16-bit CRC, 5-byte addresses, auto-acknowledgement, and the same 16-byte payload on pipe `00001`. Select `NRF24L01` mode on the transmitter. Valid received packets are shown on the OLED and reported over USB serial at 115200 baud.
