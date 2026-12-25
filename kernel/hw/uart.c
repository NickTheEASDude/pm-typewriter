#include "kernel/hw.h"
#define PORT 0x3F8
void setupUART(void);

void setupUART(void) {
	outb(PORT + 1, 0);
	outb(PORT + 3, 0x80);
	outb(PORT, 3);
	outb(PORT + 1, 0);
	outb(PORT + 3, 3);
	outb(PORT + 2, 0xC7);
	outb(PORT + 4, 0xB);
	outb(PORT + 1, 1);
}
