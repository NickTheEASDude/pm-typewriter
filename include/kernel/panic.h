#ifndef PANIC_H
#define PANIC_H
#include "kernel/registers.h"

_Noreturn void panic(const char *msg);
void dumpRegisters(const char *msg, const register_t *registers);

#endif
