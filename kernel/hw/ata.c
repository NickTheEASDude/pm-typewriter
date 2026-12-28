#include "kernel/ata.h"
#include "kernel/hw.h"
#include <stdint.h>
#include <stdbool.h>

static bool ATA_checkBusy(const ATA_disk *disk) {
	for (uint32_t attempts = 0; attempts < 1000000; attempts++) {
		const uint8_t status = inb(disk->ioBase + ATA_REG_STATUS);
		if (status == 0xFF) return false;
		if (!(status & ATA_STAT_BUSY)) return true;
	}
	return false;
}

static bool ATA_waitData(const ATA_disk *disk) {
	for (int i = 0; i < 4; i++)
		inb(disk->ctrlBase);
	for (uint32_t attempts = 0; attempts < 1000000; attempts++) {
		const uint8_t status = inb(disk->ioBase + ATA_REG_STATUS);
		if (status & ATA_STAT_BUSY) continue;
		if (status & (ATA_STAT_ERR | ATA_STAT_DF)) return false;
		if (status & ATA_STAT_DRQ) return true;
	}
	return false;
}

bool ATA_read(const ATA_disk *disk, uint32_t startLBA, uint32_t sectorCount, void *const buf) {
	if (sectorCount == 0 || sectorCount > 256) return false;
	if (startLBA > 0xFFFFFFF) return false;
	if (!ATA_checkBusy(disk)) return false;
	
	const uint8_t driveSelect = (disk->isSlave ? 0xF0 : 0xE0) | ((startLBA >> 24) & 0xF); // also LBA 24-27
	outb(disk->ioBase + ATA_REG_DRIVE, driveSelect);
	outb(disk->ioBase + ATA_REG_COUNT, (uint8_t) sectorCount);
	outb(disk->ioBase + ATA_REG_LBA_LOW, startLBA & 0xFF);
	outb(disk->ioBase + ATA_REG_LBA_MID, (startLBA >> 8) & 0xFF);
	outb(disk->ioBase + ATA_REG_LBA_HIGH, (startLBA >> 16) & 0xFF);
	outb(disk->ioBase + ATA_REG_CMD, ATA_CMD_READ);

	uint16_t *out = buf;
	for (uint32_t sector = 0; sector < sectorCount; sector++) {
		if (!ATA_waitData(disk)) return false;
		for (int i = 0; i < 256; i++)
			*out++ = inw(disk->ioBase + ATA_REG_DATA);
	}
	return true;
}
