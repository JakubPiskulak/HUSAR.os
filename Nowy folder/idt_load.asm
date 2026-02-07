global load_idt
load_idt:
    mov eax, [esp+4] ; wskaźnik do IDT
    lidt [eax]
    ret
