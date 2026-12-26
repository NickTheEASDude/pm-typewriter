%define	DEST	100000h
%define	BUF	10000h
%define	CHK	64

bits	16
org	7E00h

start16:mov	BYTE[bootDsk],dl
	mov	ax,2401h
	int	15h           ; enable A20 line (if it wasn't already)
	mov	si,500h
	call	getMemoryMap  ; Get memory map 
	mov	DWORD[mmapPtr],eax
	call	unrealEnable  ; enter unreal mode (to access high memory)
	call	loadKernelFAT ; Load kernel binary from FAT filesystem on boot disk
	cli
	lgdt	[gdtDesc]
	mov	eax,cr0
	or	al,1
	mov	cr0,eax
	jmp	far	8h:start32

bits	32
start32:mov	ax,10h
	mov	ds,ax
	mov	es,ax
	mov	fs,ax
	mov	gs,ax
	mov	ss,ax
	mov	esi,DWORD[mmapPtr]
	mov	esp,7E00h
	jmp	DEST


%include	"unreal.asm"
%include	"disk.asm"
%include	"fat.asm"
%include	"getmem.asm"
%include	"pmsg.asm"


mmapPtr:dd	0      ; buffer where pointer to memory map will be stored

gdt:	dq	0      ; entry 0 is always null

.entry1:	       ; code segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	9Bh    ; Code segment, ring 0, nonconforming, readable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

.entry2:               ; data segment entry
	dw	0FFFFh ; limit bits 15-0
	dw	0      ; base bits 15-0
	db	0      ; base bits 23-16
	db	93h    ; Data segment, ring 0, grows up, writeable
	db	0CFh   ; page granularity, 32 bit segment, limit bits 19-16
	db	0      ; base bits 31-24

gdtDesc:dw	gdtDesc-gdt-1 ; size of gdt minus 1
	dd	gdt           ; offset of gdt

bootDsk:db	0    ; boot disk number is in dl, will be stored here
kernDst:dd	DEST ; location in high memory where kernel is loaded to
sectors:dw	0    ; amount of sectors remaining to be read
chunk:	dw	0    ; DON'T RELY ON THE DAP FOR CHUNKS TO READ!

diskPacket:
.size:	db	10h      ; Size of packet, always 16 bytes
	db	0        ; Reserved, always 0
.count:	dw	0        ; Amount of sectors to transfer, 0 is a placeholder
.buf:	dw	0h,1000h ; Offset:segment of buffer to load to
.lba:	dq	16       ; LBA to start reading from

times	(512*4)-($-start16)	db 0	; pad to 4 sectors
