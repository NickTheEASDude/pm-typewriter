#ifndef PROGCTL_H
#define PROGCTL_H
#include "kernel/fat.h"
#include <stdint.h>
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char *name, uintptr_t *address);
_Noreturn void execAddr(uintptr_t *address);
int callAddr(uintptr_t *address);

#endif
