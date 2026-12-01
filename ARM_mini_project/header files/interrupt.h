//interrupt.h
//External interrupt declarations
// Declare a variable or symbol that is defined in another source file.
extern int interruptFlag;
// Execute this project operation.
void Init_interrupt(void);
// Execute this project operation.
void eint1_irq(void) __irq;
