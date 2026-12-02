# ESP32 ESP-NOW Receiver Netlist

## Power and common ground

- Power the receiver ESP32 DevKit through its USB connector or regulated board input.
- No external 3.3 V rail or ground connection is required when the board is powered by USB.

## Signal wiring

- No external GPIO connections are required. The receiver uses its built-in Wi-Fi radio for ESP-NOW.
- Connect the board to a computer by USB for power and serial telemetry; use a 115200 baud serial monitor to read the boot MAC address and received packets.
- Do not connect the transmitter's GPIO pins to the receiver. Both boards communicate wirelessly.
