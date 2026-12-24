#include "kernel/io.h"
#include "kernel/vga.h"
#include "kernel/serial.h"
#include "kernel/hw.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "kernel/globals.h"
#include "kernel/ata.h"
#include "sys/device.h"
#include <stdint.h>

intrbuf_t sCharBuf;
intrbuf_t vScanBuf;

void cstart(void) {
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	kputs("Hellorld!\n", DEVICE_ALL);
	static uint8_t sector[512];
	static const ATA_DISK disk = { ATA_PRIMARY, ATA_PRIMARY_DCD, false, 0 };

	if (!ATA_read(&disk, 0, 1, sector)) kputs("Disk read failed!\n", DEVICE_ALL);
	else { kputi(sector[255], DEVICE_ALL); kputc('\n', DEVICE_ALL); }
	for (;;) {
		int receivedChar = kgetc(DEVICE_ALL);
		if (receivedChar == '\b') kputs("\b \b", DEVICE_ALL);
		else kputc(receivedChar, DEVICE_ALL);
	}
}
