.PHONY: all clean


SOURCES := $(wildcard *.asm)
TARGETS := $(patsubst %.asm, %.bin, $(SOURCES))

all: $(TARGETS)

%.bin: %.asm
	$(NASM) $(USER_NASMFLAGS) -MD $@.d -MP -f bin -o $@ $<

clean:
	$(RM) *.bin *.d

-include *.d
