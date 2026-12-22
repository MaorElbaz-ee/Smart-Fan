#ifndef SMPL_UART0_HC05_H
#define SMPL_UART0_HC05_H

#include <stdint.h>

// ----------------------
// External Variables
// ----------------------
extern char TEXT[16], ACK[40];
extern volatile uint8_t comRbuf[2];
extern volatile uint8_t comRbytes;

// ----------------------
// Function Prototypes
// ----------------------
void UART_INT_HANDLE(void);
void Init_HC05(void);

#endif // SMPL_UART0_HC05_H
