global	panic
extern	dumpRegisters

section	.text

; We have to brute force the register_t struct, since this isn't coming from an interrupt
panic:	; This function doesn't return, we don't worry about CDECL
	pushfd
	push	cs
	push	DWORD[esp+8]
	push	0
	pushad
	cli
	add	DWORD[esp+12],20 ; esp+12 is the .esp field, register_t is 16 bytes, account for 4 byte return
	mov	ebx,esp ; pointer to the register_t type
	mov	eax,DWORD[esp+52] ; message argument
	cld
	push	ebx
	push	eax
	call	dumpRegisters
.loop:	hlt
	jmp	.loop
