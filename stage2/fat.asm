bits	16
%define	BPB		 7C00h

loadKernelFAT: ; first section parses BPB, already loaded at 7C00h
	movzx	eax,WORD[BPB+0Eh]
	mov	DWORD[.fatStart],eax
	movzx	ecx,BYTE[BPB+10h]
	movzx	edx,WORD[BPB+16h]
	imul	ecx,edx
	add	eax,ecx
	mov	DWORD[.rootStart],eax
	movzx	ecx,WORD[BPB+11h]
	shl	ecx,5
	add	ecx,511
	shr	ecx,9
	mov	WORD[.rootSectors],cx
	add	eax,ecx
	mov	DWORD[.dataStart],eax
.findKernelBIN:
	mov	eax,DWORD[.rootStart]
	mov	DWORD[diskPacket.lba],eax
	mov	bp,WORD[.rootSectors]
.loop:	mov	cx,1
	mov	dl,BYTE[bootDsk]
	call	dskRead
	mov	ax,1000h
	mov	fs,ax
	xor	bx,bx
.entry:	cmp	BYTE[fs:bx],0
	je	.entryNotFound
	mov	si,.file
	mov	di,bx
	mov	cx,11
	cld
.cmp:	mov	al,BYTE[si]
	cmp	al,BYTE[fs:di]
	jne	.next
	inc	si
	inc	di
	loop	.cmp
	jmp	.readEntry
.next:	add	bx,32
	cmp	bx,512
	jb	.entry
	inc	DWORD[diskPacket.lba]
	dec	bp
	jnz	.loop
.entryNotFound:
	lea	si,WORD[.msg1]
	call	printMsg
	jmp	.fail
.readEntry:
	mov	ax,WORD[fs:bx+26]
	mov	WORD[.cluster],ax
.load:	movzx	eax,WORD[.cluster]
	sub	eax,2
	movzx	ecx,BYTE[BPB+0Dh]
	imul	eax,ecx
	add	eax,DWORD[.dataStart]
	mov	DWORD[diskPacket.lba],eax
	mov	dl,BYTE[bootDsk]
	call	dskRead
	call	unrealEnable
	movzx	ecx,BYTE[BPB+0Dh]
	shl	ecx,7
	mov	esi,BUF
	mov	edi,DWORD[kernDst]
	cld
	a32	rep	movsd
	mov	DWORD[kernDst],edi
	movzx	eax,WORD[.cluster]
	shr	eax,8
	add	eax,DWORD[.fatStart]
	mov	DWORD[diskPacket.lba],eax
	mov	cx,1
	mov	dl,BYTE[bootDsk]
	call	dskRead
	movzx	bx,BYTE[.cluster]
	shl	bx,1
	mov	ax,WORD[fs:bx]
	mov	WORD[.cluster],ax
	cmp	ax,0FFF8h
	jae	.done
	cmp	ax,2
	jae	.load
	jmp	.readFail
.done:	ret
.readFail:
	mov	si,.msg2
	call	printMsg
.fail:	cli
	hlt
	jmp	.fail
.rootStart:
	dd	0
.rootSectors:
	dw	0
.dataStart:
	dd	0
.fatStart:
	dd	0
.cluster:
	dw	0
.file:	db	"KERNEL  BIN"
.msg1:	db	"Couldn't find KERNEL.BIN",13,10,0
.msg2:	db	"Couldn't read KERNEL.BIN",13,10,0
