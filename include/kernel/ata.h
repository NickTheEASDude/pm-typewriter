#ifndef ATA_H
#define ATA_H
#include <stdint.h>
#include <stdbool.h>

#define ATA_PRIMARY 0x1F0
#define ATA_SECONDARY 0x170
#define ATA_PRIMARY_DCD 0x3F6
#define ATA_SECONDARY_DCD 0x376

#define ATA_REG_DATA 0
#define ATA_REG_COUNT 2
#define ATA_REG_LBA_LOW 3
#define ATA_REG_LBA_MID 4
#define ATA_REG_LBA_HIGH 5
#define ATA_REG_DRIVE 6
#define ATA_REG_STATUS 7
#define ATA_REG_CMD 7

#define ATA_STAT_ERR 0x1
#define ATA_STAT_DRQ 0x8
#define ATA_STAT_DF 0x20
#define ATA_STAT_BUSY 0x80

#define ATA_CMD_READ 0x20

typedef struct {
	uint16_t ioBase;
	uint16_t ctrlBase;
	bool isSlave;
	uint32_t sectorCount;
} ATA_disk;

bool ATA_read(const ATA_disk *disk, uint32_t startLBA, uint32_t sectorCount, void *const buf);

#endif
