\# Zephyr BLE Sensor Node



Environmental sensor node firmware built with Zephyr RTOS.

Reads temperature, humidity, and pressure from a BME280

over I2C and broadcasts values over BLE (GATT notify).



\## Features

\- BME280 environmental sensor via I2C (clean driver abstraction)

\- BLE peripheral with custom GATT Environmental Sensing Service

\- Configurable polling interval via Kconfig

\- Zephyr power management integration

\- Structured logging at all layers



\## Hardware Target

\- Nordic nRF52840 DK (primary)

\- Compatible with any Zephyr-supported BLE + I2C board



\## Build



west build -b nrf52840dk/nrf52840 -- -DCONF\_FILE=prj.conf

west flash



Requires Zephyr SDK and nRF Connect SDK installed via west.



\## Project Structure



| File | Purpose |

|------|---------|

| src/main.c | App entry point, main loop |

| src/sensor.c/h | BME280 driver wrapper |

| src/ble\_service.c/h | BLE advertising + GATT service |

| prj.conf | Kconfig options (BT, I2C, sensors) |

| CMakeLists.txt | Build configuration |



\## BLE GATT Layout



\- Service UUID: 12345678-1234-5678-1234-56789abcdef0

\- Characteristic: 12345678-1234-5678-1234-56789abcdef1

&#x20; - Properties: READ, NOTIFY

&#x20; - Payload: {int32 temp\_mdeg, uint32 hum\_mpct, uint32 press\_pa}



\## Author

Venkata Ram

ramnelluri05@gmail.com

