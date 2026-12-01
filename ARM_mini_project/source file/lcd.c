//lcd.c
//LCD routines for commands, characters, strings, and numbers.
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include "lcd_defines.h"
// Include the required header file for this source file.
#include "defines.h"
// Include the required header file for this source file.
#include "lcd_connection_pins.h"
// Include the required header file for this source file.
#include "types.h"
// Include the required header file for this source file.
#include "delay.h"
// Function declaration/definition for the project operation.
void WriteLCD(u8 byte)
// Start of the block.
{
        //select write operation
        // Clear the selected GPIO output bit.
        IOCLR0=1<<LCD_RW;
        //place any byte on data pins d0 to d7
        // Execute this project operation.
        WRITEBYTE(IOPIN0,LCD_DATA,byte);
        //provide high to low pulse for latching
        // Set the selected GPIO output bit.
        IOSET0=1<<LCD_EN;
        // Provide the required software delay.
        delay_us(1);
        // Clear the selected GPIO output bit.
        IOCLR0=1<<LCD_EN;
        // Provide the required software delay.
        delay_ms(2);
// End of the block.
}
// Function declaration/definition for the project operation.
void CmdLCD(u8 cmd)
// Start of the block.
{
        //select cmd register
        // Clear the selected GPIO output bit.
        IOCLR0=1<<LCD_RS;
        //write any cmd to lcd
        // Execute this project operation.
        WriteLCD(cmd);
// End of the block.
}
// Function declaration/definition for the project operation.
void InitLCD(void)
// Start of the block.
{
        //cfg lcd connection gpio output pins
        //WRITEBYTE(IODIR0,LCD_DATA,0xFF);
        //SETBIT(IODIR0,LCD_RS);
        //SETBIT(IODIR0,LCD_RW);
        //SETBIT(IODIR0,LCD_EN);
        // Configure the GPIO direction.
        IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
                // Execute this project operation.
                (1<<LCD_RW)|(1<<LCD_EN);
        //power on delay
        // Provide the required software delay.
        delay_ms(15);
        // Send a command to the LCD.
        CmdLCD(0x30);
        // Provide the required software delay.
        delay_ms(4);
        // Provide the required software delay.
        delay_us(100);
        // Send a command to the LCD.
        CmdLCD(0x30);
        // Provide the required software delay.
        delay_us(100);
        // Send a command to the LCD.
        CmdLCD(0x30);
        // Send a command to the LCD.
        CmdLCD(MODE_8BIT_2LINE);
        // Send a command to the LCD.
        CmdLCD(DSP_ON_CUR_OFF);
        // Send a command to the LCD.
        CmdLCD(CLR_LCD);
// End of the block.
}
// Function declaration/definition for the project operation.
void CharLCD(u8 asciiVal)
// Start of the block.
{
        //select data register
        // Set the selected GPIO output bit.
        IOSET0=1<<LCD_RS;
        //write to ddram via data register
        // Execute this project operation.
        WriteLCD(asciiVal);
// End of the block.
}
// Function declaration/definition for the project operation.
void StrLCD(s8 *s)
// Start of the block.
{
        // Repeat the block while the condition is true.
        while(*s)
		// Start of the block.
		{
                // Display one character on the LCD.
                CharLCD(*s++);
		// End of the block.
		}
// End of the block.
}
// Function declaration/definition for the project operation.
void U32LCD(u32 n)
// Start of the block.
{
        // Assign or update the required variable/register value.
        s32 i=0;        u8 a[10];
        // Check the condition before executing the following block.
        if(n==0)
        // Start of the block.
        {
                // Display one character on the LCD.
                CharLCD('0');
        // End of the block.
        }
        // Execute this block when the previous conditions are false.
        else
        // Start of the block.
        {
                // Repeat the block while the condition is true.
                while(n>0)
                // Start of the block.
                {
                        // Assign or update the required variable/register value.
                        a[i++]=(n%10)+48;
                        // Assign or update the required variable/register value.
                        n/=10;
                // End of the block.
                }
                // Repeat the block using the loop counter.
                for(--i;i>=0;i--)
                // Start of the block.
                {
                        // Display one character on the LCD.
                        CharLCD(a[i]);
                // End of the block.
                }
        // End of the block.
        }
// End of the block.
}
// Function declaration/definition for the project operation.
void S32LCD(s32 n)
// Start of the block.
{
        // Check the condition before executing the following block.
        if(n<0)
        // Start of the block.
        {
                // Display one character on the LCD.
                CharLCD('-');
                // Assign or update the required variable/register value.
                n=-n;
        // End of the block.
        }
        // Display an unsigned integer on the LCD.
        U32LCD(n);
// End of the block.
}
// Function declaration/definition for the project operation.
void F32LCD(f32 fn,u8 nDP)
// Start of the block.
{
         // Declare a variable used by this operation.
         u32 n,i;
         // Check the condition before executing the following block.
         if(fn<0.0)
         // Start of the block.
         {
                 // Display one character on the LCD.
                 CharLCD('-');
                 // Assign or update the required variable/register value.
                 fn=-fn;
         // End of the block.
         }
         // Assign or update the required variable/register value.
         n=fn;
         // Display an unsigned integer on the LCD.
         U32LCD(n);
         // Display one character on the LCD.
         CharLCD('.');
         // Repeat the block using the loop counter.
         for(i=0;i<nDP;i++)
         // Start of the block.
         {
                // Assign or update the required variable/register value.
                fn=(fn-n) * 10;
                // Assign or update the required variable/register value.
                n=fn;
                // Display one character on the LCD.
                CharLCD(n+48);
         // End of the block.
         }
// End of the block.
}
// Function declaration/definition for the project operation.
void BuildCGRAM(u8 *p,u8 nBytes)
// Start of the block.
{
        // Declare a variable used by this operation.
        u32 i;
        // Send a command to the LCD.
        CmdLCD(GOTO_CGRAM_START);
        // Clear the selected GPIO output bit.
        IOCLR0=1<<LCD_RW;
        // Set the selected GPIO output bit.
        IOSET0=1<<LCD_RS;
        // Repeat the block using the loop counter.
        for(i=0;i<nBytes;i++)
        // Start of the block.
        {
                //write to cgram via  data reg
                // Execute this project operation.
                WriteLCD(p[i]);
        // End of the block.
        }
        //return back ddram
        // Send a command to the LCD.
        CmdLCD(GOTO_LINE1_POS0);
// End of the block.
}
       