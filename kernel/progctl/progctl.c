#include "kernel/progctl.h"
#include "kernel/globals.h"
#include "kernel/fat.h"
#include "sys/memory.h"
#include <stdbool.h>

int loadProgram(const FAT_volume *vol, const char *name, void *address) {
	FAT_dirEntry file;
	if (!FAT_find(vol, name, &file)) return 1;
	if (!FAT_read(vol, &file, address, PROGRAM_SIZE)) return 2;
	return 0;
}
