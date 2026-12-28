EXTRA_QEMUFLAGS ?=
EXTRA_BOCHSFLAGS ?=
DISK_IMG := disk.img
export
KERNEL_NASMFLAGS ?=
USER_NASMFLAGS ?=
KERNEL_CFLAGS ?=
USER_CFLAGS ?=
GLOBAL_INC = $(abspath $(dir $(lastword $(MAKEFILE_LIST))))/include
QEMU_I386 := qemu-system-i386

SHARED_NASMFLAGS := -I$(GLOBAL_INC)
override KERNEL_NASMFLAGS += $(SHARED_NASMFLAGS) -f elf -g -F dwarf
override USER_NASMFLAGS += $(SHARED_NASMFLAGS)

SHARED_CFLAGS := -std=gnu11 -I$(GLOBAL_INC) -MMD -MP -Wall -Wextra -g -m32 -ffreestanding -nostdlib -fno-pie -fno-pic -fno-stack-protector -mgeneral-regs-only
override KERNEL_CFLAGS += $(SHARED_CFLAGS) -fno-builtin -fno-tree-loop-distribute-patterns
override USER_CFLAGS += $(SHARED_CFLAGS)

TRUNCATE := truncate
OBJCOPY := objcopy
BOCHS := bochs
TOUCH := touch
MCOPY := mcopy
MKFS := mkfs
NASM := nasm
CAT := cat
DD := dd

.PHONY: all diskUpdate loaderUpdate kernelUpdate userUpdate loader kernel user clean depclean run debug FORCE user/FORCE

LOADER_DEPS := boot/boot.bin stage2/stage2.bin
KERNEL_DEPS := kernel/kernel.bin
USER_DEPS := user/FORCE

ALL_DEPS := $(LOADER_DEPS) $(KERNEL_DEPS) $(USER_DEPS)

all: diskUpdate

$(ALL_DEPS): FORCE
	$(MAKE) -C $(dir $@)

clean:
	@for dir in $(dir $(ALL_DEPS)); do \
		$(MAKE) -C $$dir clean; \
	\
	done

depclean: clean
	$(RM) $(DISK_IMG)


$(DISK_IMG):
	$(TRUNCATE) -s 100M $@
	$(MKFS) -t fat -F 16 -R 5 -n "BLTOS" $@

loaderUpdate: $(DISK_IMG) $(LOADER_DEPS)
	$(DD) if=boot/boot.bin of=$< bs=1 count=3 conv=notrunc
	$(DD) if=boot/boot.bin of=$< bs=1 skip=62 seek=62 conv=notrunc
	$(DD) if=stage2/stage2.bin of=$< bs=512 seek=1 conv=notrunc

kernelUpdate: $(DISK_IMG) $(KERNEL_DEPS)
	test $$(stat -c %s kernel/kernel.bin) -le $$((112 * 512))
	@for a in $(KERNEL_DEPS); do \
		STRIPPED=$${a##*/}; \
		test -z $$STRIPPED && continue; \
		test $${#STRIPPED} -gt 12 && continue; \
		echo "$(MCOPY) -o -i $< $$a ::$$STRIPPED"; \
		$(MCOPY) -o -i $< $$a ::$$STRIPPED || exit 1; \
	done

userUpdate: $(DISK_IMG) $(USER_DEPS)
	@for a in $(wildcard user/*.bin); do \
		STRIPPED=$${a##*/}; \
		test -z $$STRIPPED && continue; \
		test $${#STRIPPED} -gt 12 && continue; \
		echo "$(MCOPY) -o -i $< $$a ::$$STRIPPED"; \
		$(MCOPY) -o -i $< $$a ::$$STRIPPED || exit 1; \
	done

diskUpdate: loaderUpdate kernelUpdate userUpdate

loader: $(LOADER_DEPS)
kernel: $(KERNEL_DEPS)
user: $(USER_DEPS)

run: all
	$(QEMU_I386) $(EXTRA_QEMUFLAGS) -m 100M -drive if=ide,format=raw,file=$(DISK_IMG) -boot c
	@reset
debug: all
	cd bochs && $(BOCHS) $(EXTRA_BOCHSFLAGS) -dbg_gui
FORCE:
