//lcd.h 
//LCD function declarations.																								   lcd.h
// Include the required header file for this source file.
#include "types.h"
// Execute this project operation.
void WriteLCD(u8 byte);
// Send a command to the LCD.
void CmdLCD(u8 cmd);
// Execute this project operation.
void InitLCD(void);
// Display one character on the LCD.
void CharLCD(u8 asciiVal);
// Display a string on the LCD.
void StrLCD(s8 *);
// Display an unsigned integer on the LCD.
void U32LCD(u32);
// Execute this project operation.
void S32LCD(s32);
// Execute this project operation.
void F32LCD(f32,u8 nDP);
// Execute this project operation.
void BuildCGRAM(const u8 *p,u8 nBytes);
