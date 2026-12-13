#include "i2c_utils.h"
#include "fsl_i2c.h"
#include <string.h>

#define I2C_CLK_FREQ 15000000U
#define I2C_BASEADDR I2C0

int i2c_init(void) {
	/*
     * We are using PTC8 = I2C0_SCL and PTC9 = I2C0_SDA.
     */

	// Turn on Port C clock
	SIM->SCGC5 |= SIM_SCGC5_PORTC_MASK;

	/*
	 * Page 53 of ps://www.nxp.com/docs/en/data-sheet/KL46P121M48SF4.pdf
	 * PCR[8] and PCR[9] must be set to MUX = 2 for I2C use.
	 */
	PORTC->PCR[8] = PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
	PORTC->PCR[9] = PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;

	// Enable clock for I2C0
	SIM->SCGC4 |= SIM_SCGC4_I2C0_MASK;

	/*
	 * Create the config for the I2C bus.
	 * baud rate: 100kHz
	 */
	i2c_master_config_t master_config;
	I2C_MasterGetDefaultConfig(&master_config);
	master_config.baudRate_Bps = I2C_BAUDRATE;

	// Defined in 'fsl_i2c.c'.
	I2C_MasterInit(I2C_BASEADDR, &master_config, I2C_CLK_FREQ);

	return 1;
}

int i2c_write_byte(uint8_t device_address, uint8_t value) {
	// Create transfer struct and set
	i2c_master_transfer_t master_transfer;
	memset(&master_transfer,0,sizeof(master_transfer));

	master_transfer.slaveAddress	= device_address;
	master_transfer.direction		= kI2C_Write;
	master_transfer.subaddress		= 0;
	master_transfer.subaddressSize	= 0;
	master_transfer.data			= &value;
	master_transfer.dataSize		= 1;
	master_transfer.flags			= kI2C_TransferDefaultFlag;

	if (I2C_MasterTransferBlocking(I2C_BASEADDR, &master_transfer) == kStatus_Success) {
		return 1; // Successfully wrote data
	}

	return -1; // Failed to write data
}

int i2c_read_bytes(uint8_t device_address, uint8_t *rx_buff, uint32_t rx_size) {
	// Verify correct use of function
	if (rx_buff == NULL || rx_size == 0) return -1;

	// Create transfer struct and set
	i2c_master_transfer_t master_transfer;
	memset(&master_transfer,0,sizeof(master_transfer));

	master_transfer.slaveAddress	= device_address;
	master_transfer.direction		= kI2C_Read;
	master_transfer.subaddress		= 0;
	master_transfer.subaddressSize	= 0;
	master_transfer.data			= rx_buff;
	master_transfer.dataSize		= rx_size;
	master_transfer.flags			= kI2C_TransferDefaultFlag;

	if (I2C_MasterTransferBlocking(I2C_BASEADDR, &master_transfer) == kStatus_Success) {
		return 1; // Successfully read data
	}

	return -1; // Failed to read data
}
