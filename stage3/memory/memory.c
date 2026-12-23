#include "memory.h"
#include <stdint.h>
#include <stddef.h>

void *memset(void *s, int c, size_t n) {
    unsigned char *p = (unsigned char *)s;
    while (n--) {
        *p++ = (unsigned char)c;
    }
    return s;
}

void *memcpy(void *restrict dest, const void *restrict src, size_t n) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    while (n--) {
        *d++ = *s++;
    }
    return dest;
}

void *memmove(void *dest, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;

    if (d > s && d < s + n) {
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    } else {
        while (n--) {
            *d++ = *s++;
        }
    }
    return dest;
}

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
