#ifndef PROGCTL_H
#define PROGCTL_H
#include "kernel/fat.h"
#include <stdint.h>
#include <stdbool.h>

int loadProgram(const FAT_volume *vol, const char *name, void *address);
int callAddr(void *address);
_Noreturn void progExit(int exitCode);

#endif
