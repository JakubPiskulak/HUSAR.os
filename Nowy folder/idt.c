#include "idt.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC_EOI      0x20

idt_entry_t idt[256];
idt_ptr_t idt_ptr;

extern void keyboard_handler_asm();

void set_idt_entry(int n, uint32_t handler) {
    idt[n].offset_low = handler & 0xFFFF;
    idt[n].selector = 0x08;  // segment kodu
    idt[n].zero = 0;
    idt[n].type_attr = 0x8E; // przerwanie 32-bit
    idt[n].offset_high = (handler >> 16) & 0xFFFF;
}

void idt_init() {
    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = (uint32_t)&idt;

    for (int i = 0; i < 256; i++)
        set_idt_entry(i, 0);

    // IRQ1 → klawiatura
    set_idt_entry(33, (uint32_t)keyboard_handler_asm);

    extern void load_idt(uint32_t);
    load_idt((uint32_t)&idt_ptr);

    // włącz PIC
    asm volatile ("sti");
}
