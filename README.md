# ESP32 Multi-Transmitter

A multi-protocol RC transmitter project built around an ESP32 DevKit. The firmware supports BLE XInput, Wi-Fi/MQTT, ESP-NOW, and nRF24L01+ transmission modes, with companion receiver projects, a live MQTT telemetry dashboard, and custom KiCad hardware.


## Video

YouTube video: _https://youtu.be/3ma5YJTLYCo_

## Project areas

- [ESP32 transmitter firmware and Wokwi configuration](./transmitter_esp32/)
- [ESP32 ESP-NOW receiver](./receiver_esp32_espnow/)
- [Arduino Uno nRF24L01+ receiver](./receiver_uno_nrf24/)
- [MQTT telemetry dashboard](./mqtt_dashboard/dashboard.html)
- [KiCad carrier-board project](./transmitter_esp32/KiCAD/Transmitter_KiCad/)

## Hardware

The carrier board is designed for an ESP32 DevKit V1, nRF24L01+ module, OLED, joysticks, rotary encoder, potentiometer, switches, and status LEDs. See the [KiCad project documentation](./transmitter_esp32/KiCAD/Transmitter_KiCad/README.md) for the board details and design notes.

### Wokwi circuit reference

![Wokwi transmitter circuit reference](./transmitter_esp32/KiCAD/wokwi_transmitter_reference.png)

### Schematic

![Transmitter schematic](./transmitter_esp32/KiCAD/Schematic.png)

### PCB

![Transmitter PCB](./transmitter_esp32/KiCAD/PCB.png)

### 3D PCB view

![3D view of the transmitter PCB](./transmitter_esp32/KiCAD/Transmitter_KiCad/pcb_top.png)

### Enclosure

![Transmitter enclosure](./transmitter_esp32/enclosure/Enclosure.png)

![Exploded view of the transmitter enclosure](./transmitter_esp32/enclosure/Exploded%20View.png)

The enclosure STEP model is available on [GrabCAD](https://grabcad.com/library/esp32-multi-transmitter-1).

## Firmware configuration

Copy `transmitter_esp32/include/secrets.example.h` to `transmitter_esp32/include/secrets.h` and set your local Wi-Fi and peer configuration. `secrets.h` is ignored by Git; do not commit credentials.

## License

Unless a file states otherwise, this project is licensed under the MIT License; see [LICENSE](./LICENSE). Third-party materials retain their own license terms. For example, [NRF24L01_.lib](./transmitter_esp32/KiCAD/NRF24L01_/NRF24L01_.lib) declares CC BY-SA 4.0 with Design Exception 1.0.
