/*
 * Copyright (c) 2026 Septentrio N.V.
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gnss.h>
#include <zephyr/drivers/gpio.h>

#define EVENT_PERIOD K_SECONDS(5)
#define EVENT_PULSE_US 1000

static const struct gpio_dt_spec pps = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), pps_gpios);
static const struct gpio_dt_spec event = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), event_gpios);
static struct gpio_callback pps_cb_data;

static volatile uint32_t pps_count;  // Number of PPS edges since boot
static volatile uint32_t pps_last;   // Cycle counter at the last PPS edge
static volatile uint32_t pps_period; // Cycles between the last two PPS edges

// NMEA: called by the gnss-nmea-generic driver once per second (GGA + RMC)
static void gnss_cb(const struct device *dev, const struct gnss_data *d)
{
    if (d->info.fix_status != GNSS_FIX_STATUS_NO_FIX) {
        printk("NMEA  %02u:%02u:%02u lat=%lld lon=%lld alt=%d sats=%u\n",
               d->utc.hour, d->utc.minute, d->utc.millisecond / 1000,
               d->nav_data.latitude, d->nav_data.longitude,
               d->nav_data.altitude, d->info.satellites_cnt);
    } else {
        printk("NMEA  No fix yet\n");
    }
}

GNSS_DATA_CALLBACK_DEFINE(DEVICE_DT_GET(DT_NODELABEL(gnss)), gnss_cb);

// PPS: interrupt on each rising edge of PPS_O_1
static void pps_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    uint32_t now = k_cycle_get_32();

    pps_period = now - pps_last;
    pps_last = now;
    pps_count++;
}

int main(void)
{
    gpio_pin_configure_dt(&pps, GPIO_INPUT);
    gpio_init_callback(&pps_cb_data, pps_isr, BIT(pps.pin));
    gpio_add_callback(pps.port, &pps_cb_data);
    gpio_pin_interrupt_configure_dt(&pps, GPIO_INT_EDGE_TO_ACTIVE);

    gpio_pin_configure_dt(&event, GPIO_OUTPUT_INACTIVE);

    while (1) {
        k_sleep(EVENT_PERIOD);

        printk("PPS   count=%u period=%u us\n", pps_count,
               (uint32_t)k_cyc_to_us_floor64(pps_period));

        // Event: one pulse on Event_A, timestamped by the G5 (SBF ExtEvent)
        gpio_pin_set_dt(&event, 1);
        k_busy_wait(EVENT_PULSE_US);
        gpio_pin_set_dt(&event, 0);
        printk("EVENT pulse sent on Event_A\n");
    }
}
