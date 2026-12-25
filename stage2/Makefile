.PHONY: all clean
all: stage2.bin
stage2.bin: stage2.asm
	$(NASM) -MD stage2.bin.d -MP -f bin -o $@ $<

clean:
	$(RM) *.bin *.d

-include stage2.bin.d
