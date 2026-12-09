/*
 * Copyright (c) 2026 Septentrio N.V.
 * SPDX-License-Identifier: Apache-2.0
 *
 * Minimal DroneCAN GNSS and compass node (libcanard + Zephyr CAN).
 */
#ifndef DRONECAN_H
#define DRONECAN_H

#include <zephyr/drivers/gnss.h>
#include <zephyr/drivers/sensor.h>

/* Node ID of the G5Fly on the CAN bus (1-125, unique on the bus) */
#define DRONECAN_NODE_ID   42
/* Name shown in the flight controller DroneCAN node list */
#define DRONECAN_NODE_NAME "com.septentrio.g5fly"

/* Starts the CAN bus at 1 Mbit/s. Returns 0 or a negative error code. */
int dronecan_init(void);

/* Handles received frames for up to timeout_ms, sends NodeStatus at 1 Hz
 * and transmits the queued frames.
 */
void dronecan_spin(uint32_t timeout_ms);

/* Queues a uavcan.equipment.gnss.Fix2 message built from the GNSS data. */
void dronecan_send_fix2(const struct gnss_data *data);

/* Queues a uavcan.equipment.ahrs.MagneticFieldStrength2 message (X, Y, Z in gauss). */
void dronecan_send_mag(const struct sensor_value field[3]);

#endif /* DRONECAN_H */
