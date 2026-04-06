#include "sensor.h"
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(sensor_drv, LOG_LEVEL_INF);

static const struct device *bme280_dev;

int sensor_init(void)
{
    bme280_dev = DEVICE_DT_GET_ANY(bosch_bme280);

    if (!device_is_ready(bme280_dev)) {
        LOG_ERR("BME280 device not ready");
        return -ENODEV;
    }

    LOG_INF("BME280 initialised successfully");
    return 0;
}

bool sensor_is_ready(void)
{
    return (bme280_dev != NULL) && device_is_ready(bme280_dev);
}

int sensor_read(sensor_data_t *out)
{
    struct sensor_value temp, hum, press;
    int rc;

    if (!out) {
        return -EINVAL;
    }

    rc = sensor_sample_fetch(bme280_dev);
    if (rc) {
        LOG_ERR("Failed to fetch sensor sample: %d", rc);
        return rc;
    }

    sensor_channel_get(bme280_dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
    sensor_channel_get(bme280_dev, SENSOR_CHAN_HUMIDITY,     &hum);
    sensor_channel_get(bme280_dev, SENSOR_CHAN_PRESS,        &press);

    out->temperature_mdeg = temp.val1 * 1000 + temp.val2 / 1000;
    out->humidity_mpct    = hum.val1  * 1000 + hum.val2  / 1000;
    out->pressure_pa      = press.val1;

    LOG_INF("T=%d.%03d C  H=%d.%03d %%  P=%u Pa",
            temp.val1,  abs(temp.val2)  / 1000,
            hum.val1,   abs(hum.val2)   / 1000,
            out->pressure_pa);

    return 0;
} 
