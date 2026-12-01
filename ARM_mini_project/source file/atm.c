//atm.c
//ATM application and UART transaction logging 
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include <string.h>
// Include the required header file for this source file.
#include "atm.h"
// Include the required header file for this source file.
#include "types.h"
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

// Define a constant or macro used by the project.
#define ACCOUNT_NO "1001"
// Define a constant or macro used by the project.
#define MAX_ATTEMPTS 3
// Define a constant or macro used by the project.
#define BUZZER_PIN 15
// Define a constant or macro used by the project.
#define MAX_TRANSACTION 8

//Demo account details stored in RAM. 
// Assign or update the required variable/register value.
char ACCOUNT_PIN[5] = "1234";
// Assign or update the required variable/register value.
int balance = 100000;

/* Keep the latest eight ATM transactions in RAM. */
// Execute this project operation.
struct HISTORY
// Start of the block.
{
    // Declare a variable used by this operation.
    int date, month, year;
    // Declare a variable used by this operation.
    int hour, minute, second;
    // Declare a variable used by this operation.
    char type[12];
    // Declare a variable used by this operation.
    u32 amount;
    // Declare a variable used by this operation.
    u32 balance;
// Execute this project operation.
};

// Execute this project operation.
struct HISTORY history[MAX_TRANSACTION];
// Assign or update the required variable/register value.
int history_count = 0;

