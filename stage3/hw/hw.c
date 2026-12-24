#include "kernel/hw.h"
#include <stdint.h>

uint8_t inb(uint16_t port) {
	uint8_t result;
	asm volatile ("inb %w1, %b0" : "=a" (result) : "Nd" (port));
	return result;
}

void outb(uint16_t port, uint8_t val) {
	asm volatile ("outb %b0, %w1" :: "a" (val), "Nd" (port) : "memory");
}

uint16_t inw(uint16_t port) {
	uint16_t result;
	asm volatile ("inw %w1, %w0" : "=a" (result) : "Nd" (port));
	return result;
}

void outw(uint16_t port, uint16_t val) {
	asm volatile ("outw %w0, %w1" :: "a" (val), "Nd" (port) : "memory");
}
