
#include <xc.h>
#include "digital_keypad.h"

void init_digital_keypad(void) {
    TRISB = TRISB | 0x3F; 
}
unsigned char read_digital_keypad(unsigned char mode) {
    static unsigned char once = 1;
    unsigned char raw_keys = KEYPAD_PORT & 0x3F;

    if (mode == STATE) {
        if (raw_keys != ALL_RELEASED && once) {
            once = 0;
            return raw_keys;
        } else if (raw_keys == ALL_RELEASED) {
            once = 1;
        }
    } else if (mode == LEVEL_SENSITIVE) {
        return raw_keys;
    }
    
    return ALL_RELEASED;
}