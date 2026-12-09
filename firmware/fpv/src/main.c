/*
 * Copyright (c) 2026 Septentrio N.V.
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gnss.h>
#include <zephyr/drivers/sensor.h>
#include <fsl_clock.h>

#include "dronecan.h"

#define MAG_PERIOD_MS 50 /* 20 Hz */

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct device *const mag = DEVICE_DT_GET(DT_NODELABEL(bmm350));

/* GNSS epochs from the NMEA driver to the main loop */
K_MSGQ_DEFINE(gnss_msgq, sizeof(struct gnss_data), 2, 4);

/* Called by the NMEA driver once it has a GGA and an RMC with the same time */
static void gnss_data_cb(const struct device *dev, const struct gnss_data *data)
{
	k_msgq_put(&gnss_msgq, data, K_NO_WAIT);
}
GNSS_DATA_CALLBACK_DEFINE(DEVICE_DT_GET(DT_NODELABEL(gnss)), gnss_data_cb);

/* The frdm_mcxa156 board code gives no clock to LPUART2: use FRO 12 MHz */
static int lpuart2_clock_init(void)
{
	CLOCK_SetClockDiv(kCLOCK_DivLPUART2, 1U);
	CLOCK_AttachClk(kFRO12M_to_LPUART2);
	return 0;
}
SYS_INIT(lpuart2_clock_init, PRE_KERNEL_1, 0);

static void send_mag(void)
{
	struct sensor_value field[3];

	if (sensor_sample_fetch(mag) == 0 &&
	    sensor_channel_get(mag, SENSOR_CHAN_MAGN_XYZ, field) == 0) {
		dronecan_send_mag(field);
	}
}

int main(void)
{
	struct gnss_data data;
	bool mag_ok = device_is_ready(mag); /* without compass, the GPS still works */
	int64_t next_mag_ms = 0;

	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

	if (dronecan_init() < 0) {
		return 0; /* CAN not working: LED stays off */
	}

	while (1) {
		dronecan_spin(10);

		if (k_msgq_get(&gnss_msgq, &data, K_NO_WAIT) == 0) {
			dronecan_send_fix2(&data);
			gpio_pin_toggle_dt(&led);
		}

		if (mag_ok && k_uptime_get() >= next_mag_ms) {
			next_mag_ms = k_uptime_get() + MAG_PERIOD_MS;
			send_mag();
		}
	}

	return 0;
}
