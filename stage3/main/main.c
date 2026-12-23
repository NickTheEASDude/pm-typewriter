#include "vga.h"
#include "serial.h"
#include "hw.h"
#include "memory.h"
#include "state.h"
#include "scancodes.h"
#include <stdint.h>

intrbuf_t sCharBuf;
intrbuf_t vScanBuf;

static kbdstate_t state = STATE_NORMAL;
static const uint8_t *transPoint = translation;
static bool lShift = false;
static bool rShift = false;
static bool caps = false;
static bool capsToggle = true;

void cstart(void) {
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	vga_puts("Hellorld!\n");
	serial_puts("\nHellorld!\n");
	for (;;) {
		uint8_t scancode;
		while (ibufPop(&vScanBuf, &scancode)) {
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
					caps ^= capsToggle;
					capsToggle = false;
					break;
				case 0x12:
				case 0x59:
					if (scancode == 0x12)
						lShift = true;
					if (scancode == 0x59)
						rShift = true;
					transPoint = translationUpper;
					break;
				default:;
					uint8_t character = transPoint[scancode];
					if (character) {
						const bool isLetter = (character | 0x20) >= 'a' && (character | 0x20) <= 'z';
						if (caps && isLetter) character ^= 0x20;
						vga_putc(character);
					}
				}
				break;
			
			case STATE_RELEASE:
				switch (scancode) {
				case 0x12:
					lShift = false;
					break;
				case 0x58:
					capsToggle = true;
					break;
				case 0x59:
					rShift = false;
					break;
				}
				if (!lShift && !rShift)
					transPoint = translation;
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
				case 0x71:
					vga_puts(" \b");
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

		uint8_t serialChar;
		while (ibufPop(&sCharBuf, &serialChar)) {
			switch (serialChar) {
			case '\r':
				serial_putc('\n');
				break;
			case '\b':
			case 0x7F: // DEL
				serial_puts("\b \b");
				break;
			default:
				serial_putc(serialChar);
			}
		}
		
		asm volatile ("cli");
		if (vScanBuf.inhibit) {
			outb(0x21, inb(0x21) & ~0x02);
			vScanBuf.inhibit = false;
		}
		
		if (sCharBuf.inhibit) {
			outb(0x3FC, inb(0x3FC) | 0x02);
			sCharBuf.inhibit = false;
		}
		if (vScanBuf.head == vScanBuf.tail && sCharBuf.head == sCharBuf.tail)
			asm volatile ("sti; hlt");
		else
			asm volatile ("sti");
	}
}
