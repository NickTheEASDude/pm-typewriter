bits	32
global	kstart
global	diskSize
extern	tss0
extern	cstart
extern	stackTop
extern	enableTSS
extern	setupPIC
extern	setupUART
extern	setupIDT
extern	setupPS2
extern	bssStart
extern	bssEnd

section .data
gdt:	dq	0      ; entry 0 is always null

.entry1:	       ; kernel code segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	9Bh    ; Code segment, ring 0, nonconforming, readable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

.entry2:               ; kernel data segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	93h    ; Data segment, ring 0, grows up, writeable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

.entry3:	       ; user code segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	0FBh   ; Code segment, ring 3, conforming, readable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

.entry4:	       ; user data segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	0F3h   ; Data segment, ring 3, grows up, writeable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

.entry5:	       ; task state selector entry
	dw	104    ; limit bits 15-0
	dw	0      ; TSS entry address bits 15-0
	db	0      ; TSS entry address bits 23-16
	db	89h    ; System segment, task state selector, ring 0, 32 bit, available
	db	0      ; Byte granularity, limit bits 19-16
	db	0      ; TSS entry address bits 31-24
	
gdtDesc:dw	gdtDesc-gdt-1 ; size of gdt minus 1
	dd	gdt           ; offset of gdt

msg:	db	"Hello, world!",10
msgLen:	equ	$-msg

section	.text.start
kstart:	lgdt	[gdtDesc]
	jmp	far	08h:.reload
.reload:
	mov	ax,10h
	mov	ds,ax
	mov	es,ax
	mov	ss,ax
	lea	esp,DWORD[stackTop]
	mov	edi,bssStart
	mov	ecx,bssEnd
	sub	ecx,edi
	xor	eax,eax
	cld
	rep	stosb
	
	lea	eax,DWORD[tss0]
	mov	WORD[gdt.entry5+2],ax
	shr	eax,16
	mov	BYTE[gdt.entry5+4],al
	mov	BYTE[gdt.entry5+7],ah

	push	DWORD[esi] ; mapLength
	add	esi,4
	push	esi ; *map
	
	call	enableTSS
	call	setupPIC
	call	setupUART
	call	setupPS2
	call	setupIDT

	sti
	cld
	call	cstart
	
	cli
loop:	hlt
	jmp	loop
