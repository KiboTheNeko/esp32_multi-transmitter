# PCB Design Delegation Brief — ESP32 Wireless Transmitter

**Target CAD:** KiCad  
**Design type:** Two-layer carrier PCB with removable socket-mounted modules  
**Reference layout:** `wokwi_transmitter_reference.png` (the attached Wokwi-style layout image)  
**Status:** Initial design brief — complete the project, then stop and request owner review before treating it as fabrication-approved.

---

## 1. Mission and expected behavior

You are responsible for creating the complete KiCad project for the ESP32 transmitter: schematic, assigned symbols and footprints, custom project footprint library, 3D placeholder models for the complete assembly, PCB placement, routed PCB, and review artifacts.

Use the attached Wokwi diagram as the **starting point for physical arrangement and visual hierarchy**. The textual wiring/net table in this document is the **authoritative source for electrical connectivity**. Do not infer electrical nets from the colors or crossing paths in the Wokwi screenshot.

The board is a **carrier PCB**. The ESP32 DevKit V1, nRF24L01+, OLED, two joystick modules, encoder module, and potentiometer module must be removable and replaceable using female socket headers. Discrete LEDs, resistors, capacitors, pushbuttons, and the toggle switch may be mounted directly on the carrier PCB.

Work autonomously through the initial design. Do not stop to ask questions during ordinary implementation. Where a physical dimension or module variant is unknown, make a clearly documented provisional assumption, create an editable placeholder, and include it in a concise **Owner Verification Required** list. Do not conceal uncertainty or present approximate 3D geometry as a verified mechanical fit.

When the initial project is complete, present the owner with the schematic, PCB, 3D assembly view/render, validation results, and a short list of decisions that require owner verification. **Wait for owner approval/tweaks before claiming the design is fabrication-ready or releasing final manufacturing files.**

## 2. Source files and design authority

1. Read this document completely.
2. Open and inspect `wokwi_transmitter_reference.png`. If it is not in the working directory, ask the user to place the supplied image beside this file; do not silently ignore it.
3. Use the supplied GPIO table below as the required initial pin assignment.
4. Use the Wokwi image only for relative placement and orientation. It is not a dimensioned mechanical drawing.
5. Prefer KiCad's installed official libraries for standard parts. Create project-local custom footprints and symbols when the exact physical module or switch is not represented by a suitable standard library item.
6. Do not substitute a bare IC footprint for a breakout-board footprint. For example, the nRF24L01+ on this board is a removable module, not a bare QFN radio IC.

![Wokwi transmitter placement reference](./wokwi_transmitter_reference.png)

If a conflict is found between a generic module convention and the actual pin labels on the selected module, preserve the named electrical function and document the physical pin-number mapping. Do not guess the connector pin order.

## 3. Physical layout reference and orientation

### 3.1 Coordinate convention

For interpreting the reference image, use a normalized top-view coordinate system:

- `X = 0%` is the image's left edge; `X = 100%` is its right edge.
- `Y = 0%` is the image's top edge; `Y = 100%` is its bottom edge.
- The listed coordinates are approximate visual centers, not mechanical dimensions.
- Preserve the relative arrangement and spacing. Do not scale component footprints to make the image fit.
- Expand the PCB outline as needed to accommodate real footprints, courtyards, keepouts, mounting holes, and edge clearances.

The KiCad PCB's coordinate orientation may be transformed as needed; preserve the visual relationship when viewed from the component/top side.

### 3.2 Component placement map

