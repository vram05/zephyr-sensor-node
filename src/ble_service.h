#ifndef BLE_SERVICE_H
#define BLE_SERVICE_H

#include "sensor.h"

int  ble_service_init(void);
void ble_service_update(const sensor_data_t *data);

#endif /* BLE_SERVICE_H */
```

Press **Ctrl+S**, close, then run:
```
notepad src\ble_service.c 
