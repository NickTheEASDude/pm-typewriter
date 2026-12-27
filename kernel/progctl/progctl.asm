global	callAddr
global	progExit
extern	tss0

section	.text
callAddr:
	pushad
	pushfd
	push	DWORD[exitESP]
	push	DWORD[tss0+4]
	mov	DWORD[exitESP],esp
	mov	DWORD[tss0+4],esp
	mov	ebx,DWORD[esp+48]
	lea	edx,DWORD[ebx+100000h]
	mov	ax,23h
	mov	ds,ax
	mov	es,ax
	mov	fs,ax
	mov	gs,ax
	push	23h
	push	edx
	pushfd
	or	DWORD[esp],200h
	push	1Bh
	push	ebx
	iretd
.return:cld
	mov	cx,10h
	mov	ds,cx
	mov	es,cx
	mov	fs,cx
	mov	gs,cx
	pop	DWORD[tss0+4]
	pop	DWORD[exitESP]
	mov	DWORD[esp+32],eax
	popfd
	popad
	ret
	
progExit:
	mov	eax,DWORD[esp+4]
	mov	esp,DWORD[exitESP]
	jmp	callAddr.return

section	.data
exitESP:dd	0
