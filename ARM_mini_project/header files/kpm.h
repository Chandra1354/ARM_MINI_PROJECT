//kpm.h 
//Keypad function declarations.
// Include the required header file for this source file.
#include "types.h"
// Declare a variable used by this operation.
u32 ColScan(void);
// Declare a variable used by this operation.
u32 RowCheck(void);
// Declare a variable used by this operation.
u32 ColCheck(void);
// Read a key from the matrix keypad.
u32 KeyScan(void);
// Execute this project operation.
void InitKPM(void);
