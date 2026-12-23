#include "kernel/vga.h"
#include "kernel/hw.h"
#include <stdint.h>
#define VGA_COLS 80
#define VGA_ROWS 25
#define VGA_MEM ((volatile uint16_t *) 0xB8000)

static uint16_t vga_getCursor(void) {
	uint16_t pos = 0;
	outb(0x3D4, 0xE);
	pos |= ((uint16_t) inb(0x3D5)) << 8;
	outb(0x3D4, 0xF);
	pos |= inb(0x3D5);
	return pos;
}

static void vga_setCursor(uint16_t pos) {
	outb(0x3D4, 0xE);
	outb(0x3D5, (pos >> 8) & 0xFF);
	outb(0x3D4, 0xF);
	outb(0x3D5, pos & 0xFF);
}

void vga_cursUp(void) {
	const uint16_t oldCurs = vga_getCursor();
	if (oldCurs - VGA_COLS < 0) return;
	vga_setCursor(oldCurs - VGA_COLS);
}

void vga_cursDown(void) {
	const uint16_t oldCurs = vga_getCursor();
	if (oldCurs + VGA_COLS >= VGA_COLS * VGA_ROWS) return;
	vga_setCursor(oldCurs + VGA_COLS);
}

void vga_cursLeft(void) {
	const uint16_t oldCurs = vga_getCursor();
	if (oldCurs % VGA_COLS == 0) return;
	vga_setCursor(oldCurs - 1);
}

void vga_cursRight(void) {
	const uint16_t oldCurs = vga_getCursor();
	if (oldCurs % VGA_COLS == VGA_COLS - 1) return;
	vga_setCursor(oldCurs + 1);
}

static void vga_scroll(void) {
	for (uint16_t pos = 0; pos < VGA_COLS * (VGA_ROWS - 1); pos++)
		VGA_MEM[pos] = VGA_MEM[pos + VGA_COLS];

	for (uint16_t pos = VGA_COLS * (VGA_ROWS - 1); pos < VGA_COLS * VGA_ROWS; pos++)
		VGA_MEM[pos] = ' ' | 0x700;
	vga_setCursor(VGA_COLS * (VGA_ROWS - 1));
}

void vga_putc(const uint8_t character) {
	uint16_t pos = vga_getCursor();
	if (pos / VGA_COLS >= VGA_ROWS) {
		vga_scroll();
		pos = vga_getCursor();
	}
	switch (character) {
	case '\n':
		pos += VGA_COLS - (pos % VGA_COLS);
		break;
	case '\r':
		pos -= pos % VGA_COLS;
		break;
	case '\b':
		if (pos % VGA_COLS)
			VGA_MEM[--pos] = 0x700 | ' ';
		break;
	case '\t':
		vga_puts("    ");
		return;
	default:
		VGA_MEM[pos] = 0x700 | character;
		pos++;
	}
	if (pos / VGA_COLS >= VGA_ROWS) {
		vga_scroll();
		pos = vga_getCursor();
	}
	vga_setCursor(pos);
}

void vga_puts(const char *string) {
	int i = 0;
	while (string[i])
		vga_putc(string[i++]);
}

void vga_puti(unsigned int num) {
	char buf[100];
	buf[99] = 0;
	int point = 98;
	do {
		buf[point--] = (num % 10) + 48;
		num /= 10;
	} while (num != 0);
	vga_puts(buf + point + 1);
}
