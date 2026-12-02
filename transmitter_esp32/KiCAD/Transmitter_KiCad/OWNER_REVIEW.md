# Owner Review Required — Verification Checklist

> **This project is NOT fabrication-ready.** The following items must be verified by the hardware owner before any prototype order.

---

## 🔴 Critical — Must Resolve Before Fabrication

### 1. ESP32 DevKit Pin Count Conflict
- **Issue**: The brief specifies a **30-pin** ESP32 DevKit V1. The widely available `ESP32-DEVKITS` footprint in KiCad libraries is **38-pin** (includes extra GPIOs and bottom-row pins).
- **Current state**: A custom 30-pin symbol (`ESP32_DevKit_V1_30P`) and footprint (`ESP32_DOIT_DevKit_V1_30P_Socketed`) were created from scratch in `Transmitter.kicad_sym` / `Transmitter.pretty`. The 38-pin library part is **not used**.
- **Action required**: Confirm the exact module to be procured matches the 30-pin pinout in `PINOUT_AND_NETS.md`. If a 38-pin module is used, the symbol, footprint, schematic, and PCB must be regenerated.

### 2. Encoder Alternative: PEC11R vs KY-040
- **Issue**: The brief mentions `PEC11R-4120F-S0018` (bare rotary encoder, PCB-mount) as a documented alternative, but the design uses the **KY-040 module** (5-pin socketed, includes pull-ups and push-switch).
- **Current state**: KY-040 footprint (`Encoder_KY040_1x5_Socketed`) and symbol are used. PEC11R would need a completely different 3-5 pin footprint (no built-in pull-ups, different pinout).
- **Action required**: Confirm which encoder will be populated. If PEC11R, regenerate encoder symbol/footprint and update schematic connections (PEC11R typically has 3 pins for encoder + 2 for switch, no VCC/GND pins).

### 3. Board Outline & Envelope
- **Issue**: Board size is **195 × 150 mm** with 5 mm chamfers — **provisional**.
- **Current state**: Mounting holes at corners (M3, 3.2 mm). No enclosure model exists.
- **Action required**: Provide enclosure internal dimensions or confirm board outline. USB cutout, antenna protrusion, and connector clearance must be verified.

### 4. nRF24L01+ Antenna Clearance
- **Issue**: Keepout zone drawn per typical full-size module (antenna at -Y end of module). Actual antenna pattern varies by vendor.
- **Action required**: Verify keepout rectangle (78.92–94.00 × 7.54–17.00 mm) matches the specific nRF24L01+ module to be used. Some "mini" modules have different antenna geometry.

### 5. Socket Part Numbers & Stack Heights
- **Issue**: All modules use generic 2.54 mm female headers assumed at **8.5 mm** height.
- **Current state**: 3D models and assembly preview use this assumption.
- **Action required**: Specify exact socket part numbers (e.g., Samtec, Mill-Max, Harwin). Height affects enclosure clearance, keepout zones, and 3D model Z-offsets.

---

## 🟡 Important — Verify Before Prototype

### 6. GPIO Strapping Pins
The following GPIOs have boot-strapping functions. Carrier includes pull-ups/pulldowns per Espressif guidelines, but **verify module behavior at reset**:
| GPIO | Pin | Function | Carrier Pull | Risk if Wrong |
|------|-----|----------|--------------|---------------|
| GPIO0 | — | Boot mode (not on 30-pin header) | — | N/A |
| GPIO2 | 19 | SDIO / boot | 10k ↑ | Boot loop if held low |
| GPIO5 | 23 | SDIO 3.3V / boot | 10k ↑ | Boot loop if held low |
| GPIO12 | 12 | SDIO sampling / boot | 10k ↑ | Boot loop if held low |
| GPIO15 | 18 | SDIO 3.3V / boot | 10k ↓ | Boot loop if held high |

> ↑ = pull-up to 3V3, ↓ = pull-down to GND. All on carrier PCB.

