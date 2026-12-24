#include "kernel/io.h"
#include "kernel/serial.h"
#include "kernel/vga.h"
#include "sys/device.h"
#include <stdint.h>

void kputc(const uint8_t character, device_t device) {
	switch (device) {
	case DEVICE_ALL:
		serial_putc(character);
		vga_putc(character);
		break;
	case DEVICE_SERIAL:
		serial_putc(character);
		break;
	case DEVICE_VGA:
		vga_putc(character);
		break;
	}
}

void kputs(const char *string, device_t device) {
	int i = 0;
	while (string[i])
		kputc(string[i++], device);
}

void kputi(unsigned int number, device_t device) {
	char buf[100];
	buf[99] = 0;
	int point = 98;
	do {
		buf[point--] = (number % 10) + 48;
		number /= 10;
	} while (number > 0);
	kputs(buf + point + 1, device);
}