// Function declaration/definition for the project operation.
void save_history(char *type, u32 amount)
// Start of the block.
{
    // Declare a variable used by this operation.
    int i;

    // Check the condition before executing the following block.
    if(history_count < MAX_TRANSACTION)
    // Start of the block.
    {
        // Assign or update the required variable/register value.
        i = history_count;
        // Execute this project operation.
        history_count++;
    // End of the block.
    }
    // Execute this block when the previous conditions are false.
    else
    // Start of the block.
    {
        // Repeat the block using the loop counter.
        for(i=0; i<MAX_TRANSACTION-1; i++)
            // Assign or update the required variable/register value.
            history[i] = history[i+1];
        // Assign or update the required variable/register value.
        i = MAX_TRANSACTION-1;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    history[i].date = DOM;
    // Assign or update the required variable/register value.
    history[i].month = MONTH;
    // Assign or update the required variable/register value.
    history[i].year = YEAR;
    // Assign or update the required variable/register value.
    history[i].hour = HOUR;
    // Assign or update the required variable/register value.
    history[i].minute = MIN;
    // Assign or update the required variable/register value.
    history[i].second = SEC;
    // Copy the text into the destination string.
    strcpy(history[i].type, type);
    // Assign or update the required variable/register value.
    history[i].amount = amount;
    // Assign or update the required variable/register value.
    history[i].balance = (u32)balance;
// End of the block.
}

// Function declaration/definition for the project operation.
void atm_history(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    int i;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("TRANSACTION HISTORY");
    // Provide the required software delay.
    delay_ms(1000);

    // Check the condition before executing the following block.
    if(history_count == 0)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("NO HISTORY");
        // Transmit the specified string through UART.
        U0_TxStr("\r\nNO TRANSACTION HISTORY\r\n");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Transmit the specified string through UART.
    U0_TxStr("\r\n----- HISTORY -----\r\n");
    // Repeat the block using the loop counter.
    for(i=0; i<history_count; i++)
    // Start of the block.
    {
        // Transmit the specified string through UART.
        U0_TxStr("ACC:");
        // Transmit the specified string through UART.
        U0_TxStr(ACCOUNT_NO);
        // Transmit the specified string through UART.
        U0_TxStr(" ");
        // Execute this project operation.
        UART_TwoDigits(history[i].date);
        // Transmit one character through UART.
        UART0_Tx('/');
        // Execute this project operation.
        UART_TwoDigits(history[i].month);
        // Transmit one character through UART.
        UART0_Tx('/');
        // Transmit the unsigned integer through UART.
        U0_TxU32((u32)history[i].year);
        // Transmit the specified string through UART.
        U0_TxStr(" ");
        // Execute this project operation.
        UART_TwoDigits(history[i].hour);
        // Transmit one character through UART.
        UART0_Tx(':');
        // Execute this project operation.
        UART_TwoDigits(history[i].minute);
        // Transmit one character through UART.
        UART0_Tx(':');
        // Execute this project operation.
        UART_TwoDigits(history[i].second);
        // Transmit the specified string through UART.
        U0_TxStr(" ");
        // Transmit the specified string through UART.
        U0_TxStr(history[i].type);
        // Transmit the specified string through UART.
        U0_TxStr(" Rs.");
        // Transmit the unsigned integer through UART.
        U0_TxU32(history[i].amount);
        // Transmit the specified string through UART.
        U0_TxStr(" BALANCE Rs.");
        // Transmit the unsigned integer through UART.
        U0_TxU32(history[i].balance);
        // Transmit the specified string through UART.
        U0_TxStr("\r\n");
    // End of the block.
    }
    // Transmit the specified string through UART.
    U0_TxStr("--------------------\r\n");
    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("HISTORY SENT UART");
    // Provide the required software delay.
    delay_ms(1500);
// End of the block.
}


//Send a two-digit number through UART.
// Function declaration/definition for the project operation.
void UART_TwoDigits(u32 value)
// Start of the block.
{
    // Transmit one character through UART.
    UART0_Tx((value/10)+'0');
    // Transmit one character through UART.
    UART0_Tx((value%10)+'0');
// End of the block.
}

//Send the current RTC date and time in DD/MM/YYYY HH:MM:SS format.
// Function declaration/definition for the project operation.
void UART_DateTime(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u32 d,m,y,h,min,sec;

    // Assign or update the required variable/register value.
    d = DOM;
    // Assign or update the required variable/register value.
    m = MONTH;
    // Assign or update the required variable/register value.
    y = YEAR;
    // Assign or update the required variable/register value.
    h = HOUR;
    // Assign or update the required variable/register value.
    min = MIN;
    // Assign or update the required variable/register value.
    sec = SEC;

    // Execute this project operation.
    UART_TwoDigits(d);
    // Transmit one character through UART.
    UART0_Tx('/');
    // Execute this project operation.
    UART_TwoDigits(m);
    // Transmit one character through UART.
    UART0_Tx('/');
    // Transmit the unsigned integer through UART.
    U0_TxU32(y);
    // Transmit the specified string through UART.
    U0_TxStr(" ");
    // Execute this project operation.
    UART_TwoDigits(h);
    // Transmit one character through UART.
    UART0_Tx(':');
    // Execute this project operation.
    UART_TwoDigits(min);
    // Transmit one character through UART.
    UART0_Tx(':');
    // Execute this project operation.
    UART_TwoDigits(sec);
// End of the block.
}

//Print one common transaction-log prefix with account and timestamp.
// Function declaration/definition for the project operation.
void UART_LogStart(void)
// Start of the block.
{
    // Transmit the specified string through UART.
    U0_TxStr("ACC:");
    // Transmit the specified string through UART.
    U0_TxStr(ACCOUNT_NO);
    // Transmit the specified string through UART.
    U0_TxStr(" ");
    // Execute this project operation.
    UART_DateTime();
    // Transmit the specified string through UART.
    U0_TxStr(" ");
// End of the block.
}

//Display the welcome message and print it on the serial terminal. 
// Function declaration/definition for the project operation.
void Welcome_ATM(void)
// Start of the block.
{
    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);
    // Display a string on the LCD.
    StrLCD("....WELCOME....");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display a string on the LCD.
    StrLCD("..ATM SIMULATOR..");

    // Transmit the specified string through UART.
    U0_TxStr("\r\nATM SIMULATOR\r\n");
    // Transmit the specified string through UART.
    U0_TxStr("-------------------------\r\n");
    // Provide the required software delay.
    delay_ms(1500);
// End of the block.
}

//Show the RTC edit menu after the external interrupt flag is detected. 
// Function declaration/definition for the project operation.
void menu(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("1.RTC EDIT");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display a string on the LCD.
    StrLCD("2.EXIT");

    // Read a key from the matrix keypad.
    key=KeyScan();
    // Check the condition before executing the following block.
    if(key=='1')
	// Start of the block.
	{
        // Execute this project operation.
        rtc_edit();
	// End of the block.
	}
	// Check the next condition when the previous condition was false.
	else if(key=='2')
	// Start of the block.
	{
	  	// Execute this project operation.
	  	Display_rtc();
		// Provide the required software delay.
		delay_ms(1000);
		// Execute this project operation.
		ATM_LOGIN();
	// End of the block.
	}

    // Assign or update the required variable/register value.
    interruptFlag=0;
// End of the block.
}

// Select time edit or date edit.
// Function declaration/definition for the project operation.
void rtc_edit(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("1.TIME EDIT");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display a string on the LCD.
    StrLCD("2.DATE EDIT 3.EX");

    // Read a key from the matrix keypad.
    key=KeyScan();
    // Check the condition before executing the following block.
    if(key=='1')
	// Start of the block.
	{
        //SetTime_rtc();
		// Execute this project operation.
		time_edit();
	// End of the block.
	}
    // Check the next condition when the previous condition was false.
    else if(key=='2')
	// Start of the block.
	{
        //SetDate_rtc();
		// Execute this project operation.
		date_edit();
	// End of the block.
	}
	// Check the next condition when the previous condition was false.
	else if(key=='3')
	// Start of the block.
	{
        // Execute this project operation.
        menu();
	// End of the block.
	}
	// Execute this block when the previous conditions are false.
	else
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("INVALID OPTION");
        // Provide the required software delay.
        delay_ms(1000);
		// Execute this project operation.
		rtc_edit();
    // End of the block.
    }
// End of the block.
}
//Edit the time
// Function declaration/definition for the project operation.
void time_edit(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;
    // Declare a variable used by this operation.
    int value;

    // Repeat the block while the condition is true.
    while(1)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("1.HOUR 2.MIN");
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE2_POS0);
        // Display a string on the LCD.
        StrLCD("3.SEC 4.EX");

        // Read a key from the matrix keypad.
        key = KeyScan();
        // Provide the required software delay.
        delay_ms(200);

        // Check the condition before executing the following block.
        if(key == '1')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadTwoDigits("Enter Hour:");
            // Check the condition before executing the following block.
            if(value <= 23)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                HOUR = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Hour Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Hour");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '2')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadTwoDigits("Enter Minute:");
            // Check the condition before executing the following block.
            if(value <= 59)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                MIN = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Minute Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Minute");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '3')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadTwoDigits("Enter Second:");
            // Check the condition before executing the following block.
            if(value <= 59)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                SEC = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Second Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Second");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '4')
        // Start of the block.
        {
			// Execute this project operation.
			rtc_edit();
            //return;
        // End of the block.
        }
        // Execute this block when the previous conditions are false.
        else
        // Start of the block.
        {
            // Send a command to the LCD.
            CmdLCD(0x01);
            // Display a string on the LCD.
            StrLCD("INVALID OPTION");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
    // End of the block.
    }
// End of the block.
}
//Edit the date
// Function declaration/definition for the project operation.
void date_edit(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;
    // Declare a variable used by this operation.
    int value;

    // Repeat the block while the condition is true.
    while(1)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("1.DATE 2.MONTH");
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE2_POS0);
        // Display a string on the LCD.
        StrLCD("3.YEAR 4.EX");

        // Read a key from the matrix keypad.
        key = KeyScan();

        // Check the condition before executing the following block.
        if(key == '1')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadTwoDigits("Enter Date:");
            // Check the condition before executing the following block.
            if(value >= 1 && value <= 31)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                DOM = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Date Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Date");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '2')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadTwoDigits("Enter Month:");
            // Check the condition before executing the following block.
            if(value >= 1 && value <= 12)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                MONTH = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Month Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Month");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '3')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value = ReadFourDigits("Enter Year:");
            // Check the condition before executing the following block.
            if(value >= 2000 && value <= 2099)
            // Start of the block.
            {
                // Configure or control the RTC clock.
                CCR = 0x00;
                // Write the selected value into the RTC register.
                YEAR = value;
                // Configure or control the RTC clock.
                CCR = 0x11;
                // Display a string on the LCD.
                StrLCD("Year Updated");
            // End of the block.
            }
            // Execute this block when the previous conditions are false.
            else
                // Display a string on the LCD.
                StrLCD("Invalid Year");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key == '4')
        // Start of the block.
        {
            // Return to the calling function.
            return;
        // End of the block.
        }
        // Execute this block when the previous conditions are false.
        else
        // Start of the block.
        {
            // Send a command to the LCD.
            CmdLCD(0x01);
            // Display a string on the LCD.
            StrLCD("INVALID OPTION");
            // Provide the required software delay.
            delay_ms(1000);
        // End of the block.
        }
    // End of the block.
    }
