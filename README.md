# Smart Fan

Final project for the Embedded Systems course at HIT.
A fan mounted on two servos (X/Y) that looks around the room, turns on when someone
is standing in front of it, and sets its speed by the room temperature.
You can also take control from the phone over Bluetooth.

Board: Nuvoton NUC140 (Cortex-M0), NUC1xx-LB_002 learning board. Written in C in Keil uVision.

## How it works

There are two modes, switched by sending `c` over Bluetooth.

**Auto** - the servos sweep left/right in steps of 5 degrees, and move up/down a step
at the end of each sweep. At every step the SR04 measures the distance. If something is
closer than 15 cm the fan stops moving and spins at a speed picked from the TMP36:

- below 25°C - off
- 25-30 - speed 1
- 30-35 - speed 2
- above 35 - speed 3

When the object leaves, the fan turns off and the scan continues.

**Manual** - commands from the phone:
`u` `d` `l` `r` move, `h` back to center, `+` / `-` change speed, `0` stops the fan.

In both modes the board sends mode, speed and temperature back to the phone,
and the LCD shows the angles, temperature, distance and speed.

## Connections

- Servo X - PWM0 (GPA12), Servo Y - PWM1 (GPA13), 50Hz
- DC motor - PWM2 + GPIO for direction
- SR04 - trigger on GPB4, echo on GPB2 (pulse width measured with Timer2 capture)
- TMP36 - ADC
- HC-05 - UART0

## Files

- `Smart_Fan.c` - main loop and the two modes
- `Driver_PWM` - PWM init and servo angle
- `DC_Motor` - motor speed and direction
- `Ultrasonic_SR04` - trigger and echo measurement
- `Temperature_TMP36` - ADC read, average of several samples, conversion to °C
- `Bluetooth_HC05` - UART receive interrupt and sending data back

## Build

Open `Smart_Fan.uvproj` in Keil with the Nuvoton NUC1xx BSP installed
(the `Driver/` and `NUC1xx-LB_002/` libraries come from it), build and flash with Nu-Link.
