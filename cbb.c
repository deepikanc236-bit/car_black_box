
#include <xc.h>
#include "clcd.h"
#include "cbb.h"
#include "adc.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "ext.h"
#include <stdio.h>

void display_time(void)
{
    unsigned char clock_reg[3];

    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);

    clcd_putch(((clock_reg[0] >> 4) & 0x03) + '0', LINE2(0));
    clcd_putch((clock_reg[0] & 0x0F) + '0', LINE2(1));
    clcd_putch(':', LINE2(2));

    clcd_putch(((clock_reg[1] >> 4) & 0x07) + '0', LINE2(3));
    clcd_putch((clock_reg[1] & 0x0F) + '0', LINE2(4));
    clcd_putch(':', LINE2(5));

    clcd_putch(((clock_reg[2] >> 4) & 0x07) + '0', LINE2(6));
    clcd_putch((clock_reg[2] & 0x0F) + '0', LINE2(7));
}
void display_dashboard(const char *event, unsigned char speed)
{
    clcd_print("TIME  EV  SP", LINE1(0));

    display_time();

    clcd_print(event, LINE2(10));

    clcd_putch((speed / 10) + '0', LINE2(14));
    clcd_putch((speed % 10) + '0', LINE2(15));
}
void display_view_log(unsigned char log_no)
{
    unsigned char hour, minute, second, speed;
    unsigned char count;
    char event[3];
    char buffer[17];

    count = read_ext_eeprom(0x01);

    if (count == 0)
    {
        clcd_print("NO LOGS         ", LINE1(0));
        clcd_print("                ", LINE2(0));
        return;
    }

    if (log_no >= count)
        log_no = 0;

    read_log(log_no, event, &hour, &minute, &second, &speed);

    sprintf(buffer, "LOG NO : %02u     ", log_no);
    clcd_print(buffer, LINE1(0));

    sprintf(buffer, "%c%c %02X:%02X:%02X",
            event[0], event[1], hour, minute, second);

    clcd_print(buffer, LINE2(0));

    clcd_putch((speed / 10) + '0', LINE2(14));
    clcd_putch((speed % 10) + '0', LINE2(15));
}