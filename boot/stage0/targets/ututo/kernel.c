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
    outb(COM1 + 1, 0x00);    // Disable all interrupts
    outb(COM1 + 3, 0x80);    // Enable DLAB (set baud rate divisor)
    outb(COM1 + 0, 0x03);    // Set divisor to 3 (lo byte) 38400 baud
    outb(COM1 + 1, 0x00);    //                  (hi byte)
    outb(COM1 + 3, 0x03);    // 8 bits, no parity, one stop bit
    outb(COM1 + 2, 0xC7);    // Enable FIFO, clear them, with 14-byte threshold
    outb(COM1 + 4, 0x0B);    // IRQs enabled, RTS/DSR set
}

int is_transmit_empty() {
    return inb(COM1 + 5) & 0x20;
}

void write_serial(char a) {
    while (is_transmit_empty() == 0);
    outb(COM1, a);
}

void kputc(char c) {
    if (c == '\n') write_serial('\r');
    write_serial(c);
}

void kputs(const char *s) {
    while (*s) kputc(*s++);
}

void kmain(void) {
    serial_init();
    kputs("\n# Titi Ututo Boot (x86_64)\n");
    kputs("# Architecture: x86_64\n");
    kputs("# Status: Stage 0 Bootstrap Initialized\n");
    kputs("# Shell ready. Type commands.\n");
    kputs("ututo$ ");

    while(1) {
        // Echo loop for now
        if (inb(COM1 + 5) & 0x01) {
            char c = inb(COM1);
            if (c == '\r') {
                kputc('\n');
                kputs("ututo$ ");
            } else {
                kputc(c);
            }
        }
    }
}
