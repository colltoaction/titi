#include <stdint.h>

/* x86 Serial Port (COM1) */
#define COM1 0x3F8

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    asm volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void serial_init() {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

void kputc(char c) {
    if (c == '\n') {
        while (!(inb(COM1 + 5) & 0x20));
        outb(COM1, '\r');
    }
    while (!(inb(COM1 + 5) & 0x20));
    outb(COM1, c);
}

void kputs(const char *s) {
    while (*s) kputc(*s++);
}

void kmain(void) {
    serial_init();
    kputs("\nGW-BASIC 1.10\n");
    kputs("(C) Copyright Microsoft 1983\n");
    kputs("62940 Bytes free\n");
    kputs("Ok\n");

    while(1) {
        if (inb(COM1 + 5) & 0x01) {
            char c = inb(COM1);
            if (c == '\r') {
                kputc('\n');
                kputs("Ok\n");
            } else {
                kputc(c);
            }
        }
    }
}
