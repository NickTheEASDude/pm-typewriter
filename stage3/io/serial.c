#include "kernel/serial.h"
#include "kernel/hw.h"
#include <stdint.h>

void serial_putc(const uint8_t character) {
	while (!(inb(0x3FD) & 0x20));
	if (character == '\n') {
		outb(0x3F8, '\r');
		while (!(inb(0x3FD) & 0x20));
	}
	outb(0x3F8, character);
}

void serial_puts(const char *string) {
	int i = 0;
	while (string[i])
		serial_putc(string[i++]);
}

void serial_puti(unsigned int num) {
	char buf[100];
	buf[99] = 0;
	int point = 98;
	do {
		buf[point--] = (num % 10) + 48;
		num /= 10;
	} while (num != 0);
	serial_puts(buf + point + 1);
}
