
#include <xc.h>
#include "adc.h"
#define _XTAL_FREQ 20000000

void init_adc(void)
{
    ADCON1 = 0x8E;

    ADCON0 = 0x81;
}

unsigned short read_adc(unsigned char channel)
{
    unsigned short result;

    ADCON0 = (ADCON0 & 0xC7) | (channel << 3);

    __delay_us(20);

    GO = 1;
    while(GO);

    result = ((unsigned short)ADRESH << 8) | ADRESL;

    return result;
}

