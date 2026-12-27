#ifndef SYS_SYSCALLS_H
#define SYS_SYSCALLS_H
#include "sys/device.h"
#include <stdint.h>
#define SYSRET_ERR UINT32_MAX
#define SYSRET_ENOSYS SYSRET_ERR
#define SYSRET_EINVALDEV (SYSRET_ERR - 1)
#define SYSRET_EADDRINUSE (SYSRET_ERR - 2)
#define SYSRET_ENOENT (SYSRET_ERR - 3)
#define SYSRET_EDSKFAIL (SYSRET_ERR - 4)

typedef enum {
	// size_t;
	SYS_INPUT = 0,   // (char *const buf, const size_t size);
	// size_t;
	SYS_OUTPUT = 1,  // (const char *buf, const size_t count);
	// int;
	SYS_EXECUTE = 2, // (const char *filename, const bool replace);
	// _Noreturn void;
	SYS_EXIT = 3     // (const int exitCode);
} syscall_t;


#endif
