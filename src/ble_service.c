#include "ble_service.h"
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/logging/log.h>
#include <string.h>

LOG_MODULE_REGISTER(ble_svc, LOG_LEVEL_INF);

#define ENV_SVC_UUID \
    BT_UUID_DECLARE_128(BT_UUID_128_ENCODE( \
        0x12345678, 0x1234, 0x5678, 0x1234, 0x56789abcdef0))

#define ENV_CHAR_UUID \
    BT_UUID_DECLARE_128(BT_UUID_128_ENCODE( \
        0x12345678, 0x1234, 0x5678, 0x1234, 0x56789abcdef1))

static sensor_data_t current_data;

static ssize_t read_sensor_data(struct bt_conn *conn,
                                const struct bt_gatt_attr *attr,
                                void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset,
                             &current_data, sizeof(current_data));
}

BT_GATT_SERVICE_DEFINE(env_svc,
    BT_GATT_PRIMARY_SERVICE(ENV_SVC_UUID),
    BT_GATT_CHARACTERISTIC(ENV_CHAR_UUID,
        BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
        BT_GATT_PERM_READ,
        read_sensor_data, NULL, NULL),
    BT_GATT_CCC(NULL, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),
);

static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS,
                  BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_NAME_COMPLETE, 'S','e','n','s','o','r','N','o','d','e'),
};

int ble_service_init(void)
{
    int rc = bt_enable(NULL);
    if (rc) {
        LOG_ERR("Bluetooth init failed: %d", rc);
        return rc;
    }

    rc = bt_le_adv_start(BT_LE_ADV_CONN, ad, ARRAY_SIZE(ad), NULL, 0);
    if (rc) {
        LOG_ERR("Advertising start failed: %d", rc);
        return rc;
    }

    LOG_INF("BLE advertising started");
    return 0;
}

void ble_service_update(const sensor_data_t *data)
{
    if (!data) return;
    memcpy(&current_data, data, sizeof(current_data));
    bt_gatt_notify(NULL, &env_svc.attrs[1],
                   &current_data, sizeof(current_data));
} 
