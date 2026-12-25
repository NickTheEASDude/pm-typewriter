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
