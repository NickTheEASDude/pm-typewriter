#include <stdint.h>
#include <stdbool.h>
#include "scancodes.h" // translation, translationUpper, translationCaps, translationUpper
#include "memory.h"
#include "io.h"

#define CL_INTR __attribute__((section(".text.interrupts")))

typedef enum {
	STATE_NORMAL,
	STATE_RELEASE,
	STATE_EXTEND,
	STATE_EXTEND_RELEASE
} kbdState_t;

static kbdState_t state = STATE_NORMAL;


static const uint8_t *transPoint = translation;
static bool lShift = false;
static bool rShift = false;
static bool caps = false;

CL_INTR void c_exception8(void) { // uninmplemented exceptions | double fault
	serial_puts("FATAL: CPU Exception, halting system.\n");
	vga_puts("FATAL: CPU Exception, halting system.\n");
	asm volatile ("cli; hlt");
}

CL_INTR void c_irq1(void) { // ps2 keyboard
	while (inb(0x64) & 1) {
		uint8_t scancode = inb(0x60);
		switch (state) {
		case STATE_NORMAL:
			switch (scancode) {
			case 0xE0:
				state = STATE_EXTEND;
				break;
			case 0xF0:
				state = STATE_RELEASE;
				break;
			case 0x58:
				caps = !caps;
				if (lShift || rShift)
					transPoint = (caps ? translationCapsUpper : translationUpper);
				else
					transPoint = (caps ? translationCaps : translation);
				break;
			case 0x12:
			case 0x59:
				if (scancode == 0x12)
					lShift = true;
				if (scancode == 0x59)
					rShift = true;
				transPoint = (caps ? translationCapsUpper : translationUpper);
				break;
			default:;
				uint8_t character = transPoint[scancode];
				if (character)
					vga_putc(character);
			}
			break;
		
		case STATE_RELEASE:
			if (scancode == 0x12)
				lShift = false;
			if (scancode == 0x59)
				rShift = false;
			if (!lShift && !rShift)
				transPoint = (caps ? translationCaps : translation);
			state = STATE_NORMAL;
			break;

		case STATE_EXTEND:
			if (scancode == 0xF0) {
				state = STATE_EXTEND_RELEASE;
				break;
			}
			switch (scancode) {
			case 0x4A:
				vga_putc('/');
				break;
			case 0x5A:
				vga_putc('\n');
				break;
			case 0x75:
				vga_cursUp();
				break;
			case 0x72:
				vga_cursDown();
				break;
			case 0x6B:
				vga_cursLeft();
				break;
			case 0x74:
				vga_cursRight();
				break;
			}
			state = STATE_NORMAL;
			break;
		
		case STATE_EXTEND_RELEASE:
			state = STATE_NORMAL;
			break;
		}
	}
}
CL_INTR void c_irq4(void) { // serial io
	uint8_t charReceived = inb(0x3F8);
	if (charReceived == '\r')
		serial_putc('\n');
	else if (charReceived == 8 || charReceived == 0x7F) {
		serial_putc(8);
		serial_putc(' ');
		serial_putc(8);
	} else
		serial_putc(charReceived);
}
