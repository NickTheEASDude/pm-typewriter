%_c.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

%_asm.o: %.asm
	$(NASM) $(NASMFLAGS) -MD $(@:.o=.d) -MP -o $@ $<

memory.a: memory_c.o ringbuf_c.o acpi_c.o
	$(AR) scrT $@ $^

.PHONY: clean
clean:
	$(RM) *.a *.o *.d

-include $(wildcard *.d) 
