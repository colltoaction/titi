/* Multiboot Header */
#define MULTIBOOT_MAGIC 0x1BADB002
#define MULTIBOOT_FLAGS (1 << 0) | (1 << 1)
#define MULTIBOOT_CHECKSUM -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

.section .multiboot
.align 4
.long MULTIBOOT_MAGIC
.long MULTIBOOT_FLAGS
.long MULTIBOOT_CHECKSUM

.section .text
.global _start
_start:
    /* Set up stack */
    mov $stack_top, %esp

    /* Call kernel */
    call kmain

    /* Hang */
halt:
    hlt
    jmp halt

.section .bss
.align 16
stack_bottom:
.skip 16384 /* 16 KiB */
stack_top:
