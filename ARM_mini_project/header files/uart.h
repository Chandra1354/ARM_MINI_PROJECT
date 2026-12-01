//uart.h 
//UART0 function declarations 
// Include the required header file for this source file.
#include "types.h"

// Execute this project operation.
void UART0_Init(void);
// Transmit one character through UART.
void UART0_Tx(u8 data);
// Receive one character from UART.
u8 UART0_Rx(void);

// Transmit the specified string through UART.
void U0_TxStr(s8 *str);
// Execute this project operation.
void U0_TxNum(u32 number);
// Transmit the unsigned integer through UART.
void U0_TxU32(u32 number);
// Execute this project operation.
void U0_TxS32(s32 number);
// Execute this project operation.
void U0_TxF32(f32 number, u8 decimalPlaces);
// Execute this project operation.
s8 *U0_RxStr(void);
