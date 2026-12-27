%include	"sys/memory.mac"
org	INITLOAD
bits	32

_start:	push	ebp
	mov	ebp,esp
	mov	eax,3
	xor	ebx,ebx
	int	80h
	mov	eax,2
	lea	ebx,[file]
	mov	ecx,0
	int	80h
.top:	mov	eax,0
	lea	ebx,[msgBuf]
	mov	ecx,256
	int	80h
	lea	esi,[msgBuf]
	xor	ecx,ecx
.loop:	lodsb
	or	al,al
	jz	.done
	inc	ecx
	jmp	.loop
.done:	mov	eax,1
	lea	ebx,[msgBuf]
	int	80h
	jmp	.top

file:	db	"prog.bin"
msgBuf:	times	256	db	0
