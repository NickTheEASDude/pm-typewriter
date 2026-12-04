#include <stdint.h>
#include <stdbool.h>
#include "memory.h"
#include "io.h"

#define CL_INTR __attribute__((section(".text.interrupts")))



extern intrbuf_t sCharBuf;
extern intrbuf_t vScanBuf;

CL_INTR void c_exception8(void) { // uninmplemented exceptions | double fault
	serial_puts("FATAL: CPU Exception, halting system.\n");
	vga_puts("FATAL: CPU Exception, halting system.\n");
	asm volatile ("cli; hlt");
}

CL_INTR void c_irq1(void) { // ps2 keyboard
	while (inb(0x64) & 1) {
		const uint8_t scancode = inb(0x60);
		ibufPush(&vScanBuf, scancode);
	}
	const bool aboveHigh = ((vScanBuf.head - vScanBuf.tail) & (IBUF_SIZE - 1)) >= IBUF_SIZE - 32;
	if (aboveHigh && !vScanBuf.inhibit) {
		outb(0x21, inb(0x21) | 0x02);
		vScanBuf.inhibit = true;
	}
}
CL_INTR void c_irq4(void) { // serial io
	while (inb(0x3FD) & 1) {
		const uint8_t charReceived = inb(0x3F8);
		ibufPush(&sCharBuf, charReceived);
	}
	const bool aboveHigh = ((sCharBuf.head - sCharBuf.tail) & (IBUF_SIZE - 1)) >= IBUF_SIZE - 32;
	if (aboveHigh && !sCharBuf.inhibit) {
		outb(0x3FC, inb(0x3FC) & ~0x02);
		sCharBuf.inhibit = true;
	}
}
