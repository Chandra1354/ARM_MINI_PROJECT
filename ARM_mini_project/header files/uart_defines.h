//uart_defines.h
//UART0 pin, baud-rate, and register bit definitions.
// Define a constant or macro used by the project.
#define TXD0_PIN_FUNC 0X00000001
// Define a constant or macro used by the project.
#define RXD0_PIN_FUNC 0X00000004
// Define a constant or macro used by the project.
#define BAUD 9600
// Define a constant or macro used by the project.
#define FOSC 12000000
// Define a constant or macro used by the project.
#define CCLK (FOSC*5)
// Define a constant or macro used by the project.
#define PCLK (CCLK/4)
// Define a constant or macro used by the project.
#define DIVISOR (PCLK/(16*BAUD))

//defines for UxLCR sfr
// Define a constant or macro used by the project.
#define _8BIT             3
// Define a constant or macro used by the project.
#define WORD_LEN_SEL_BITS 0
// Define a constant or macro used by the project.
#define DLAB_BIT          7

//defines for UxLSR sfr
// Define a constant or macro used by the project.
#define TEMT_BIT 6
// Define a constant or macro used by the project.
#define DR_BIT  0
