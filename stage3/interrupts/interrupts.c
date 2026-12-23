#include "memory.h"
#include "serial.h"
#include "vga.h"
#include "hw.h"
#include <stdint.h>
#include <stdbool.h>

#define CL_INTR __attribute__((section(".text.interrupts")))
typedef struct {
	uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
	uint32_t errCode;
	uint32_t eip, cs, eflags;
} __attribute__((packed)) intr_t;

extern intrbuf_t sCharBuf;
extern intrbuf_t vScanBuf;

CL_INTR uint8_t cpuException(intr_t *const info, const uint8_t exceptionNumber) {
	const char *msg;
	switch (exceptionNumber) {
	case 0: // division exception, fatal
		msg = "FATAL: CPU Exception (division error), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 2: // NMI, fatal for now
		msg = "FATAL: CPU Exception (NMI interrupt), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 4: // overflow exception
		msg = "ERROR: CPU Exception (overflow error), skipping.\n";
		serial_puts(msg);
		vga_puts(msg);
		break;
	case 6: // invalid opcode, fatal
		msg = "FATAL: CPU Exception (invalid opcode), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 7: // no fpu, fatal in this case
		msg = "FATAL: Attempt to use FPU, none available, halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 8: // double fault, fatal
		msg = "FATAL: CPU Exception (double fault), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 11: // segment not present, fatal
		msg = "FATAL: CPU Exception (segment not present), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 12: // stack segment fault, fatal
		msg = "FATAL: CPU Exception (stack segment fault), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 13: // general protection, fatal for now
		msg = "FATAL: CPU Exception (general protection fault), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	case 14: // page fault, fatal for now
		msg = "FATAL: CPU Exception (page fault), halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	default: // everything else, always fatal
		msg = "FATAL: Unhandled CPU Exception, halting system.\n";
		serial_puts(msg);
		vga_puts(msg);
		return 1;
	}
	return 0;
}

CL_INTR void cpuInterrupt(intr_t *const info, const uint8_t interruptNumber) {
	bool aboveHigh;
	switch (interruptNumber) {
	case 1: // ps2 keyboard
		while (inb(0x64) & 1) {
			const uint8_t scancode = inb(0x60);
			ibufPush(&vScanBuf, scancode);
		}
		aboveHigh = ((vScanBuf.head - vScanBuf.tail) & (IBUF_SIZE - 1)) >= IBUF_SIZE - 32;
		if (aboveHigh && !vScanBuf.inhibit) {
			outb(0x21, inb(0x21) | 0x02);
			vScanBuf.inhibit = true;
		}
		break;
	case 4: // serial io
		while (inb(0x3FD) & 1) {
			const uint8_t charReceived = inb(0x3F8);
			ibufPush(&sCharBuf, charReceived);
		}
		aboveHigh = ((sCharBuf.head - sCharBuf.tail) & (IBUF_SIZE - 1)) >= IBUF_SIZE - 32;
		if (aboveHigh && !sCharBuf.inhibit) {
			outb(0x3FC, inb(0x3FC) & ~0x02);
			sCharBuf.inhibit = true;
		}
		break;
	}
}
