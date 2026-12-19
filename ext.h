/* 
 * File:   ext.h
 * Author: ELCOT
 *
 * Created on 7 December, 2026, 1:47 PM
 */

#ifndef EXT_EEPROM_H
#define EXT_EEPROM_H

#define EEPROM_SLAVE_WRITE  0xA0
#define EEPROM_SLAVE_READ   0xA1

void write_ext_eeprom(unsigned char address, unsigned char data);
unsigned char read_ext_eeprom(unsigned char address);
void log_event(const char *event, unsigned char speed);
void read_log(unsigned char log_number,
              unsigned char *event,
              unsigned char *hour,
              unsigned char *minute,
              unsigned char *second,
              unsigned char *speed);

#endif