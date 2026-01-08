#include <stdint.h>

#define PORT 0x3f8

static void outb(uint16_t port, uint8_t val) {
    __asm__ __volatile__ ( "outb %0, %1" : : "a"(val), "Nd"(port) );
}

static uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ __volatile__ ( "inb %1, %0" : "=a"(ret) : "Nd"(port) );
    return ret;
}

static void serial_init() {
    outb(PORT + 1, 0x00);    // Disable all interrupts
    outb(PORT + 3, 0x80);    // Enable DLAB (set baud rate divisor)
    outb(PORT + 0, 0x03);    // Set divisor to 3 (38400 baud)
    outb(PORT + 1, 0x00);
    outb(PORT + 3, 0x03);    // 8 bits, no parity, one stop bit
    outb(PORT + 2, 0xC7);    // Enable FIFO, clear them, with 14-byte threshold
    outb(PORT + 4, 0x0B);    // IRQs enabled, RTS/DSR set
}

static int is_transmit_empty() {
    return inb(PORT + 5) & 0x20;
}

static void write_serial(char a) {
    while (is_transmit_empty() == 0);
    outb(PORT, a);
}

static void print_serial(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        write_serial(s[i]);
    }
}

void kmain(void) {
    serial_init();
    print_serial("\n# Titi QEMU Boot\n");
    print_serial("# Morse: T I T I\n");
    
    while(1) {
        // T (-)
        print_serial("- ");
        // I (..)
        print_serial(".. ");
        // T (-)
        print_serial("- ");
        // I (..)
        print_serial(".. \n");
        
        for (volatile int i = 0; i < 10000000; i++); // Simple delay
    }
}
