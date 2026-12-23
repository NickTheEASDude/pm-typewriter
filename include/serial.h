#ifndef SERIAL_H
#define SERIAL_H
#include "memory.h"
#include <stdint.h>

void serial_inhibit(void);
void serial_resume(void);
void serial_putc(const uint8_t character);
void serial_puts(const char *string);
void serial_puti(unsigned int num);

#endif
