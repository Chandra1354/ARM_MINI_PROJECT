//uart.c
//UART0 serial communication driver
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include "types.h"
// Include the required header file for this source file.
#include "uart_defines.h"

//Configure UART0 for 9600 baud, 8 data bits, no parity and 1 stop bit.
// Function declaration/definition for the project operation.
void UART0_Init(void)
// Start of the block.
{
    // Configure the microcontroller pin function.
    PINSEL0&=~((3<<0) | (3<<2));
    // Configure the microcontroller pin function.
    PINSEL0|=TXD0_PIN_FUNC | RXD0_PIN_FUNC;

    // Assign or update the required variable/register value.
    U0LCR=(1<<DLAB_BIT) | (_8BIT<<WORD_LEN_SEL_BITS);
    // Assign or update the required variable/register value.
    U0DLL=DIVISOR & 0xFF;
    // Assign or update the required variable/register value.
    U0DLM=(DIVISOR>>8) & 0xFF;
    // Assign or update the required variable/register value.
    U0LCR&=~(1<<DLAB_BIT);     //Disable latch access
// End of the block.
}

//Transmit one character.
// Function declaration/definition for the project operation.
void UART0_Tx(u8 data)
// Start of the block.
{
    // Repeat the block while the condition is true.
    while((U0LSR & (1<<5))==0);  //Wait until transmit register is empty
    // Assign or update the required variable/register value.
    U0THR = data;
// End of the block.
}

//Receive one character.
// Function declaration/definition for the project operation.
u8 UART0_Rx(void)
// Start of the block.
{
    // Repeat the block while the condition is true.
    while((U0LSR & (1<<DR_BIT))==0);
    // Return the result to the calling function.
    return U0RBR;
// End of the block.
}

//Transmit a null-terminated string.
// Function declaration/definition for the project operation.
void U0_TxStr(s8 *str)
// Start of the block.
{
    // Repeat the block while the condition is true.
    while(*str)
        // Transmit one character through UART.
        UART0_Tx((u8)*str++);
// End of the block.
}

//Transmit an unsigned 32-bit number without using printf.
// Function declaration/definition for the project operation.
void U0_TxU32(u32 number)
// Start of the block.
{
    // Declare a variable used by this operation.
    u8 digits[10];
    // Assign or update the required variable/register value.
    int i = 0;

    // Check the condition before executing the following block.
    if(number==0)
    // Start of the block.
    {
        // Transmit one character through UART.
        UART0_Tx('0');
        // Return to the calling function.
        return;
    // End of the block.
    }

    // Repeat the block while the condition is true.
    while(number>0 && i<10)
    // Start of the block.
    {
        // Assign or update the required variable/register value.
        digits[i] = (u8)((number % 10)+'0');
        // Assign or update the required variable/register value.
        number = number/10;
        // Execute this project operation.
        i++;
    // End of the block.
    }

    // Repeat the block while the condition is true.
    while(i > 0)
    // Start of the block.
    {
        // Execute this project operation.
        i--;
        // Transmit one character through UART.
        UART0_Tx(digits[i]);
    // End of the block.
    }
// End of the block.
}

//Keep the old function name available for existing project files.
// Function declaration/definition for the project operation.
void U0_TxNum(u32 number)
// Start of the block.
{
    // Transmit the unsigned integer through UART.
    U0_TxU32(number);
// End of the block.
}

//Transmit a signed 32-bit number.
// Function declaration/definition for the project operation.
void U0_TxS32(s32 number)
// Start of the block.
{
    // Check the condition before executing the following block.
    if(number<0)
    // Start of the block.
    {
        // Transmit one character through UART.
        UART0_Tx('-');
        // Assign or update the required variable/register value.
        number = -number;
    // End of the block.
    }
    // Transmit the unsigned integer through UART.
    U0_TxU32((u32)number);
// End of the block.
}

//Transmit a floating-point value with the requested decimal places.
// Function declaration/definition for the project operation.
void U0_TxF32(f32 number, u8 decimalPlaces)
// Start of the block.
{
    // Declare a variable used by this operation.
    u32 whole;
    // Declare a variable used by this operation.
    u32 i;

    // Check the condition before executing the following block.
    if(number<0.0)
    // Start of the block.
    {
        // Transmit one character through UART.
        UART0_Tx('-');
        // Assign or update the required variable/register value.
        number = -number;
    // End of the block.
    }

    // Assign or update the required variable/register value.
    whole=(u32)number;
    // Transmit the unsigned integer through UART.
    U0_TxU32(whole);
    // Transmit one character through UART.
    UART0_Tx('.');

    // Repeat the block using the loop counter.
    for(i=0;i<decimalPlaces;i++)
    // Start of the block.
    {
        // Assign or update the required variable/register value.
        number=(number - whole)*10;
        // Assign or update the required variable/register value.
        whole=(u32)number;
        // Transmit one character through UART.
        UART0_Tx((u8)(whole+'0'));
    // End of the block.
    }
// End of the block.
}

//Receive a line of text. Characters are echoed to the terminal.
// Execute this project operation.
s8 *U0_RxStr(void)
// Start of the block.
{
    // Execute this project operation.
    static s8 receiveBuffer[100];
    // Assign or update the required variable/register value.
    int i = 0;
    // Declare a variable used by this operation.
    u8 ch;

    // Repeat the block while the condition is true.
    while(i<99)
    // Start of the block.
    {
        // Receive one character from UART.
        ch=UART0_Rx();

        // Check the condition before executing the following block.
        if(ch=='\r' || ch=='\n')
		// Start of the block.
		{
            // Exit the current loop or switch case.
            break;
		// End of the block.
		}
        // Assign or update the required variable/register value.
        receiveBuffer[i++]=(s8)ch;
        // Transmit one character through UART.
        UART0_Tx(ch);
    // End of the block.
    }

    // Assign or update the required variable/register value.
    receiveBuffer[i] = '\0';
    // Transmit the specified string through UART.
    U0_TxStr("\r\n");
    // Return the result to the calling function.
    return receiveBuffer;
// End of the block.
}
