#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "sensor.h"
#include "ble_service.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define SENSOR_READ_INTERVAL_MS  5000

int main(void)
{
    int rc;
    sensor_data_t data;

    LOG_INF("=== Zephyr BLE Sensor Node starting ===");

    rc = sensor_init();
    if (rc) {
        LOG_ERR("Sensor init failed (%d) — halting", rc);
        return rc;
    }

    rc = ble_service_init();
    if (rc) {
        LOG_ERR("BLE init failed (%d) — halting", rc);
        return rc;
    }

    LOG_INF("System ready. Reading every %d ms", SENSOR_READ_INTERVAL_MS);

    while (1) {
        rc = sensor_read(&data);
        if (rc == 0) {
            ble_service_update(&data);
        } else {
            LOG_WRN("Sensor read error: %d", rc);
        }
        k_msleep(SENSOR_READ_INTERVAL_MS);
    }

    return 0;
} 
