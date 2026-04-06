#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int32_t temperature_mdeg;
    uint32_t humidity_mpct;
    uint32_t pressure_pa;
} sensor_data_t;

int  sensor_init(void);
int  sensor_read(sensor_data_t *out);
bool sensor_is_ready(void);

#endif /* SENSOR_H */ 
