# ESP32 Multi-Transmitter Carrier Board

KiCad 9 project for a carrier PCB that hosts an ESP32 DevKit V1 (30-pin), nRF24L01+ module, 0.96" I2C OLED, two KY-023 joysticks, a KY-040 rotary encoder, a 10 kΩ potentiometer module, tactile buttons, a toggle switch, status LEDs, and decoupling. All modules are socketed via female headers; passive components are SMD.

## Repository Layout
```
Transmitter_KiCad/
├── Transmitter_KiCad.kicad_pro      # project file
├── Transmitter_KiCad.kicad_sch      # schematic (A2, functional blocks)
├── Transmitter_KiCad.kicad_pcb      # PCB (195 × 150 mm, 2-layer)
├── Transmitter.kicad_sym            # project-local symbol library
├── Transmitter.pretty/              # project-local footprint library
├── Transmitter.3dshapes/            # placeholder STEP models
├── sym-lib-table                    # symbol library table (project-local)
├── fp-lib-table                     # footprint library table (project-local)
├── BOM.csv                          # bill of materials
├── ERC_REPORT.txt                   # electrical rule check (0 violations)
├── DRC_REPORT.txt                   # design rule check (0 violations)
├── README.md                        # this file
├── MECHANICAL_ASSUMPTIONS.md        # mechanical assumptions & unknowns
├── PINOUT_AND_NETS.md               # authoritative pin/net table
├── OWNER_REVIEW.md                  # items requiring owner verification
├── schematic.png                    # rendered schematic
├── pcb_top.png                      # rendered PCB top view
└── assembly_3d.png                  # isometric assembly preview
```

## Quick Start
1. Open `Transmitter_KiCad.kicad_pro` in KiCad 9.
2. All libraries are project-local (`${KIPRJMOD}`) — no system libraries required.
3. Schematic and PCB are synced; ERC/DRC both report 0 violations.

## Electrical Summary
- **Power**: 5 V in via USB on ESP32 DevKit → onboard 3.3 V LDO → all modules.
- **nRF24L01+**: SPI on GPIOs 18/23/19 (SCK/MOSI/MISO), CE=GPIO25, CSN=GPIO26, IRQ=GPIO27 (NC on carrier).
- **OLED**: I2C on GPIO21 (SDA), GPIO22 (SCL).
- **Joysticks**: J1 VRX/VRY/SW on GPIO36/39/34; J2 on GPIO35/32/33.
- **Encoder**: CLK/DT on GPIO16/17, SW on GPIO5.
- **Potentiometer**: Wiper on GPIO4.
- **Buttons**: UP/DOWN/LEFT/RIGHT on GPIO13/14/12/2.
- **Toggle**: GPIO15.
- **LEDs**: LINK (green) on GPIO23, TX (red) on GPIO19 (shared with SPI MOSI — LED only lights during TX).

⚠️ **Strapping notes**: GPIO2, GPIO5, GPIO12, GPIO15 have boot-strapping functions. The carrier includes pull-ups/pulldowns per Espressif guidelines, but verify module behavior at reset.

## Fabrication Notes
- 2-layer, 1.6 mm FR-4, 1 oz Cu, ENIG or HASL.
- Min track/space 0.15 mm / 0.15 mm; min via 0.3/0.6 mm.
- GND pours on both layers, stitching vias on 11 mm grid.
- Antenna keepout zones under ESP32 and nRF24L01+ (no copper, no silk).
- Board outline 195 × 150 mm with 5 mm chamfers — **provisional**, verify enclosure.

## Deliverables Checklist
- [x] Schematic (`.kicad_sch`)
- [x] PCB (`.kicad_pcb`)
- [x] Project-local symbol library (`Transmitter.kicad_sym`)
- [x] Project-local footprint library (`Transmitter.pretty/`)
- [x] 3D placeholder models (`Transmitter.3dshapes/`)
- [x] BOM.csv
- [x] ERC_REPORT.txt (0 violations)
- [x] DRC_REPORT.txt (0 violations)
- [x] README.md
- [x] MECHANICAL_ASSUMPTIONS.md
- [x] PINOUT_AND_NETS.md
- [x] OWNER_REVIEW.md
- [x] schematic.png
- [x] pcb_top.png
- [x] assembly_3d.png

## License
This project is licensed under the MIT License; see the repository-root [LICENSE](../../../LICENSE). Third-party materials retain their own license terms.