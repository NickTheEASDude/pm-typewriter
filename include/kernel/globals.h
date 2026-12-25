#ifndef GLOBALS_H
#define GLOBALS_H
#include "kernel/ringbuf.h"
#include "sys/device.h"

#ifndef CONSOLE_INPUT
#define CONSOLE_INPUT DEVICE_PS2
#endif

#ifndef CONSOLE_OUTPUT
#define CONSOLE_OUTPUT DEVICE_VGA
#endif

#define PROGRAM_SIZE 0x100000

extern intrbuf_t sCharBuf;
extern intrbuf_t vScanBuf;

extern device_t deviceInput;
extern device_t deviceOutput;

extern uint8_t initLoad[];
extern uint8_t progLoad[];

#endif
