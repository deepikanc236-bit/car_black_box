/* 
 * File:   digital_keypad.h
 * Author: ELCOT
 *
 * Created on 3 December, 2026, 6:49 PM
 */


#ifndef DIGITAL_KEYPAD_H
#define DIGITAL_KEYPAD_H

#define LEVEL_SENSITIVE     0
#define STATE       1

#define KEYPAD_PORT         PORTB
#define ALL_RELEASED        0x3F

#define SW1             0x3E
#define SW2             0x3D
#define SW3             0x3B
#define SW4             0x37
#define SW5             0x2F

void init_digital_keypad(void);
unsigned char read_digital_keypad(unsigned char mode);

#endif