| Ref / assembly | Approx. image center (X%, Y%) | Starting orientation | Placement and orientation instruction |
|---|---:|---:|---|
| OLED module | 26%, 39% | 0° | Upper-left area. Display long axis horizontal. Display face points toward the enclosure/front. Keep its connector/header edge oriented toward the top edge as seen in the reference unless the actual module geometry requires otherwise. |
| nRF24L01+ module | 42%, 41% | 0° | Upper-middle, between OLED and ESP32. Orient the module antenna toward the top edge of the board/reference image. Keep the radio and antenna region clear of copper and tall components according to the actual module antenna geometry. |
| ESP32 DevKit V1 | 65%, 40% | 0° | Upper-right area. Long axis horizontal. The antenna end faces left in the reference and the USB connector faces the right board edge. Keep the USB connector accessible at/through the right edge; do not cover it with enclosure walls or components. |
| Left joystick J1 | 30%, 61% | 0° | Left-middle control area. Keep the joystick actuator centered in its enclosure opening. Orient the module connector toward the board center/right where possible. Preserve its full board outline and any mounting holes. |
| Right joystick J2 | 71%, 61% | 0° | Right-middle control area. Keep the joystick actuator centered in its enclosure opening. Orient the module connector toward the board center/left where possible. Preserve its full board outline and any mounting holes. |
| Toggle S1 | 46%, 61% | To suit exact switch body | Near the center gap between the joystick modules, approximately as shown. Keep the actuator accessible from the enclosure/front. Use the exact manufacturer's mounting geometry. |
| UP button | 23%, 77% | 0° | Lower-left control area. Top switch in the vertical UP/DOWN pair. Actuator centered under its enclosure cap. |
| DOWN button | 23%, 88% | 0° | Directly below UP, aligned on the same vertical axis. |
| Rotary encoder module | 35%, 83% | 0° | Lower-middle-left. Keep its shaft/knob accessible from the enclosure/front. Preserve room for the complete module body and connector. Encoder push-switch pin is intentionally unused electrically. |
| Potentiometer module | 50%, 85% | 0° | Lower-middle, to the right of the encoder as shown. Keep its knob/shaft accessible. Use the actual module's 3-pin connector and mounting geometry. |
| LEFT button | 63%, 84% | 0° | Lower-right control area, left member of the LEFT/RIGHT pair. |
| RIGHT button | 75%, 84% | 0° | To the right of LEFT, aligned horizontally. |
| Green connection LED | Near lower/right side of ESP32/control area | As convenient | Place where visible through the enclosure. Clearly mark `LINK` or `CONNECTED` on silkscreen. |
| Red transmit LED | Near green LED | As convenient | Place beside the green LED with clear separation. Clearly mark `TX`. |
| Radio decoupling capacitor(s) | Immediately beside nRF socket power pins | As convenient | Keep the electrolytic and optional ceramic capacitor close to the nRF24 3V3/GND pins with short supply/return paths. |

**Placement priorities:**

1. Preserve joystick, button, encoder, potentiometer, OLED, and toggle actuator positions relative to the reference image.
2. Preserve the ESP32 USB access and antenna clearances.
3. Preserve the nRF antenna clearance and put its supply capacitors next to the socket.
4. Keep all module sockets, module outlines, and mechanical mounting features inside the PCB outline with suitable edge clearance.
5. If the reference arrangement cannot fit with real dimensions, enlarge the PCB. Do not overlap components or shrink footprints.
6. Add sensible mounting holes/standoffs, but do not place holes through a module, trace, socket, or control actuator. Their final locations can be provisional if no enclosure drawing exists.

### 3.3 Orientation and enclosure assumptions

The screenshot appears to show the ESP32 USB connector at the right, the ESP32 antenna at the left, and the nRF antenna toward the top. Preserve those directions in the initial top-side 3D assembly. The actual enclosure dimensions, panel thickness, control-cap dimensions, and mounting-hole locations have not been supplied. Do not invent final enclosure dimensions; create a provisional board outline and flag mechanical integration for review.

## 4. Electrical connectivity — authoritative net list

Create a clean, readable schematic grouped into functional blocks: ESP32, radio, display, joysticks, encoder/potentiometer, buttons/toggle, LEDs, and power/decoupling. Use named nets and connector pin labels. Avoid a schematic that reproduces the Wokwi wire-crossing spaghetti.

### 4.1 ESP32 GPIO mapping

