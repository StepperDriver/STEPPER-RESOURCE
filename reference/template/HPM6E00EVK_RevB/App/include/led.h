/*
 * led.h - On-board RGB LED (PWM dimming), HPM6E00EVK RevB
 *
 * Pins: R = PE14 (PWM1_P6), G = PE15 (PWM1_P7), B = PE04 (PWM0_P4)
 * LED is active high; brightness is controlled by PWM duty.
 */
#ifndef LED_H
#define LED_H

#include <stdint.h>

typedef enum {
    LED_OFF = 0,
    LED_RED,
    LED_GREEN,
    LED_BLUE,
    LED_YELLOW,
    LED_CYAN,
    LED_MAGENTA,
    LED_WHITE,
    LED_COLOR_MAX
} led_color_t;

/* Switch PE14/PE15/PE04 to PWM function and start the PWM channels. */
void led_init(void);

/* Direct duty setting, each channel 0.0f ~ 100.0f (%). */
void led_set_rgb(float r, float g, float b);

/* Set one color at a given brightness, level 0.0f ~ 100.0f (%). */
void led_set_color(led_color_t color, float level);

/* All channels at 100%. */
void led_all_on(void);

/* All channels off. */
void led_off(void);

#endif /* LED_H */
