ARM MINI PROJECT

Project Name:
ATM Simulator with Real-Time Transaction Logging

Description:
This project is an ATM system developed using ARM7 microcontroller.

The project is used to perform basic ATM operations like:
- Login
- Check balance
- Deposit
- Withdraw
- Change PIN
- Transaction history
- Date and time display
- Date and time editing
- UART transaction logging

Hardware Used:
- ARM7 LPC2148
- LCD
- Keypad
- UART
- RTC
- Push buttons

Software Used:
- Keil
- Flash Magic
- Embedded C

Files:
- main.c - Main program
- atm.c - ATM operations
- atm.h - ATM function declarations
- uart.c - UART functions
- uart.h - UART declarations
- Other files - Used for LCD, keypad, RTC and required functions

RTC:
RTC is used to maintain the date and time.
The date and time can be edited using the keypad.

UART:
UART is used to display transaction details with date and time.

Example:
ACC:1001 LOGIN SUCCESS
ACC:1001 BALANCE Rs.25000
ACC:1001 WITHDRAW Rs.5000

Block Diagram:

4x4 Matrix Keypad
        |
        v
     LPC2148 <---- RTC
        |
   +----+----+----------+
   |         |          |
   v         v          v
  LCD      Buzzer     MAX232
                         |
                         v
                         PC
                    (UART Logging)

Switch ---> EINT ---> LPC2148

How to Run:
1. Open the project in Keil.
2. Build the project.
3. Create the HEX file.
4. Connect the ARM7 board.
5. Download the HEX file using Flash Magic.
6. Open the serial terminal if UART output is required.

Project Result:
The ATM system performs the required ATM operations and displays transaction details with date and time.