| ESP32 signal | Connect to | Electrical behavior / notes |
|---|---|---|
| GPIO32 | J1 joystick X / VRX | ADC1 analog input |
| GPIO33 | J1 joystick Y / VRY | ADC1 analog input |
| GPIO34 | J2 joystick X / VRX | ADC1 input-only |
| GPIO35 | J2 joystick Y / VRY | ADC1 input-only |
| GPIO36 / VP | Potentiometer wiper | ADC1 analog input; pot outer terminals to 3V3 and GND |
| GPIO39 / VN | J1 joystick SW | Input-only; external 10kΩ pull-up to 3V3; switch closes to GND |
| GPIO15 | J2 joystick SW | Active-low switch to GND; use internal pull-up in firmware. Do not hold low during reset/boot. |
| GPIO25 | Encoder CLK | Encoder output; internal pull-up in firmware |
| GPIO26 | Encoder DT | Encoder output; internal pull-up in firmware |
| GPIO27 | RIGHT button | Active-low momentary switch to GND; this is the RIGHT button, not the encoder SW |
| GPIO13 | Toggle switch S1 | Active-low switch to GND; internal pull-up in firmware |
| GPIO14 | UP button | Active-low momentary switch to GND; internal pull-up in firmware |
| GPIO16 | DOWN button | Active-low momentary switch to GND; internal pull-up in firmware |
| GPIO17 | LEFT button | Active-low momentary switch to GND; internal pull-up in firmware |
| GPIO2 | Green connection LED anode through 330Ω | LED cathode to GND; active-high |
| GPIO12 | Red transmit LED anode through 330Ω | LED cathode to GND; active-high |
| GPIO21 | OLED SDA | I²C data, 3.3V logic |
| GPIO22 | OLED SCL | I²C clock, 3.3V logic |
| GPIO4 | nRF24 CE | Radio control |
| GPIO5 | nRF24 CSN | SPI chip select |
| GPIO18 | nRF24 SCK | VSPI clock |
| GPIO19 | nRF24 MISO | VSPI MISO |
| GPIO23 | nRF24 MOSI | VSPI MOSI |
| GPIO0 | No connection | Leave unused. Do not assign it to a control or strap. |

All other ESP32 pins should remain unconnected unless required by the actual DevKit board's power/ground connections. Do not reroute or reassign the table above without presenting the proposed change to the owner.

### 4.2 Power and common ground

- The ESP32 DevKit V1 is powered through its own USB connector or its documented regulated board input. The carrier PCB must not add an unrequested battery charger, battery connector, or voltage regulator.
- Take the carrier's peripheral `3V3` rail from the ESP32 DevKit's `3V3` pin.
- Connect every module ground and all discrete circuit returns to the common `GND` net.
- Do **not** connect nRF24L01+ VCC to 5V. It must be supplied from 3.3V.
- Power the OLED, both joystick modules, potentiometer module, encoder module, and nRF24L01+ from 3V3, provided the actual breakout boards support 3.3V operation.
- If a breakout's silkscreen calls its supply pin `5V` or `VCC`, connect it to 3V3 only after verifying its circuit accepts 3.3V. Never assume the label means 5V is required.
- Put a polarized 47µF electrolytic capacitor directly across the nRF socket's 3V3 and GND, close to the radio. Positive to 3V3, negative to GND. The specified allowable range is 10–100µF; 47µF is the initial BOM choice.
- Also place a 100nF ceramic bypass capacitor close to the nRF power pins if practical. This is an added decoupling recommendation, not a replacement for the bulk capacitor.
- Check the current demand of all modules against the DevKit's 3.3V regulator capability. Record the result and any uncertainty; do not silently assume the regulator has unlimited current.

### 4.3 Connector functional pin definitions

Use functional pin names in the schematic. Determine physical pin numbers/orientation from the actual selected module's silkscreen, datasheet, or a verified board drawing before assigning pads. Do not rely on an assumed connector orientation.

