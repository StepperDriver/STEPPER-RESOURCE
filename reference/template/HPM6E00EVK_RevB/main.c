/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************

-------------------------- END-OF-HEADER -----------------------------

File    : main.c
Purpose : HPM6E00EVK RevB RGB LED PWM demo (see Test/testled.c)

*/

#include "board.h"
#include "led.h"
#include "key.h"

int main(void)
{
    uint8_t color = LED_WHITE;   /* KEYA: switch color */
    uint8_t breathe = 1;         /* KEYB: breathing / steady */
    int16_t level = 0;
    int16_t step = 2;

    board_init();
    led_init();
    key_init();

    led_set_color((led_color_t)color, 0.0f);

    while (1) {
        switch (key_scan()) {
        case KEY_A_PRESSED:
            color = (uint8_t)((color + 1U) % LED_COLOR_MAX);
            led_set_color((led_color_t)color, breathe ? (float)level : 100.0f);
            break;
        case KEY_B_PRESSED:
            breathe = (uint8_t)!breathe;
            if (breathe) {
                level = 0;
                step = 2;
            } else {
                led_set_color((led_color_t)color, 100.0f);
            }
            break;
        default:
            break;
        }

        if (breathe) {
            level += step;
            if (level >= 100) { level = 100; step = -2; }
            if (level <= 0)   { level = 0;   step = 2;  }
            led_set_color((led_color_t)color, (float)level);
        }

        board_delay_ms(10);
    }
}

/*************************** End of file ****************************/
