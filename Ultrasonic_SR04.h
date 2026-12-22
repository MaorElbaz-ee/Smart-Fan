#ifndef ULTRASONIC_SR04_H
#define ULTRASONIC_SR04_H

#include <stdint.h>
#include "NUC1xx.h"

// GPIO pin macros
#define _SR04A_ECHO       (GPB_2)
#define _SR04A_TRIG       (GPB_4)
#define	_SR04A_TRIG_Low	 (GPB_4=0)
#define	_SR04A_TRIG_High (GPB_4=1)

// External global variables
extern volatile uint32_t SR04A_Echo_Width;
extern volatile uint32_t SR04A_Echo_Flag;

// Function declarations
void Init_GPIO_SR04(void);
void Init_TMR2(void);
void TMR2_IRQHandler(void);
void SR04_Trigger(void);

#endif // ULTRASONIC_SR04_H
