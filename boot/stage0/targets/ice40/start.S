.section .text
.global _start

_start:
    # Init Stack Pointer to Top of RAM (8KB = 0x2000)
    li sp, 0x2000
    
    # Jump to C kmain
    call kmain
    
loop:
    j loop
