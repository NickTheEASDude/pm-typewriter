org	7C00h
bits	16

entry:
	jmp	short	start16
	nop
times	87	db	0
start16:
	cli
	mov	ax,0
	mov	ds,ax
	mov	es,ax
	mov	ss,ax
	mov	ax,7C00h
	mov	sp,ax
	sti
	mov	BYTE[bootDsk],dl
.retry:	mov	si,disk
	mov	ah,42h
	mov	dl,BYTE[bootDsk]
	stc
	int	13h
	jc	.retry
	
	mov	dl,BYTE[bootDsk]
	jmp	far	0:7E00h

disk:	db	10h
	db	0
	dw	15
	dw	7E00h
	dw	0
	dd	01
	dd	0

bootDsk:db	0

pad:	times	510-($-entry)	db	0
	dw	0AA55h
