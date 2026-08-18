#ifndef TEMP_CONTROLLER_H
#define TEMP_CONTROLLER_H

#include <stdbool.h>
#include <stdint.h>

/* Temperatures are expressed in 0.1 degree Celsius. */
enum {
    TEMP_SENSOR_MIN_DC = -400,
    TEMP_FAN_OFF_DC = 680,
    TEMP_FAN_HALF_DC = 750,
    TEMP_FAN_FULL_DC = 850,
    TEMP_SENSOR_MAX_DC = 1500
};

typedef enum {
    FAN_OFF = 0,
    FAN_HALF = 50,
    FAN_FULL = 100
} FanLevel;

typedef struct {
    FanLevel fan;
    int16_t last_temperature_dc;
    bool sensor_valid;
} TempController;

void temp_controller_init(TempController *controller);
FanLevel temp_controller_update(TempController *controller,
                                int16_t temperature_dc);
uint8_t temp_controller_duty_percent(const TempController *controller);
const char *fan_level_name(FanLevel level);

#endif

