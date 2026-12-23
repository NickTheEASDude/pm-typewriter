#ifndef SYSCALLS_H
#define SYSCALLS_H
#include "registers.h"
#include <stdint.h>

typedef enum {
	SYS_INPUT,
	SYS_OUTPUT
} syscall_t;

uint32_t handleSyscall(register_t *const registers);

#endif