- **J1 / J2 joystick module:** `GND`, `3V3`, `VRX`, `VRY`, `SW`. Map the functions to the module's real 1×5 pin order. Analog outputs must remain within ESP32 3.3V limits.
- **Encoder module:** `CLK`, `DT`, `SW`, `3V3`, `GND` (or the verified order printed on the module). `SW` is intentionally marked `No Connect`; do not route it to GPIO27. GPIO27 belongs to the separate RIGHT button.
- **Potentiometer module:** `3V3`, `WIPER`, `GND` in the verified physical order. Wiper to GPIO36.
- **OLED module:** `GND`, `VCC/3V3`, `SCL`, `SDA` in the verified physical order. SDA to GPIO21, SCL to GPIO22.
- **Standard nRF24L01+ module:** use a 2×4, 2.54mm socket only if the physical radio is the common full-size 2×4 board. Functional pins are `GND`, `VCC`, `CE`, `CSN`, `SCK`, `MOSI`, `MISO`, and `IRQ`. Connect the first seven functions as required; `IRQ` is not used and should be marked `No Connect` unless the selected module requires otherwise. Verify actual pin positions and orientation from the module marking/datasheet.
- **Mini nRF24L01+ variant:** if the owner’s actual board is the 1×8, 1.27mm mini version, do not use the 2×4 footprint. Create the matching 1×8 socket footprint and update the module 3D placeholder. This variant must be called out for owner verification.

### 4.4 Switch and LED circuit details

- Four momentary switches: `UP`, `DOWN`, `LEFT`, `RIGHT`. Each connects its assigned GPIO to GND when pressed. Use ESP32 internal pull-ups in firmware; no external pull-ups are required for these four buttons by the supplied design.
- Toggle S1: connects GPIO13 to GND when active/closed; internal pull-up in firmware. Verify the selected C&K switch's contact configuration and pin numbering. Show its actual common/throw wiring in the schematic.
- J1 joystick SW: add one external 10kΩ resistor from GPIO39/J1_SW to 3V3. J1 switch shorts that net to GND.
- J2 joystick SW: switch between GPIO15 and GND; internal pull-up in firmware. Note the ESP32 boot-strapping behavior.
- Encoder SW: no-connect marker; it is intentionally unused.
- Green LED: GPIO2 → 330Ω series resistor → LED anode; LED cathode → GND (or electrically equivalent ordering with the anode on the GPIO side). Active-high.
- Red LED: GPIO12 → 330Ω series resistor → LED anode; LED cathode → GND. Active-high.
- Verify LED polarity and resistor placement in schematic, footprint pin numbering, and silkscreen.

### 4.5 ESP32 boot-strap and pin-safety review

The supplied mapping uses ESP32 strapping pins, including GPIO2, GPIO5, GPIO12, and GPIO15. Preserve the user's mapping in the initial design, but perform an explicit startup-state review:

- Check whether the LED/load on GPIO2 or GPIO12 can disturb reset sampling.
- Check the nRF module's CSN behavior on GPIO5 during reset/power-up.
- Check the GPIO15 joystick switch state during reset; make the enclosure/controls unlikely to hold it active while booting and document the requirement.
- Pay special attention to GPIO12's flash-voltage strapping role on classic ESP32 modules.
- Do not silently move a signal to another GPIO. If a real boot conflict is identified, add a clearly justified proposed alternative and ask the owner to approve the pin change.

## 5. Footprints and project-local libraries

Use the following standard KiCad footprint library IDs where the physical geometry genuinely matches. Verify the installed KiCad version/library name in the local environment; do not invent an ID if it is absent.

### 5.1 Standard library candidates

