DEPS := main/main.o interrupts/interrupts.a hw/hw.a memory/memory.a \
	io/io.a syscalls/syscalls.a fs/fs.a progctl/progctl.a \
	panic/panic.a
.PHONY: all clean FORCE

all: kernel.bin

$(DEPS): FORCE
	$(MAKE) -C $(dir $@)

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary $< $@

kernel.elf: $(DEPS) kernel.ld
	$(LD) --no-pie -T kernel.ld -Map=kernel.map -o $@ --start-group $(DEPS) --end-group

clean:
	@for dir in $(dir $(DEPS)); do \
		$(MAKE) -C $$dir clean; \
	\
	done
	$(RM) *.bin *.o *.map *.elf

FORCE:
