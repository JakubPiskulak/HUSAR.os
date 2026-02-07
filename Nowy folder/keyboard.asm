global keyboard_handler_asm
extern kbd_callback

keyboard_handler_asm:
    pusha
    in al, 0x60         ; odczyt klawisza
    push eax
    call kbd_callback
    pop eax
    mov al, 0x20
    out 0x20, al        ; koniec przerwania
    popa
    iretd
