bits	16

; si = pointer to string to print, null-terminated
printMsg:
	push	si
	push	ax
	push	bx
	cld
.loop:	lodsb
	or	al,al
	jz	.done
	mov	bh,0
	mov	ah,0Eh
	int	10h
	jmp	.loop
.done:	pop	bx
	pop	ax
	pop	si
	ret	
