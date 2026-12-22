//
// Smart Fan - main file
// NUC140 (Cortex-M0), NUC1xx-LB_002 board
//
// A fan mounted on two servos (X/Y). In auto mode it scans the room and
// turns on when the SR04 sees someone closer than 15 cm, speed set by the
// TMP36 temperature. In manual mode it is controlled from the phone over
// Bluetooth (HC-05). Send 'c' to switch between the modes.
//
// Servo X - PWM0 (GPA12), Servo Y - PWM1 (GPA13), 50Hz
// DC motor - PWM2, SR04 - GPB4 trig / GPB2 echo, TMP36 - ADC, HC-05 - UART0
//

#include <stdio.h>
#include <string.h>
#include "NUC1xx.h"
#include "Driver\DrvSYS.h"
#include "Driver\DrvGPIO.h"
#include "Driver\DrvUART.h"
#include "NUC1xx-LB_002\LCD_Driver.h"
#include "NUC1xx-LB_002\ScanKey.h"
#include "Driver_PWM.h"
#include "Ultrasonic_SR04.h"
#include "Bluetooth_HC05.h"
#include "Temperature_TMP36.h"
#include "DC_Motor.h"

// Global definitions
// X3109 - 2-axis camera stand
#define MIN_X_ANGLE 55
#define MAX_X_ANGLE 120
#define MIN_Y_ANGLE 80
#define MAX_Y_ANGLE 100
#define	START_ANGLE 90
#define X_AXIS 0
#define Y_AXIS 1
#define DC_PWM 2
#define STEP 5

// Global variables
volatile uint8_t sys_state; // 2 - manual, 1 - auto
volatile uint32_t x_angle, y_angle, distance = 100;
uint8_t dutyPercent = 0;    // duty cycle for DC motor
int fanSpeed;
float temperature;
char TEXT0[16]; // x,y angles
char TEXT1[16]; // temperature
char TEXT2[16]; // fan speed
char TEXT3[16]; // distance


// send data to app
void sendData() {
	int len;
	if(sys_state == 1)
		sprintf(ACK, "Mode: Auto ,Speed: %d ,Temp: %.1f", fanSpeed, temperature);
	else sprintf(ACK, "Mode: Manual ,Speed: %d ,Temp: %.1f", fanSpeed, temperature);
	len = strlen(ACK);
	ACK[len] = 0x0D;       // '\r'
	ACK[len + 1] = 0x0A;   // '\n'
	ACK[len + 2] = '\0';   // Null terminator
	DrvUART_Write(UART_PORT0,ACK,40);
}

// change fan speed according to temperature
void setFanSpeed(int level) {
	// change fan's speed only if the range of the temperature changed.
	if(level != fanSpeed) {
		fanSpeed = level;
		Backward();
		SetMotorSpeed(level);
	}
}

// checks temperature and then change the fan's rotation speed
void updateFanByTemperature() {
	temperature = TMP36_ReadAverageCelsius();
	sprintf(TEXT1, "Temperature: %f", temperature);
	print_lcd(1, TEXT1);
	
	sprintf(TEXT3,"F.S: %d  S.M = A", fanSpeed);
	print_lcd(3, TEXT3);
	
	if (temperature < 25) setFanSpeed(0);
	else if (temperature < 30) setFanSpeed(1);
	else if (temperature < 35) setFanSpeed(2);
	else setFanSpeed(3);
}

// calculates the distance of an object in front of the SR04 sensor
uint32_t get_distance(){
	SR04_Trigger();     	// Trigger Ultrasound Sensor for 10us   		
	DrvSYS_Delay(40000); 	// Wait 40ms for Echo to trigger interrupt
	
	// get SR04 diatance
	if(SR04A_Echo_Flag == TRUE) {
		SR04A_Echo_Flag = FALSE;			
		distance = SR04A_Echo_Width * (340/2) / 10000;
		//memset(TEXT3, 0, sizeof(TEXT3));
		sprintf(TEXT3,"Distance: %d", distance);
		print_lcd(2, TEXT3);
	}
	DrvSYS_Delay(10000);           // 10ms from Echo to next Trigger
	return distance;
}

// check if there is an object in front of the SR04 sensor
void object_detection(){
	while(get_distance() < 15)
		updateFanByTemperature();
	fanSpeed = 0; // if there is no object, turn off fan
	SetMotorSpeed(0);
}

