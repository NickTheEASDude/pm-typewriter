%_c.o: %.c
	$(CC) $(KERNEL_CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(KERNEL_NASMFLAGS) -MD $(@:.o=.d) -MP -o $@ $<

progctl.a: progctl_c.o progctl_asm.o tss_asm.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o *.d

-include $(wildcard *.d)
