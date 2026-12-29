#ifndef INTERRUPTS_H
#define INTERRUPTS_H
#include <stdint.h>

#define IOAPIC_ID 0x00
#define IOAPIC_VER 0x01
#define IOAPIC_ARB 0x02
#define IOAPIC_REDTBL(a) (0x10 + 2 * a)

typedef struct {
	uint32_t GSI;
	uint16_t flags;
} irq_t;

void irqEnable(uint8_t irq);
void irqDisable(uint8_t irq);

void sendEOI(void);

#endif
