#ifndef DC_MOTOR_H
#define DC_MOTOR_H

#include <stdio.h>
#include "NUC1xx.h"
#include "Driver/DrvGPIO.h"
#include "Driver/DrvSYS.h"
#include "Driver\DrvPWM.h"
#include "NUC1xx-LB_002/LCD_Driver.h"

void InitMotorGPIO(void);

// Motor control functions
void SetMotorSpeed(unsigned char level);  // motor speed
void Forward(void);   // motor forward
void Backward(void);  // motor backward
void Stop(void);      // stop motor

#endif
