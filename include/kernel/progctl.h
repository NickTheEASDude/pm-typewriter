#ifndef PROGCTL_H
#define PROGCTL_H
#include <stdint.h>
#include <stdbool.h>

_Noreturn void execAddr(uint32_t address);
int callAddr(uint32_t address);

#endif
