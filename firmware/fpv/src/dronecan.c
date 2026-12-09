/*
 * Copyright (c) 2026 Septentrio N.V.
 * SPDX-License-Identifier: Apache-2.0
 *
 * Minimal DroneCAN GNSS and compass node (libcanard + Zephyr CAN).
 */
#include "dronecan.h"

#include <math.h>
#include <string.h>
#include <time.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/can.h>
#include <zephyr/drivers/hwinfo.h>
#include <zephyr/sys/timeutil.h>

#include <canard.h>

/* DroneCAN data types: ID and signature */
#define NODESTATUS_ID         341
#define NODESTATUS_SIGNATURE  0x0F0868D0C1A7C6F1ULL
#define GETNODEINFO_ID        1
#define GETNODEINFO_SIGNATURE 0xEE468A8121C46A9EULL
#define FIX2_ID               1063
#define FIX2_SIGNATURE        0xCA41E7000F37435FULL
#define MAG2_ID               1002
#define MAG2_SIGNATURE        0xB6AC0C442430297EULL

#define DEG_TO_RAD (3.14159265358979f / 180.0f)

static const struct device *const can = DEVICE_DT_GET(DT_CHOSEN(zephyr_canbus));
CAN_MSGQ_DEFINE(rx_msgq, 16);

static CanardInstance canard;
static uint8_t canard_pool[2048] __aligned(4);
static uint8_t health; /* 0 OK, 1 WARNING */

static uint64_t uptime_us(void)
{
	return k_ticks_to_us_floor64(k_uptime_ticks());
}

/* ---------- uavcan.protocol.NodeStatus ---------- */

static void encode_node_status(uint8_t *buf)
{
	uint32_t uptime_sec = (uint32_t)(uptime_us() / 1000000U);

	/* uptime_sec: 32 bits, health: 2 bits, mode/sub_mode/vendor status: 0 */
	canardEncodeScalar(buf, 0, 32, &uptime_sec);
	canardEncodeScalar(buf, 32, 2, &health);
}

static void send_node_status(void)
{
	static uint8_t transfer_id;
	uint8_t buf[7] = {0};

	encode_node_status(buf);
	canardBroadcast(&canard, NODESTATUS_SIGNATURE, NODESTATUS_ID, &transfer_id,
			CANARD_TRANSFER_PRIORITY_LOW, buf, sizeof(buf));
}

/* ---------- uavcan.protocol.GetNodeInfo ---------- */

static void answer_get_node_info(CanardRxTransfer *req)
{
	/* status (7 bytes) + software_version (15) + hardware_version (19) + name */
	uint8_t buf[41 + sizeof(DRONECAN_NODE_NAME) - 1] = {0};

	encode_node_status(buf);
	buf[7] = 1;   /* software_version.major */
	buf[22] = 1;  /* hardware_version.major */
	(void)hwinfo_get_device_id(&buf[24], 16); /* hardware_version.unique_id */
	/* buf[40]: certificate_of_authenticity length = 0 */
	memcpy(&buf[41], DRONECAN_NODE_NAME, sizeof(DRONECAN_NODE_NAME) - 1);

	canardRequestOrRespond(&canard, req->source_node_id, GETNODEINFO_SIGNATURE,
			       GETNODEINFO_ID, &req->transfer_id, req->priority,
			       CanardResponse, buf, sizeof(buf));
}

static bool should_accept(const CanardInstance *ins, uint64_t *signature, uint16_t id,
			  CanardTransferType type, uint8_t source_node_id)
{
	if (type == CanardTransferTypeRequest && id == GETNODEINFO_ID) {
		*signature = GETNODEINFO_SIGNATURE;
		return true;
	}
	return false;
}

static void on_reception(CanardInstance *ins, CanardRxTransfer *transfer)
{
	if (transfer->transfer_type == CanardTransferTypeRequest &&
	    transfer->data_type_id == GETNODEINFO_ID) {
		answer_get_node_info(transfer);
	}
}

/* ---------- uavcan.equipment.gnss.Fix2 ---------- */

/* UTC time in microseconds since 1970, or 0 if unknown */
static uint64_t utc_usec(const struct gnss_time *t)
{
	struct tm tm = {
		.tm_year = 100 + t->century_year,
		.tm_mon = t->month - 1,
		.tm_mday = t->month_day,
		.tm_hour = t->hour,
		.tm_min = t->minute,
		.tm_sec = t->millisecond / 1000,
	};

	if (t->month == 0) {
		return 0;
	}
	return (uint64_t)timeutil_timegm64(&tm) * 1000000ULL + (t->millisecond % 1000) * 1000ULL;
}

