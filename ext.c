#include <xc.h>
#include "i2c.h"
#include "ext.h"
#include "ds1307.h"

#define NEXT_INDEX_ADDR  0x00
#define LOG_COUNT_ADDR   0x01
#define LOG_START_ADDR   0x02
#define RECORD_SIZE      6
#define MAX_LOGS         10

#define _XTAL_FREQ 20000000

void write_ext_eeprom(unsigned char address, unsigned char data)
{
    i2c_start();

    i2c_write(EEPROM_SLAVE_WRITE);
    i2c_write(address);
    i2c_write(data);

    i2c_stop();

    __delay_ms(10);
}

unsigned char read_ext_eeprom(unsigned char address)
{
    unsigned char data;

    i2c_start();

    i2c_write(EEPROM_SLAVE_WRITE);
    i2c_write(address);

    i2c_start();

    i2c_write(EEPROM_SLAVE_READ);

    data = i2c_read(1);

    i2c_stop();

    return data;
}
void log_event(const char *event, unsigned char speed)
{
    unsigned char index;
    unsigned char count;
    unsigned char address;

    index = read_ext_eeprom(NEXT_INDEX_ADDR);
    count = read_ext_eeprom(LOG_COUNT_ADDR);

    if (index >= MAX_LOGS || count > MAX_LOGS)
    {
        index = 0;
        count = 0;
    }

    address = LOG_START_ADDR + (index * RECORD_SIZE);

    write_ext_eeprom(address, event[0]);
    write_ext_eeprom(address + 1, event[1] ? event[1] : ' ');

    write_ext_eeprom(address + 2, read_ds1307(HOUR_ADDR));
    write_ext_eeprom(address + 3, read_ds1307(MIN_ADDR));
    write_ext_eeprom(address + 4, read_ds1307(SEC_ADDR));

    write_ext_eeprom(address + 5, speed);

    index++;

    if (index >= MAX_LOGS)
        index = 0;

    if (count < MAX_LOGS)
        count++;

    write_ext_eeprom(NEXT_INDEX_ADDR, index);
    write_ext_eeprom(LOG_COUNT_ADDR, count);
}
void read_log(unsigned char log_number,
              unsigned char *event,
              unsigned char *hour,
              unsigned char *minute,
              unsigned char *second,
              unsigned char *speed)
{
    unsigned char index;
    unsigned char count;
    unsigned char address;

    index = read_ext_eeprom(NEXT_INDEX_ADDR);
    count = read_ext_eeprom(LOG_COUNT_ADDR);

    if (log_number >= count)
    {
        return;
    }

    if (count < MAX_LOGS)
    {
        address = LOG_START_ADDR + (log_number * RECORD_SIZE);
    }
    else
    {
        address = LOG_START_ADDR +
                  (((index + log_number) % MAX_LOGS) * RECORD_SIZE);
    }

    event[0] = read_ext_eeprom(address);
    event[1] = read_ext_eeprom(address + 1);
    event[2] = '\0';

    *hour   = read_ext_eeprom(address + 2);
    *minute = read_ext_eeprom(address + 3);
    *second = read_ext_eeprom(address + 4);
    *speed  = read_ext_eeprom(address + 5);
}