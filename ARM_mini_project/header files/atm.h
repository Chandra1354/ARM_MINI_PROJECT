//atm.h
// RTC interrupt flag set by ISR 
// Include the required header file for this source file.
#include "types.h"
// Declare a variable or symbol that is defined in another source file.
extern int interruptFlag;
// Function declarations 
// Declare a variable used by this operation.
int ATM_LOGIN(void);
// Execute this project operation.
void ATM_MENU(void);
// Execute this project operation.
void Balance_enquiry(void);
// Execute this project operation.
void withdraw(void);
// Execute this project operation.
void deposit(void);
// Execute this project operation.
void atm_history(void);
// Execute this project operation.
void Change_PIN(void);
// Execute this project operation.
void Welcome_ATM(void);
// Execute this project operation.
void Init_rtc(void);
// Execute this project operation.
void Display_rtc(void);
// Execute this project operation.
void menu(void);
// Execute this project operation.
void rtc_edit(void);
// Execute this project operation.
void time_edit(void);
// Execute this project operation.
void date_edit(void);

// Execute this project operation.
void UART_TwoDigits(u32 value);

