/* 
 * File:   adc.h
 * Author: ELCOT
 *
 * Created on 3 December, 2026, 6:48 PM
 */


#ifndef ADC_H
#define ADC_H

#define CHANNEL0  0x00

void init_adc(void);
unsigned short read_adc(unsigned char channel);

#endif

