%_c.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(NASMFLAGS) -MD $(@:.o=.d) -MP -o $@ $<

io.a: vga_c.o serial_c.o io_c.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o *.d

-include $(wildcard *.d)