| Part | Qty. | Initial KiCad footprint ID / approach |
|---|---:|---|
| Generic 1×4 female socket | 1 | `Connector_PinSocket_2.54mm:PinSocket_1x04_P2.54mm_Vertical` |
| Generic 1×5 female socket | 3 | `Connector_PinSocket_2.54mm:PinSocket_1x05_P2.54mm_Vertical` |
| Generic 1×3 female socket | 1 | `Connector_PinSocket_2.54mm:PinSocket_1x03_P2.54mm_Vertical` |
| Generic 2×4 female socket | 1 | `Connector_PinSocket_2.54mm:PinSocket_2x04_P2.54mm_Vertical` |
| 0805 LED | 2 | `LED_SMD:LED_0805_2012Metric` |
| 0805 resistor | 3 | `Resistor_SMD:R_0805_2012Metric` |
| 47µF radial electrolytic, provisional body Ø5mm, lead pitch 2mm | 1 | `Capacitor_THT:CP_Radial_D5.0mm_P2.00mm` only if the selected capacitor datasheet matches |
| 100nF ceramic bypass, provisional 0603 | 1 | `Capacitor_SMD:C_0603_1608Metric` |
| M3 mounting hole, 3.2mm drill | 4 provisional | `MountingHole:MountingHole_3.2mm_M3` |
| 6×6mm tactile switch candidate | 4 | `Button_Switch_THT:SW_PUSH_6mm_H7.3mm` only if hole spacing, height and actuator match; otherwise custom TS01 footprint |

The above generic connector footprints are suitable for socket strips only when the exact connector pitch, row count, pin count, body height, and physical insertion method match. The module body outline and full assembly 3D placeholder still need to be represented in a custom project footprint/model.

### 5.2 Required project-local footprints

Create a project-local library named `Transmitter.pretty`. Use clear, stable footprint identifiers similar to the following (names may be adjusted if justified, but keep the meaning):

| Project-local footprint ID | Use |
|---|---|
| `Transmitter:ESP32_DOIT_DevKit_V1_30P_Socketed` | Combined 30-pin ESP32 DevKit assembly footprint with two socket rows, complete module outline, USB opening/clearance, antenna keepout annotation, and 3D placeholder |
| `Transmitter:NRF24L01_FullSize_2x4_Socketed` | Full-size 2×4 radio module socket/assembly footprint, board outline and 3D placeholder |
| `Transmitter:NRF24L01_Mini_1x8_Socketed` | Alternative mini-radio 1×8 footprint/model, only if needed; do not assign both variants simultaneously |
| `Transmitter:OLED_096_I2C_1x4_Socketed` | OLED module socket, display-board outline, connector and display-area keepout/3D placeholder |
| `Transmitter:Joystick_KY023_1x5_Socketed` | Joystick breakout socket and board outline; assign twice, once for J1 and once for J2 |
| `Transmitter:Encoder_KY040_1x5_Socketed` | Encoder breakout socket, board outline and 3D placeholder |
| `Transmitter:Potentiometer_Module_1x3_Socketed` | Potentiometer module socket, board outline and 3D placeholder |
| `Transmitter:TS01_66_73_Tactile_Switch` | Exact tactile switch pattern if not fully matched by the standard library footprint |
| `Transmitter:CK_7103MD9V3BE_Toggle` | Exact C&K toggle footprint from manufacturer mounting drawing |

For the combined ESP32 footprint, the schematic symbol must expose the actual 30-pin DevKit connections with correct pad numbering. A pair of independent 1×15 connectors is not enough if it leaves the schematic-to-PCB pin mapping ambiguous. Either create one custom 30-pin module symbol and one matching combined footprint, or use a rigorously checked equivalent method that preserves one-to-one pin/pad mapping.

For each module footprint:

- Include actual socket pad dimensions, drill sizes, pitch, row spacing, and pad numbering.
- Include `F.SilkS` board outline and module name/pin-one marker.
- Include a courtyard large enough for the actual breakout module, not just the connector.
- Include `F.Fab` outline and connector/actuator reference marks.
- Include explicit mounting holes/mechanical supports if the real daughterboard has them and they are required for retention.
- Add a component-side keepout for actuator travel and antenna clearance where applicable.
- Record the physical source, source URL/file, dimensions, and confidence level in `MECHANICAL_ASSUMPTIONS.md`.

