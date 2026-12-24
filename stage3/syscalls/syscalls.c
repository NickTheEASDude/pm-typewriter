#include "kernel/syscalls.h"
#include "kernel/registers.h"
#include "kernel/io.h"
#include <stdint.h>
#include <stddef.h>

uint32_t handleSyscall(register_t *const registers) {
	const syscall_t syscallNumber = registers->eax;
	switch (syscallNumber) {
	case SYS_INPUT: { // ebx = pointer to output buffer,
			  // ecx is the buf size,
			  // edx is the device
		char *const buf = (char *) registers->ebx;
		const size_t size = registers->ecx;
		const device_t device = registers->edx;
		switch (device) {
		case DEVICE_SERIAL:
			break;
		case DEVICE_PS2:
			break;
		default:
			return SYSRET_EINVALDEV;
		}
		uint32_t bytesRead = 0;
		return bytesRead;
	} case SYS_OUTPUT: { // ebx = pointer to input buffer,
			   // ecx is how many bytes we're writing,
			   // edx is the device
		const char *buf = (const char *) registers->ebx;
		const device_t device = registers->edx;
		switch (device) {
		case DEVICE_ALL:
		case DEVICE_SERIAL:
		case DEVICE_VGA:
			for (size_t i = 0; i < registers->ecx; i++)
				kputc(buf[i], device);
			return registers->ecx;
		default:
			return SYSRET_EINVALDEV;
		}
	} default: { // Unimplemented
		return SYSRET_ENOSYS;
	}}
}
