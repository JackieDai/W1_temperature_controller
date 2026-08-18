#include "temp_controller.h"

#include <stdio.h>

static int failures = 0;
static int checks = 0;

#define CHECK_EQ(expected, actual)                                           \
    do {                                                                     \
        const int expected_value = (int)(expected);                          \
        const int actual_value = (int)(actual);                              \
        ++checks;                                                            \
        if (expected_value != actual_value) {                                \
            fprintf(stderr, "%s:%d expected %d, got %d\n",                 \
                    __FILE__, __LINE__, expected_value, actual_value);       \
            ++failures;                                                      \
        }                                                                    \
    } while (0)

static void test_initial_state_is_safe_and_off(void)
{
    TempController controller;

    temp_controller_init(&controller);

    CHECK_EQ(FAN_OFF, controller.fan);
    CHECK_EQ(false, controller.sensor_valid);
}

static void test_three_fan_levels_and_boundaries(void)
{
    TempController controller;
    temp_controller_init(&controller);

    CHECK_EQ(FAN_OFF, temp_controller_update(&controller, 680));
    CHECK_EQ(FAN_OFF, temp_controller_update(&controller, 749));
    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 750));
    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 849));
    CHECK_EQ(FAN_FULL, temp_controller_update(&controller, 850));
}

static void test_hysteresis_preserves_previous_output(void)
{
    TempController controller;
    temp_controller_init(&controller);

    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 760));
    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 700));
    CHECK_EQ(FAN_OFF, temp_controller_update(&controller, 680));
    CHECK_EQ(FAN_OFF, temp_controller_update(&controller, 700));
}

static void test_full_speed_steps_down_before_turning_off(void)
{
    TempController controller;
    temp_controller_init(&controller);

    CHECK_EQ(FAN_FULL, temp_controller_update(&controller, 900));
    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 800));
    CHECK_EQ(FAN_HALF, temp_controller_update(&controller, 700));
    CHECK_EQ(FAN_OFF, temp_controller_update(&controller, 670));
}

static void test_invalid_sensor_uses_safe_output(void)
{
    TempController controller;
    temp_controller_init(&controller);

    CHECK_EQ(FAN_FULL, temp_controller_update(&controller, 1501));
    CHECK_EQ(false, controller.sensor_valid);
    CHECK_EQ(FAN_FULL, temp_controller_update(&controller, -401));
    CHECK_EQ(FAN_FULL, temp_controller_update(NULL, 700));
    CHECK_EQ(100, temp_controller_duty_percent(NULL));
}

int main(void)
{
    test_initial_state_is_safe_and_off();
    test_three_fan_levels_and_boundaries();
    test_hysteresis_preserves_previous_output();
    test_full_speed_steps_down_before_turning_off();
    test_invalid_sensor_uses_safe_output();

    if (failures == 0) {
        printf("PASS: %d checks\n", checks);
        return 0;
    }

    fprintf(stderr, "FAIL: %d of %d checks failed\n", failures, checks);
    return 1;
}

