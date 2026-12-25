#include "kernel/progctl.h"
#include "kernel/globals.h"
#include "kernel/fat.h"
#include <stdbool.h>

bool loadProgram(const FAT_volume *vol, const char name[static 12]) {
	FAT_dirEntry file;
	return FAT_find(vol, name, &file)
		&& FAT_read(vol, &file, initLoad, PROGRAM_SIZE);
}
