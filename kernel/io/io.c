#include "kernel/io.h"
#include "kernel/hw.h"
#include "kernel/serial.h"
#include "kernel/vga.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "kernel/globals.h"
#include "sys/device.h"
#include <stdint.h>
#include <stdbool.h>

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

static char serialDecode(uint8_t byte) {
	static enum { NORMAL, ESC, CSI } state = NORMAL;
	switch (state) {
	case ESC:
		state = (byte == '[') ? CSI : NORMAL;
		return 0;
	case CSI:
		if (byte >= 0x40 && byte <= 0x7E) {
			state = NORMAL;
#if 0 // i'm disabling this at the moment because it's causing more harm than good now that i've refactored a bunch of code
			ksetCursor(byte);
#endif
		}
		return 0;
	default:
		if (byte == 0x1B) {
			state = ESC;
			return 0;
		}
		return (byte == '\r') ? '\n' : (byte == 0x7F) ? '\b' : byte;
	}
}

static bool kgetcInternal(device_t device, char *character) {
	switch (device) {
	case DEVICE_PS2:
		return ps2ToChar(&vScanBuf, character) ? true : false;
	case DEVICE_SERIAL: {
		uint8_t byte;
		while (ibufPop(&sCharBuf, &byte)) {
			*character = serialDecode(byte);
			if (*character) return true;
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
		bool haveChar = kgetcInternal(device, &character);
		bufResume();
		if (haveChar)
			break;
		asm volatile ("sti; hlt; cli" ::: "memory");
	}
	asm volatile ("push %0; popf" :: "r" (flags) : "memory", "cc");
	return (uint8_t) character;
}

void ksetCursor(const char direction) {
	switch (direction) {
	case 'A':
		vga_cursUp();
		break;
	case 'B':
		vga_cursDown();
		break;
	case 'C':
		vga_cursRight();
		break;
	case 'D':
		vga_cursLeft();
		break;
	default:
		return;
	}
	kputs("\x1b[", DEVICE_SERIAL);
	kputc(direction, DEVICE_SERIAL);
}

int kgetln(char *const buf, const size_t size, device_t input, device_t output) {
	if (!size) return -1;
	size_t length = 0;
	while (length < size - 1) {
		int character = kgetc(input);
		if (character == '\b') {
			if (length > 0) {
				length--;
				kputs("\b \b", output);
			}
		} else if (character == '\n' || (character >= ' ' && character <= '~')) {
			buf[length++] = character;
			kputc(character, output);
			if (character == '\n') break;
		}
	}
	buf[length] = 0;
	return length;
}
