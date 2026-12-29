#include "kernel/ps2.h"
#include "kernel/memory.h"
#include "kernel/hw.h"
#include "kernel/io.h"
#include "kernel/scancodes.h"
#include "kernel/ringbuf.h"
#include "sys/device.h"
#include <stdint.h>
#include <stdbool.h>

typedef enum {
	STATE_NORMAL,
	STATE_RELEASE,
	STATE_EXTEND,
	STATE_EXTEND_RELEASE
} ps2state_t;

static ps2state_t state = STATE_NORMAL;
static const uint8_t *transPoint = translation;
static bool lShift = false;
static bool rShift = false;
static bool caps = false;
static bool capsToggle = true;

static inline void ps2Wait(void) {
	while (inb(0x64) & 2);
}

static void ps2CMD(uint8_t cmd) {
	ps2Wait();
	outb(0x64, cmd);
}

static void ps2Write(uint8_t data) {
	ps2Wait();
	outb(0x60, data);
}

static uint8_t ps2ReadInternal(void) {
	while (!(inb(0x64) & 1));
	return inb(0x60);
}

void readPS2(intrbuf_t *buf) {
	while (inb(0x64) & 1) {
		const uint8_t scancode = inb(0x60);
		ibufPush(buf, scancode);
	}
}

void setupPS2(void) {
	ps2CMD(0xAD);
	ps2CMD(0xA7);
	while (inb(0x64) & 1)
		inb(0x60);

	ps2CMD(0x20);
	uint8_t config = ps2ReadInternal();
	config &= 0b10111100;
	ps2CMD(0xAA);
	if (ps2ReadInternal() != 0x55) {
		kputs("WARNING: PS/2 self-test failed, keyboard will not work.\n", DEVICE_ALL);
		return;
	}
	config |= 1;
	ps2CMD(0x60);
	ps2Write(config);
	ps2CMD(0xAE);
}

static char ps2State(uint8_t scancode) {
	switch (state) {
	case STATE_NORMAL:
		switch (scancode) {
		case 0xE0:
			state = STATE_EXTEND;
			return 0;
		case 0xF0:
			state = STATE_RELEASE;
			return 0;
		case 0x58:
			caps ^= capsToggle;
			capsToggle = false;
			return 0;
		case 0x12:
		case 0x59:
			if (scancode == 0x12)
				lShift = true;
			if (scancode == 0x59)
				rShift = true;
			transPoint = translationUpper;
			return 0;
		default:;
			char character = transPoint[scancode];
			const bool isLetter = (character | 0x20) >= 'a' && (character | 0x20) <= 'z';
			if (caps && isLetter) character ^= 0x20;
			return character;
		}
	case STATE_RELEASE:
		switch (scancode) {
		case 0x12:
			lShift = false;
			break;
		case 0x58:
			capsToggle = true;
			break;
		case 0x59:
			rShift = false;
			break;
		}
		if (!lShift && !rShift)
			transPoint = translation;
		state = STATE_NORMAL;
		return 0;

	case STATE_EXTEND:
		if (scancode == 0xF0) {
			state = STATE_EXTEND_RELEASE;
			return 0;
		}
		state = STATE_NORMAL;
		switch (scancode) {
		case 0x4A:
			return '/';
		case 0x5A:
			return '\n';
		case 0x71:
			kputs(" \b", DEVICE_VGA);
			return 0;
#if 0 // i'm disabling this at the moment because it's causing more harm than good now that i've refactored a bunch of code
		case 0x75:
			ksetCursor('A');
			return 0;
		case 0x72:
			ksetCursor('B');
			return 0;
		case 0x6B:
			ksetCursor('D');
			return 0;
		case 0x74:
			ksetCursor('C');
			return 0;
#endif
		}
		return 0;
	
	case STATE_EXTEND_RELEASE:
		state = STATE_NORMAL;
		return 0;
	}
	return 0;
}

bool ps2ToChar(intrbuf_t *ringBuf, char *out) {
	uint8_t scancode;
	while (ibufPop(ringBuf, &scancode)) {
		char character = ps2State(scancode);
		if (character) {
			*out = character;
			return true;
		}
	}
	return false;
}
