#include "syscalls.h"
#include "registers.h"
#include "io.h"
#include <stdint.h>

uint32_t handleSyscall(register_t *const registers) {
	const syscall_t syscallNumber = registers->eax;
	switch (syscallNumber) {
	case SYS_INPUT:
	case SYS_OUTPUT:
	default:
		kputs("WARNING: Syscall number ");
		kputi(syscallNumber);
		kputs(" is invalid, skipping.\n");
		return 0;
	}
}
