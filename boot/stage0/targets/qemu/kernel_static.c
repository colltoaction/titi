#include <stdint.h>
#include "mini_libc.h"

// Shell hooks
extern void sh_grammar_init();
extern void sh_run_command(char *cmd);

#ifdef ICE40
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

static void serial_init() {
    // No init needed for FGPA soft-core uart
}

static int is_transmit_empty() {
    // Status Bit 0: TX Ready
    return mmio_read(UART_STAT) & 0x01;
}

static int is_receive_ready() {
    // Status Bit 1: RX Ready
    return mmio_read(UART_STAT) & 0x02;
}

static void write_serial(char a) {
    while (is_transmit_empty() == 0);
    mmio_write(UART_DATA, a);
}

static int serial_getc() {
    if (is_receive_ready()) {
        return mmio_read(UART_DATA);
    }
    return -1;
}

#else
// QEMU Maps (Default)
#define UART0_BASE 0x10000000
// ... repeated from original kernel.c ...
// Register Offsets
#define UART_RBR 0x00 // Receiver Buffer Register (Read)
#define UART_THR 0x00 // Transmitter Holding Register (Write)
#define UART_DLL 0x00 // Divisor Latch Low (Write, DLAB=1)
#define UART_IER 0x01 // Interrupt Enable Register
#define UART_DLM 0x01 // Divisor Latch High (Write, DLAB=1)
#define UART_FCR 0x02 // FIFO Control Register
#define UART_LCR 0x03 // Line Control Register
#define UART_MCR 0x04 // Modem Control Register
#define UART_LSR 0x05 // Line Status Register

static inline void mmio_write(uintptr_t reg, uint8_t val) {
    *((volatile uint8_t *)(UART0_BASE + reg)) = val;
}

static inline uint8_t mmio_read(uintptr_t reg) {
    return *((volatile uint8_t *)(UART0_BASE + reg));
}

static void serial_init() {
    mmio_write(UART_IER, 0x00);
    mmio_write(UART_LCR, 0x80);
    mmio_write(UART_DLL, 0x03);
    mmio_write(UART_DLM, 0x00);
    mmio_write(UART_LCR, 0x03);
    mmio_write(UART_FCR, 0xC7);
    mmio_write(UART_MCR, 0x0B);
}

static int is_transmit_empty() {
    return mmio_read(UART_LSR) & 0x20;
}

static void write_serial(char a) {
    while (is_transmit_empty() == 0);
    mmio_write(UART_THR, a);
}

static int serial_getc() {
    if (mmio_read(UART_LSR) & 0x01) {
        return mmio_read(UART_RBR);
    }
    return -1;
}
#endif

void kputc(char c) {
    if (c == '\n') write_serial('\r');
    write_serial(c);
}

void kmain(void) {
    serial_init();
    
    #ifdef ICE40
    printf("\n# Titi iCE40 SoC Boot\n");
    #else
    printf("\n# Titi QEMU Boot (RISC-V) - Categorical Grammar Shell\n");
    #endif
    
    printf("# Architecture: riscv32\n");
    
    // sh_grammar_init(); // Static runtime init handles printing, or valid stub
    // wait, sh_static_runtime.c implements sh_grammar_init().
    sh_grammar_init();
    
    printf("# Shell ready. Type commands.\n");
    printf("titi$ ");

    char line[256];
    int pos = 0;

    while(1) {
        int c = serial_getc();
        if (c != -1) {
            char ch = (char)c;
            if (ch == '\r' || ch == '\n') {
                kputc('\n'); 
                line[pos] = 0;
                
                if (pos < 255) {
                    line[pos] = '\n';
                    line[pos+1] = 0;
                } else {
                    line[254] = '\n';
                    line[255] = 0; 
                }

                sh_run_command(line);
                
                pos = 0;
                printf("titi$ ");
            } else if (ch == 0x7F || ch == 0x08) { 
                if (pos > 0) {
                    pos--;
                    kputc('\b');
                    kputc(' ');
                    kputc('\b');
                }
            } else {
                if (pos < 254) {
                    line[pos++] = ch;
                    kputc(ch); 
                }
            }
        }
    }
}