### 5.3 Mechanical measurements — do not guess silently

The Wokwi image is not to scale. Verify from physical measurements, module drawings, or trusted CAD for:

- ESP32 DevKit V1 exact 30-pin variant, row-to-row center spacing, board outline, USB connector position/overhang, antenna end, and socket height.
- OLED board width/height, connector pin order and location, display window position, and socket height.
- nRF24 module variant (full-size 2×4 vs mini 1×8), board outline, connector location and antenna end.
- Each joystick board outline, 5-pin header location/order, mounting-hole locations, actuator center, and total installed height.
- Encoder board outline, pin order, shaft center/height, and mounting details.
- Potentiometer module outline, pin order and shaft center/height.
- Tactile switch exact body, lead pattern, actuator center and height.
- C&K toggle exact bushing/panel geometry and PCB mounting footprint.
- 47µF capacitor's exact diameter, height, lead spacing and polarity marking.

If a measurement cannot be verified, create a clearly labeled provisional placeholder and list the value in `MECHANICAL_ASSUMPTIONS.md` with `VERIFY WITH OWNER`.

## 6. 3D models and full assembly placeholders

The finished KiCad 3D Viewer must show the complete PCB and the major installed components/modules, not just bare solder pads.

Create a project-local 3D model directory named `Transmitter.3dshapes/`. Prefer STEP models (`.step`/`.stp`) linked from footprints using a project-relative path such as `${KIPRJMOD}/Transmitter.3dshapes/<model>.step`. Use available, dimensionally appropriate vendor models when they can be verified. Otherwise create simple, visually distinct placeholder STEP geometry.

At minimum, provide models/placeholders for:

- ESP32 DevKit V1 board, two socket strips, metal USB connector, antenna region/shield, and major components.
- nRF24L01+ module board, socket, radio can/antenna representation as applicable.
- OLED breakout board, display glass/window, header and socket.
- Both joystick breakout boards, joystick bodies/sticks/caps, header pins and sockets.
- Encoder breakout board, encoder body/shaft/knob, header and socket.
- Potentiometer module, body/knob/shaft and header/socket.
- Four tactile pushbuttons and their actuators.
- C&K toggle switch body/actuator and mounting hardware.
- LEDs, resistors, radial capacitor, ceramic capacitor and mounting hardware.

3D implementation requirements:

1. Align every model origin and Z-height with its footprint so it renders at the correct location above the PCB.
2. Represent socket height and the daughterboard separation realistically enough to reveal collisions and enclosure-height concerns.
3. Keep the module models as provisional if they are not based on verified dimensions. Use a visible/simple placeholder body rather than falsely accurate detail.
4. Include source and confidence notes for each model in `MECHANICAL_ASSUMPTIONS.md`.
5. Make sure the ESP32 USB connector, joystick caps, encoder/pot knobs, OLED display area, toggle actuator and mounting holes are clearly visible in the assembled 3D view.
6. If STEP color support is inconsistent in the installed KiCad viewer, prioritize shape, scale, orientation and collision checking over appearance.
7. Do not use the reference screenshot as a texture or substitute for actual component solids.

## 7. PCB construction and routing requirements

