#include "kernel/ringbuf.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

bool ibufPush(intrbuf_t *buf, uint8_t data) {
	size_t head = buf->head;
	size_t headNext = (head + 1) & (IBUF_SIZE - 1);
	if (headNext == buf->tail) return false;
	buf->buffer[head] = data;
	asm volatile ("" ::: "memory");
	buf->head = headNext;
	return true;
}

bool ibufPop(intrbuf_t *buf, uint8_t *data) {
	size_t tail = buf->tail;
	if (tail == buf->head) return false;
	*data = buf->buffer[tail];
	asm volatile ("" ::: "memory");
	buf->tail = (tail + 1) & (IBUF_SIZE - 1);
	return true;
}
