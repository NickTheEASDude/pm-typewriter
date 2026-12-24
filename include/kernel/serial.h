#ifndef SERIAL_H
#define SERIAL_H
#include <stdint.h>

void serial_inhibit(void);
void serial_resume(void);
void serial_putc(const uint8_t character);

#endif
