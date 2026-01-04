//
// This is just to help us debug timer-critical parts. Wiggle a4 n times
//
#include <xc.h>
//
void trigger(char n)
{
    while(n--)
    {
        LATBbits.LATB4 = 1;
        LATBbits.LATB4 = 0;    
    }
    Nop();
    Nop();
}