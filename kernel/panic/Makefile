%_c.o: %.c
	$(CC) $(KERNEL_CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(KERNEL_NASMFLAGS) -MD $(@:.o=.d) -MP -o $@ $<

panic.a: panic_c.o panic_asm.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o *.d

-include $(wildcard *.d)
