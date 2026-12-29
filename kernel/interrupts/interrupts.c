#include "kernel/interrupts.h"
#include "kernel/ringbuf.h"
#include "kernel/io.h"
#include "kernel/hw.h"
#include "kernel/registers.h"
#include "kernel/panic.h"
#include "kernel/syscalls.h"
#include "kernel/globals.h"
#include "kernel/acpi.h"
#include <stdint.h>
#include <stdbool.h>

#define CL_INTR __attribute__((section(".text.interrupts")))

static irq_t irqTable[16];
static uintptr_t lapicAddress = 0;
static uintptr_t ioapicAddress = 0;
static uint32_t gsiBase = 0;

static void ioapicWrite(const uintptr_t base, const uint8_t offset, const uint32_t value) {
	*(volatile uint32_t *)(base) = offset;
	*(volatile uint32_t *)(base + 0x10) = value;
}

static uint32_t ioapicRead(const uintptr_t base, const uint8_t offset) {
	*(volatile uint32_t *)(base) = offset;
	return *(volatile uint32_t *)(base + 0x10);
}

static void irqInit(uint8_t irq, uint32_t apicID) {
	if (irq >= 16) return;
	uint32_t ioapicData = 0;
	uint16_t flags = irqTable[irq].flags;
	uint8_t entry = irqTable[irq].GSI - gsiBase;
	if ((flags & 3) == 3) ioapicData |= 0x2000; // bit 13
	if ((flags & 12) == 12) ioapicData |= 0x8000; // bit 15
	ioapicData |= irq + 0x20;
	ioapicWrite(ioapicAddress, IOAPIC_REDTBL(entry) + 1, apicID << 24);
	ioapicWrite(ioapicAddress, IOAPIC_REDTBL(entry), ioapicData);
}

void irqEnable(uint8_t irq) {
	if (irq >= 16) return;
	uint32_t entry = irqTable[irq].GSI - gsiBase;
	uint32_t data = ioapicRead(ioapicAddress, IOAPIC_REDTBL(entry));
	data &= ~0x10000;
	ioapicWrite(ioapicAddress, IOAPIC_REDTBL(entry), data);
}

void irqDisable(uint8_t irq) {
	if (irq >= 16) return;
	uint32_t entry = irqTable[irq].GSI - gsiBase;
	uint32_t data = ioapicRead(ioapicAddress, IOAPIC_REDTBL(entry));
	data |= 0x10000;
	ioapicWrite(ioapicAddress, IOAPIC_REDTBL(entry), data);
}
	

void setupAPIC(void) {
	struct XSDP *xsdp = findXSDP();
	if (xsdp == NULL) panic("Could not find RSDP/XSDP");
	struct MADT *madt = findTable(xsdp, "APIC");
	if (madt == NULL) panic("Could not find Multiple APIC Description Table");
	lapicAddress = madt->localAPICAddress;
	
	for (int index = 0; index < 16; index++) {
		irqTable[index].GSI = index;
		irqTable[index].flags = 0;
	}
	
	for (uint32_t offset = 0; offset < madt->table.length - sizeof (struct MADT);) {
		struct madtEntry *entry = (struct madtEntry *) &madt->entries[offset];
		if (entry->recordLength < 2) break;
		switch (entry->entryType) {
		case 1: {
			ioapicAddress = entry->ioAPIC.apicAddress;		
			gsiBase = entry->ioAPIC.gsiBase;
			break;
		} case 2: {
			if (entry->ioapicISO.irqSource < 16) {
				irq_t *irqOverride = &irqTable[entry->ioapicISO.irqSource];
				irqOverride->GSI = entry->ioapicISO.GSI;
				irqOverride->flags = entry->ioapicISO.flags;
			}
			break;
		}}
		offset += entry->recordLength;
	}
	if (ioapicAddress == 0) panic("No I/O APIC detected");
	outb(0x21, 0xFF);
	outb(0xA1, 0xFF);
	irqInit(1, 0);
	irqInit(4, 0);
	*(volatile uint32_t *)(lapicAddress + 0xF0) = 0x1FF;
}

void sendEOI(void) {
	*(volatile uint32_t *)(lapicAddress + 0xB0) = 0;
}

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
		dumpRegisters("CPU Exception (NMI, possible hardware failure)", registers);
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
			irqDisable(1);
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
