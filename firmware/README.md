# Firmware

Zephyr applications for G5Fly NXP. Pick the folder that matches how the
board is used:

| Use | Folder | MCU flashed | Link to the rest of the system |
|---|---|---|---|
| Stacked on the NXP MR-MCXN-T1 hub | [robotics](robotics/) | MCXN947 (hub) | DF40: NMEA, PPS, Event A |
| On a drone with ArduPilot or PX4 | [fpv](fpv/) | MCXA154 (G5Fly) | CAN `J6`/`J9`: DroneCAN GPS and compass |

Each folder has its own README with the mosaic-G5 configuration, the build
and flash commands, and how to check that it works.

Both applications were tested with Zephyr 4.5.0, Zephyr SDK 1.0.1 and
LinkServer 26.9.130.

## License

The firmware is released under the [Apache License 2.0](LICENSE).
[fpv/lib/libcanard](fpv/lib/libcanard) keeps its original MIT license.
