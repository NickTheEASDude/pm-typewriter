%include	"sys/memory.mac"
bits	32
org	PROGLOAD

_start:	mov	eax,1 ; SYS_OUTPUT
	lea	ebx,DWORD[.msg]
	mov	ecx,.len
	int	80h
	
	mov	eax,3 ; SYS_EXIT
	xor	ebx,ebx
	int	80h

.msg:	db	"Hellorld!",10
.len:	equ	$-.msg
