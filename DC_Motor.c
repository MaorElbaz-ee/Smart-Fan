//
// Sampl_GPIO_DCMotor 
// L298N is used to drive two DC Motor (+12V DC, 200~250rpm)
//
// L298N pin connections
// pin1 Sense A : to Gnd
// pin2 Output1 : to MotorA +
// pin3 Output2 : to MotorA -
// pin4 Vs      : to +12V
// pin5 Input1  : to GPA1
// pin6 Enable A: to +5V
// pin7 Input2  : to GPA2
// pin8 Gnd     : to Gnd
// pin9 Vss     : to +5V
//
#include <stdio.h>
#include "NUC1xx.h"
#include "Driver\DrvGPIO.h"
#include "Driver\DrvSYS.h"
#include "Driver\DrvPWM.h"
#include "NUC1xx-LB_002\LCD_Driver.h"
#include "DC_Motor.h"

void InitMotorGPIO() {
    DrvGPIO_Open(E_GPA, 1, E_IO_OUTPUT);
    DrvGPIO_Open(E_GPA, 2, E_IO_OUTPUT);
    DrvGPIO_ClrBit(E_GPA, 1);
    DrvGPIO_ClrBit(E_GPA, 2);
}

void SetMotorSpeed(uint8_t level){
	uint8_t dutyPercent;
  uint32_t CNR, CMR;

	switch (level) {
		case 0: dutyPercent = 0; break;
		case 1: dutyPercent = 25; break;
		case 2: dutyPercent = 50; break;
		case 3: dutyPercent = 75; break;
	}

	CNR = PWMA->CNR2;  // Read current period
	CMR = (CNR + 1) * dutyPercent / 100;

	PWMA->CMR2 = CMR;  // Set new duty
}


void Forward() {
	DrvGPIO_SetBit(E_GPA,1); 
	DrvGPIO_ClrBit(E_GPA,2);
}

void Backward() {
	DrvGPIO_ClrBit(E_GPA,1); 
	DrvGPIO_SetBit(E_GPA,2);
}

void Stop() {
	DrvGPIO_ClrBit(E_GPA,1);
	DrvGPIO_ClrBit(E_GPA,2);
}