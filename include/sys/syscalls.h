#ifndef SYSCALLS_H
#define SYSCALLS_H
#include "kernel/registers.h"
#include <stdint.h>
#define SYSRET_ERR UINT32_MAX

typedef enum {
	SYS_INPUT, // (char *const buf, const size_t size, const device_t device);
	SYS_OUTPUT // (const char *buf, const size_t count, const device_t device);
} syscall_t;

typedef enum {
	DEVICE_ALL,
	DEVICE_SERIAL,
	DEVICE_VGA
} device_t;

uint32_t handleSyscall(register_t *const registers);

#endif
