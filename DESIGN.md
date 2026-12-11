# G5Fly NXP-MCXA154 hardware design guide

This document is for contributors who need to understand or modify the NXP MCXA154 hardware design.

## 1. Purpose of this document

Use this guide to locate the important hardware references, modify the KiCad project, and prepare a checked production release.

## 2. Project overview

G5Fly NXP is a compact GNSS board built around the Septentrio mosaic-G5 and an NXP MCXA154VLH. The MCXA154 is intended to run a user application built with Zephyr; no application firmware is supplied by default.

## 3. Repository structure

Start with these locations:

- [hardware/versions/v1/kicad](hardware/versions/v1/kicad): the current KiCad project
- [hardware/versions/v1/kicad/production](hardware/versions/v1/kicad/production): production files of the manufactured v1 boards
- [hardware/common/libraries](hardware/common/libraries): project symbols, footprints, and 3D models
- [hardware/common/design_rules/design-rules.md](hardware/common/design_rules/design-rules.md): track, via, and clearance values
- [resources/schematics/G5Fly_NXP_schematics.pdf](resources/schematics/G5Fly_NXP_schematics.pdf): NXP schematic PDF
- [VERSIONING.md](VERSIONING.md): changes between hardware revisions

## 4. Hardware architecture
![G5Fly NXP architecture](resources/schematics/G5Fly_NXP_drawio.png)

*MCXA154 architecture showing the mosaic-G5, GNSS antennas, BMM350 magnetometer, CAN transceiver, external interfaces, SWD access, and the DF40 connector used to stack the board on the NXP MR-MCXN-T1 Hub.*

The NXP schematic is the authoritative detailed reference for this repository: [G5Fly_NXP_schematics.pdf](resources/schematics/G5Fly_NXP_schematics.pdf).

### 4.1 Main functional blocks

The following references are taken from the [G5Fly NXP v1 BOM](hardware/versions/v1/kicad/production/G5Fly_NXP_v1_bom.csv):

| Function | Reference | Component / value | Role |
| --- | --- | --- | --- |
| GNSS receiver | `U1` | Septentrio mosaic-G5 | Main GNSS receiver |
| Microcontroller | `IC1` | NXP MCXA154VLH | Runs the user Zephyr application |
| Crystal | `Y1` | OT201624MJBA4SL | 48 MHz clock for the MCXA154 |
| Magnetometer | `U4` | Bosch BMM350 | Compass sensor on a dedicated I2C bus |
| CAN transceiver | `U3` | NXP TJA1462ATK | Physical-layer interface for DroneCAN/CAN |
| Main power regulator | `U8` | MPM3632CGQV-Z | Main switching regulator |
| Low-noise regulators | `U7`, `U12` | TPS7A9401DSCR | Low-noise regulated power rails |
| 1.8 V regulator | `U14` | MP2002AGD-Z | 1.8 V supply for the magnetometer |

### 4.2 Interfaces and configuration

The following interfaces and pin assignments are taken from the NXP schematic and the [G5Fly NXP v1 BOM](hardware/versions/v1/kicad/production/G5Fly_NXP_v1_bom.csv):

| Interface or function | Reference | MCU pins / component | Purpose |
| --- | --- | --- | --- |
| GNSS to MCU UART | `U1` | `P3_15` (mosaic RX), `P3_14` (mosaic TX) | Link between the mosaic-G5 and the MCXA154 |
| GNSS serial connector | `J4` | mosaic-G5 COM2 (TX, RX, RTS, CTS), 5 V | Direct mosaic-G5 access from an external device |
| PPS and event | `J1` | `P3_30` (PPS) | mosaic-G5 PPS output and event input; PPS is also routed to the MCU. On the September 2026 boards, PPS is on `P3_29` (see [VERSIONING.md](VERSIONING.md)) |
| ISP mode | `R35` | `P3_29` (ISP) | 10 kΩ pull-up to +3.3V_DIG, so the MCU always starts in normal mode |
| Debug UART | `TP3`–`TP5` | `P2_0` RX, `P2_1` TX | Temporary PC or Raspberry Pi debug port |
| CAN / DroneCAN | `U3`, `J6`, `J9` | `P1_2` TX, `P1_3` RX | CAN physical layer and external DroneCAN connections |
| CAN status LED | - | `P1_1` | CAN activity indication |
| Magnetometer | `U4` | `P3_27` SCL, `P3_28` SDA | BMM350 interface; probe through `TP7`/`TP8` (`MAG access`) |
| External I2C | `J7` | `P1_9` SCL, `P1_8` SDA | External sensor or expansion interface |
| SWD programming and debug | `J5` | `P0_0` SWDIO, `P0_1` SWCLK, `P0_2` SWO | Tag-Connect TC2030 access to the MCXA154 |
| Reset | `SW3`, `R36` | `P1_29` (NRST) | Resets the MCXA154; `R36` is a 10 kΩ pull-up |
| USB | `J3` | USB4105-GF-A | USB 2.0 communication and board power |
| GNSS antennas | `J10`, `J11` | MMCX-J-P-H-RA-TH1 | Main and auxiliary RF connections |
| Mezzanine expansion | `J8` | DF40TC(2.5)-50DS-0.4V(51) | Board-to-board connection to the MR-MCXN-T1 Hub; see the [DF40 connector image](resources/integration/Connector-DF40.png) |
| Antenna power selection | `JP1` | 3-position solder jumper | Selects antenna power between `+3.3V_RF` and `+5V` |

## 5. Modification workflow

### Step 1: Create a new hardware revision

Copy [hardware/versions/v1](hardware/versions/v1) to a new revision directory before making a hardware change. Keep released revisions unchanged. Record the change in [VERSIONING.md](VERSIONING.md).

### Step 2: Change the schematic first

Open `hardware/versions/v1/kicad/G5FLY.kicad_pro` and modify `G5FLY.kicad_sch` before editing the PCB. For every changed component, check its pin mapping, footprint, value, and datasheet. Pay particular attention to the GNSS RF path, `VANT`, the MCXA154 pin assignment, the magnetometer I2C bus, the CAN transceiver, and the SWD access.

### Step 3: Update and review the PCB

Update the PCB from the schematic, then review the board outline, connector orientation, antenna connectors, magnetometer orientation, copper clearances, and power paths. Follow the library rules in [GUIDELINES.md](GUIDELINES.md).

### Step 4: Run checks before export

Run ERC on the schematic and DRC on the PCB. Resolve errors, or document an intentional exception before continuing. Confirm that the schematic, PCB, BOM, and designators describe the same revision.

### Step 5: Prepare production files

Before sending the board for manufacturing, prepare:

- schematic export or PDF,
- KiCad project archive or source files,
- BOM,
- CPL/placement file,
- Gerbers and drill files,
- assembly notes for connectors, jumpers, and antennas.

<div style="background-color:#fff8e1; border-left:5px solid #f9a825; padding:10px; border-radius:5px; margin-top:10px;">
	<strong>Tip:</strong> It is recommended to use the KiCad Fabrication Toolkit to extract the fabrication files, including the Fab BOM and CPL, in the format required for production by JLCPCB.
</div>

## 6. Checks specific to this board

### 6.1 RF and antenna layout

- keep the antenna path short and direct,
- keep switching and high-speed digital traces away from the GNSS RF path,
- verify antenna power and connector wiring directly against the NXP schematic and the antenna datasheet.

The antenna supply is selected with `JP1`. Solder only the bridge required by the antenna specification:

<table>
	<tr>
		<td align="center"><img src="resources/board/Vant-3V3.png" alt="JP1 configured for 3.3 V antenna power" width="300"><br><strong>3.3 V antenna</strong><br>Connect `VANT` to `+3.3V_RF`.</td>
		<td align="center"><img src="resources/board/Vant-5V.png" alt="JP1 configured for 5 V antenna power" width="300"><br><strong>5 V antenna</strong><br>Connect `VANT` to `+5V`.</td>
	</tr>
</table>

### 6.2 Power integrity

- preserve the existing separation between digital, RF, and low-noise regulated rails,
- verify the regulator ratings and output voltages after any power-tree change,
- check the USB and external 5 V paths for reverse-current or short-circuit risks,
- use the track widths and via sizes defined in [design-rules.md](hardware/common/design_rules/design-rules.md).

### 6.3 Mechanical integration

- preserve the board outline and the 30.5 x 30.5 mm / 30.5 x 40 mm mounting patterns unless creating a new derivative,
- confirm the clearance around `J3`, `J8`, `J10`, and `J11`,
- keep the magnetometer clear of ferromagnetic parts and high-current paths,
- check connector access against the intended enclosure or frame.

## 7. Release checklist

Before sending a revision to production:

- confirm the revision identifier and update [VERSIONING.md](VERSIONING.md),
- run schematic ERC and PCB DRC,
- every component follows the library rules in [GUIDELINES.md](GUIDELINES.md),
- verify that all 3D models use relative paths,
- compare the BOM and designator list with the final schematic and PCB,
- inspect the connectors, SWD access, CAN interface, GNSS interface, and antenna connections against the NXP schematic,
- verify antenna power selection and connector orientation,
- generate Gerbers, drill files, Fab BOM, and CPL with the Fabrication Toolkit,
- open the generated files or use the manufacturer preview before ordering,
- record the validation result and any intentional exceptions.