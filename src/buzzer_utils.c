#include "buzzer_utils.h"
#include <MKL46Z4.h>

#define BUZZER_PORT_MASK SIM_SCGC5_PORTA_MASK
#define BUZZER_PORT PORTA
#define BUZZER_PIN  5

// According to https://www.nxp.com/docs/en/data-sheet/KL46P121M48SF4.pdf,
// We have to use TPM0 and channel 2 with PTA5.
#define BUZZER_TPM_MASK SIM_SCGC6_TPM0_MASK
#define BUZZER_TPM      TPM0
#define BUZZER_CHANNEL  2

#define BUZZER_PIN_MUX 3

// TPM source = MCGPLLCLK / 2 = 30 MHz
#define TPM_SOURCE_CLOCK_HZ 30000000u

#define BUZZER_FREQ_HZ 2300u

#define TPM_PRESCALE 16u
#define TPM_PS_VALUE 4


void buzzer_init() {
	// First, enable the clock for the buzzer pin
	SIM->SCGC5 |= BUZZER_PORT_MASK;

	// Route PTA5 to TPM0_CH2 instead of GPIO
	BUZZER_PORT->PCR[BUZZER_PIN] = PORT_PCR_MUX(BUZZER_PIN_MUX);

	// Enable clock to TPM0
	SIM->SCGC6 |= BUZZER_TPM_MASK;

	// Select TPM clock source (MCGPLLCLK / 2) 30MHz
	SIM->SOPT2 &= ~(SIM_SOPT2_TPMSRC_MASK | SIM_SOPT2_PLLFLLSEL_MASK);
	SIM->SOPT2 |= SIM_SOPT2_TPMSRC(1) | SIM_SOPT2_PLLFLLSEL_MASK;

	// Stop TPM while configuring and reset counter
	BUZZER_TPM->SC = 0;
	BUZZER_TPM->CNT = 0;

	// Set PWM period
	// PWM frequency = TPM_SOURCE_CLOCK_HZ / prescaler / (MOD + 1)
	uint32_t tpm_counter_freq = TPM_SOURCE_CLOCK_HZ / TPM_PRESCALE;
	uint32_t mod_value = (tpm_counter_freq / BUZZER_FREQ_HZ) - 1;

	BUZZER_TPM->MOD = mod_value;

	// High-true pulses (clear Output on match, set Output on reload)
	BUZZER_TPM->CONTROLS[BUZZER_CHANNEL].CnSC =
			TPM_CnSC_MSB_MASK | TPM_CnSC_ELSB_MASK;

	BUZZER_TPM->CONTROLS[BUZZER_CHANNEL].CnV = 0;

	BUZZER_TPM->SC = TPM_SC_PS(TPM_PS_VALUE) | TPM_SC_CMOD(1);
}

void buzzer_on() {
    // 50% duty cycle
    BUZZER_TPM->CONTROLS[BUZZER_CHANNEL].CnV =
        (BUZZER_TPM->MOD + 1) / 2;
}

void buzzer_off() {
    // 0% duty cycle
    BUZZER_TPM->CONTROLS[BUZZER_CHANNEL].CnV = 0;
}
