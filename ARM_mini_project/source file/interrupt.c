//interrupt.c 
//EINT1 setup and interrupt service routine
// Include the required header file for this source file.
#include <LPC21xx.h>
// Include the required header file for this source file.
#include "interrupt.h"
// Include the required header file for this source file.
#include "rtc.h"
// Include the required header file for this source file.
#include "atm.h"

//The ISR sets this flag; the main program handles the display later.
// Assign or update the required variable/register value.
int interruptFlag=0;

//Configure P0.3 as EINT1 and enable VIC channel 15.
// Function declaration/definition for the project operation.
void Init_interrupt(void)
// Start of the block.
{
    // Configure the microcontroller pin function.
    PINSEL0&=~(3<<6);
    // Configure the microcontroller pin function.
    PINSEL0|=(3<<6);          //P0.3 function = EINT1

    // Assign or update the required variable/register value.
    VICIntSelect&=~(1<<15);    //EINT1 is an IRQ 
    // Assign or update the required variable/register value.
    VICIntEnable=(1<<15);
    // Assign or update the required variable/register value.
    VICVectAddr0=(unsigned)eint1_irq;
    // Assign or update the required variable/register value.
    VICVectCntl0=(1<<5) | 15;

    // Assign or update the required variable/register value.
    EXTMODE|=(1<<1);           // EINT1 is edge sensitive
    // Assign or update the required variable/register value.
    EXTPOLAR&=~(1<<1);         // Falling edge 
    // Assign or update the required variable/register value.
    EXTINT=(1<<1);             // Clear pending EINT1
// End of the block.
}

//Interrupt service routine for the board's EINT1 input.
// Execute this project operation.
void eint1_irq(void) __irq
// Start of the block.
{
     // Execute this project operation.
     menu();
    // Assign or update the required variable/register value.
    EXTINT=(1<<1);             //Clear EINT1 interrupt flag 
    // Assign or update the required variable/register value.
    VICVectAddr=0;               // End of interrupt
// End of the block.
}
