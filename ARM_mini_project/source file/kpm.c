//kpm.c
//4x4 matrix keypad
// Include the required header file for this source file.
#include<LPC21xx.h>
// Include the required header file for this source file.
#include "defines.h"
// Include the required header file for this source file.
#include "types.h"
// Include the required header file for this source file.
#include "delay.h"
// Include the required header file for this source file.
#include "kpm_defines.h"
// Declare a variable or symbol that is defined in another source file.
extern u8 kpmLUT[4][4];
// Function declaration/definition for the project operation.
u32 ColScan(void)
// Start of the block.
{
        // Declare a variable used by this operation.
        u32 status;
        // Assign or update the required variable/register value.
        status=READNIBBLE(IOPIN1,COL0);
        // Return the result to the calling function.
        return ((status<15) ? 0 : 1);
// End of the block.
}

// Function declaration/definition for the project operation.
u32 RowCheck(void)
// Start of the block.
{
        // Declare a variable used by this operation.
        u32 r;
        // Repeat the block using the loop counter.
        for(r=0;r<=3;r++)
        // Start of the block.
        {
                // Execute this project operation.
                WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
                // Check the condition before executing the following block.
                if(ColScan()==0)
                // Start of the block.
                {
                        // Exit the current loop or switch case.
                        break;
                // End of the block.
                }
        // End of the block.
        }
        // Execute this project operation.
        WRITENIBBLE(IOPIN1,ROW0,0);
        // Return the result to the calling function.
        return r;
// End of the block.
}
// Function declaration/definition for the project operation.
u32 ColCheck(void)
// Start of the block.
{
        // Declare a variable used by this operation.
        u32 c;
        // Repeat the block using the loop counter.
        for(c=0;c<=3;c++)
        // Start of the block.
        {
                // Check the condition before executing the following block.
                if(READBIT(IOPIN1,COL0+c)==0)
                        // Exit the current loop or switch case.
                        break;
        // End of the block.
        }
        // Return the result to the calling function.
        return c;
// End of the block.
}

// Function declaration/definition for the project operation.
u8 KeyScan(void)
// Start of the block.
{
         // Declare a variable used by this operation.
         u8 row,col,keyV;
         // Repeat the block while the condition is true.
         while(ColScan());
		 // Provide the required software delay.
		 delay_ms(200);
   // Assign or update the required variable/register value.
   row=RowCheck();
   // Assign or update the required variable/register value.
   col=ColCheck();
   // Repeat the block while the condition is true.
   while(!ColScan());			    
   // Assign or update the required variable/register value.
   keyV=kpmLUT[row][col];
   // Return the result to the calling function.
   return keyV;
// End of the block.
}
// Function declaration/definition for the project operation.
void InitKPM(void)
// Start of the block.
{
        //all rows grounded(output)
        // Configure the GPIO direction.
        IODIR1|=15<<ROW0;
        //all cols high (input)
        //IODIR1 &=~(15<<COL0); //default
// End of the block.
}
// Assign or update the required variable/register value.
u8 kpmLUT[4][4]=
// Start of the block.
{
        // Execute this project operation.
        {'1','2','3','A'},
        // Execute this project operation.
        {'4','5','6','B'},
        // Execute this project operation.
        {'7','8','9','C'},
        // Execute this project operation.
        {'*','0','#','D'}
// Execute this project operation.
};
