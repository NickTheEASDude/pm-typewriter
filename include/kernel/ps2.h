#ifndef PS2_H
#define PS2_H
#include "kernel/ringbuf.h"
#include <stdint.h>
#include <stdbool.h>

void setupPS2(void);
bool ps2ToChar(intrbuf_t *ringBuf, char *out);

#endif
