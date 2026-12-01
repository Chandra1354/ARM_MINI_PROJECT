//defines.h
//Common bit manipulation macros.
// Define a constant or macro used by the project.
#define SETBIT(WORD,BITPOS) WORD|=1<<BITPOS
// Define a constant or macro used by the project.
#define CLRBIT(WORD,BITPOS) WORD&=~(1<<BITPOS)
// Define a constant or macro used by the project.
#define CPLBIT(WORD,BITPOS) WORD^=1<<BITPOS
// Define a constant or macro used by the project.
#define WRITEBIT(WORD,BITPOS,BIT) WORD=((WORD&~(1<<BITPOS))|(BIT<<BITPOS))
// Define a constant or macro used by the project.
#define READBIT(WORD,BITPOS) ((WORD>>BITPOS)&1)
// Define a constant or macro used by the project.
#define READWRITEBIT(WORD,DBIT,SBIT) WORD=((WORD&~(1<<DBIT))|(((WORD>>SBIT)&1)<<DBIT))
// Define the following multi-line macro without changing its original implementation.
#define READWRITEBIT2(DWORD,DBIT,SWORD,SBIT) DWORD=((DWORD&~(1<<DBIT))|\
                                                                 (((WORD>>SBIT)&1)<<DBIT))
// Define a constant or macro used by the project.
#define WRITENIBBLE(WORD,STARTBIT,VAL) WORD=((WORD&~(15<<STARTBIT))|(VAL<<STARTBIT))
// Define a constant or macro used by the project.
#define READNIBBLE(WORD,STARTBIT) ((WORD>>STARTBIT)&15)
// Define a constant or macro used by the project.
#define WRITEBYTE(WORD,STARTBIT,VAL) WORD=((WORD&~(255<<STARTBIT))|(VAL<<STARTBIT))
// Define a constant or macro used by the project.
#define READBYTE(WORD,STARTBIT) ((WORD>>STARTBIT)&255)
