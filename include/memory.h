#ifndef MEMORY_H
#define MEMORY_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define IBUF_SIZE 256

void *memset(void *s, int c, size_t n);
void *memcpy(void *restrict dest, const void *restrict src, size_t n);
void *memmove(void *dest, const void *src, size_t n);

typedef struct {
	uint8_t buffer[IBUF_SIZE];
	volatile size_t head;
	volatile size_t tail;
	volatile bool inhibit;
} intrbuf_t;

bool ibufPush(intrbuf_t *buf, uint8_t data);
bool ibufPop(intrbuf_t *buf, uint8_t *data);

#endif
