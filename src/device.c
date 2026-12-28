#include <stdint.h>
#include <math.h>

#include "pico/stdlib.h"
#include "hardware/pwm.h"

#define PIN_U 13
#define PIN_V 14
#define PIN_W 15

#define PWM_TOP 1000

void init_pwn_pin(uint32_t pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);

    uint32_t slice = pwm_gpio_to_slice_num(pin);

    pwm_set_wrap(slice, PWM_TOP); // 70.. 71 now
    pwm_set_clkdiv(slice, 6.0f);
    pwm_set_enabled(slice, 1);
}

int32_t main(void) {
    stdio_init_all();

    init_pwn_pin(PIN_U);
    init_pwn_pin(PIN_V);
    init_pwn_pin(PIN_W);

    float angle = 0.0f;
    float step = 0.05f; // speed
    float amplitude = 0.35f; // power/torque

    float two_PI = 6.2831853f;
    float offset = (two_PI / 3.0f); // (two PI / 3) = 120 deg

    while (true) {
        float du = 0.5f + 0.5f * amplitude * sinf(angle);
        float dv = 0.5f + 0.5f * amplitude * sinf(angle + offset);
        float dw = 0.5f + 0.5f * amplitude * sinf(angle + 2.0f * offset);

        pwm_set_gpio_level(PIN_U, (uint16_t) (du * PWM_TOP));
        pwm_set_gpio_level(PIN_V, (uint16_t) (dv * PWM_TOP));
        pwm_set_gpio_level(PIN_W, (uint16_t) (dw * PWM_TOP));

        angle += step;
        if (angle >= two_PI) {
            angle -= two_PI;
        }

        sleep_ms(2);
    }

    return 0;
}