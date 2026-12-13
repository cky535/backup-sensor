#include "led_utils.h"
#include <MKL46Z4.h>


#define RED_MASK SIM_SCGC5_PORTC_MASK
#define RED_PORT PORTC
#define RED_GPIO PTC
#define RED_PIN  10

#define GREEN_MASK  SIM_SCGC5_PORTC_MASK
#define GREEN_PORT  PORTC
#define GREEN_GPIO  PTC
#define GREEN_PIN   11


void led_init() {
	SIM->SCGC5 |= RED_MASK | GREEN_MASK;

	// MUX to GPIO]
	RED_PORT->PCR[RED_PIN]     = PORT_PCR_MUX(001);
	GREEN_PORT->PCR[GREEN_PIN] = PORT_PCR_MUX(001);

	// Set pin directions
	RED_GPIO->PDDR   |= 1<<RED_PIN;
	GREEN_GPIO->PDDR |= 1<<GREEN_PIN;

	// Make sure LEDs are off
	RED_GPIO->PSOR   = 1<<RED_PIN;
	GREEN_GPIO->PSOR = 1<<GREEN_PIN;
}

void set_leds(bool red, bool green) {
	if (red) {
		red_on();
	} else {
		red_off();
	}

	if (green) {
		green_on();
	} else {
		green_off();
	}
}

void red_on() {
	RED_GPIO->PCOR = 1<<RED_PIN;
}

void red_off() {
	RED_GPIO->PSOR = 1<<RED_PIN;
}

void green_on() {
	GREEN_GPIO->PCOR = 1<<GREEN_PIN;
}

void green_off() {
	GREEN_GPIO->PSOR = 1<<GREEN_PIN;
}
