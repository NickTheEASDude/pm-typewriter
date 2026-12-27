#include "kernel/progctl.h"
#include "kernel/globals.h"
#include "kernel/fat.h"
#include "sys/memory.h"
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char *name) {
	FAT_dirEntry file;
	return FAT_find(vol, name, &file)
		&& FAT_read(vol, &file, (uint8_t *) INITLOAD, PROGRAM_SIZE);
}
