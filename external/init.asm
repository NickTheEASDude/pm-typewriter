%include	"sys/memory.mac"
org	PROGLOAD
bits	32

_start:	push	ebp
	mov	ebp,esp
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



msgBuf:	times	256	db	0
