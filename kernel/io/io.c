#include "kernel/io.h"
#include "kernel/hw.h"
#include "kernel/serial.h"
#include "kernel/vga.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "kernel/globals.h"
#include "kernel/interrupts.h"
#include "kernel/memory.h"
#include "sys/device.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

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

int kputs(const char *string, device_t device) {
	int i = 0;
	while (string[i])
		kputc(string[i++], device);
	return i;
}

static int kputiInternal(uint32_t num, int32_t width, uint8_t fill, uint8_t base, bool sign, bool caps, device_t device) {
	int count = 0;
	const char *characters = caps ? "0123456789ABCDEF" : "0123456789abcdef";
	char buf[100];
	int point = 99;
	buf[point] = 0;
	do {
		buf[--point] = characters[num % base];
		num /= base;
	} while (num);
	int length = 99 - point + sign;
	if (sign && fill == '0') {
		kputc('-', device);
		count++;
	}
	while (width-- > length) {
		kputc(fill, device);
		count++;
	}
	if (sign && fill != '0') {
		kputc('-', device);
		count++;
	}
	return count + kputs(buf + point, device);
}

int kputi(uint32_t number, device_t device) {
	return kputiInternal(number, 0, ' ', 10, false, false, device);
}



__attribute__((format(printf, 2, 3))) int kprintf(device_t device, const char *restrict format, ...) {
	va_list args;
	va_start(args, format);
	int count = 0;
	while (*format) {
		if (*format != '%') {
			kputc(*format++, device);
			count++;
			continue;
		}
		const char *formatStart = format++;
		bool zeroPad = false, isShort = false;
		uint32_t width = 0;
		if (*format == '0') {
			zeroPad = true;
			format++;
		}

		while (*format >= '0' && *format <= '9')
			width = width * 10 + (*format++ - '0');

		if (*format == 'h') {
			isShort = true;
			format++;
		}

		uint8_t fill = zeroPad ? '0' : ' ';
		switch (*format) {
		case '%':
			kputc('%', device);
			count++;
			break;
		case 'd': {
			int value = va_arg(args, int);
			int32_t number = isShort ? (short) value : value;
			bool sign = number < 0;
			uint32_t absNumber = sign ? 0u - (uint32_t) number : (uint32_t) number;
			count += kputiInternal(absNumber, width, fill, 10, sign, false, device);
			break;
		}
		case 'u':
		case 'x':
		case 'X': {
			unsigned int value = va_arg(args, unsigned int);
			uint32_t number = isShort ? (unsigned short) value : value;
			count += kputiInternal(number, width, fill, (*format != 'u' ? 16 : 10), false, *format == 'X', device);
			break;
		}
		case 'c': {
			char character = (char) va_arg(args, int);
			kputc(character, device);
			count++;
			break;
		}
		case 's': {
			const char *string = va_arg(args, const char *);
			count += kputs(string ? string : "(null)", device);
			break;
		}
		default:
			while (formatStart < format) {
				kputc(*formatStart++, device);
				count++;
			}
			if (*format) {
				kputc(*format, device);
				count++;
			}
			break;
		}
		if (*format) format++;
	}
	va_end(args);
	return count;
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
		irqEnable(1);
		vScanBuf.inhibit = false;
		readPS2(&vScanBuf);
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
