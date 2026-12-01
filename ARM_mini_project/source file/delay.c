//delay.c 
// Include the required header file for this source file.
#include "delay.h"

//Software delay routines.
 // Function declaration/definition for the project operation.
 void delay_us(unsigned int dlyUS)
// Start of the block.
{
// Assign or update the required variable/register value.
dlyUS*=12;
// Repeat the block while the condition is true.
while(dlyUS--);
// End of the block.
}
// Function declaration/definition for the project operation.
void delay_ms(unsigned int dlyMS)
// Start of the block.
{
// Assign or update the required variable/register value.
dlyMS*=12000;
// Repeat the block while the condition is true.
while(dlyMS--);
// End of the block.
}
// Function declaration/definition for the project operation.
void delay_s(unsigned int dlyS)
// Start of the block.
{
// Assign or update the required variable/register value.
dlyS*=12000000;
// Repeat the block while the condition is true.
while(dlyS--);
// End of the block.
}
