<a name="readme-top"></a>
<div align="center">

<img src="resources/marketing/flyer-marketing-nxp.jpg" alt="G5Fly NXP: precise GNSS for NXP mobile robotics and FPV drones, with a Septentrio mosaic-G5 and an NXP MCXA154, stackable on the NXP MR-MCXN-T1 hub or any 30.5 x 30.5 mm flight controller">

**Open-source Septentrio GNSS board for NXP mobile robotics and FPV drones.**

[![License: CC BY-SA 4.0](https://img.shields.io/badge/License-CC%20BY--SA%204.0-lightgrey.svg)](https://creativecommons.org/licenses/by-sa/4.0/)
[![Open Source Hardware](https://img.shields.io/badge/Open%20Source-Hardware-blue.svg)](https://www.oshwa.org/definition/)
![MR-MCXN-T1](https://img.shields.io/badge/NXP-MR--MCXN--T1%20compatible-0066A1.svg)
![Form factor](https://img.shields.io/badge/Form%20factor-30.5%20x%2030.5%20mm-orange.svg)
![MCU](https://img.shields.io/badge/MCU-NXP%20MCXA154-0066A1.svg)
![Zephyr](https://img.shields.io/badge/RTOS-Zephyr-6E40C9.svg)
![KiCad](https://img.shields.io/badge/Made%20with-KiCad-314CB0.svg)

</div>

G5Fly NXP puts a Septentrio mosaic-G5 GNSS receiver and an NXP MCXA154 microcontroller on one compact board, made for two uses:

- **NXP mobile robotics**: it stacks directly on the NXP MR-MCXN-T1 hub through a DF40 board-to-board connector.
- **FPV drones**: it mounts in a standard 30.5 x 30.5 mm FPV stack.

On the hub, the MR-MCXN-T1 reads the GNSS data directly; on its own, the board's MCXA154 runs your own Zephyr application. This repository contains the hardware design (KiCad), the production files and a Zephyr test application for the MR-MCXN-T1 hub.

G5Fly NXP is part of the [G5Fly](https://github.com/septentrio-gnss/G5Fly) family of open-source Septentrio GNSS boards.

<table>
  <tr>
    <td><strong>Author</strong></td>
    <td><a href="https://github.com/TheophileRaimbault">Théophile Raimbault</a></td>
  </tr>
  <tr>
    <td><strong>Contributors</strong></td>
    <td><a href="https://github.com/amelaille">Amélie Hidalgo Peryllous</a>, <a href="https://github.com/robbe2000martens">Robbe Martens</a></td>
  </tr>
  <tr>
    <td><strong>Maintainer</strong></td>
    <td>Septentrio GNSS GitHub user (<a href="mailto:githubuser@septentrio.com">githubuser@septentrio.com</a>)</td>
  </tr>
  <tr>
    <td><strong>License</strong></td>
    <td><a href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0</a> and <a href="https://www.oshwa.org/definition/">Open Source Hardware</a></td>
  </tr>
</table>

<details open>
<summary><strong>Table of contents</strong></summary>

- [Why G5Fly NXP?](#why-g5fly-nxp)
- [About the project](#about-the-project)
  - [What is G5Fly?](#what-is-g5fly)
  - [What is a mosaic-G5 module?](#what-is-a-mosaic-g5-module)
  - [Who is Septentrio?](#who-is-septentrio)
  - [Who is NXP?](#who-is-nxp)
- [Who is this repository for?](#who-is-this-repository-for)
- **[User guide](#user-guide)**
  - [Use it with the NXP MR-MCXN-T1 hub](#use-it-with-the-nxp-mr-mcxn-t1-hub)
  - [Use it on an FPV drone](#use-it-on-an-fpv-drone)
  - [Interfaces](#interfaces)
  - [Antenna](#antenna)
- **[Developer guide](#developer-guide)**
  - [Deliverables](#deliverables)
  - [Production and manufacturing](#production-and-manufacturing)
  - [Hardware design](#hardware-design)
  - [Firmware development](#firmware-development)
  - [Repository structure](#repository-structure)
  - [Contributing](#contributing)
- [License](#license)

</details>

## Why G5Fly NXP?

- **Native NXP robotics integration**: stacks on the MR-MCXN-T1 hub through a DF40 connector, with GNSS data, PPS and power on a single connector
- **Septentrio mosaic-G5 accuracy**: multi-constellation, multi-frequency GNSS
- **Programmable NXP MCU**: MCXA154 for your own Zephyr application, with a dedicated BMM350 magnetometer
- **Fits your FPV stack**: 30.5 x 30.5 mm mounting pattern
- **Drone-standard connectors**: JST-GH connectors for CAN, UART, I2C and PPS / event
- **Flexible antenna power**: 3.3 V or 5 V active antenna supply, selected with a jumper
- **Fully open source**: schematics, PCB, BOM, production files and a Zephyr test application for the hub

<table>
  <tr>
    <td align="center" valign="bottom"><img src="resources/board/G5Fly-NXP_rob_top.png" alt="G5Fly NXP robotics version, top view" ><br><strong>Robotics version, top</strong></td>
    <td align="center" valign="bottom"><img src="resources/board/G5Fly-NXP_rob_bottom.png" alt="G5Fly NXP robotics version, bottom view" width="540"><br><strong>Robotics version, bottom</strong></td>
  </tr>
  <tr>
    <td align="center" valign="bottom"><img src="resources/board/G5Fly-NXP_fpv_top.png" alt="G5Fly NXP FPV version, top view" ><br><strong>FPV version, top</strong></td>
    <td align="center" valign="bottom"><img src="resources/board/G5Fly-NXP_fpv_bottom.png" alt="G5Fly NXP FPV version, bottom view" width="460"><br><strong>FPV version, bottom</strong></td>
  </tr>
</table>

## About the project

### What is G5Fly?

G5Fly is a family of open-source GNSS boards that brings Septentrio's high-precision positioning to drones and mobile robots. Each board combines a Septentrio mosaic-G5 receiver with a microcontroller on a compact board that fits a standard 30.5 x 30.5 mm FPV stack and stacks on the NXP MR-MCXN-T1 hub. G5Fly comes in two variants: [G5Fly STM](https://github.com/septentrio-gnss/G5Fly-STM) and [G5Fly NXP](https://github.com/septentrio-gnss/G5Fly-NXP). This repository is the NXP variant.

### What is a mosaic-G5 module?

The [mosaic-G5](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules) is a compact GNSS receiver module from Septentrio, engineered for high reliability and precise positioning. It tracks all major GNSS constellations (GPS, Galileo, GLONASS, BeiDou) on multiple frequency bands, providing accurate positions while keeping power consumption low.

Several versions of the mosaic-G5 exist for different applications. The G5Fly prototypes are built with a mosaic-G5 P6.

| Features | [mosaic-G5 P1](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules/mosaic-g5-p1) | [mosaic-G5 P3](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules/mosaic-G5-P3) | [mosaic-G5 P3H](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules/mosaic-G5-P3H) | [mosaic-G5 P6](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules/mosaic-G5-P6) | [mosaic-G5 P8](https://www.septentrio.com/en/products/gnss-receivers/gnss-receiver-modules/mosaic-g5-p8) |
|---|---|---|---|---|---|
| Functionality | High-precision positioning | High-precision positioning | High-precision positioning + heading | High-precision positioning + heading | High-precision positioning + heading with top resilience |
| Use cases | Robotics (e.g. robotic mowers), GIS devices | UAV, commercial mowers, industrial robotics, survey, marine navigation | Marine navigation, machine control, autonomous vehicles, survey | Autonomous vehicles, marine navigation, machine control, survey | Defense, high-end autonomous systems, robotics, marine navigation, survey, machine control |
| GNSS bands | Triple-band | Quad-band | Quad-band | Quad-band | Quad-band |
| RTK support | Yes | Yes | Yes | Yes | Yes |
| Dual antenna | No | No | Yes | Yes | Yes |
| Heading | No | No | Yes | Yes | Yes |
| Anti-jamming and anti-spoofing (AIM+) | Basic | Advanced | Advanced | Premium | Ultra (top resilience) |

### Who is Septentrio?

[Septentrio](https://web.septentrio.com/GH-SSN-home) designs, manufactures and sells high-precision, multi-frequency GNSS receivers for demanding applications. Its receivers are used in many industries: UAVs, robotics, automotive, marine, construction, machine control, precision agriculture, surveying, mapping and scientific research. They deliver positioning down to centimeter level and are designed to keep performing in challenging environments.

Septentrio's technology combines advanced GNSS signal processing with [AIM+ (Advanced Interference Monitoring and Mitigation)](https://www.septentrio.com/en/learn-more/advanced-positioning-technology/aim-anti-jamming-protection), which protects your application against jamming (RF interference) and spoofing (malicious attacks).

### Who is NXP?

[NXP Semiconductors](https://www.nxp.com/) is a global semiconductor company that provides microcontrollers, processors and connectivity solutions for the automotive, industrial and IoT markets. NXP is a partner of Septentrio. Its Mobile Robotics program provides open reference designs such as the MR-MCXN-T1 hub, and its MCX microcontroller family includes the MCXA154 used on G5Fly NXP.

## Who is this repository for?

This documentation has two parts. Pick the one that matches what you want to do.

| | [User guide](#user-guide) | [Developer guide](#developer-guide) |
|---|---|---|
| **For** | Robotics engineers and drone builders who want to install and use the board as-is | Hardware and firmware developers who want to manufacture, modify or extend the board |
| **You will find** | Setup on the MR-MCXN-T1 hub, setup on an FPV drone, interfaces, antenna | Production files, hardware design, firmware sources, repository structure, contribution rules |

# User guide

This part explains how to install, connect and use G5Fly NXP. You do not need to modify the hardware or the firmware.

## Use it with the NXP MR-MCXN-T1 hub

### What is the MR-MCXN-T1?

The MR-MCXN-T1 hub is the sensor and I/O node reference design of the NXP Mobile Robotics family. It is built around the NXP MCXN947, a dual-core Arm Cortex-M33 microcontroller. It provides 100BASE-T1 single-pair Ethernet with IEEE 1588 hardware timestamping, CAN, and a stacking header with SPI, I2C, UART, PWM, ADC and GPIO. The hub is supported in Zephyr as the `mr_mcxn_t1` board.

See the [NXP getting started guide](https://www.nxp.com/document/guide/getting-started-with-mr-mcxn-t1:GS-MR-MCXN-T1) and the [Zephyr board documentation](https://docs.zephyrproject.org/latest/boards/nxp/mr_mcxn_t1/doc/index.html).

### What G5Fly NXP adds to the hub

G5Fly NXP turns the hub into a high-precision GNSS node for your robot:

- **Septentrio mosaic-G5 positioning**, directly available to the hub's MCXN947
- **PPS time pulse**: the hub can align its clock with GNSS time, for example to synchronize its 100BASE-T1 Ethernet timestamps with GNSS time
- **Event input**: lets the hub timestamp an external event with GNSS time
- **Power from the hub**: the board runs from the hub's 5 V supply through the DF40 connector, with no extra cable
<p align="center">
  <img src="resources/schematics/G5Fly_with_NXP_drawio.png" alt="G5Fly NXP connected to the MR-MCXN-T1 hub"><br>
  <em>G5Fly NXP and the MR-MCXN-T1 hub</em>
</p>

### DF40 connection

The board connects to the hub through `J8`, a Hirose DF40TC(2.5)-50DS-0.4V(51) connector.

| Signal | Direction | Purpose |
|---|---|---|
| mosaic-G5 COM2 (TX, RX, RTS, CTS) | GNSS ↔ hub | GNSS data and receiver commands, with flow control |
| PPS | GNSS → hub | Time pulse for clock synchronization |
| Event A | hub → GNSS | Event timestamping |
| +5 V | hub → G5Fly | Board power |
| GND | | Ground |

<table>
  <tr>
    <td align="center"><img src="resources/integration/3D_Housing_G5Fly_t1.png" alt="G5Fly NXP in the MR-MCXN-T1 housing" ><br><strong>MR-MCXN-T1 housing</strong></td>
    <td align="center"><img src="resources/integration/Connector-DF40.png" alt="DF40 connector" width="500"><br><strong>DF40 connector</strong></td>
  </tr>
</table>

### Getting started on the MR-MCXN-T1

> 📖 **Full guide: [firmware/robotics/README.md](firmware/robotics/README.md)**: mosaic-G5 configuration, DF40 pins, build and flashing of the hub test application.

1. **Get a board**: have it manufactured from the production files (see [Production and manufacturing](#production-and-manufacturing)).
2. **Set the antenna voltage**: solder `JP1` according to your antenna (see [Antenna](#antenna)).
3. **Stack it on the hub**: align `J8` with the hub's DF40 connector, press it in place and fix the board with the mounting screws.
4. **Connect the antennas**: main antenna on `J10` (MAIN), and optionally a second antenna on `J11` (AUX).
5. **Power the hub**: G5Fly NXP is powered by the hub through the DF40 connector.
6. **Configure the mosaic-G5**: enable NMEA output (GGA + RMC) on COM2, the PPS output and the Event A input. The commands are in the [robotics firmware guide](firmware/robotics/README.md#2-configure-the-mosaic-g5).
7. **Flash the test application**: build and flash the Zephyr application in [firmware/robotics](firmware/robotics/) on the hub.
8. **Check the link**: on the hub console, you should see the GNSS time and position, a PPS period of about 1 s, and an Event A pulse every 5 s.

The test application reads the mosaic-G5 with Zephyr's built-in `gnss-nmea-generic` driver, which exposes the data through the standard Zephyr GNSS API. It is a good starting point for your own robotics application.

For an overview of the hardware and software integration, see the [MR-MCXN-T1 integration slides](resources/integration/NXP%20integration%20HW-FW.pdf).

<details>
<summary><strong>Example console output on the hub, with a GNSS fix</strong></summary>

```
PPS   count=24 period=1000002 us
EVENT pulse sent on Event_A
NMEA  14:57:02 lat=50848631666 lon=4732135114 alt=83396 sats=27
NMEA  14:57:03 lat=50848631746 lon=4732135081 alt=83386 sats=27
```

</details>

## Use it on an FPV drone

> 📖 **Full guide: [firmware/fpv/README.md](firmware/fpv/README.md)**: mosaic-G5 configuration, flashing and flight controller parameters for DroneCAN.

G5Fly NXP also fits a standard 30.5 x 30.5 mm FPV stack. On a drone, you can use it in two ways:

- **DroneCAN GPS and compass** (ArduPilot, PX4): flash the [firmware/fpv](firmware/fpv/) application on the MCXA154. It sends the mosaic-G5 position and the BMM350 magnetometer on the CAN bus (`J6`, `J9`).
- **Direct GNSS link** (Betaflight, INAV, or any flight controller): connect `J4` (mosaic-G5 COM2) to a UART of your flight controller. This needs no MCU firmware.

1. **Set the antenna voltage**: solder `JP1` according to your antenna (see [Antenna](#antenna)).
2. **Mount it in the stack**: install the board on the 30.5 x 30.5 mm pattern. Remove the V-cut extension if your frame needs it.
3. **Wire it to the flight controller**: connect `J6` or `J9` to a CAN port (DroneCAN), or `J4` to a free UART (direct link). Power the board from the 5 V supply of the stack or via USB on the bench.
4. **Configure and flash**: for DroneCAN, follow the [fpv firmware guide](firmware/fpv/README.md) (mosaic-G5 configuration, flashing, flight controller parameters).
5. **Check before flying**: verify the status LEDs and wait for a valid GNSS fix outdoors.

## Interfaces

<p align="center">
  <img src="resources/marketing/flyer_g5fly-nxp.jpg" alt="G5Fly NXP interfaces: top and bottom views with numbered connectors and the interface table" width="100%">
</p>

- **DF40 (`J8`)**: MR-MCXN-T1 hub connection (GNSS UART, PPS, event, 5 V)
- **GNSS UART (`J4`)**: mosaic-G5 COM2 with flow control, for a flight controller or companion computer
- **PPS / event (`J1`)**: GNSS time pulse output and event input
- **CAN (`J6`, `J9`)**: CAN bus connected to the MCXA154
- **I2C (`J7`)**: MCXA154 I2C for external sensors
- **SWD (`J5`)**: Tag-Connect TC2030 for programming and debugging the MCXA154
- **USB-C (`J3`)**: power and communication on the bench
- **Reset button and status LEDs**

## Antenna

- Use an active antenna only with the voltage specified by the antenna manufacturer.
- Check the antenna connector and the `JP1` configuration before powering the board.
- Route the antenna cable away from motors, ESCs and other noisy electronics, and mount the antenna with a clear view of the sky.

> [!WARNING]
> **Solder `JP1` before using an active antenna.** If the jumper is left open, the `VANT` net is not powered and the antenna may not work, causing a significant loss of GNSS performance. Select only one voltage according to the antenna datasheet.

<table>
  <tr>
    <td align="center"><img src="resources/board/Vant-3V3.png" alt="JP1 configured for 3.3 V antenna power" width="300"><br><strong>3.3 V antenna</strong><br>Connect <code>VANT</code> to <code>+3.3V_RF</code>.</td>
    <td align="center"><img src="resources/board/Vant-5V.png" alt="JP1 configured for 5 V antenna power" width="300"><br><strong>5 V antenna</strong><br>Connect <code>VANT</code> to <code>+5V</code>.</td>
  </tr>
</table>

### Recommended antennas

- D-Helix HX-CHX600A
- D-Helix HX-CH7609A
- Calian HC990EXF

An SMA-to-MMCX adapter is often needed to connect these antennas to the board.

# Developer guide

This part is for developers who want to manufacture the board, understand its design, change the firmware or contribute to the project.

## Deliverables

This repository provides everything needed to build, use and modify G5Fly NXP.

| Category | Files | Description |
|---|---|---|
| Hardware design | [G5FLY.kicad_pro](hardware/versions/v1/kicad/G5FLY.kicad_pro) | KiCad project |
| | [G5FLY.kicad_sch](hardware/versions/v1/kicad/G5FLY.kicad_sch) | KiCad schematic |
| | [G5FLY.kicad_pcb](hardware/versions/v1/kicad/G5FLY.kicad_pcb) | KiCad layout (6 layers) |
| | [G5Fly_NXP_schematics.pdf](resources/schematics/G5Fly_NXP_schematics.pdf) | Schematic in PDF |
| | [hardware/common/libraries](hardware/common/libraries) | KiCad symbols and footprints |
| | [hardware/common/3d_models](hardware/common/3d_models) | 3D models of the components, including the [mosaic-G5](hardware/common/3d_models/mosaic-G5.STEP) |
| | [design-rules.md](hardware/common/design_rules/design-rules.md) | Track, via and clearance rules |
| Production | [G5Fly_NXP_v1.zip](hardware/versions/v1/kicad/production/G5Fly_NXP_v1.zip) | Gerber files |
| | [G5Fly_NXP_v1_bom.csv](hardware/versions/v1/kicad/production/G5Fly_NXP_v1_bom.csv) | Bill of materials, with LCSC part numbers |
| | [G5Fly_NXP_v1_positions.csv](hardware/versions/v1/kicad/production/G5Fly_NXP_v1_positions.csv) | Component placement file (CPL) |
| Firmware | [firmware/robotics](firmware/robotics) | Zephyr application for the MR-MCXN-T1 hub (NMEA, PPS, Event A) |
| | [firmware/fpv](firmware/fpv) | Zephyr application for the G5Fly MCXA154 (DroneCAN GPS and compass) |
| Documentation | [DESIGN.md](DESIGN.md) | Hardware design guide |
| | [PRODUCTION.md](PRODUCTION.md) | Production and ordering guide |
| | [firmware/README.md](firmware/README.md) | Firmware overview, with a guide for each application |
| | [VERSIONING.md](VERSIONING.md), [GUIDELINES.md](GUIDELINES.md) | Board versions and contribution rules |
| | [NXP integration HW-FW.pdf](resources/integration/NXP%20integration%20HW-FW.pdf) | MR-MCXN-T1 integration slides |

## Production and manufacturing

> 📖 **Full guide: [PRODUCTION.md](PRODUCTION.md)**: PCB order parameters, part sourcing, consigned mosaic-G5 modules, placement checks and regeneration of the production files.

The production files in [hardware/versions/v1/kicad/production](hardware/versions/v1/kicad/production/) are ready for JLCPCB: Gerbers ([G5Fly_NXP_v1.zip](hardware/versions/v1/kicad/production/G5Fly_NXP_v1.zip)), BOM with LCSC part numbers, and placement file (CPL). They are generated from the KiCad project. They include the changes made after the September 2026 boards (`R35`, `R36`, PPS on `P3_30`, see [VERSIONING.md](VERSIONING.md)).

### JLCPCB requirements

- 6-layer FR-4 PCB, 1.6 mm, OSP finish (see [PRODUCTION.md](PRODUCTION.md#4-ordering-the-pcb)).
- Add this remark to the order: `PCB Requirement: User.1 layer should be used as the V-cut guide layer.`
- The mosaic-G5 (`U1`) is not sold by JLCPCB: it must be sent to JLCPCB as a consigned part before assembly.
- After an assembly order, check the placement corrected by JLCPCB in the order history.

## Hardware design

> 📖 **Full guide: [DESIGN.md](DESIGN.md)**: overall architecture, MCXA154 pin assignments and interfaces, custom derivative boards, manufacturing and validation recommendations.

Useful resources:

- NXP schematic: [resources/schematics/G5Fly_NXP_schematics.pdf](resources/schematics/G5Fly_NXP_schematics.pdf)
- Block diagram: [resources/schematics/G5Fly_NXP_drawio.png](resources/schematics/G5Fly_NXP_drawio.png)

## Firmware development

> 📖 **Full guide: [firmware/README.md](firmware/README.md)**: how to choose between the two Zephyr applications, with a dedicated guide for each one.

The [firmware](firmware) folder contains two Zephyr applications:

- [firmware/robotics](firmware/robotics): runs on the MR-MCXN-T1 hub. The DF40 pin assignment on the hub side (UART, PPS and Event A pins) is described in its [guide](firmware/robotics/README.md#pins-used-on-the-df40-connector).
- [firmware/fpv](firmware/fpv): runs on the G5Fly MCXA154, DroneCAN GPS and compass for ArduPilot and PX4.

## Repository structure

- [hardware](hardware): KiCad projects, libraries, 3D models, design rules and production files
- [firmware](firmware): Zephyr applications, see its [README](firmware/README.md) to pick one
  - [firmware/robotics](firmware/robotics): for the MR-MCXN-T1 hub, reads NMEA, PPS and Event A from the stacked G5Fly
  - [firmware/fpv](firmware/fpv): for the G5Fly MCXA154, DroneCAN GPS and compass for ArduPilot and PX4
- [resources](resources): photos, marketing visuals, schematics and MR-MCXN-T1 integration documents

## Contributing

> 📖 **Read first: [GUIDELINES.md](GUIDELINES.md)** (contribution rules) and **[VERSIONING.md](VERSIONING.md)** (board versions and changes between them).

# License

The G5Fly hardware design files (schematics, PCB layouts, production files) and documentation are released under the [Creative Commons Attribution-ShareAlike 4.0 International License](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0). See the [LICENSE](LICENSE) file for the full text.

You are free to share and adapt this design, including for commercial purposes, as long as you:
- **give appropriate credit** to Septentrio and the original authors,
- **indicate if changes were made**,
- **distribute your derivatives under the same license**.

The firmware in [firmware](firmware) is released under the [Apache License 2.0](firmware/LICENSE), like Zephyr. The DroneCAN library in [firmware/fpv/lib/libcanard](firmware/fpv/lib/libcanard) keeps its original [MIT license](firmware/fpv/lib/libcanard/LICENSE).

G5Fly is open-source hardware and follows the [Open Source Hardware Definition](https://www.oshwa.org/definition/).

<p align="right"><a href="#readme-top">Back to top ↑</a></p>