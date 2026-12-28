#include "kernel/ringbuf.h"
#include "kernel/io.h"
#include "kernel/hw.h"
#include "kernel/registers.h"
#include "kernel/panic.h"
#include "kernel/syscalls.h"
#include "kernel/globals.h"
#include <stdint.h>
#include <stdbool.h>

#define CL_INTR __attribute__((section(".text.interrupts")))

static void checkCS(const char *msg, register_t *const registers) {
	if ((registers->cs & 3) == 3) {
		kprintf(deviceOutput, "FATAL: %s, stopping program\n", msg);
		registers->ebx = 130;
		registers->eax = SYS_EXIT;
		handleSyscall(registers); // this doesn't return
	}
	dumpRegisters(msg, registers);
}


// NOLINTNEXTLINE(misc-use-internal-linkage)
CL_INTR uint8_t cpuException(register_t *const registers, const uint8_t exceptionNumber) {
	switch (exceptionNumber) {
	case 0: // division exception, fatal
		checkCS("CPU Exception (division error)", registers);
		return 1;
	case 2: // NMI, always fatal
		dumpRegisters("CPU Exception (NMI interrupt)", registers);
		return 1;
	case 4: // overflow exception
		kputs("ERROR: CPU Exception (overflow error), skipping.\n", DEVICE_ALL);
		break;
	case 6: // invalid opcode, fatal
		checkCS("CPU Exception (invalid opcode)", registers);
		return 1;
	case 7: // no fpu, fatal in this case
		checkCS("CPU Exception (no FPU available)", registers);
		return 1;
	case 8: // double fault, fatal
		dumpRegisters("CPU Exception (double fault)", registers);
		return 1;
	case 11: // segment not present, fatal
		checkCS("CPU Exception (segment not present)", registers);
		return 1;
	case 12: // stack segment fault, fatal
		checkCS("CPU Exception (stack segment fault)", registers);
		return 1;
	case 13: // general protection, fatal for now
		checkCS("CPU Exception (general protection fault)", registers);
		return 1;
	case 14: // page fault, fatal for now
		checkCS("CPU Exception (page fault)", registers);
		return 1;
	default: // everything else, always fatal
		dumpRegisters("Unhandled CPU Exception", registers);
		return 1;
	}
	return 0;
}

// NOLINTNEXTLINE(misc-use-internal-linkage)
CL_INTR void cpuInterrupt(register_t *const registers, const uint8_t interruptNumber) {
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
	case 0x60: // system call, handled in a separate file
		  registers->eax = handleSyscall(registers);
		  break;
	default:
		kputs("ERROR: Unhandled interrupt: ", DEVICE_ALL);
		kputi(interruptNumber + 32, DEVICE_ALL);
		kputs(", skipping.\n", DEVICE_ALL);
		break;
	}
}
