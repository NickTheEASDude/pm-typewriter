#include "kernel/panic.h"
#include "kernel/io.h"
#include "kernel/registers.h"
#include <stdint.h>

void dumpRegisters(const char *msg, const register_t *registers) {
	kprintf(DEVICE_ALL, "KERNEL PANIC: %s\n", msg);
	kprintf(DEVICE_ALL, "eax=%08x, ebx=%08x, ecx=%08x, edx=%08x\n",
		registers->eax, registers->ebx, registers->ecx, registers->edx);
	kprintf(DEVICE_ALL, "esi=%08x, edi=%08x, ebp=%08x, esp=%08x\n",
		registers->esi, registers->edi, registers->ebp, registers->esp);
	kprintf(DEVICE_ALL, "eip=%08x, cs=%04x, eflags=%08x\n",
		registers->eip, registers->cs, registers->eflags);
}
