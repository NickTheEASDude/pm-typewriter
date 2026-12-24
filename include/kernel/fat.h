#ifndef FAT_H
#define FAT_H
#include <stdint.h>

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

#endif
