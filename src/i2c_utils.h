#ifndef I2C_UTILS_H_
#define I2C_UTILS_H_

#include <stdint.h>

#define I2C_BAUDRATE 100000U

int i2c_init(void);

int i2c_write_byte(uint8_t device_address, uint8_t value);

int i2c_read_bytes(uint8_t device_address, uint8_t *rx_buff, uint32_t rx_size);

#endif
