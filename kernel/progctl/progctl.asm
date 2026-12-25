global	execAddr
global	callAddr

section	.text
execAddr:
	jmp	[esp+4]

callAddr:
	push	ebp
	mov	ebp,esp
	push	ebx
	push	esi
	push	edi
	call	[ebp+8]
	pop	edi
	pop	esi
	pop	ebx
	leave
	ret
