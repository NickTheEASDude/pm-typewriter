global	enableTSS
global	tss0
extern	memset

section	.text

enableTSS:
	push	ebp
	mov	ebp,esp
	push	104
	push	0
	lea	eax,DWORD[tss0]
	push	eax
	cld
	call	memset
	add	esp,12
	mov	WORD[tss0+8h],10h
	mov	WORD[tss0+66h],104
	mov	ax,28h
	ltr	ax
	leave
	ret



section	.bss
tss0:	resq	13 ; 104 bytes
