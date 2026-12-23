EXTRA_QEMUFLAGS ?=
EXTRA_BOCHSFLAGS ?=
export
GLOBAL_INC = $(abspath $(dir $(lastword $(MAKEFILE_LIST))))/include
QEMU_I386 := qemu-system-i386
NASMFLAGS := -I$(CURDIR)/include -f elf -g -F dwarf
TRUNCATE := truncate
OBJCOPY := objcopy
CFLAGS = -I$(GLOBAL_INC) -MMD -MP -Wall -Wextra -g -m32 -ffreestanding -nostdlib -fno-pie -fno-pic -fno-builtin -fno-stack-protector -mgeneral-regs-only -fno-tree-loop-distribute-patterns
NASM := nasm
BOCHS := bochs
CAT := cat
DD := dd

DEPS := boot/boot.bin stage2/stage2.bin stage3/stage3.bin
.PHONY: all clean run FORCE

all: $(DEPS) disk.img

$(DEPS): FORCE
	$(MAKE) -C $(dir $@)

clean:
	@for dir in $(dir $(DEPS)); do \
		$(MAKE) -C $$dir clean; \
	\
	done
	$(RM) disk.img

disk.img: $(DEPS)
	$(RM) $@
	$(TRUNCATE) -s 100M $@
	$(CAT) $(DEPS) | $(DD) of=$@ conv=notrunc

run: disk.img
	$(QEMU_I386) $(EXTRA_QEMUFLAGS) -m 100M -drive if=ide,format=raw,file=$< -boot c
	@reset
debug: disk.img
	cd bochs && $(BOCHS) $(EXTRA_BOCHSFLAGS) -dbg_gui
FORCE:
