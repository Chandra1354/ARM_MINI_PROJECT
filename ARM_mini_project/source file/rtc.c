//rtc.c
//RTC setup, date/time editing and LCD display
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include "kpm.h"
// Include the required header file for this source file.
#include "lcd.h"
// Include the required header file for this source file.
#include "lcd_defines.h"
// Include the required header file for this source file.
#include "delay.h"
// Include the required header file for this source file.
#include "rtc.h"
// Include the required header file for this source file.
#include "atm.h"
// Include the required header file for this source file.
#include "types.h"

//Read RTC values into variables when a separate copy is required.
// Declare a variable used by this operation.
int rhour, rmin, rsec, rdom, rmonth, ryear;

//Start the RTC. The project uses the RTC clock-source setting.
// Function declaration/definition for the project operation.
void Init_rtc(void)
// Start of the block.
{
    // Configure or control the RTC clock.
    CCR = 0x02;                    //Stop and reset RTC counters
    // Configure or control the RTC clock.
    CCR = 0x11;                    //Enable RTC and select clock source 
// End of the block.
}

// Function declaration/definition for the project operation.
void getTime_rtc(void)
// Start of the block.
{
    // Assign or update the required variable/register value.
    rhour = HOUR;
    // Assign or update the required variable/register value.
    rmin = MIN;
    // Assign or update the required variable/register value.
    rsec = SEC;
// End of the block.
}

// Function declaration/definition for the project operation.
void getDate_rtc(void)
// Start of the block.
{
    // Assign or update the required variable/register value.
    rdom = DOM;
    // Assign or update the required variable/register value.
    rmonth = MONTH;
    // Assign or update the required variable/register value.
    ryear = YEAR;
// End of the block.
}

//Read exactly two digits from the keypad. B removes the previous digit.
// Function declaration/definition for the project operation.
int ReadTwoDigits(char *message)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;
    // Assign or update the required variable/register value.
    int value = 0;
    // Assign or update the required variable/register value.
    int count = 0;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);
    // Display a string on the LCD.
    StrLCD((s8 *)message);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);

    // Repeat the block while the condition is true.
    while(count<2)
    // Start of the block.
    {
        // Read a key from the matrix keypad.
        key=KeyScan();

        // Check the condition before executing the following block.
        if(key>='0' && key<='9')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value=(value*10)+(key-'0');
            // Display one character on the LCD.
            CharLCD(key);
            // Execute this project operation.
            count++;
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key=='B' && count>0)
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value=value/10;
            // Execute this project operation.
            count--;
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
    // Return the result to the calling function.
    return value;
// End of the block.
}

//Read exactly four digits for the year.
// Function declaration/definition for the project operation.
int ReadFourDigits(char *message)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 key;
    // Assign or update the required variable/register value.
    int value = 0;
    // Assign or update the required variable/register value.
    int count = 0;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);
    // Display a string on the LCD.
    StrLCD((s8 *)message);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);

    // Repeat the block while the condition is true.
    while(count<4)
    // Start of the block.
    {
        // Read a key from the matrix keypad.
        key=KeyScan();

        // Check the condition before executing the following block.
        if(key>='0' && key<='9')
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value=(value*10)+(key-'0');
            // Display one character on the LCD.
            CharLCD(key);
            // Execute this project operation.
            count++;
        // End of the block.
        }
        // Check the next condition when the previous condition was false.
        else if(key=='B' && count>0)
        // Start of the block.
        {
            // Assign or update the required variable/register value.
            value=value/10;
            // Execute this project operation.
            count--;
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
    // Return the result to the calling function.
    return value;
// End of the block.
}

//Update hour, minute and second after checking their ranges.
// Function declaration/definition for the project operation.
void SetTime_rtc(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    int h,m,s;

    // Assign or update the required variable/register value.
    h=ReadTwoDigits("Enter Hours:");
    // Check the condition before executing the following block.
    if(h>23)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Hours");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    m=ReadTwoDigits("Enter Minutes:");
    // Check the condition before executing the following block.
    if(m>59)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Minutes");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    s=ReadTwoDigits("Enter Seconds:");
    // Check the condition before executing the following block.
    if(s>59)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Seconds");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Configure or control the RTC clock.
    CCR = 0x00;                    //Stop RTC before changing registers
    // Write the selected value into the RTC register.
    HOUR = h;
    // Write the selected value into the RTC register.
    MIN = m;
    // Write the selected value into the RTC register.
    SEC = s;
    // Configure or control the RTC clock.
    CCR = 0x11;                    //Restart RTC with the selected clock source

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Time Updated");
    // Provide the required software delay.
    delay_ms(500);
	// Execute this project operation.
	rtc_edit();
// End of the block.
}

//Update day, month and year after checking their basic ranges.
// Function declaration/definition for the project operation.
void SetDate_rtc(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    int date,month,year;

    // Assign or update the required variable/register value.
    date=ReadTwoDigits("Enter Date:");
    // Check the condition before executing the following block.
    if(date<1 || date>31)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Date");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    month=ReadTwoDigits("Enter Month:");
    // Check the condition before executing the following block.
    if(month<1 || month>12)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Month");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    year=ReadFourDigits("Enter Year:");
    // Check the condition before executing the following block.
    if(year<2000 || year>2099)
    // Start of the block.
    {
        // Send a command to the LCD.
        CmdLCD(0x01);
        // Display a string on the LCD.
        StrLCD("Invalid Year");
        // Provide the required software delay.
        delay_ms(1500);
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Configure or control the RTC clock.
    CCR = 0x00;                    //Stop RTC before changing registers
    // Write the selected value into the RTC register.
    DOM = date;
    // Write the selected value into the RTC register.
    MONTH = month;
    // Write the selected value into the RTC register.
    YEAR = year;
    // Configure or control the RTC clock.
    CCR = 0x11;                    //Restart RTC with the selected clock source

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Display a string on the LCD.
    StrLCD("Date Updated");
    // Provide the required software delay.
    delay_ms(500);
	// Execute this project operation.
	ATM_LOGIN();
// End of the block.
}

//Display RTC time on LCD line 1 and date on LCD line 2.
// Function declaration/definition for the project operation.
void Display_rtc(void)
// Start of the block.
{
    // Declare a variable used by this operation.
    int h,m,s,d,mon,y;

    // Assign or update the required variable/register value.
    h = HOUR;
    // Assign or update the required variable/register value.
    m = MIN;
    // Assign or update the required variable/register value.
    s = SEC;
    // Assign or update the required variable/register value.
    d = DOM;
    // Assign or update the required variable/register value.
    mon = MONTH;
    // Assign or update the required variable/register value.
    y = YEAR;

    // Send a command to the LCD.
    CmdLCD(0x01);
    // Send a command to the LCD.
    CmdLCD(GOTO_LINE1_POS0);

    // Display one character on the LCD.
    CharLCD((h / 10) + '0');
    // Display one character on the LCD.
    CharLCD((h % 10) + '0');
    // Display one character on the LCD.
    CharLCD(':');
    // Display one character on the LCD.
    CharLCD((m / 10) + '0');
    // Display one character on the LCD.
    CharLCD((m % 10) + '0');
    // Display one character on the LCD.
    CharLCD(':');
    // Display one character on the LCD.
    CharLCD((s / 10) + '0');
    // Display one character on the LCD.
    CharLCD((s % 10) + '0');

    // Send a command to the LCD.
    CmdLCD(GOTO_LINE2_POS0);
    // Display one character on the LCD.
    CharLCD((d / 10) + '0');
    // Display one character on the LCD.
    CharLCD((d % 10) + '0');
    // Display one character on the LCD.
    CharLCD('/');
    // Display one character on the LCD.
    CharLCD((mon / 10) + '0');
    // Display one character on the LCD.
    CharLCD((mon % 10) + '0');
    // Display one character on the LCD.
    CharLCD('/');
    // Display one character on the LCD.
    CharLCD((y / 1000) + '0');
    // Display one character on the LCD.
    CharLCD(((y / 100) % 10) + '0');
    // Display one character on the LCD.
    CharLCD(((y / 10) % 10) + '0');
    // Display one character on the LCD.
    CharLCD((y % 10) + '0');
// End of the block.
}
