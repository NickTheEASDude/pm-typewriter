EXTRA_QEMUFLAGS ?=
EXTRA_BOCHSFLAGS ?=
EXTRA_NASMFLAGS ?=
EXTRA_CFLAGS ?=
export
GLOBAL_INC = $(abspath $(dir $(lastword $(MAKEFILE_LIST))))/include
QEMU_I386 := qemu-system-i386
NASMFLAGS = -I$(CURDIR)/include -f elf -g -F dwarf
NASMFLAGS += $(EXTRA_NASMFLAGS)
TRUNCATE := truncate
OBJCOPY := objcopy
CFLAGS = -I$(GLOBAL_INC) -MMD -MP -Wall -Wextra -g -m32 -ffreestanding -nostdlib -fno-pie -fno-pic -fno-builtin -fno-stack-protector -mgeneral-regs-only -fno-tree-loop-distribute-patterns
CFLAGS += $(EXTRA_CFLAGS)
BOCHS := bochs
TOUCH := touch
MCOPY := mcopy
MKFS := mkfs
NASM := nasm
CAT := cat
DD := dd

.PHONY: all clean depclean run debug FORCE external/FORCE

DEPS := boot/boot.bin stage2/stage2.bin kernel/kernel.bin external/FORCE

all: $(DEPS) disk.img

$(DEPS): FORCE
	$(MAKE) -C $(dir $@)

clean:
	@for dir in $(dir $(DEPS)); do \
		$(MAKE) -C $$dir clean; \
	\
	done

depclean: clean
	$(RM) disk.img
	$(RM) disk.img.tmp

disk.img: $(DEPS)
	test $$(stat -c %s kernel/kernel.bin) -le $$((112 * 512))
	@test -f $@ || echo "GEN	disk.img"
	@test -f $@ || $(TRUNCATE) -s 100M $@.tmp
	@test -f $@ || $(MKFS) -t fat -F 16 -R 5 $@.tmp 
	@test -f $@ || mv $@.tmp $@
	$(DD) if=boot/boot.bin of=$@ bs=1 count=3 conv=notrunc
	$(DD) if=boot/boot.bin of=$@ bs=1 skip=62 seek=62 conv=notrunc
	$(DD) if=stage2/stage2.bin of=$@ bs=512 seek=1 conv=notrunc
	$(MCOPY) -o -i $@ kernel/kernel.bin ::KERNEL.BIN
	@echo "COPY	external/*.bin"
	@for a in $(wildcard external/*.bin); do \
		STRIPPED=$${a##*/}; \
		test -z $$STRIPPED && continue; \
		test $${#STRIPPED} -gt 12 && continue; \
		echo "$(MCOPY) -o -i $@ $$a ::$$STRIPPED"; \
		$(MCOPY) -o -i $@ $$a ::$$STRIPPED; \
	done
	$(TOUCH) $@

run: disk.img
	$(QEMU_I386) $(EXTRA_QEMUFLAGS) -m 100M -drive if=ide,format=raw,file=$< -boot c
	@reset
debug: disk.img
	cd bochs && $(BOCHS) $(EXTRA_BOCHSFLAGS) -dbg_gui
FORCE:
