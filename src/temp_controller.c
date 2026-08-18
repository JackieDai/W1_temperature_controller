#include "temp_controller.h"

#include <stddef.h>

static bool temperature_is_valid(int16_t temperature_dc)
{
    return temperature_dc >= TEMP_SENSOR_MIN_DC &&
           temperature_dc <= TEMP_SENSOR_MAX_DC;
}

void temp_controller_init(TempController *controller)
{
    if (controller == NULL) {
        return;
    }

    controller->fan = FAN_OFF;
    controller->last_temperature_dc = 0;
    controller->sensor_valid = false;
}

FanLevel temp_controller_update(TempController *controller,
                                int16_t temperature_dc)
{
    if (controller == NULL) {
        return FAN_FULL;
    }

    controller->last_temperature_dc = temperature_dc;
    controller->sensor_valid = temperature_is_valid(temperature_dc);

    if (!controller->sensor_valid) {
        controller->fan = FAN_FULL;
    } else if (temperature_dc >= TEMP_FAN_FULL_DC) {
        controller->fan = FAN_FULL;
    } else if (temperature_dc >= TEMP_FAN_HALF_DC) {
        controller->fan = FAN_HALF;
    } else if (temperature_dc <= TEMP_FAN_OFF_DC) {
        controller->fan = FAN_OFF;
    } else {
        /* Between OFF and HALF thresholds, preserve the previous output. */
    }

    return controller->fan;
}

uint8_t temp_controller_duty_percent(const TempController *controller)
{
    if (controller == NULL) {
        return (uint8_t)FAN_FULL;
    }

    return (uint8_t)controller->fan;
}

const char *fan_level_name(FanLevel level)
{
    switch (level) {
    case FAN_OFF:
        return "OFF";
    case FAN_HALF:
        return "HALF";
    case FAN_FULL:
        return "FULL";
    default:
        return "UNKNOWN";
    }
}

