#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/pwm.h"

#define PIN_U 13
#define PIN_V 14
#define PIN_W 15

#define PWM_TOP 1000

void init_pwn_pin(uint32_t pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);

    uint32_t slice = pwm_gpio_to_slice_num(pin);

    pwm_set_wrap(slice, PWM_TOP);
    pwm_set_clkdiv(slice, 6.0f);
    pwm_set_enabled(slice, 1);
}

int32_t main(void) {
    stdio_init_all();

    init_pwn_pin(PIN_U);
    init_pwn_pin(PIN_V);
    init_pwn_pin(PIN_W);

    return 0;
}