#include "ECE3140.h"
#include "i2c_utils.h"
#include "led_utils.h"
#include "buzzer_utils.h"
#include <stdlib.h>
#include <stdbool.h>


#define UM_PER_FEET 304800U


int ultrasonic_read_data(uint32_t *raw_data) {
	int write_status = i2c_write_byte(0x57, 0x01);
	if (write_status == -1) {
		return -1;
	}

	delay(150);

	uint8_t response[3];

	int read_status = i2c_read_bytes(0x57, response, 3);
	if (read_status == -1) {
		return -1;
	}

	// Return response buffer in the form of one 32 bit integer
	*raw_data = ((int32_t)response[0] << 16) |
			    ((int32_t)response[1] << 8)  |
				((int32_t)response[2]);

	return 1;
}


uint32_t process_raw_data(uint32_t *raw_data) {
	/*
	 * After some testing, we realized that the raw data is measured in
	 * micrometers. For now, we will keep it in micrometers
	 */
	return *raw_data;
}


void update_alert_system(uint32_t *distance) {
	if (*distance <= 0.667*UM_PER_FEET) {
		// If distance is less than 6 inches
		set_leds(false, true);
		buzzer_on();
	} else if (*distance <= 2*UM_PER_FEET) {
		// If distance is less than 2 feet
		set_leds(true, false);
		buzzer_off();
	} else {
		set_leds(false, false);
		buzzer_off();
	}
}


int test_case_1_sensor(void) {
	i2c_init(); // Must be called after setting BUS clock to 15MHz

	uint32_t raw_data = 0;
	int status;

	int counter = 10;
	while (counter > 0) {
		status = ultrasonic_read_data(&raw_data);
		if (status == -1) {
			red_on_frdm();
			return -1;
		}
		// Put a breakpoint here for testing. Run in debug mode and test
		// different distances infront of the ultrasonic sensor.
		volatile uint32_t distance = process_raw_data(&raw_data);
		counter --;
	}
	return 1;
}

int test_case_2_LEDs() {
	led_init();

	//       RED,   GREEN
	set_leds( false, true );
	delay(500);
	set_leds( true,  false );
	delay(500);
	set_leds( false, false );
	delay(500);
	set_leds( true,  true );
	delay(500);
	set_leds( false, false );
	delay(500);

	return 1;
}

int test_case_3_buzzer() {
	buzzer_init();

	buzzer_on();
	delay(500);
	buzzer_off();
	delay(500);
	buzzer_on();
	delay(500);
	buzzer_off();
	delay(500);

	return 1;
}

int main(void) {
	// Set the SYS clock and BUS clock to 15MHz. This is important because
	// I2C0 (what we are using to communicate with the ultra-sonic sensor
	// uses the BUS clock for timing.
	set15MHz();
	leds_init_frdm();
	volatile int test1_status = test_case_1_sensor();
	volatile int test2_status = test_case_2_LEDs();
	volatile int test3_status = test_case_3_buzzer();
}
