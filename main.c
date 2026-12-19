
#include <xc.h>
#include <string.h>
#include "clcd.h"
#include "cbb.h"
#include "adc.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "ext.h"

#pragma config WDTE = OFF

void init_config(void)
{
    init_adc();
    init_digital_keypad();
    init_clcd();
    init_i2c(100000);
    init_ds1307();
}

void main(void)
{
    init_config();

    const char *gear[] = {"GN","GR","G1", "G2", "G3", "G4"};

    unsigned char speed = 0;
    unsigned int key;

    char event[3] = "GN";
    unsigned char gr = 0;

    unsigned char screen_flag = DASHBOARD_SCREEN;
   unsigned char log_no = 0;
    while (1)
    {
      speed = (read_adc(CHANNEL0) * 99UL) / 1023;

        if (speed > 99)
        {
            speed = 99;
        }

        key = read_digital_keypad(STATE);
   
        if (key == SW1)
        {
            if (gr < 5)
            {
                gr++;
            }

            strcpy(event, gear[gr]);
            log_event(event, speed);
        }
        else if (key == SW2)
        {
            if (gr > 0)
            {
                gr--;
            }

            strcpy(event, gear[gr]);
            log_event(event, speed);
        }
        else if (key == SW3)
        {
            strcpy(event, "C ");
            log_event(event, speed);
        }

        switch (screen_flag)
        {
            case DASHBOARD_SCREEN:
                display_dashboard(event, speed);
                break;
            case VIEW_LOG_SCREEN:

    display_view_log(log_no);

    if (key == SW4)
    {
        log_no++;

        if (log_no >= read_ext_eeprom(0x01))
        {
            log_no = 0;
        }
    }
    else if (key == SW5)
    {
        if (log_no == 0)
        {
            if (read_ext_eeprom(0x01) > 0)
            {
                log_no = read_ext_eeprom(0x01) - 1;
            }
        }
        else
        {
            log_no--;
        }
    }

    break;
            
            

        }
    }
}
