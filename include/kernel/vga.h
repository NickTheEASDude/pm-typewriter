#ifndef VGA_H
#define VGA_H
#include "kernel/ringbuf.h"
#include <stdint.h>

void vga_cursUp(void);
void vga_cursDown(void);
void vga_cursLeft(void);
void vga_cursRight(void);

void vga_inhibit(intrbuf_t *buf);
void vga_resume(intrbuf_t *buf);

void vga_putc(const uint8_t character);
void vga_puts(const char *string);
void vga_puti(unsigned int num);

#endif