void dronecan_send_fix2(const struct gnss_data *data)
{
	static uint8_t transfer_id;
	const struct navigation_data *nav = &data->nav_data;
	const struct gnss_info *info = &data->info;
	uint8_t buf[50] = {0};

	uint64_t timestamp = uptime_us();
	uint64_t gnss_timestamp = utc_usec(&data->utc);
	uint8_t time_standard = gnss_timestamp ? 2 : 0;       /* 2 = UTC */
	int64_t lon = nav->longitude / 10;                    /* 1e-9 deg -> 1e-8 deg */
	int64_t lat = nav->latitude / 10;
	int32_t height_ellipsoid = nav->altitude + info->geoid_separation; /* mm */
	int32_t height_msl = nav->altitude;                   /* mm */
	float speed = nav->speed / 1000.0f;                   /* m/s */
	float course = nav->bearing / 1000.0f * DEG_TO_RAD;   /* rad */
	float vel_n = speed * cosf(course);
	float vel_e = speed * sinf(course);
	float vel_d = 0.0f;                                   /* not in NMEA */
	uint8_t sats = MIN(info->satellites_cnt, 63);
	uint8_t status = 0;                                   /* 0 no fix, 2 2D, 3 3D */
	uint8_t mode = 0;                                     /* 0 single, 1 DGPS, 2 RTK */
	uint8_t sub_mode = 0;                                 /* RTK: 0 float, 1 fixed */
	uint16_t pdop = canardConvertNativeFloatToFloat16(info->hdop / 1000.0f);

	if (info->fix_status != GNSS_FIX_STATUS_NO_FIX) {
		status = sats >= 4 ? 3 : 2;
	}
	if (info->fix_quality == GNSS_FIX_QUALITY_DGNSS) {
		mode = 1;
	} else if (info->fix_quality == GNSS_FIX_QUALITY_RTK) {
		mode = 2;
		sub_mode = 1;
	} else if (info->fix_quality == GNSS_FIX_QUALITY_FLOAT_RTK) {
		mode = 2;
	}

	health = status == 0 ? 1 : 0;

	canardEncodeScalar(buf, 0, 56, &timestamp);
	canardEncodeScalar(buf, 56, 56, &gnss_timestamp);
	canardEncodeScalar(buf, 112, 3, &time_standard);
	/* 115: void13, 128: num_leap_seconds = 0 (unknown) */
	canardEncodeScalar(buf, 136, 37, &lon);
	canardEncodeScalar(buf, 173, 37, &lat);
	canardEncodeScalar(buf, 210, 27, &height_ellipsoid);
	canardEncodeScalar(buf, 237, 27, &height_msl);
	canardEncodeScalar(buf, 264, 32, &vel_n);
	canardEncodeScalar(buf, 296, 32, &vel_e);
	canardEncodeScalar(buf, 328, 32, &vel_d);
	canardEncodeScalar(buf, 360, 6, &sats);
	canardEncodeScalar(buf, 366, 2, &status);
	canardEncodeScalar(buf, 368, 4, &mode);
	canardEncodeScalar(buf, 372, 6, &sub_mode);
	/* 378: covariance length = 0 (no accuracy in NMEA) */
	canardEncodeScalar(buf, 384, 16, &pdop);
	/* ecef_position_velocity: empty, nothing to send */

	canardBroadcast(&canard, FIX2_SIGNATURE, FIX2_ID, &transfer_id,
			CANARD_TRANSFER_PRIORITY_MEDIUM, buf, sizeof(buf));
}

/* ---------- uavcan.equipment.ahrs.MagneticFieldStrength2 (7 bytes) ---------- */

void dronecan_send_mag(const struct sensor_value field[3])
{
	static uint8_t transfer_id;
	uint8_t buf[7] = {0};
	uint8_t sensor_id = 0;

	canardEncodeScalar(buf, 0, 8, &sensor_id);
	for (int i = 0; i < 3; i++) {
		uint16_t gauss = canardConvertNativeFloatToFloat16(sensor_value_to_float(&field[i]));

		canardEncodeScalar(buf, 8 + 16 * i, 16, &gauss);
	}
	/* magnetic_field_covariance: empty, nothing to send */

	canardBroadcast(&canard, MAG2_SIGNATURE, MAG2_ID, &transfer_id,
			CANARD_TRANSFER_PRIORITY_MEDIUM, buf, sizeof(buf));
}

/* ---------- CAN <-> libcanard ---------- */

/* With a callback, can_send() does not wait for the frame to be sent */
static void tx_done(const struct device *dev, int error, void *user_data)
{
}

static void send_queued_frames(void)
{
	const CanardCANFrame *cf;

	while ((cf = canardPeekTxQueue(&canard)) != NULL) {
		struct can_frame frame = {
			.id = cf->id & CANARD_CAN_EXT_ID_MASK,
			.dlc = can_bytes_to_dlc(cf->data_len),
			.flags = CAN_FRAME_IDE,
		};

		memcpy(frame.data, cf->data, cf->data_len);
		if (can_send(can, &frame, K_NO_WAIT, tx_done, NULL) == -EAGAIN) {
			return; /* TX mailboxes full, retry on the next spin */
		}
		canardPopTxQueue(&canard);
	}
}

void dronecan_spin(uint32_t timeout_ms)
{
	static uint64_t next_status_us;
	struct can_frame frame;

	if (k_msgq_get(&rx_msgq, &frame, K_MSEC(timeout_ms)) == 0) {
		do {
			CanardCANFrame cf = {
				.id = frame.id | CANARD_CAN_FRAME_EFF,
				.data_len = can_dlc_to_bytes(frame.dlc),
			};

			memcpy(cf.data, frame.data, cf.data_len);
			canardHandleRxFrame(&canard, &cf, uptime_us());
		} while (k_msgq_get(&rx_msgq, &frame, K_NO_WAIT) == 0);
	}

	if (uptime_us() >= next_status_us) {
		next_status_us = uptime_us() + 1000000U;
		send_node_status();
		canardCleanupStaleTransfers(&canard, uptime_us());
	}

	send_queued_frames();
}

int dronecan_init(void)
{
	/* Receive all extended frames: DroneCAN only uses extended IDs */
	const struct can_filter filter = { .flags = CAN_FILTER_IDE };
	int ret;

	if (!device_is_ready(can)) {
		return -ENODEV;
	}

	ret = can_add_rx_filter_msgq(can, &rx_msgq, &filter);
	if (ret < 0) {
		return ret;
	}

	ret = can_start(can);
	if (ret < 0) {
		return ret;
	}

	canardInit(&canard, canard_pool, sizeof(canard_pool), on_reception, should_accept, NULL);
	canardSetLocalNodeID(&canard, DRONECAN_NODE_ID);
	return 0;
}
