#include "kernel/io.h"
#include "kernel/vga.h"
#include "kernel/serial.h"
#include "kernel/hw.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "kernel/globals.h"
#include "sys/device.h"
#include "kernel/ata.h"
#include "kernel/disk.h"
#include "kernel/fat.h"
#include "kernel/memory.h"
#include "kernel/progctl.h"
#include <stdint.h>

intrbuf_t sCharBuf;
intrbuf_t vScanBuf;
device_t deviceInput = CONSOLE_INPUT;
device_t deviceOutput = CONSOLE_OUTPUT;

void cstart(void) {
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	kputs("Hellorld!\n", DEVICE_ALL);
	
	for (;;) {
		int receivedChar = kgetc(deviceInput);
		if (receivedChar == '\b') kputs("\b \b", deviceOutput);
		else kputc(receivedChar, deviceOutput);
	}
}