// End of the block.
}

//Read account number and PIN. Return 1 for success and 0 for failure.
// Function declaration/definition for the project operation.
int ATM_LOGIN(void)
// Start of the block.
{
    // Assign or update the required variable/register value.
    int attempts = 0;
    // Declare a variable used by this operation.
    int i;
    // Declare a variable used by this operation.
    u8 key;
    // Declare a variable used by this operation.
    char account[5];
    // Declare a variable used by this operation.
    char pin[5];

    // Repeat the block while the condition is true.
    while(attempts<MAX_ATTEMPTS)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE1_POS0);
        // Display a string on the LCD.
        StrLCD("Enter Account:");
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE2_POS0);

        // Assign or update the required variable/register value.
        i = 0;
        // Repeat the block while the condition is true.
        while(i<4)
        // Start of the block.
        {
            // Read a key from the matrix keypad.
            key=KeyScan();
            // Check the condition before executing the following block.
            if(key>='0' && key<='9')
            // Start of the block.
            {
                // Assign or update the required variable/register value.
                account[i] = key;
                // Display one character on the LCD.
                CharLCD(key);
                // Execute this project operation.
                i++;
            // End of the block.
            }
            // Check the next condition when the previous condition was false.
            else if(key=='B' && i>0)
            // Start of the block.
            {
                // Execute this project operation.
                i--;
                // Send a command to the LCD.
                CmdLCD(0x10);
                // Display one character on the LCD.
                CharLCD(' ');
                // Send a command to the LCD.
                CmdLCD(0x10);
            // End of the block.
            }
        // End of the block.
        }
        // Assign or update the required variable/register value.
        account[4] = '\0';

        // Send a command to the LCD.
        CmdLCD(0x01);
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE1_POS0);
        // Display a string on the LCD.
        StrLCD("ENTER PIN:");
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE2_POS0);

        // Assign or update the required variable/register value.
        i = 0;
        // Repeat the block while the condition is true.
        while(i<4)
        // Start of the block.
        {
            // Read a key from the matrix keypad.
            key=KeyScan();
            // Check the condition before executing the following block.
            if(key>='0' && key<='9')
            // Start of the block.
            {
                // Assign or update the required variable/register value.
                pin[i]=key;
                // Display one character on the LCD.
                CharLCD('*');
                // Execute this project operation.
                i++;
            // End of the block.
            }
            // Check the next condition when the previous condition was false.
            else if(key=='B' && i>0)
            // Start of the block.
            {
                // Execute this project operation.
                i--;
                // Send a command to the LCD.
                CmdLCD(0x10);
                // Display one character on the LCD.
                CharLCD(' ');
                // Send a command to the LCD.
                CmdLCD(0x10);
            // End of the block.
            }
        // End of the block.
        }
        // Assign or update the required variable/register value.
        pin[4] = '\0';

        // Check the condition before executing the following block.
        if (strcmp(account,ACCOUNT_NO)==0 && strcmp(pin, ACCOUNT_PIN)==0)
        // Start of the block.
        {
            // Send a command to the LCD.
            CmdLCD(0x01);
            // Display a string on the LCD.
            StrLCD("Login Success");

            // Start a UART transaction log entry with account and date/time.
            UART_LogStart();
            // Transmit the specified string through UART.
            U0_TxStr("LOGIN SUCCESS\r\n");

            // Provide the required software delay.
            delay_ms(1500);
            // Return the result to the calling function.
            return 1;
        // End of the block.
        }

        // Execute this project operation.
        attempts++;
        // Start a UART transaction log entry with account and date/time.
        UART_LogStart();
        // Transmit the specified string through UART.
        U0_TxStr("LOGIN FAILED\r\n");

		//Buzzer ON for failed login, Buzzer pin is @p0.15
		// Set the selected GPIO output bit.
		IOSET0=(1<<BUZZER_PIN);
		// Provide the required software delay.
		delay_ms(500);
		// Clear the selected GPIO output bit.
		IOCLR0= (1<<BUZZER_PIN);

        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Login");
        // Provide the required software delay.
        delay_ms(1500);

        // Check the condition before executing the following block.
        if(attempts>=MAX_ATTEMPTS)
        // Start of the block.
        {
			//Buzzer ON
			// Set the selected GPIO output bit.
			IOSET0=(1<<BUZZER_PIN);
			// Provide the required software delay.
			delay_ms(1000);
			//IOCLR0= (1<<BUZZER_PIN);
            // Send a command to the LCD.
            CmdLCD(0x01);
            // Display a string on the LCD.
            StrLCD("ATM LOCKED");
            // Send a command to the LCD.
            CmdLCD(GOTO_LINE2_POS0);
            // Display a string on the LCD.
            StrLCD("TRY AFTER 24 HRS");
			// Clear the selected GPIO output bit.
			IOCLR0= (1<<BUZZER_PIN);
            // Start a UART transaction log entry with account and date/time.
            UART_LogStart();
            // Transmit the specified string through UART.
            U0_TxStr("ACCOUNT LOCKED\r\n");
            // Provide the required software delay.
            delay_ms(3000);
            // Return the result to the calling function.
            return 0;
        // End of the block.
        }

        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Try Again");
        // Provide the required software delay.
        delay_ms(1000);
    // End of the block.
    }
    // Return the result to the calling function.
    return 0;
// End of the block.
}

//Display the current balance
// Function declaration/definition for the project operation.
void Balance_enquiry(void)
// Start of the block.
{
    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);
    // Display a string on the LCD.
    StrLCD("Balance:");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display an unsigned integer on the LCD.
    U32LCD((u32)balance);

    // Start a UART transaction log entry with account and date/time.
    UART_LogStart();
    // Transmit the specified string through UART.
    U0_TxStr("BALANCE Rs.");
    // Transmit the unsigned integer through UART.
    U0_TxU32((u32)balance);
    // Transmit the specified string through UART.
    U0_TxStr("\r\n");

    // Execute this project operation.
    save_history("BALANCE", (u32)balance);
    // Provide the required software delay.
    delay_ms(2500);
// End of the block.
}

//Get an amount from the keypad. # confirms, D cancels and B deletes.
// Function declaration/definition for the project operation.
u32 ReadAmount(void)
// Start of the block.
{
    // Assign or update the required variable/register value.
    u32 amount = 0;
    // Declare a variable used by this operation.
    u8 key;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);
    // Display a string on the LCD.
    StrLCD("Enter Amount:");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);

    // Repeat the block while the condition is true.
    while(1)
    // Start of the block.
    {
        // Read a key from the matrix keypad.
        key=KeyScan();

        // Check the condition before executing the following block.
        if(key>='0' && key<='9')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            amount=(amount*10)+(key-'0');
            // Send a command to the LCD.
            CmdLCD(GOTO_LINE2_POS0);
            // Display a string on the LCD.
            StrLCD("                ");
            // Send a command to the LCD.
            CmdLCD(GOTO_LINE2_POS0);
            // Display an unsigned integer on the LCD.
            U32LCD(amount);
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key=='#')
		// Start of the block.
		{
            // Return the result to the calling function.
            return amount;
		// End of the block.
		}
        // Check the next condition when the previous condition was false.
        else if(key=='D')
		// Start of the block.
		{
            // Return the result to the calling function.
            return 0;
		// End of the block.
		}
        // Check the next condition when the previous condition was false.
        else if(key=='B' && amount>0)
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            amount=amount/10;
            // Send a command to the LCD.
            CmdLCD(GOTO_LINE2_POS0);
            // Display a string on the LCD.
            StrLCD("                ");
            // Send a command to the LCD.
            CmdLCD(GOTO_LINE2_POS0);
            // Display an unsigned integer on the LCD.
            U32LCD(amount);
        // End of the block.
        }
    // End of the block.
    }
// End of the block.
}

//Withdraw money only when the entered amount is valid. 
// Function declaration/definition for the project operation.
void withdraw(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u32 amount;

    // Assign or update the required variable/register value.
    amount=ReadAmount();

    // Check the condition before executing the following block.
    if(amount==0)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Cancelled/Invalid");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Check the condition before executing the following block.
    if((amount>(u32)balance)||(amount%100!=0))
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Insufficient Amt");
        // Start a UART transaction log entry with account and date/time.
        UART_LogStart();
        // Transmit the specified string through UART.
        U0_TxStr("WITHDRAW FAILED AMOUNT Rs.");
        // Transmit the unsigned integer through UART.
        U0_TxU32(amount);
        // Transmit the specified string through UART.
        U0_TxStr("\r\n");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    balance=balance-amount;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Withdraw Success");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display an unsigned integer on the LCD.
    U32LCD(amount);

    // Start a UART transaction log entry with account and date/time.
    UART_LogStart();
    // Transmit the specified string through UART.
    U0_TxStr("WITHDRAW Rs.");
    // Transmit the unsigned integer through UART.
    U0_TxU32(amount);
    // Transmit the specified string through UART.
    U0_TxStr(" BALANCE Rs.");
    // Transmit the unsigned integer through UART.
    U0_TxU32((u32)balance);
    // Transmit the specified string through UART.
    U0_TxStr("\r\n");

    // Execute this project operation.
    save_history("WITHDRAW", amount);
    // Provide the required software delay.
    delay_ms(1500);
// End of the block.
}

//Add the entered amount to the account balance.
// Function declaration/definition for the project operation.
void deposit(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u32 amount;

    // Assign or update the required variable/register value.
    amount = ReadAmount();

    // Check the condition before executing the following block.
    if((amount==0)||(amount%100!=0))
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Deposit Cancelled");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    balance=balance+amount;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Deposit Success");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display an unsigned integer on the LCD.
    U32LCD(amount);

    // Start a UART transaction log entry with account and date/time.
    UART_LogStart();
    // Transmit the specified string through UART.
    U0_TxStr("DEPOSIT Rs.");
    // Transmit the unsigned integer through UART.
    U0_TxU32(amount);
    // Transmit the specified string through UART.
    U0_TxStr(" BALANCE Rs.");
    // Transmit the unsigned integer through UART.
    U0_TxU32((u32)balance);
    // Transmit the specified string through UART.
    U0_TxStr("\r\n");

    // Execute this project operation.
    save_history("DEPOSIT", amount);
    // Provide the required software delay.
    delay_ms(1500);
