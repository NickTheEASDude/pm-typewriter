bits	16

; dl = disk to read, si = disk address packet, cx = sector count
dskRead:push	ax
	push	si
	mov	WORD[diskPacket.count],cx
	lea	si,WORD[diskPacket]
	mov	ah,42h
	stc
	int	13h
	jc	.fail
	pop	si
	pop	ax
	ret
.fail:	lea	si,WORD[.msg]
	call	printMsg
	cli
.loop:	hlt
	jmp	.loop

.msg:	db	"Disk read failed!",13,10,0
