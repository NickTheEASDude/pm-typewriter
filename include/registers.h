#ifndef REGISTERS_H
#define REGISTERS_H
#include <stdint.h>

typedef struct {
	uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
	uint32_t errCode; // only used by exception handlers
	uint32_t eip, cs, eflags;
} __attribute__((packed)) register_t;

#endif
