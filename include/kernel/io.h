#ifndef IO_H
#define IO_H
#include "sys/device.h"
#include <stdint.h>
#include <stddef.h>

void kputc(const uint8_t character, device_t device);
void kputs(const char *string, device_t device);
void kputi(unsigned int number, device_t device);

int kgetc(device_t device);
int kgetln(char *const buf, const size_t size, device_t input, device_t output);

void ksetCursor(const char direction);

#endif
