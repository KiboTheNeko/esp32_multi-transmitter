# Mechanical Assumptions & Unknowns

> **All values below are provisional.** Verify against actual modules and enclosure before fabrication.

---

## Board Outline
- **Size**: 195 × 150 mm (provisional).
- **Corners**: 5 mm chamfers at all four corners.
- **Mounting holes**: 4 × M3 (3.2 mm clearance) at (10,10), (185,10), (10,140), (185,140) mm from bottom-left.
- **Thickness**: 1.6 mm FR-4, 2-layer.

---

## Module Socket Heights (Above PCB)
| Module | Assumed Socket Height | Notes |
|--------|----------------------|-------|
| ESP32 DevKit V1 (30-pin) | 8.5 mm | Standard 2.54 mm female header; module sits ~8.5 mm above PCB. |
| nRF24L01+ (full-size 2×4) | 8.5 mm | Same header height; antenna extends toward board edge. |
| OLED 0.96" I2C (1×4) | 8.5 mm | Display face up; PCB sits behind. |
| KY-023 Joystick (1×5) ×2 | 8.5 mm | Stick protrudes ~25 mm above socket. |
| KY-040 Encoder (1×5) | 8.5 mm | Shaft protrudes ~15 mm above socket. |
| Potentiometer Module (1×3) | 8.5 mm | Shaft protrudes ~15 mm above socket. |

**Unknown**: Exact socket part numbers. Heights assume generic 2.54 mm female headers. If lower-profile sockets are used, all heights change.

---

## Component Heights (SMD, on PCB)
| Ref | Package | Height | Notes |
|-----|---------|--------|-------|
| D_LINK, D_TX | 0805 LED | ~0.85 mm | Top-mounted. |
| R_LINK, R_TX, R_J1SW | 0805 | ~0.5 mm | Top-mounted. |
| C_RADIO (47 µF) | Radial D5 × P2.0 | ~5.4 mm | Through-hole, polarized. |
| C_RADIO_HF (100 nF) | 0603 | ~0.8 mm | Top-mounted, adjacent to nRF socket. |
| SW_UP/DOWN/LEFT/RIGHT | 6×6 tactile | ~4.3 mm | Through-hole, top-actuated. |
| SW_TOGGLE | SPDT toggle | ~9.5 mm | Through-hole, bat lever. |

---

## Keepout Zones
| Zone | Rectangle (mm) | Purpose |
|------|----------------|---------|
| ESP32 antenna | (140.87, 19.30) – (145.93, 52.70) | No copper, no silk, no components. |
| nRF24L01+ antenna | (78.92, 7.54) – (94.00, 17.00) | No copper, no silk, no components. |

Both zones are drawn on `F.Cu` and `B.Cu` as keepout areas in the PCB file.

---

## 3D Model Notes
- All STEP files in `Transmitter.3dshapes/` are **placeholder envelopes only** (simple extruded boxes/cylinders).
- They do **not** represent actual mechanical drawings.
- Socket height (8.5 mm) is baked into the model Z-offset.
- The assembly preview (`assembly_3d.png`) uses these placeholders.

---

## Envelope Unknowns Requiring Owner Input
1. **Exact enclosure internal dimensions** — board outline may need to shrink/grow.
2. **Connector positions** — USB, programming header, external antenna if any.
3. **Module sourcing** — if different joystick/encoder/pot modules are used, footprints and placements change.
4. **Socket part numbers** — affect stack height, keepout, and 3D model Z-offset.
5. **Panel/mounting method** — M3 holes are provisional; may need standoffs, clips, or different pattern.
6. **Thermal** — no thermal analysis done; ESP32 and nRF may need airflow or heatsink clearance.

---

## Version
`MECHANICAL_ASSUMPTIONS.md` — Rev A (provisional) — 2026-11-30