%define	IDT_ENTRIES	256
%define	IDT_SIZE	IDT_ENTRIES*8

bits	32
global	setupPIC
global	setupIDT
extern	cpuException
extern	cpuInterrupt
extern	sendEOI

%include	"kernel/pic.mac"

%macro	addID	3
	mov	edi,idt+((%2)*8)
	lea	eax,DWORD[%1]
	mov	WORD[edi],ax
	mov	WORD[edi+2],8h
	mov	BYTE[edi+4],0
	mov	BYTE[edi+5],80h|%3
	shr	eax,16
	mov	WORD[edi+6],ax
%endmacro

%macro	EXCEPTION_ENTRY	2
exception_%1:
%if	%2 == 0
	push	0
%endif
	pushad
	push	ds
	push	es
	push	fs
	push	gs
	push	%1
	mov	ax,10h
	mov	ds,ax
	mov	es,ax
	mov	fs,ax
	mov	gs,ax
	lea	eax,[esp+20]
	push	eax
	cld
	call	cpuException
	add	esp,8
	and	al,al
	jz	.return
	cli
.loop:	hlt
	jmp	.loop
.return:
	pop	gs
	pop	fs
	pop	es
	pop	ds
	popad
	add	esp,4
	iretd
%endmacro

%macro	INTERRUPT_ENTRY	2
interrupt_%1:
	push	0
	pushad
	push	ds
	push	es
	push	fs
	push	gs
	push	%1
	mov	ax,10h
	mov	ds,ax
	mov	es,ax
	mov	fs,ax
	mov	gs,ax
	lea	eax,[esp+20]
	push	eax
	cld
	call	cpuInterrupt
	add	esp,8
%if	%2 == 0
	call	sendEOI
%endif
	pop	gs
	pop	fs
	pop	es
	pop	ds
	popad
	add	esp,4
	iretd
%endmacro

section	.bss
align	16
idt:	resq	256

section	.data
idtDesc:
	dw	IDT_SIZE-1
	dd	idt

section	.text
setupPIC:
	pout	ICW1_INIT|ICW1_ICW4,PIC1_COMMAND
	io_wait
	pout	ICW1_INIT|ICW1_ICW4,PIC2_COMMAND
	io_wait
	pout	20h,PIC1_DATA
	io_wait
	pout	28h,PIC2_DATA
	io_wait
	pout	1<<CASCADE_IRQ,PIC1_DATA
	io_wait
	pout	CASCADE_IRQ,PIC2_DATA
	io_wait
	pout	ICW4_8086,PIC1_DATA
	io_wait
	pout	ICW4_8086,PIC2_DATA
	io_wait
	pout	0FFh,PIC1_DATA // We now mask both fully, because we're now using IO APIC
	pout	0FFh,PIC2_DATA
	ret

setupIDT:
	push	eax
	push	edi
%assign i 0
%rep	32 ; exceptions
	addID	exception_%+i,i,0Eh
%assign	i i+1
%endrep
	addID	exception_4,4,0EEh
%assign	i 0
%rep	16
	addID	interrupt_%+i,32+i,0Eh
%assign	i i+1
%endrep
	addID	interrupt_60h,80h,0EEh ; int 80h is accessed from ring 3
	addID	spurious_0FFh,0FFh,0Eh ; for spurious interrupts from the APIC
	lidt	DWORD[idtDesc]
	pop	edi
	pop	eax
	ret

section	.text.interrupts
%assign	i 0
%rep	32
%if	i == 8 || (i >= 10 && i <= 14) || i == 17 || i == 21 || i == 29 || i == 30
	EXCEPTION_ENTRY	i,1
%else
	EXCEPTION_ENTRY	i,0
%endif
%assign	i i+1
%endrep

%assign	i 0
%rep	16
	INTERRUPT_ENTRY	i,0
%assign	i i+1
%endrep

	INTERRUPT_ENTRY 60h,1 ; translates to 80h, this will be syscalls

spurious_0FFh:
	iret
