org 	200000h
bits	32

_start:	push	ebp
	mov	ebp,esp
	push	ebx
	push	esi
	mov	eax,0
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
	pop	esi
	pop	ebx
	mov	eax,0
	leave
	ret



msgBuf:	times	256	db	0
