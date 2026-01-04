/*******************************************************************************
Copyright 2020 Anders Gustafsson, anders.gustafsson@pedago.fi
*******************************************************************************/

#ifndef SYSTEM_H
#define SYSTEM_H

#include <xc.h>
#include <stdbool.h>

#define MAIN_RETURN int

#define    FCY    32000000UL    // Instruction cycle frequency, Hz - required for __delayXXX() to work

#define VERSION "0.2"

#define MARK  {LATBbits.LATB8 = 0;LATBbits.LATB8 = 1;LATBbits.LATB8 = 0;}

#endif //SYSTEM_H
