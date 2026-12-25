#include "kernel/syscalls.h"
#include "kernel/registers.h"
#include "kernel/globals.h"
#include "kernel/io.h"
#include <stdint.h>
#include <stddef.h>

uint32_t handleSyscall(register_t *const registers) {
	const syscall_t syscallNumber = registers->eax;
	switch (syscallNumber) {
	case SYS_INPUT: { // ebx = pointer to output buffer,
			  // ecx is the buf size,
		char *const buf = (char *) registers->ebx;
		const size_t size = registers->ecx;
		uint32_t bytesRead;
		switch (deviceInput) {
		case DEVICE_SERIAL:
		case DEVICE_PS2:
			bytesRead = kgetln(buf, size, deviceInput, deviceOutput);
			break;
		default:
			return SYSRET_EINVALDEV;
		}
		return bytesRead;
	} case SYS_OUTPUT: { // ebx = pointer to input buffer,
			   // ecx is how many bytes we're writing,
		const char *buf = (const char *) registers->ebx;
		switch (deviceOutput) {
		case DEVICE_ALL:
		case DEVICE_SERIAL:
		case DEVICE_VGA:
			for (size_t i = 0; i < registers->ecx; i++)
				kputc(buf[i], deviceOutput);
			return registers->ecx;
		default:
			return SYSRET_EINVALDEV;
		}
	} default: { // Unimplemented
		return SYSRET_ENOSYS;
	}}
}
