# G5Fly NXP: DroneCAN GPS and compass

Zephyr application for the MCXA154 of the G5Fly, for a drone with a CAN
flight controller. It turns the G5Fly into a DroneCAN GPS and compass:

- **GPS**: reads the mosaic-G5 NMEA frames (COM1) and sends the position on
  the CAN bus.
- **Compass**: reads the BMM350 magnetometer at 20 Hz and sends it on the
  CAN bus.
- **Node**: answers the flight controller as the DroneCAN node
  `com.septentrio.g5fly` (ID 42).

Works with flight controllers that have a CAN port and support DroneCAN GPS:

| Firmware | Status |
|---|---|
| ArduPilot | Tested on a Cube Orange |

Tested with:

| Item | Version |
|---|---|
| Zephyr | 4.5.0 |
| Zephyr SDK | 1.0.1 |
| west | 1.5.0 |
| LinkServer | 26.9.130 |

## Contents

```bash
fpv/
├── CMakeLists.txt
├── prj.conf
├── app.overlay       # G5Fly pins, BMM350 and MCXA154 memory
├── src/
│   ├── main.c        # NMEA and compass in, LED, main loop
│   ├── dronecan.c    # DroneCAN messages (Fix2, MagneticFieldStrength2, NodeStatus, GetNodeInfo)
│   └── dronecan.h    # node ID and node name
├── lib/libcanard/    # DroneCAN C library (MIT), see its README
└── README.md
```

The NMEA frames are read by the Zephyr `gnss-nmea-generic` driver. Zephyr
has no MCXA154 board. The MCXA154 is in the same family as the MCXA156, with
the same pin names and functions, so the application is built for the
`frdm_mcxa156` board and [app.overlay](app.overlay) adapts it to the G5Fly
(pins, peripherals and memory size).

## 1. Hardware

- G5Fly with a GNSS antenna
- Flight controller with a CAN port, and a 4-pin JST-GH cable
- 5 V supply: the stack 5 V or USB-C. The CAN connector does not power the
  G5Fly.
- MCU-Link probe with a Tag-Connect TC2030 cable, to flash the G5Fly

### CAN connection

`J6` and `J9` use the standard DroneCAN pinout. The G5Fly has a 120 Ω
termination on the bus.

| `J6` / `J9` pin | Signal |
|---|---|
| 1 | 5 V (only linked between `J6` and `J9`) |
| 2 | CAN_H |
| 3 | CAN_L |
| 4 | GND |

### Pins used on the MCXA154

| MCXA154 | G5Fly | Use |
|---|---|---|
| P3_14 | mosaic TXD1 | NMEA in (LPUART2 RX) |
| P3_15 | mosaic RXD1 | not used (LPUART2 TX) |
| P1_2 | CAN transceiver | CAN TX |
| P1_3 | CAN transceiver | CAN RX |
| P3_27 | BMM350 SCL | Compass (LPI2C3, address 0x14) |
| P3_28 | BMM350 SDA | Compass (LPI2C3) |
| P1_1 | LED D2 | toggles on each position sent |

## 2. Configure the mosaic-G5

With RxControl, output NMEA GGA and RMC on COM1 (wired to the MCU) at 5 Hz.
The Zephyr NMEA driver needs both GGA and RMC.

```
setCOMSettings, COM1, baud115200, bits8, No, bit1, none
setDataInOut, COM1, , NMEA
setNMEAOutput, Stream1, COM1, GGA+RMC, msec200
exeCopyConfigFile, Current, Boot
```

## 3. Build

Set up Zephyr with the [Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html)
and install [LinkServer](https://www.nxp.com/linkserver).

```bash
cd ~/zephyrproject && source .venv/bin/activate
west build -p always -b frdm_mcxa156 -d ~/zephyrproject/build-fpv \
  /path/to/G5Fly-NXP/firmware/fpv
```

Replace `/path/to/G5Fly-NXP` with the folder where you cloned this
repository. The application does not need to be copied into the Zephyr
workspace.

The node ID is 42. To change it, edit `DRONECAN_NODE_ID` in
[src/dronecan.h](src/dronecan.h).

## 4. Flash

With the G5Fly powered and the MCU-Link connected to `J5` (Tag-Connect):

> **Boards manufactured in September 2026 only: P3_29 must be high when
> flashing.** On these boards, P3_29 is the MCXA ISP pin and it is wired to
> the mosaic PPS. If it is low at reset, the MCU starts in ISP mode and
> flashing can fail. Hold it high (10 kΩ to 3V3 on `J1` pin 1). Boards built
> from the current files have `R35` for this and need nothing extra (see
> [VERSIONING.md](../../VERSIONING.md)).

```bash
west flash -d ~/zephyrproject/build-fpv -r linkserver --device MCXA156
```

## 5. Set up the flight controller

### ArduPilot

Set these parameters, then reboot the flight controller:

| Parameter | Value |
|---|---|
| `CAN_P1_DRIVER` | 1 |
| `CAN_D1_PROTOCOL` | 1 (DroneCAN) |
| `GPS1_TYPE` | 9 (DroneCAN), `GPS_TYPE` before ArduPilot 4.6 |

Use `CAN_P2_*` and `CAN_D2_*` for the second CAN port.

The compass is detected automatically. Set its orientation with
`COMPASS_ORIENT` (or `COMPASS_ORIENT2`/`3` if it is not the first compass)
to match how the G5Fly is mounted, then run the compass calibration in
Mission Planner (Setup > Mandatory Hardware > Compass).
