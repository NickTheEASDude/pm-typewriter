#ifndef PROGCTL_H
#define PROGCTL_H
#include "kernel/fat.h"
#include <stdint.h>
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char name[static 12]);
_Noreturn void execAddr(uint32_t address);
int callAddr(uint32_t address);

#endif