- Use a two-layer PCB unless a specific routing/electrical reason is documented for another stackup.
- Use continuous GND copper zones where practical; avoid splitting the ground return under the radio, ESP32, SPI and analog joystick/potentiometer signals.
- Keep the nRF24 3V3/GND capacitor loop short and place the capacitor next to the socket power pads.
- Give the 3V3 feed and radio branch sensible width for transient radio current. Document the chosen widths and the assumed fab capabilities.
- Keep analog nets `J1_VRX`, `J1_VRY`, `J2_VRX`, `J2_VRY`, and `POT_WIPER` away from noisy switching/power loops as practical.
- Keep SPI routes reasonably short and avoid unnecessary stubs.
- Keep antenna regions free of copper, vias, traces, and tall parts to the extent required by the module vendor's antenna guidance. Add explicit keepout/notes on the PCB.
- Do not route through the ESP32 USB insertion/plug area or block access to the connector.
- Keep module pin labels legible on silkscreen. At minimum label all module connectors with their signal names and pin 1.
- Add polarity markings for LEDs and electrolytic capacitor. Clearly mark 3V3 and GND at external module connectors.
- Add reference designators and short functional labels: `OLED`, `RADIO`, `J1`, `J2`, `ENC`, `POT`, `UP`, `DOWN`, `LEFT`, `RIGHT`, `LINK`, and `TX`.
- Use thermal reliefs where appropriate for through-hole pads and copper zones.
- Use conservative default design rules only as a provisional starting point; inspect the installed KiCad DRC settings and record the chosen minimum clearance, track width, via size, annular ring, and copper-to-edge clearance. Do not claim these match a particular PCB manufacturer unless one is specified.
- Keep test pads or accessible probe points for `3V3`, `GND`, `SCK`, `MOSI`, `MISO`, `CSN`, `CE`, `SDA`, and `SCL` if space allows.

## 8. Schematic quality requirements

- Use a custom, clearly named ESP32 DevKit V1 symbol with correct 30-pin mapping; do not draw an ESP32-WROOM bare module in place of the DevKit board.
- Use functional connector symbols for all plug-in modules. Pin names should be human-readable and correspond to actual module signals.
- Use explicit power symbols/net labels for `3V3` and `GND`.
- Use no-connect markers on unused module pins, including encoder SW and nRF IRQ where applicable.
- Add the external J1_SW 10kΩ pull-up explicitly.
- Show the two LED series resistors and LED polarities explicitly.
- Add the nRF24 47µF capacitor and optional 100nF ceramic bypass capacitor explicitly.
- Add notes for active-low buttons, internal pull-ups, and boot-strap pin caution.
- Add ERC exclusions only where electrically justified and documented. Do not suppress genuine pin/power errors just to obtain a clean ERC report.
- Give every component a unique reference and a meaningful value/part description.

## 9. Project deliverables

Create a tidy project directory, for example:

```text
Transmitter_KiCad/
├── Transmitter_KiCad.kicad_pro
├── Transmitter_KiCad.kicad_sch
├── Transmitter_KiCad.kicad_pcb
├── Transmitter.pretty/
│   └── *.kicad_mod
├── Transmitter.3dshapes/
│   └── *.step
├── sym-lib-table              # only if a project-local symbol library is used
├── fp-lib-table
├── README.md
├── MECHANICAL_ASSUMPTIONS.md
├── PINOUT_AND_NETS.md
├── BOM.csv
├── ERC_REPORT.txt
├── DRC_REPORT.txt
├── assembly_3d.png            # screenshot/render of complete 3D assembly
├── pcb_top.png                # top-side PCB render
└── schematic.png              # readable schematic export
```

Also include a short `OWNER_REVIEW.md` that lists every unresolved decision, dimensional assumption, and proposed change requiring approval.

Do not include generated build/cache files or absolute paths that only work on your machine. Keep the project portable using `${KIPRJMOD}` paths and project-local library tables.

## 10. Validation and completion criteria

Before presenting the project:

