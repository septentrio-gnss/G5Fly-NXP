# Hardware versioning

This file lists every hardware version of the G5Fly NXP board.
A released version never changes: any hardware change requires a new version (see [GUIDELINES.md](GUIDELINES.md)).

| Version | Directory | Git tag | Status | Date |
|---|---|---|---|---|
| v1 | [`hardware/versions/v1`](hardware/versions/v1) | `v1.0` | Prototype | 2026-09 |

Status values:
- `Prototype` (validation in progress)
- `Validated` (tested and working)
- `Released` (published for production)
- `Obsolete` (replaced)

---

## v1 (current)

**Status:** Prototype (validation in progress)

### Main features
- 30.5 x 30.5 mm FPV mounting pattern, with a removable V-cut extension (30.5 x 40 mm)
- Septentrio mosaic-G5 GNSS receiver, dual MMCX antenna connectors (MAIN / AUX)
- NXP MCXA154VLH microcontroller (user Zephyr application), TJA1462 CAN transceiver
- BMM350 magnetometer on a dedicated I2C bus
- USB-C (USB 2.0 and power)
- JST-GH connectors: CAN (x2), GNSS UART, MCU I2C, PPS / event
- Tag-Connect TC2030 SWD programming footprint
- Antenna supply selected with JP1 (3.3 V or 5 V)
- DF40 connector for the NXP MR-MCXN-T1 hub

### Manufacturing
- JLCPCB, September 2026: 2 assembled boards
- 6-layer FR-4, 1.6 mm, OSP finish
- V-cut requested with the remark `PCB Requirement: User.1 layer should be used as the V-cut guide layer.`
- mosaic-G5 (`U1`) consigned to JLCPCB
- Order procedure: [PRODUCTION.md](PRODUCTION.md)

### Changes after manufacturing (not yet manufactured or tested)
The files in [`hardware/versions/v1`](hardware/versions/v1) are not exactly the boards manufactured in September 2026. They include these changes:
- **PPS moved from `P3_29` to `P3_30`.** `P3_29` is the MCXA154 ISP pin: when the PPS held it low at reset, the MCU started in ISP mode and flashing could fail.
- **Added `R35`** (10 kΩ): pull-up from `P3_29` to +3.3V_DIG, so the MCU always starts normally.
- **Added `R36`** (10 kΩ): pull-up on `NRST`.
- **Production files regenerated from the KiCad project** (December 2026). The LCSC part numbers chosen during the September order were copied into the `LCSC Part` field of the schematic, and the test points were excluded from the BOM. Apart from the changes above, parts, board outline, V-cut and copper are identical to the September 2026 order.

### Assembly notes
- R30 and R31 (0 Ω, marked `SHUNT`) are not populated.
- JP1: solder the bridge for the antenna supply voltage (see [DESIGN.md](DESIGN.md)).

### Known issues
- The copper zones cross the V-cut line (GND on F.Cu, B.Cu, In1, In2, In4; +3.3V_DIG on In3). A future revision should keep copper away from the line.
- The silkscreen texts use the `72 Black` font, which is not a KiCad font: on a computer without it, the silkscreen is drawn with another font.
- Some footprints and symbols still come from external libraries (EasyEDA, legacy).
- Some 3D models are missing (3D view only, no impact on manufacturing).

### Validation
Validation in progress. Test results: [`G5Fly_NXP_test_plan.xlsx`](hardware/versions/v1/G5Fly_NXP_test_plan.xlsx)

## Template for a new version

Copy this block above the previous version:

    ## vX

    **Status:**

    ### Changes from vX-1
    - Added:
    - Changed:
    - Fixed:
    - Removed:

    ### Manufacturing
    -

    ### Known issues
    -

    ### Validation
    Test results: `hardware/versions/vX/G5Fly_NXP_test_plan.xlsx`