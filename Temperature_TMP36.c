#include <stdio.h>
#include "NUC1xx.h"
#include "DrvSYS.h"
#include "DrvADC.h"
#include "Temperature_TMP36.h"

#define TMP36_ADC_CHANNEL 0  // ADC0 on GPA0

void TMP36_Init(void) {
	// Enable ADC engine clock
	DrvSYS_SetIPClock(E_SYS_ADC_CLK, 1);

	// Open ADC:
	// - Single-end input
	// - Single-cycle operation
	// - Channel 0 only (0x01)
	// - Clock source: internal 22MHz RC
	// - Divisor = 7 ? ADC clock = 22 MHz / (7+1) = 2.75 MHz (below 4 MHz max)
	DrvADC_Open(ADC_SINGLE_END, ADC_SINGLE_CYCLE_OP, 0x01, INTERNAL_RC22MHZ, 7);

	// Enable GPA0 as ADC0 pin
	SYS->GPAMFP.ADC0 = 1;

	// Disable digital input on GPA0 to reduce leakage
	GPIOA->OFFD |= (1 << 16);  // PA.0 input disable
}

float TMP36_ReadVoltage(void) {
	uint32_t adcValue;
	DrvADC_StartConvert();
	while (DrvADC_IsConversionDone() == FALSE);  // wait for complete
	adcValue = DrvADC_GetConversionData(TMP36_ADC_CHANNEL);

	return (adcValue * 3.3f) / 4096.0f;
}

float TMP36_ReadCelsius(void) {
	float voltage = TMP36_ReadVoltage();
	return (voltage - 0.5f) * 100.0f;
}

float TMP36_ReadAverageCelsius(void) {
	int i;
	float total = 0;
	for (i = 0; i < 16; i++)
		total += TMP36_ReadCelsius();
	return total / 16.0f;
}

