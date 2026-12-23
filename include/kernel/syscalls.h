#ifndef KERNEL_SYSCALLS_H
#define KERNEL_SYSCALLS_H
#include "kernel/registers.h"
#include "sys/syscalls.h"
#include <stdint.h>

uint32_t handleSyscall(register_t *const registers);

#endif
