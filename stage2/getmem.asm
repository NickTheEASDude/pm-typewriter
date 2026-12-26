bits	16

; si = offset to load memory map to (segment is assumed 0)
; Returns pointer to start of map in eax. This should be passed to the OS
getMemoryMap:
	push	di
	push	ebx
	push	ecx
	push	edx
	push	es
	mov	di,si
	xor	ebx,ebx
	mov	es,ebx
	mov	DWORD[es:si],0
	add	di,4
.loop:	mov	edx,534D4150h
	mov	eax,0E820h
	mov	ecx,24
	mov	DWORD[es:di+20],1
	int	15h
	jc	.done
	inc	DWORD[es:si]
	or	ebx,ebx
	jz	.done
	add	di,24
	jmp	.loop
.done:	movzx	eax,si
	pop	es
	pop	edx
	pop	ecx
	pop	ebx
	pop	di
	ret
