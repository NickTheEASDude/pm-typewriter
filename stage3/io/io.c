#include "kernel/io.h"
#include "kernel/serial.h"
#include "kernel/vga.h"
#include <stdint.h>

void kputc(const uint8_t character) {
	vga_putc(character);
	serial_putc(character);
}

void kputs(const char *string) {
	vga_puts(string);
	serial_puts(string);
}

void kputi(unsigned int number) {
	vga_puti(number);
	serial_puti(number);
}
