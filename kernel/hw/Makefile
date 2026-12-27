%_c.o: %.c
	$(CC) $(KERNEL_CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(KERNEL_NASMFLAGS) -MD $(@:.o=.d) -MP -o $@ $<

hw.a: hw_c.o uart_c.o ps2_c.o ata_c.o disk_c.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o *.d

-include $(wildcard *.d)
