#ifndef SYS_SYSCALLS_H
#define SYS_SYSCALLS_H
#include "sys/device.h"
#include <stdint.h>
#define SYSRET_ERR UINT32_MAX
#define SYSRET_ENOSYS SYSRET_ERR
#define SYSRET_EINVALDEV (SYSRET_ERR - 1)


typedef enum {
	SYS_INPUT, // (char *const buf, const size_t size, const device_t device);
	SYS_OUTPUT // (const char *buf, const size_t count, const device_t device);
} syscall_t;


#endif
