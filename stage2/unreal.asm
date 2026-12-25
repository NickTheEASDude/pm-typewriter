bits	16

unrealEnable:
	cli
	push	ds
	push	es
	push	bx
	push	eax
	lgdt	[gdtDesc]
	mov	eax,cr0
	or	al,1
	mov	cr0,eax
	jmp	short	.pmode
.pmode:	mov	bx,10h
	mov	ds,bx
	mov	es,bx
	and	al,0FEh
	mov	cr0,eax
	jmp	short	.unreal
.unreal:pop	eax
	pop	bx
	pop	es
	pop	ds
	sti
	ret
