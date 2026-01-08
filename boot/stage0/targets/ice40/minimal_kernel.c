#include <stdint.h>
#include "../../core/mini_libc.h"

// iCE40 Memory Map
#define UART_BASE 0x10000000
#define UART_DATA 0x00
#define UART_STAT 0x04

static inline void mmio_write(uintptr_t reg, uint8_t val) {
    *((volatile uint32_t *)(UART_BASE + reg)) = val;
}

static inline uint8_t mmio_read(uintptr_t reg) {
    uint32_t v = *((volatile uint32_t *)(UART_BASE + reg));
    return (uint8_t)v;
}

static int is_receive_ready() {
    return mmio_read(UART_STAT) & 0x02;
}

static int serial_getc() {
    if (is_receive_ready()) {
        return mmio_read(UART_DATA);
    }
    return -1;
}

static void serial_putc(char c) {
    mmio_write(UART_DATA, c);
}

void kputc(char c) {
    if (c == '\n') serial_putc('\r');
    serial_putc(c);
}

void kmain(void) {
    // Direct MMIO Blink (if mapped?) 
    // Our soc_memory.v maps 0x1000xxxx to IO.
    // Address 0x10000004 reads status. Write might control something?
    // We added debug_leds = mem_addr[3:0] in soc_memory.v
    // So reading/writing different addresses flickers LEDs.
    
    // Send "Hi"
    serial_putc('H');
    serial_putc('i');
    serial_putc('\n');

    while(1) {
        int c = serial_getc();
        if (c != -1) {
            serial_putc(c); // Echo
        }
        
        // Blink logic via memory access patterns? 
        // Or just trust UART echo.
    }
}
