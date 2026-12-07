/*
 * key.h - On-board keys KEYA / KEYB (PB24 / PB25, pull-up input, active low)
 *
 * NOTE: not used by main() yet, kept for later key integration.
 */
#ifndef KEY_H
#define KEY_H

#include <stdint.h>

typedef enum {
    KEY_NONE = 0,
    KEY_A_PRESSED,   /* PB24, call key_scan() every 10 ms, 30 ms debounce */
    KEY_B_PRESSED,   /* PB25 */
} key_event_t;

void key_init(void);

/* Call every 10 ms. Returns a press event once (falling edge only). */
key_event_t key_scan(void);

#endif /* KEY_H */
