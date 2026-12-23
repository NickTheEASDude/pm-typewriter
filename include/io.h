#ifndef IO_H
#define IO_H
#include <stdint.h>

void kputc(const uint8_t character);
void kputs(const char *string);
void kputi(unsigned int number);

#endif
