OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH("i386")
ENTRY(kstart)

SECTIONS {
	. = 0x100000;
	.text : ALIGN(16) {
		KEEP(*(.text.start))
		*(.text .text.*)
	}
	.rodata : ALIGN(16) {
		*(.rodata .rodata.*)
	}
	.data : ALIGN(16) {
		*(.data .data.*)
		. = ALIGN(512);
	}
	.bss (NOLOAD) : ALIGN(16) {
		bssStart = .;
		. = ALIGN(4);
		*(.bss .bss.*)
		*(COMMON)
		bssEnd = .;
		
		. = ALIGN(16);
		stack = .;
		. += 0x50000;
		stackTop = .;
	}
	initCheck = 0x200000;
	progCheck = 0x300000;
	ASSERT(stackTop <= initCheck, "kernel overlaps program load area")
	/DISCARD/ : {
		*(.comment)
		*(.note*)
		*(.eh_frame*)
	}
}