// End of the block.
}
//Change the PIN after entering and confirming the new four-digit PIN.
// Function declaration/definition for the project operation.
void Change_PIN(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    char newpin[5];
    // Declare a variable used by this operation.
    char confirmPin[5];
    // Declare a variable used by this operation.
    u8 key;
    // Declare a variable used by this operation.
    int i;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Enter New PIN:");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);

    // Assign or update the required variable/register value.
    i=0;
    // Repeat the block while the condition is true.
    while(i<4)
    // Start of the block.
    {
        // Read a key from the matrix keypad.
        key=KeyScan();
        // Check the condition before executing the following block.
        if(key>='0' && key<='9')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            newpin[i]=key;
            // Display one character on the LCD.
            CharLCD('*');
            // Execute this project operation.
            i++;
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key=='B' && i>0)
        // Start of the block.
        {
            // Execute this project operation.
            i--;
            // Send a command to the LCD.
            CmdLCD(0x10);
            // Display one character on the LCD.
            CharLCD(' ');
            // Send a command to the LCD.
            CmdLCD(0x10);
        // End of the block.
        }
    // End of the block.
    }
    // Assign or update the required variable/register value.
    newpin[4] = '\0';

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Confirm PIN:");
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);

    // Assign or update the required variable/register value.
    i = 0;
    // Repeat the block while the condition is true.
    while(i<4)
    // Start of the block.
    {
        // Read a key from the matrix keypad.
        key=KeyScan();
        // Check the condition before executing the following block.
        if(key>='0' && key<='9')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            confirmPin[i]=key;
            // Display one character on the LCD.
            CharLCD('*');
            // Execute this project operation.
            i++;
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key=='B' && i>0)
        // Start of the block.
        {
            // Execute this project operation.
            i--;
            // Send a command to the LCD.
            CmdLCD(0x10);
            // Display one character on the LCD.
            CharLCD(' ');
            // Send a command to the LCD.
            CmdLCD(0x10);
        // End of the block.
        }
    // End of the block.
    }
    // Assign or update the required variable/register value.
    confirmPin[4]='\0';

    // Check the condition before executing the following block.
    if(strcmp(newpin,confirmPin)==0)
    // Start of the block.
    {
        // Copy the text into the destination string.
        strcpy(ACCOUNT_PIN, newpin);
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("PIN Changed");

        // Start a UART transaction log entry with account and date/time.
        UART_LogStart();
        // Transmit the specified string through UART.
        U0_TxStr("PIN CHANGE SUCCESS\r\n");
    // End of the block.
    }
    // Execute this block when the previous conditions are false.
    else
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("PIN Mismatch");

        // Start a UART transaction log entry with account and date/time.
        UART_LogStart();
        // Transmit the specified string through UART.
        U0_TxStr("PIN CHANGE FAILED\r\n");
    // End of the block.
    }
    // Provide the required software delay.
    delay_ms(1500);
// End of the block.
}

//Main ATM menu.
// Function declaration/definition for the project operation.
void ATM_MENU(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;

    // Repeat the block while the condition is true.
    while(1)
    // Start of the block.
    {
	    // Send a command to the LCD.
	    CmdLCD(0x01);
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE1_POS0);
        // Display a string on the LCD.
        StrLCD("1.BAL 2.W/D 3.DP");
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE2_POS0);
        // Display a string on the LCD.
        StrLCD("4.H 5.CP 6.EXT");

        // Read a key from the matrix keypad.
        key = KeyScan();

        // Select an operation based on the keypad/input value.
        switch (key)
        // Start of the block.
        {
            // Handle this particular input option.
            case '1':
                // Execute this project operation.
                Balance_enquiry();
                // Exit the current loop or switch case.
                break;
            // Handle this particular input option.
            case '2':
                // Execute this project operation.
                withdraw();
                // Exit the current loop or switch case.
                break;
            // Handle this particular input option.
            case '3':
                // Execute this project operation.
                deposit();
                // Exit the current loop or switch case.
                break;
            // Handle this particular input option.
            case '4':
                // Execute this project operation.
                atm_history();
                // Exit the current loop or switch case.
                break;
            // Handle this particular input option.
            case '5':
                // Execute this project operation.
                Change_PIN();
                // Exit the current loop or switch case.
                break;
            // Handle this particular input option.
            case '6':
				// Start a UART transaction log entry with account and date/time.
				UART_LogStart();
			    // Transmit the specified string through UART.
			    U0_TxStr("LOGOUT\r\n");
			    // Transmit the specified string through UART.
			    U0_TxStr("\r\nTHANK YOU\r\n");
				// Send a command to the LCD.
				CmdLCD(0x01);
				// Send a command to the LCD.
				CmdLCD(GOTO_LINE1_POS0);
        		// Display a string on the LCD.
        		StrLCD("...THANK YOU...");
				// Send a command to the LCD.
				CmdLCD(GOTO_LINE2_POS0);
				// Display a string on the LCD.
				StrLCD("..VISIT AGAIN..");
				// Provide the required software delay.
				delay_ms(1500);
                // Execute this project operation.
                Welcome_ATM();
                // Return to the calling function.
                return;
            // Handle any input option that is not listed above.
            default:
                // Send a command to the LCD.
                CmdLCD(0x01);
                // Display a string on the LCD.
                StrLCD("INVALID OPTION");
                // Provide the required software delay.
                delay_ms(1000);
                // Exit the current loop or switch case.
                break;
        // End of the block.
        }
    // End of the block.
    }
// End of the block.
}
