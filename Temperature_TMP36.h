#ifndef __TEMPERATURE_TMP36_H__
#define __TEMPERATURE_TMP36_H__

void TMP36_Init(void);
float TMP36_ReadVoltage(void);
float TMP36_ReadCelsius(void);
float TMP36_ReadAverageCelsius(void);
#endif
