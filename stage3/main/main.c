#include "kernel/io.h"
#include "kernel/vga.h"
#include "kernel/serial.h"
#include "kernel/hw.h"
#include "kernel/ps2.h"
#include "kernel/ringbuf.h"
#include "sys/device.h"
#include <stdint.h>

intrbuf_t sCharBuf;
intrbuf_t vScanBuf;

void cstart(void) {
	sCharBuf.head = 0;
	sCharBuf.tail = 0;
	sCharBuf.inhibit = false;
	vScanBuf.head = 0;
	vScanBuf.tail = 0;
	vScanBuf.inhibit = false;
	kputs("Hellorld!\n", DEVICE_ALL);
	for (;;) {
		char vgaChar;
		while (ps2ToChar(&vScanBuf, &vgaChar))
			kputc(vgaChar, DEVICE_VGA);
		uint8_t serialChar;
		while (ibufPop(&sCharBuf, &serialChar)) {
			switch (serialChar) {
			case '\r':
				kputc('\n', DEVICE_SERIAL);
				break;
			case '\b':
			case 0x7F: // DEL
				kputs("\b \b", DEVICE_SERIAL);
				break;
			default:
				kputc(serialChar, DEVICE_SERIAL);
			}
		}
		
		asm volatile ("cli");
		if (vScanBuf.inhibit) {
			outb(0x21, inb(0x21) & ~0x02);
			vScanBuf.inhibit = false;
		}
		
		if (sCharBuf.inhibit) {
			outb(0x3FC, inb(0x3FC) | 0x02);
			sCharBuf.inhibit = false;
		}
		if (vScanBuf.head == vScanBuf.tail && sCharBuf.head == sCharBuf.tail)
			asm volatile ("sti; hlt");
		else
			asm volatile ("sti");
	}
}
