#include "temp_controller.h"

#include <stddef.h>
#include <stdio.h>

int main(void)
{
    const int16_t temperatures_dc[] = {
        650, 700, 749, 750, 820, 850, 800, 740, 681, 680, 1510
    };
    const size_t count = sizeof(temperatures_dc) / sizeof(temperatures_dc[0]);
    TempController controller;

    temp_controller_init(&controller);
    puts("temperature  sensor  fan   duty");

    for (size_t index = 0; index < count; ++index) {
        const int16_t temperature = temperatures_dc[index];
        const FanLevel fan = temp_controller_update(&controller, temperature);

        printf("%6.1f C   %-7s %-5s %3u%%\n",
               (double)temperature / 10.0,
               controller.sensor_valid ? "OK" : "FAULT",
               fan_level_name(fan),
               (unsigned int)temp_controller_duty_percent(&controller));
    }

    return 0;
}

