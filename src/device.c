#include <stdint.h>
#include <math.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "pico/multicore.h"
#include "hardware/pwm.h"

#include "lwip/ip_addr.h"
#include "lwip/udp.h"

#define PIN_U 13
#define PIN_V 14
#define PIN_W 15

#define PWM_TOP 1000

#define WIFI_SSID "UNKNOWN"
#define WIFI_PASS "UNKNOWN"

#define PORT 4242

enum opcode {
    CMD_NONE = 0x00,
    CMD_LEFT = 0x01,
    CMD_RIGHT = 0x02
};

static volatile uint8_t g_cmd = CMD_NONE;
static volatile uint32_t g_time_of_last_cmd = 0U;

void init_pwn_pin(uint32_t pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);

    uint32_t slice = pwm_gpio_to_slice_num(pin);

    pwm_set_wrap(slice, PWM_TOP); // 70.. 71 now
    pwm_set_clkdiv(slice, 6.0f);
    pwm_set_enabled(slice, 1);
}

void motor_tick(void) {
    init_pwn_pin(PIN_U);
    init_pwn_pin(PIN_V);
    init_pwn_pin(PIN_W);

    float two_PI = 6.2831853f;
    float offset = (two_PI / 3.0f); // (two PI / 3) = 120 deg

    float step = 0.02f; // speed !Wohoo it works
    float amplitude = 0.9f; // power/torque !Wohoooo x2

    float angle = 0.0f;

    while (1) {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        uint8_t cmd = g_cmd;

        if ((now - g_time_of_last_cmd) > 250U) {
            cmd = CMD_NONE;
        }

        if (cmd == CMD_NONE) {
            pwm_set_gpio_level(PIN_U, 0);
            pwm_set_gpio_level(PIN_V, 0);
            pwm_set_gpio_level(PIN_W, 0);
        } else {
            float du = 0.5f + 0.5f * amplitude * sinf(angle);
            float dv = 0.5f + 0.5f * amplitude * sinf(angle - offset);
            float dw = 0.5f + 0.5f * amplitude * sinf(angle - 2.0f * offset);

            pwm_set_gpio_level(PIN_U, (uint16_t) (du * PWM_TOP));
            pwm_set_gpio_level(PIN_V, (uint16_t) (dv * PWM_TOP));
            pwm_set_gpio_level(PIN_W, (uint16_t) (dw * PWM_TOP));

            if (cmd == CMD_RIGHT) {
                angle += step;
                if (angle >= two_PI) {
                    angle -= two_PI;
                }
            } else if (cmd == CMD_LEFT) {
                angle -= step;
                if (angle < 0.0f) {
                    angle += two_PI;
                }
            }
        }

        sleep_ms(1);
    }
}

static void udp_recv_cb(void *arg, struct udp_pcb *pcb, struct pbuf *p, const ip_addr_t *addr, u16_t port) {
    (void) arg; (void) pcb; (void) addr; (void) port;
    if (p != NULL && p->len >= 1) {
        uint8_t opcode = ((uint8_t*) p->payload)[0];
        if (opcode == CMD_NONE || opcode == CMD_LEFT || opcode == CMD_RIGHT) {
            g_cmd = opcode;
            g_time_of_last_cmd = to_ms_since_boot(get_absolute_time());
        }
    }
    if (p != NULL) {
        pbuf_free(p);
    }
}

int32_t main(void) {
    stdio_init_all();

    if (cyw43_arch_init() != 0) {
        return 1;
    }

    multicore_launch_core1(motor_tick);

    cyw43_arch_enable_sta_mode();
    while (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 15000) != 0) {
        sleep_ms(1000);
    }

    struct udp_pcb *pcb = udp_new();
    udp_bind(pcb, IP_ADDR_ANY, PORT);
    udp_recv(pcb, udp_recv_cb, NULL);

    uint8_t led_state = 0U;
    while (1) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, (led_state = !led_state));
        sleep_ms(1000);
    }

    // uint8_t is_led_ok = (cyw43_arch_init() == 0);
    // uint8_t led_state = 0U;
    // uint32_t led_counter = 0U;

    // init_pwn_pin(PIN_U);
    // init_pwn_pin(PIN_V);
    // init_pwn_pin(PIN_W);

    // float two_PI = 6.2831853f;
    // float offset = (two_PI / 3.0f); // (two PI / 3) = 120 deg

    // float angle = 0.0f;
    // float step = 0.02f; // speed !Wohoo it works
    // float amplitude = 0.9f; // power/torque !Wohoooo x2

    // while (1) {
    //     float du = 0.5f + 0.5f * amplitude * sinf(angle);
    //     float dv = 0.5f + 0.5f * amplitude * sinf(angle - offset);
    //     float dw = 0.5f + 0.5f * amplitude * sinf(angle - 2.0f * offset);

    //     pwm_set_gpio_level(PIN_U, (uint16_t) (du * PWM_TOP));
    //     pwm_set_gpio_level(PIN_V, (uint16_t) (dv * PWM_TOP));
    //     pwm_set_gpio_level(PIN_W, (uint16_t) (dw * PWM_TOP));

    //     angle += step;
    //     if (angle >= two_PI) {
    //         angle -= two_PI;
    //     }

    //     if (is_led_ok && ++led_counter >= 1000U) {
    //         cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, (led_state = !led_state));
    //         led_counter = 0U;
    //     }

    //     sleep_ms(1);
    // }

    return 0;
}