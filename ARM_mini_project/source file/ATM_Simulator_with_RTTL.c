//ATM_Simulator_with_RTTL.c
//Main function for the ATM project
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include "atm.h"
// Include the required header file for this source file.
#include "delay.h"
// Include the required header file for this source file.
#include "lcd.h"
// Include the required header file for this source file.
#include "lcd_defines.h"
// Include the required header file for this source file.
#include "kpm.h"
// Include the required header file for this source file.
#include "rtc.h"
// Include the required header file for this source file.
#include "uart.h"
// Include the required header file for this source file.
#include "interrupt.h"

// Function declaration/definition for the project operation.
int main()
// Start of the block.
{
    //Initialize all hardware before starting the ATM application.
	// Configure the GPIO direction.
	IODIR0|=(1<<15);
	// Clear the selected GPIO output bit.
	IOCLR0=(1<<15);
    // Execute this project operation.
    InitLCD();
    // Execute this project operation.
    InitKPM();
    // Execute this project operation.
    UART0_Init();
    // Execute this project operation.
    Init_interrupt();
    // Execute this project operation.
    Init_rtc();

    // Transmit the specified string through UART.
    U0_TxStr("\r\nATM SYSTEM STARTED\r\n");
    // Execute this project operation.
    Welcome_ATM();
	//Display_rtc();
  //  delay_ms(1500);

    // Repeat the block while the condition is true.
    while(1)
    // Start of the block.
    {
	 	// Execute this project operation.
	 	Display_rtc();
     	// Provide the required software delay.
     	delay_s(3);
        // Check the condition before executing the following block.
        if(ATM_LOGIN())
		// Start of the block.
		{
            // Execute this project operation.
            ATM_MENU();
		// End of the block.
		}
    // End of the block.
    }
// End of the block.
}
