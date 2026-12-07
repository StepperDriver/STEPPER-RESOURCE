/*
 * key.c - On-board key scan (software debounce + falling edge detect)
 *
 * KEYA = PB24, KEYB = PB25. pinmux configures internal pull-up, active low.
 * (board.h: BOARD_APP_GPIO_PIN / PIN2, BOARD_BUTTON_PRESSED_VALUE = 0)
 *
 * NOTE: not used by main() yet, kept for later key integration.
 */
#include "board.h"
#include "hpm_gpio_drv.h"
#include "key.h"

#define KEY_PORT           GPIO_DI_GPIOB
#define KEY_A_PIN          BOARD_APP_GPIO_PIN
#define KEY_B_PIN          BOARD_APP_GPIO_PIN2
#define KEY_PRESSED_VAL    BOARD_BUTTON_PRESSED_VALUE
#define KEY_SCAN_PERIOD_MS (10U)
#define KEY_DEBOUNCE_N     (3U)   /* 3 x 10 ms = 30 ms */

static uint8_t s_level_a;
static uint8_t s_level_b;
static uint8_t s_cnt_a;
static uint8_t s_cnt_b;

/* Return 1 when the level is stable and changed to "pressed". */
static uint8_t key_update(uint8_t now, uint8_t *level, uint8_t *cnt)
{
    if (now == *level) {
        *cnt = 0;
        return 0;
    }
    if (++(*cnt) < KEY_DEBOUNCE_N) {
        return 0;
    }
    *cnt = 0;
    *level = now;
    return (now == KEY_PRESSED_VAL) ? 1U : 0U;
}

void key_init(void)
{
    init_butn_pins();   /* PB24 / PB25 -> GPIO with pull-up and hysteresis */
    gpio_set_pin_input(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_A_PIN);
    gpio_set_pin_input(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_B_PIN);

    s_level_a = gpio_read_pin(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_A_PIN);
    s_level_b = gpio_read_pin(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_B_PIN);
    s_cnt_a = 0;
    s_cnt_b = 0;
}

key_event_t key_scan(void)
{
    uint8_t now_a = gpio_read_pin(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_A_PIN);
    uint8_t now_b = gpio_read_pin(BOARD_APP_GPIO_CTRL, KEY_PORT, KEY_B_PIN);

    if (key_update(now_a, &s_level_a, &s_cnt_a)) {
        return KEY_A_PRESSED;
    }
    if (key_update(now_b, &s_level_b, &s_cnt_b)) {
        return KEY_B_PRESSED;
    }
    return KEY_NONE;
}