// prints servo's angles on the screen
void lcd_display(){
	memset(TEXT0, 0, sizeof(TEXT1));
	sprintf(TEXT0,"X , Y: %d %d ", x_angle, y_angle);
	print_lcd(0, TEXT0);
}

// change servo's angels automaticlly - scan mode
void autoMovement() {
	static int dirX = 1;
	static int dirY = 1;

	PWM_Servo(X_AXIS, x_angle);
	PWM_Servo(Y_AXIS, y_angle);
	sendData();
	object_detection();
	x_angle += (STEP * dirX);
	if (x_angle >= MAX_X_ANGLE || x_angle <= MIN_X_ANGLE) {
			dirX *= -1;
			y_angle += (STEP * dirY);
			if (y_angle == MAX_Y_ANGLE || y_angle == MIN_Y_ANGLE) 
				dirY *= -1;
	}
}

// move fan's position via bluetooth
void manualMovement() {
	sendData();
	if (TEXT[0] == 'u') // up
		y_angle -= STEP;
	else if (TEXT[0] == 'd') // down
		y_angle += STEP;
	else if (TEXT[0] == 'l') // left
		x_angle -= STEP;
	else if (TEXT[0] == 'r') // right
		x_angle += STEP;
	else if (TEXT[0] == 'h') { // reset
		x_angle = START_ANGLE;
		y_angle = START_ANGLE;
	}
	else if (TEXT[0] == '+') { // increase fan speed
		fanSpeed++;
		if(fanSpeed > 3)
			fanSpeed = 3;
	}
	else if (TEXT[0] == '-') { // decrease fan speed
		fanSpeed--;
		if(fanSpeed < 0)
			fanSpeed = 0;
	}
	else if (TEXT[0] == '0') // zero - off
		fanSpeed = 0;
	
	memset(TEXT, 0, sizeof(TEXT));  // Clear buffer only once
	Backward();
	SetMotorSpeed(fanSpeed);
	sprintf(TEXT3,"F.S: %d  S.M = M", fanSpeed);
	print_lcd(3, TEXT3);
	// boundries check
	if      (x_angle < MIN_X_ANGLE) x_angle = MIN_X_ANGLE;
	else if (x_angle > MAX_X_ANGLE) x_angle = MAX_X_ANGLE;
	if      (y_angle < MIN_Y_ANGLE) y_angle = MIN_Y_ANGLE;
	else if (y_angle > MAX_Y_ANGLE) y_angle = MAX_Y_ANGLE;
	
	// movment apply
	PWM_Servo(X_AXIS, x_angle);
	PWM_Servo(Y_AXIS, y_angle);
}

int32_t main (void)
{
	UNLOCKREG();
	SYSCLK->PWRCON.XTL12M_EN=1;
	DrvSYS_Delay(5000);					// Waiting for 12M Xtal stalble
	SYSCLK->CLKSEL0.HCLK_S=0;
	LOCKREG();

	Initial_panel();
	clr_all_panel();

	OpenKeyPad();
	InitPWM(X_AXIS);		// initialize PWM for Horizontal Axis
	InitPWM(Y_AXIS);   	// initialize PWM for Vertical Axis
	InitPWM(DC_PWM);		// initialize PWM for DC Motor
	Init_TMR2();    		// initialize Timer2 Capture
	Init_HC05();				// initillize Bluttoth module
	TMP36_Init();				// initillize Temerature sensor
	InitMotorGPIO();		// initillize Motor
	
	x_angle = START_ANGLE;
	y_angle = START_ANGLE;
	sys_state = 1; // manual
	fanSpeed = 1;
	
	while(1) {
		if (TEXT[0] == 'c') {
			if (sys_state == 2) { // in manual mode
				sys_state = 1;
				fanSpeed = 0;
			}
			else sys_state = 2; // switch to auto mode
			memset(TEXT, 0, sizeof(TEXT));  // Clear buffer only once
		}
		switch(sys_state) {
			case 1: 
							autoMovement(); 
							break;
			case 2: 
							manualMovement(); 
							break;
			default:
							break; 	
		}
		
		lcd_display();
		DrvSYS_Delay(100000);
	}
}
