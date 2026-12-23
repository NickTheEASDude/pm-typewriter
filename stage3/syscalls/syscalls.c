#include "kernel/syscalls.h"
#include "kernel/registers.h"
#include "kernel/ringbuf.h"
#include "kernel/io.h"
#include <stdint.h>
#include <stddef.h>

extern intrbuf_t sCharBuf;
extern intrbuf_t vScanBuf;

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
		case DEVICE_VGA:
			break;
		default:
			return SYSRET_ERR - 1; // EINVALDEV
		}
		uint32_t bytesRead = 0;
		return bytesRead;
	} case SYS_OUTPUT: { // ebx = pointer to input buffer,
			   // ecx is how many bytes we're writing,
			   // edx is the device
		const char *buf = (const char *) registers->ebx;
		const size_t bytesToWrite = registers->ecx;
		const device_t device = registers->edx;

		uint32_t bytesWritten = 0;
		return bytesWritten;
	} default: { // Unimplemented
		return SYSRET_ERR; // ENOSYS 
	}}
}
