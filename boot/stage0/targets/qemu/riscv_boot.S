/* RISC-V Boot Code for QEMU 'virt' machine */
.section .text.init
.global _start

_start:
    /* Disable interrupts (Optional, assumed disabled on reset) */
    /* csrw mie, zero */
    
    /* Setup stack pointer */
    /* Stack grows down from 0x80100000 (1MB into RAM) */
    li sp, 0x80100000
    
    /* Jump to C code */
    call kmain
    
    /* Halt */
halt:
    wfi
    j halt