1. Re-open the generated schematic and PCB in KiCad to verify the files are valid and linked.
2. Run the available KiCad schematic ERC and PCB DRC command-line checks. First inspect the installed `kicad-cli` help/version and use the correct syntax for that installed version.
3. Resolve all avoidable ERC/DRC errors. Document any remaining intentional warning/error with the reason; do not claim a clean check if it is not clean.
4. Verify every signal in Section 4 against the schematic netlist and PCB pad mapping.
5. Confirm there are no accidentally connected pins, swapped joystick axes, LED polarity errors, missing pull-up resistor, or 5V connection to the nRF24 VCC.
6. Confirm the footprint pad numbers match the custom symbols and physical connector orientations.
7. Open the KiCad 3D Viewer and check module orientation, socket height, overlapping bodies, USB access, control actuator clearance, antenna keepouts, and mounting holes.
8. Export clear review images: schematic, top-side PCB, bottom-side PCB, and complete 3D assembly.
9. Export a provisional BOM and list any unverified part numbers/footprints.
10. Keep Gerbers/drill files clearly marked as **PROVISIONAL — NOT OWNER APPROVED** if generated for review. Do not state that they are ready to order until the owner approves the mechanical assumptions and pin/boot review.

The project is ready for owner review when the schematic and PCB are internally consistent, the custom libraries and 3D placeholders are included, validation has been run and reported honestly, and unresolved assumptions are clearly visible.

## 11. Required owner handoff message

When finished, stop implementation and report:

- Where the KiCad project directory was created.
- Which files are the schematic and PCB.
- A top-view and 3D assembly preview.
- ERC and DRC summary, including remaining warnings/errors.
- Confirmation that the pin mapping in Section 4 was preserved, or a precise list of proposed changes.
- Which footprints/models are verified versus provisional placeholders.
- A concise numbered **Owner Verification Required** list. Prioritize ESP32 variant/row spacing, nRF24 module variant, joystick/OLED/encoder/pot module dimensions and pin order, toggle/pushbutton mounting patterns, enclosure/board size, and any boot-strapping concern.

Then ask the owner to mark up the preview or request tweaks. Do not continue into a final manufacturing release until the owner has reviewed the first complete design.

---

## Appendix A — Initial component/BOM inventory

| Ref. | Component | Qty. | Mounting |
|---|---|---:|---|
| U1 | DOIT ESP32 DevKit V1, 30-pin variant | 1 | Removable female sockets |
| J_RADIO | nRF24L01+ module | 1 | Removable female socket; 2×4 or mini 1×8 variant to verify |
| J_OLED | I²C OLED module | 1 | Removable female socket, normally 1×4 |
| J1, J2 | Dual-axis joystick modules | 2 | Removable 1×5 sockets |
| J_ENC | Rotary encoder module | 1 | Removable 1×5 socket |
| J_POT | Potentiometer module | 1 | Removable 1×3 socket |
| SW_UP, SW_DOWN, SW_LEFT, SW_RIGHT | Momentary tactile switches | 4 | Direct PCB mount |
| SW_TOGGLE | C&K 7103MD9V3BE toggle switch (per prior component selection) | 1 | Direct PCB mount; exact pattern required |
| D_LINK | Green connection LED | 1 | 0805 SMD |
| D_TX | Red transmit LED | 1 | 0805 SMD |
| R_LINK, R_TX | 330Ω resistors | 2 | 0805 SMD |
| R_J1SW | 10kΩ pull-up resistor | 1 | 0805 SMD |
| C_RADIO | 47µF electrolytic capacitor | 1 | Through-hole, provisional dimensions |
| C_RADIO_HF | 100nF ceramic capacitor | 1 | 0603 SMD, recommended addition |
| H1–H4 | M3 mounting holes | 4 provisional | PCB mechanical features |

## Appendix B — Explicit non-goals / things not to change silently

- Do not redesign the transmitter firmware or change GPIO assignments.
- Do not connect the nRF24L01+ to 5V.
- Do not connect the encoder SW pin to GPIO27; GPIO27 is the separate RIGHT button.
- Do not use GPIO0; it is explicitly unused.
- Do not remove the external 10kΩ pull-up on GPIO39/J1_SW.
- Do not assume the Wokwi screenshot supplies physical dimensions.
- Do not substitute a bare nRF24 IC footprint for the radio breakout module.
- Do not claim generated placeholder 3D geometry is a certified mechanical fit.
- Do not mark the PCB fabrication-ready until the owner has reviewed the first complete design.
