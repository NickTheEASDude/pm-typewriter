#ifndef MEMORY_H
#define MEMORY_H
#include "sys/memory.h"
#include <stdint.h>
#include <stddef.h>

void *memset(void *s, int c, size_t n);
void *memcpy(void *restrict dest, const void *restrict src, size_t n);
void *memmove(void *dest, const void *src, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);

struct __attribute__((packed)) memoryMap { // BE CAREFUL USING THIS STRUCT! 64 BIT VALUES WITH 32 BIT DIVISION DON'T MIX WELL!
	uint64_t baseAddress;
	uint64_t regionLength;
	uint32_t regionType;
	uint32_t acpiAttributes;
};

#endif
