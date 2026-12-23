#include <stdint.h>
#include "serial.h"
#include "hw.h"

static inline void ps2Wait(void) {
	while (inb(0x64) & 2);
}

static void ps2CMD(uint8_t cmd) {
	ps2Wait();
	outb(0x64, cmd);
}

static void ps2Write(uint8_t data) {
	ps2Wait();
	outb(0x60, data);
}

static uint8_t ps2Read(void) {
	while (!(inb(0x64) & 1));
	return inb(0x60);
}

void setupPS2(void) {
	ps2CMD(0xAD);
	ps2CMD(0xA7);
	while (inb(0x64) & 1)
		inb(0x60);

	ps2CMD(0x20);
	uint8_t config = ps2Read();
	config &= 0b10111100;
	ps2CMD(0xAA);
	if (ps2Read() != 0x55) {
		serial_puts("WARNING: PS/2 self-test failed, keyboard will not work.\n");
		return;
	}
	config |= 1;
	ps2CMD(0x60);
	ps2Write(config);
	ps2CMD(0xAE);
}
