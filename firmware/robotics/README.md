# G5Fly NXP: GNSS on the MR-MCXN-T1 hub

Zephyr application for the NXP MR-MCXN-T1 hub, with the G5Fly stacked on it
through the DF40 connector. It tests the three signals between the two
boards:

- **NMEA**: reads the mosaic-G5 NMEA frames (COM2) and prints the UTC time
  and position on the hub console.
- **PPS**: counts the mosaic-G5 PPS pulses and measures their period.
- **Event A**: sends a 1 ms pulse to the mosaic-G5 every 5 s. The mosaic-G5
  timestamps it.

Tested with:

| Item | Version |
|---|---|
| Zephyr | 4.5.0 |
| Zephyr SDK | 1.0.1 |
| west | 1.5.0 |
| LinkServer | 26.9.130 |

## Contents

```bash
robotics/
├── CMakeLists.txt
├── prj.conf
├── app.overlay       # G5Fly UART, PPS and Event A pins on the hub
├── src/
│   └── main.c        # NMEA, PPS and Event A test
└── README.md
```

The NMEA frames are read by the Zephyr `gnss-nmea-generic` driver. The hub
is supported in Zephyr as the `mr_mcxn_t1` board.

## 1. Hardware

- MR-MCXN-T1 hub
- G5Fly with a GNSS antenna, stacked on the hub (`J8` on the G5Fly). The hub
  powers the G5Fly.
- MCU-Link probe: SWD to flash the hub, VCOM for the console

### MCU-Link connection

| Hub | Signal | MCU-Link |
|---|---|---|
| 1 | VREF | SWD 1 |
| 4 | SWDIO | SWD 2 |
| 5 | SWCLK | SWD 4 |
| 9 | nRST | SWD 10 |
| 10 | GND | SWD 3 |
| 2 | UART TX | VCOM RX |
| 3 | UART RX | VCOM TX |
| 10 | GND | VCOM GND |

### Pins used on the DF40 connector

The TX/RX and RTS/CTS crossing is done on the G5Fly.

| DF40 pin | G5Fly | Hub | Use |
|---|---|---|---|
| 21 | mosaic_TX2 | P4_0 | NMEA in |
| 23 | mosaic_RX2 | P4_1 | not used |
| 27 | mosaic_CTS2 | P4_2 | not used |
| 29 | mosaic_RTS2 | P4_3 | not used |
| 16 | PPS_O_1 | P1_9 | PPS in, interrupt on rising edge |
| 20 | Event_A | P1_22 | Event out, 1 ms pulse every 5 s |

## 2. Configure the mosaic-G5

With RxControl, output NMEA GGA and RMC on COM2 (wired to the hub) at 1 Hz,
and enable the PPS output and the Event A input. The Zephyr NMEA driver
needs both GGA and RMC. The `ExtEvent` output on USB is only used to see the
Event A pulses in RxControl.

```
setCOMSettings, COM2, baud115200, bits8, No, bit1, none
setDataInOut, COM2, , NMEA
setNMEAOutput, Stream2, COM2, GGA+RMC, sec1
setPPSParameters, sec1, Low2High
setEventParameters, EventA, Low2High
setSBFOutput, Stream3, USB1, ExtEvent, OnChange
exeCopyConfigFile, Current, Boot
```

## 3. Build

Set up Zephyr with the [Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html)
and install [LinkServer](https://www.nxp.com/linkserver).

```bash
cd ~/zephyrproject && source .venv/bin/activate
west build -p always -b mr_mcxn_t1/mcxn947/cpu0 -d ~/zephyrproject/build-robotics \
  /path/to/G5Fly-NXP/firmware/robotics
```

Replace `/path/to/G5Fly-NXP` with the folder where you cloned this
repository. The application does not need to be copied into the Zephyr
workspace.

## 4. Flash

With the hub powered over USB and the MCU-Link connected:

```bash
west flash -d ~/zephyrproject/build-robotics -r linkserver --device MCXN947
```

## 5. Check

Open the hub console:

```bash
picocom -b 115200 /dev/ttyACM0
```

Without a fix, the mosaic-G5 sends no PPS:

```
NMEA  No fix yet
PPS   count=0 period=0 us
EVENT pulse sent on Event_A
```

With a fix:

```
PPS   count=24 period=1000002 us
EVENT pulse sent on Event_A
NMEA  14:57:02 lat=50848631666 lon=4732135114 alt=83396 sats=27
NMEA  14:57:03 lat=50848631746 lon=4732135081 alt=83386 sats=27
NMEA  14:57:04 lat=50848631769 lon=4732135034 alt=83403 sats=27
NMEA  14:57:05 lat=50848631804 lon=4732135046 alt=83418 sats=27
NMEA  14:57:06 lat=50848631873 lon=4732135058 alt=83430 sats=27
PPS   count=29 period=1000002 us
EVENT pulse sent on Event_A
```
