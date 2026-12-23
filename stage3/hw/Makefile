%_c.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

hw.a: hw_c.o uart_c.o ps2_c.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o
