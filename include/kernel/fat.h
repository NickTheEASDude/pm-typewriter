#ifndef FAT_H
#define FAT_H
#include "kernel/disk.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
	uint8_t reserved[3];
	char oem[8];
	uint16_t bytesPerSector;
	uint8_t sectorsPerCluster;
	uint16_t reservedSectors;
	uint8_t fatCount;
	uint16_t directoryEntries;
	uint16_t sectorCount;
	uint8_t mdt;
	uint16_t sectorsPerFAT;
	uint16_t sectorsPerTrack;
	uint16_t heads;
	uint32_t hiddenSectors;
	uint32_t largeSectorCount;
} __attribute__((packed)) FAT_bpb;

typedef struct {
	uint8_t fileName[11];
	uint8_t attributes;
	uint8_t reserved;
	uint8_t unused; // Time it was created in hundredths of a second, pretty useless
	uint16_t creationTime;
	uint16_t creationDate;
	uint16_t dateLastAccessed;
	uint16_t startClusterUpper; // this is always 0 on FAT16
	uint16_t timeLastModified;
	uint16_t dateLastModified;
	uint16_t startClusterLower;
	uint32_t fileSize;
} __attribute__((packed)) FAT_dirEntry;

typedef struct {
	const disk_t *disk;
	uint32_t fatStart;
	uint32_t rootDirStart;
	uint32_t rootDirSectors;
	uint32_t dataStart;
	uint8_t sectorsPerCluster;
} FAT_volume;

bool FAT_mount(FAT_volume *vol, const disk_t *disk);
bool FAT_find(const FAT_volume *vol, const char name[12], FAT_dirEntry *file);
bool FAT_read(const FAT_volume *vol, const FAT_dirEntry *file, void *buf, size_t bufSize);

#endif
