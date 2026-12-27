#include "kernel/disk.h"
#include "kernel/fat.h"
#include "kernel/memory.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool FAT_mount(FAT_volume *vol, const disk_t *disk) {
	uint8_t lba0[512];
	if (!diskRead(disk, 0, 1, lba0)) return false;
	
	const FAT_bpb *bpb = (const FAT_bpb *) lba0;
	if (bpb->bytesPerSector != DISK_SECTOR_SIZE) return false;
	if (!bpb->sectorsPerFAT) return false;
	if (!bpb->sectorsPerCluster) return false;

	vol->disk = disk;
	vol->sectorsPerCluster = bpb->sectorsPerCluster;
	vol->fatStart = bpb->reservedSectors;
	vol->rootDirStart = vol->fatStart + bpb->fatCount * bpb->sectorsPerFAT;
	vol->rootDirSectors = (bpb->directoryEntries * 32 + bpb->bytesPerSector - 1) / bpb->bytesPerSector;
	vol->dataStart = vol->rootDirStart + vol->rootDirSectors;

	return true;
}

static bool FAT_convertName(const char *input, char output[static 12]) {
	memset(output, ' ', 11);
	output[11] = 0;
	int index = 0, limit = 8;
	for (; *input; input++) {
		if (*input == '.') {
			if (index == 0 || limit == 11) return false;
			index = 8;
			limit = 11;
			continue;
		}
		if (index >= limit) return false;
		output[index++] = (*input >= 'a' && *input <= 'z') ? *input - 32 : *input;
	}
	return index > 0;
}

bool FAT_find(const FAT_volume *vol, const char *name, FAT_dirEntry *file) {
	char name83[12];
	if (!FAT_convertName(name, name83)) return false;
	uint8_t lbaData[512];
	for (uint32_t lba = vol->rootDirStart; lba < vol->rootDirStart + vol->rootDirSectors; lba++) {
		if (!diskRead(vol->disk, lba, 1, lbaData)) return false;
		const FAT_dirEntry *entries = (const FAT_dirEntry *) lbaData;
		for (uint8_t index = 0; index < DISK_SECTOR_SIZE / 32; index++) {
			const FAT_dirEntry *entry = &entries[index];
			if (!entry->fileName[0]) return false;
			if (entry->attributes & 0x18) continue;
			if (memcmp(entry->fileName, name83, 11) == 0) {
				*file = *entry;
				return true;
			}
		}
	}
	return false;
}

bool FAT_read(const FAT_volume *vol ,const FAT_dirEntry *file, void *buf, size_t bufSize) {
	if (file->fileSize > bufSize) return false;
	uint16_t currentCluster = file->startClusterLower;
	uint32_t sizeRemaining = file->fileSize;

	uint8_t *outBuf = buf;
	while (sizeRemaining > 0) {
		if (currentCluster < 2 || currentCluster >= 0xFFF8) return false;
		for (int sector = 0; sector < vol->sectorsPerCluster && sizeRemaining; sector++) {
			const uint32_t lba = vol->dataStart + (currentCluster - 2) * vol->sectorsPerCluster + sector;
			uint8_t lbaData[DISK_SECTOR_SIZE];
			if (!diskRead(vol->disk, lba, 1, lbaData)) return false;
			const uint32_t min = (sizeRemaining < DISK_SECTOR_SIZE) ? sizeRemaining : DISK_SECTOR_SIZE;
			memcpy(outBuf, lbaData, min);
			outBuf += min;
			sizeRemaining -= min;
		}

		if (sizeRemaining) {
			const uint32_t perSector = DISK_SECTOR_SIZE / sizeof(uint16_t);
			uint16_t fatSector[perSector];
			if (!diskRead(vol->disk, vol->fatStart + currentCluster / perSector, 1, fatSector)) return false;
			currentCluster = fatSector[currentCluster % perSector];
		}
	}
	return true;
}
