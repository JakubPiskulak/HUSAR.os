#include <stdint.h>

uint16_t* vga = (uint16_t*)0xB8000;
int pos = 0;

void putc(char c) {
    vga[pos++] = (0x0F << 8) | c;
}

void puts(const char* s) {
    while (*s) putc(*s++);
}

void kmain() {
    puts("HUSAR OS\n");
    puts("Kernel 32-bit OK\n");

    while (1) {
        asm volatile("hlt");
    }
}
