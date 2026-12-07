/*
 * testled.c - RGB LED breathing test (HPM6E00EVK RevB)
 *
 * This file is a drop-in replacement for main.c:
 *     copy it over main.c (or paste its content into main.c), then build.
 * It is NOT added to the SES project on purpose, otherwise its main() would
 * conflict with main.c.
 *
 * App layer headers are on the include path, so led.h can be used directly.
 * Effect: white -> red -> green -> blue, each color breathes 0..100..0, loop.
 */
#include "board.h"
#include "led.h"

#define TEST_LED_STEP_MS (5U)

int main(void)
{
    static const led_color_t colors[] = {
        LED_WHITE, LED_RED, LED_GREEN, LED_BLUE,
    };
    uint32_t i;
    int32_t level;

    board_init();
    led_init();

    while (1) {
        for (i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
            for (level = 0; level <= 100; level += 2) {
                led_set_color(colors[i], (float)level);
                board_delay_ms(TEST_LED_STEP_MS);
            }
            for (level = 100; level >= 0; level -= 2) {
                led_set_color(colors[i], (float)level);
                board_delay_ms(TEST_LED_STEP_MS);
            }
        }
    }
}
