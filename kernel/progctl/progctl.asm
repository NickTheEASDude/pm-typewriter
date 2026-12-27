global	callAddr
global	progExit

section	.text
callAddr:
	pushad
	pushfd
	push	DWORD[exitESP]
	mov	DWORD[exitESP],esp
	call	DWORD[esp+44]
.return:cld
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