### 7. Joystick J1 SW Pull-Up (R3)
- **Net**: `J1_SW` (GPIO34, input-only ADC pin).
- **Current**: 10k Ω (R_J1SW) from 3V3 to J1_SW.
- **Verify**: KY-023 switch is open-drain to GND. 10k is typical but confirm with module datasheet.

### 8. LED_TX on SPI MISO (GPIO19)
- **Net**: `LED_TX` shared with `NRF_MISO`.
- **Behavior**: Red LED lights during SPI transactions (MISO toggles).
- **Risk**: LED + 330 Ω loads MISO line. nRF24L01+ MISO drive strength must overcome this. Verify with scope.

### 9. NRF_IRQ Not Connected
- **Pin**: nRF24L01+ pin 8 (IRQ) → ESP32 GPIO27.
- **Current**: NC on carrier (pin 8 of J_RADIO left floating).
- **Action**: Confirm if IRQ is needed. If yes, add trace and update schematic/netlist.

### 10. Potentiometer Taper & Value
- **Current**: 10 kΩ linear assumed (`RV-10K-Module`).
- **Action**: Confirm value (10k/50k/100k) and taper (linear/log). Affects ADC range and firmware scaling.

### 11. OLED I2C Address
- **Current**: 0x3C assumed (common for 0.96" SSD1306).
- **Action**: Verify module address (some are 0x3D). Firmware must match.

### 12. Decoupling Capacitor Values
- **C_RADIO**: 47 µF 6.3 V electrolytic (bulk) + 100 nF 0603 (HF) at nRF socket.
- **Action**: Confirm ESR of 47 µF is low enough for nRF24L01+ current spikes (up to 115 mA TX). Consider 100 µF or add 10 µF ceramic.

---

## 🟢 Nice-to-Have — For Next Revision

### 13. Programming / Debug Header
- No dedicated UART or JTAG header on carrier. ESP32 programmed via USB on DevKit.
- **Consider**: Adding 6-pin UART header (GPIO1/GPIO3) for external debug if DevKit USB is inaccessible in enclosure.

### 14. External Antenna Option
- nRF24L01+ uses on-board PCB antenna. No U.FL / SMA provision.
- **Consider**: Add U.FL footprint with 0 Ω resistor selector for external antenna.

### 15. Power Input Protection
- Carrier derives 3V3 from ESP32 DevKit onboard LDO (max ~500 mA).
- **Risk**: All modules + LEDs + ESP32 TX current may exceed LDO capability.
- **Consider**: Add external 3.3 V LDO (e.g., AMS1117-3.3) on carrier if current budget > 400 mA.

### 16. Reverse Polarity / ESD Protection
- No protection on 3V3/GND nets at module sockets.
- **Consider**: Add TVS diodes (e.g., ESD122) on I2C, SPI, and button lines if cables exit enclosure.

### 17. Silkscreen Legend Completeness
- Functional labels present (J1, J2, ENC, POT, RADIO, OLED, TOGGLE, LINK, TX, UP/DOWN/LEFT/RIGHT).
- **Missing**: Pin-1 indicators on all socket footprints, polarity marks on C_RADIO, LED cathode marks.

---

## ✅ Verification Sign-Off

| Item | Verified By | Date | Notes |
|------|-------------|------|-------|
| ESP32 30-pin pinout matches module | | | |
| Encoder: KY-040 vs PEC11R | | | |
| Board outline fits enclosure | | | |
| nRF antenna keepout matches module | | | |
| Socket part numbers & heights | | | |
| Strapping pull-ups/pulldowns correct | | | |
| J1_SW pull-up value | | | |
| LED_TX on MISO acceptable | | | |
| NRF_IRQ needed? | | | |
| Potentiometer value/taper | | | |
| OLED I2C address | | | |
| Decoupling capacitor selection | | | |

---

## Version
`OWNER_REVIEW.md` — Rev A — 2026-11-30