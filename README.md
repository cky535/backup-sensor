## Website

[https://pages.github.coecis.cornell.edu/ece3140-spr2026/cy535-gsb88-zcr5/](https://pages.github.coecis.cornell.edu/ece3140-spr2026/cy535-gsb88-zcr5/).

## Project Overview
For our final project, we created a backup sensor for a car. For our external hardware, we used an ultrasonic sensor, a buzzer, and two LEDs. If the backup sensor detects that the car is getting close to an object, then the green LED will turn on. If the sensor is very close to an object, it will sound the buzzer and turn on the red LEDs. The ultrasonic sensor is the device used to measure the distance to an object. It works by sending out a high frequency sound wave and then waiting for that sound wave to reflect back and return to the sensor. We communicate with the ultrasonic sensor using the I2C protocol. First, we send a message to the sensor indicating that we are ready to take a measurement, and then we send a second request to receive the data.

## File Structure
main.c contains the main control loop for the backup sensor system. It initializes the clock, I2C, LEDs, and buzzer, then repeatedly requests distance measurements and updates the alert system.

i2c_utils.c and i2c_utils.h contain helper functions for initializing I2C0 and sending/receiving data over I2C.

led_utils.c and led_utils.h contain helper functions for initializing and controlling the external red and green LEDs.

buzzer_utils.c and buzzer_utils.h contain helper functions for initializing and controlling the PWM buzzer.

ECE3140.c, ECE3140.h, and ECE3140_lowlevel.s were provided by the course staff. These files provide utilities such as clock setup, delays, and onboard LED functions.

## Hardware
The system uses the FRDM-KL46Z board, an ultrasonic sensor, two external LEDs, and a buzzer. The ultrasonic sensor is connected to the board using I2C0. The LEDs are connected to GPIO pins and are active low, meaning that driving the pin low turns the LED on and driving the pin high turns the LED off. The buzzer is connected to a PWM output pin so that the board can generate a square wave.

| Component      | FRDM-KL46Z Pin | Purpose           |
| :------------: | :------------: | :---------------: |
| Ultrasonic SCL | PTC8           | I2C clock         |
| Ultrasonic SDA | PTC9           | I2C data          |
| Red LED        | PTC10          | Warning LED       |
| Green LED      | PTC11          | Nearby object LED |
| Buzzer         | PTA5           | PWM buzzer output |

## Software
The software starts by setting the system and bus clock to 15MHz. This is necessary because I2C0 uses the bus clock for timing. After the clock is configured, the program initializes the onboard FRDM LEDs, external LEDs, I2C module, and buzzer PWM.

Then, the program enters a loop. During each loop iteration, The board sends command 0x01 to the ultrasonic sensor at I2C address 0x57 to request a new measurement. The program waits 150ms for the sensor to complete the measurement, then reads three bytes back from the sensor. These three bytes are combined into one 32-bit integer distance value. Based on testing with known distances, we determined that this value is returned in micrometers.

The distance is then passed to the alert system. If the distance is less than or equal to about 8 inches, the red LED and buzzer turn on. If the distance is less than or equal to 2 feet but greater than 8 inches, the green LED turns on and the buzzer stays off. If the distance is greater than 2 feet, the LEDs and buzzer turn off.

## Build and Run Instructions
To run the program, create a new project in MCUXpresso with the FRDM-KL46Z board. While creating, look under the 'components' section, click the arrow next to 'drivers', and ensure that 'i2c' is checked off. This driver is used by our program, so it is needed for it's functionality.

Secondly, note that there are two files containing a main function. If you run it as is, MCUXpresso will complain. Make sure you exclude 'test_cases.c' from from build to avoid this conflict.

## Testing
To assess functionality, we created three separate test cases that verify distinct parts of our project. Test Case 1 verifies the ultrasonic sensor and I2C communication. In this test, the program attempts to read data from the sensor in a loop that runs 10 times. A breakpoint is placed at the end of each loop iteration so that we can inspect the measured distance value and confirm that the board is receiving changing data from the sensor.

Test Case 2 verifies the LED output logic. In this test, the program displays every possible combination of the red and green LEDs. This allows us to confirm that both LEDs are wired correctly, that the GPIO pins are configured correctly, and that the active-low LED logic works as expected.

Test Case 3 verifies the buzzer output. In this test, the program turns the buzzer on and off twice. This confirms that the PWM signal is being generated correctly and that changing the duty cycle successfully enables and disables the buzzer.

## Resources and Provided Code
For this project, we used the I2C driver provided in the NXP SDK. This driver was used to configure the KL46Z’s I2C hardware and perform I2C read/write transactions with the ultrasonic sensor. We also used the arduino library for the ultrasonic sensor for information on I2C message formatting and we used the provided I2C tutorial provided by the class.  We used the files ECE3140.c, ECE3140.h, and ECE3140_lowlevel.s from Lab 2 for course-provided utility functions such as ‘set15MHz()’ and ‘delay()’. All other code was created from scratch.

[Ultrasonic Sensor Library](https://github.com/Alash-electronics/AlashUltrasonic/tree/main)

[I2C Tutorial Code](https://github.coecis.cornell.edu/ece3140-sp2020/3140_accel)
