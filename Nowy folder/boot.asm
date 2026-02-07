[BITS 16]
[ORG 0x7C00]

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    mov si, bootmsg
    call print

    mov si, kernelmsg
    call print

hang:
    hlt
    jmp hang

print:
    lodsb
    or al, al
    jz .ret
    mov ah, 0x0E
    int 0x10
    jmp print
.ret:
    ret

bootmsg   db "HUSAR OS BOOT OK", 13, 10, 0
kernelmsg db "KERNEL START OK", 0

times 510 - ($ - $$) db 0
dw 0xAA55
