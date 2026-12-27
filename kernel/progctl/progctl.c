#include "kernel/progctl.h"
#include "kernel/globals.h"
#include "kernel/fat.h"
#include "sys/memory.h"
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char *name, void *address) {
	FAT_dirEntry file;
	return FAT_find(vol, name, &file)
		&& FAT_read(vol, &file, address, PROGRAM_SIZE);
}
