#include "kernel/io.h"
#include "kernel/vga.h"
#include "kernel/serial.h"
#include "kernel/hw.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "kernel/progctl.h"
#include "kernel/globals.h"
#include "kernel/memory.h"
#include "kernel/panic.h"
#include "sys/device.h"
#include "kernel/ata.h"
#include "kernel/disk.h"
#include "kernel/fat.h"
#include <stdint.h>

intrbuf_t sCharBuf;
intrbuf_t vScanBuf;
device_t deviceInput = CONSOLE_INPUT;
device_t deviceOutput = CONSOLE_OUTPUT;
FAT_volume *activeVol;

extern uint8_t initCheck[];
extern uint8_t progCheck[];

_Noreturn void cstart(struct memoryMap *map, uint32_t mapLength) {
	if (initCheck != INITLOAD) panic("Address for init load area doesn't match check value");
	if (progCheck != PROGLOAD) panic("Address for program load area doesn't match check value");
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	static const ATA_disk ata0 = { ATA_PRIMARY, ATA_PRIMARY_DCD, false, 0 };
	static const disk_t bootDisk = { DISK_ATA, &ata0 };
	static FAT_volume bootVolume;
	activeVol = &bootVolume;
	if (!FAT_mount(activeVol, &bootDisk)) panic("Failed to mount boot disk");
	if (loadProgram(activeVol, "init.bin", INITLOAD) != 0) panic("Failed to load init");
	callAddr(INITLOAD);
	panic("Init program exited");
}
