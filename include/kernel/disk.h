#ifndef DISK_H
#define DISK_H
#include <stdint.h>
#include <stdbool.h>

#define DISK_SECTOR_SIZE 512

typedef enum {
	DISK_ATA
} diskSubsystem_t;

typedef struct {
	diskSubsystem_t type;
	const void *device;
} disk_t;

bool diskRead(const disk_t *disk, uint32_t lba, uint32_t count, void *buf);

#endif
