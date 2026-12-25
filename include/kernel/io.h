#ifndef IO_H
#define IO_H
#include "sys/device.h"
#include <stdint.h>
#include <stddef.h>

void kputc(const uint8_t character, device_t device);
void kputs(const char *string, device_t device);
void kputi(uint32_t number, device_t device);
__attribute__((format(printf, 2, 3))) int kprintf(device_t device, const char *restrict format, ...);

int kgetc(device_t device);
int kgetln(char *const buf, const size_t size, device_t input, device_t output);

void ksetCursor(const char direction);

#endif
