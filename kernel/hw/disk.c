#include "kernel/disk.h"
#include "kernel/ata.h"
#include <stdint.h>
#include <stdbool.h>

bool diskRead(const disk_t *disk, uint32_t lba, uint32_t count, void *buf) {
	switch (disk->type) {
	case DISK_ATA:
		return ATA_read(disk->device, lba, count, buf);
	default:
		return false;
	}
}
