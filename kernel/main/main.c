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

struct __attribute__((packed)) memoryMap {
	uint64_t baseAddress;
	uint64_t regionLength;
	uint32_t regionType;
	uint32_t acpiAttributes;
};

_Noreturn void cstart(struct memoryMap *map, uint32_t mapLength) {
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	kputs("Hellorld!\n", deviceOutput);
	static const ATA_disk ata0 = { ATA_PRIMARY, ATA_PRIMARY_DCD, false, 0 };
	static const disk_t bootDisk = { DISK_ATA, &ata0 };
	static FAT_volume bootVolume;
	if (!FAT_mount(&bootVolume, &bootDisk)) kputs("Disk mount failed!\n", deviceOutput);
	else if (!loadProgram(&bootVolume, "INIT    BIN")) kputs("Program load failed!\n", deviceOutput);
	else callAddr((uint32_t) initLoad);
	kputs("Entering loop\n", deviceOutput);
	for (;;) {
		char buf[256];
		kgetln(buf, 256, deviceInput, deviceOutput);
		kputs(buf, deviceOutput);
	}
}
