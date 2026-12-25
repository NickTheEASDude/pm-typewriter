bits	16

; dl = disk to read, cx is sector count
dskRead:mov	WORD[diskPacket.count],cx
	lea	si,[diskPacket]
	mov	ah,42h
	stc
	int	13h
	jc	.fail
	ret
.fail:	cli
	hlt
	jmp	.fail

