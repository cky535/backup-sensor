#ifndef LED_UTILS_H_
#define LED_UTILS_H_

#include <stdbool.h>

void led_init();

void set_leds(bool red, bool green);

void red_on(void);
void red_off(void);
void green_on(void);
void green_off(void);

#endif
