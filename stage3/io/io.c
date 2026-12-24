#include "kernel/io.h"
#include "kernel/hw.h"
#include "kernel/serial.h"
#include "kernel/vga.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "sys/device.h"
#include <stdint.h>
#include <stdbool.h>

extern intrbuf_t vScanBuf;
extern intrbuf_t sCharBuf;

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
	default:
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

static bool kgetcInternal(device_t device, char *character) {
	switch (device) {
	case DEVICE_PS2:
		return ps2ToChar(&vScanBuf, character) ? true : false;
	case DEVICE_SERIAL: {
		uint8_t byte;
		if (ibufPop(&sCharBuf, &byte)) {
			*character = (byte == '\r') ? '\n' : (byte == 0x7F) ? '\b' : byte;
			return true;
		}
		return false;
	} default:
		return false;
	}
}

static bool hasRoom(const intrbuf_t *buf) {
	return ((buf->head - buf->tail) & (IBUF_SIZE - 1)) < IBUF_SIZE / 2;
}

static void bufResume(void) {
	if (vScanBuf.inhibit && hasRoom(&vScanBuf)) {
		outb(0x21, inb(0x21) & ~0x02);
		vScanBuf.inhibit = false;
	}
	if (sCharBuf.inhibit && hasRoom(&sCharBuf)) {
		outb(0x3FC, inb(0x3FC) | 0x02);
		sCharBuf.inhibit = false;
	}
}

int kgetc(device_t device) {
	char character;
	uint32_t flags;
	asm volatile ("pushf; pop %0; cli" : "=r" (flags) :: "memory");
	for (;;) {
		bool haveChar;
		if (device == DEVICE_ALL)
			haveChar = kgetcInternal(DEVICE_SERIAL, &character) | kgetcInternal(DEVICE_PS2, &character);
		else
			haveChar = kgetcInternal(device, &character);
		bufResume();
		if (haveChar)
			break;
		asm volatile ("sti; hlt; cli" ::: "memory");
	}
	asm volatile ("push %0; popf" :: "r" (flags) : "memory", "cc");
	return (uint8_t) character;
}
