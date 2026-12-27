%include	"sys/memory.mac"
bits	32
org	PROGLOAD

_start: mov	eax,DWORD[.msg]
	mov	eax,1
	lea	ebx,DWORD[.msg]
	mov	ecx,.len
	int	80h
	mov	ebx,0DEADBEEFh
	mov	esi,ebx
	mov	edi,ebx
	mov	ebp,ebx
	mov	eax,3
	xor	ebx,ebx
	int	80h

.msg:	db	"Hellorld!",10
.len:	equ	$-.msg
