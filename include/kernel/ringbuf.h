#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define IBUF_SIZE 256

typedef struct {
	uint8_t buffer[IBUF_SIZE];
	volatile size_t head;
	volatile size_t tail;
	volatile bool inhibit;
} intrbuf_t;

bool ibufPush(intrbuf_t *buf, uint8_t data);
bool ibufPop(intrbuf_t *buf, uint8_t *data);

#endif
