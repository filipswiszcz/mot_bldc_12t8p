#include <stdint.h>
#include <math.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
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

    uint8_t is_led_ok = (cyw43_arch_init() == 0);
    uint8_t led_state = 0U;
    uint32_t led_counter = 0U;

    init_pwn_pin(PIN_U);
    init_pwn_pin(PIN_V);
    init_pwn_pin(PIN_W);

    float angle = 0.0f;
    float step = 0.02f; // speed !Wohoo it works
    float amplitude = 0.9f; // power/torque !Wohoooo x2

    float two_PI = 6.2831853f;
    float offset = (two_PI / 3.0f); // (two PI / 3) = 120 deg

    while (true) {
        float du = 0.5f + 0.5f * amplitude * sinf(angle);
        float dv = 0.5f + 0.5f * amplitude * sinf(angle - offset);
        float dw = 0.5f + 0.5f * amplitude * sinf(angle - 2.0f * offset);

        pwm_set_gpio_level(PIN_U, (uint16_t) (du * PWM_TOP));
        pwm_set_gpio_level(PIN_V, (uint16_t) (dv * PWM_TOP));
        pwm_set_gpio_level(PIN_W, (uint16_t) (dw * PWM_TOP));

        angle += step;
        if (angle >= two_PI) {
            angle -= two_PI;
        }

        if (is_led_ok && ++led_counter >= 1000U) {
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, (led_state = !led_state));
            led_counter = 0U;
        }

        sleep_ms(1);
    }

    return 0;
}