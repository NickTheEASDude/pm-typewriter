#ifndef PROGCTL_H
#define PROGCTL_H
#include "kernel/fat.h"
#include <stdint.h>
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char *name, void *address);
_Noreturn void execAddr(void *address);
int callAddr(void *address);

#endif
