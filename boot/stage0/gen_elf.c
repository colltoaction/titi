#include <stdio.h>
#include <stdint.h>
#include <string.h>

// A minimal ELF64 generator for x86_64 Linux
// This follows the structure defined in elf.bnf

void generate_elf_hello(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;

    // ELF Header (64-byte)
    uint8_t e_ident[16] = {
        0x7f, 'E', 'L', 'F', 
        2, // class: 64-bit
        1, // data: little endian
        1, // version
        0, // osabi: System V
        0, // abiversion
        0,0,0,0,0,0,0 // pad
    };
    fwrite(e_ident, 1, 16, f);
    
    uint16_t e_type = 2; // ET_EXEC
    uint16_t e_machine = 0x3e; // x86-64
    uint32_t e_version = 1;
    uint64_t e_entry = 0x400078; // entry point
    uint64_t e_phoff = 64; // program header table offset
    uint64_t e_shoff = 0; // no section headers for now
    uint32_t e_flags = 0;
    uint16_t e_ehsize = 64;
    uint16_t e_phentsize = 56;
    uint16_t e_phnum = 1;
    uint16_t e_shentsize = 64;
    uint16_t e_shnum = 0;
    uint16_t e_shstrndx = 0;

    fwrite(&e_type, 2, 1, f);
    fwrite(&e_machine, 2, 1, f);
    fwrite(&e_version, 4, 1, f);
    fwrite(&e_entry, 8, 1, f);
    fwrite(&e_phoff, 8, 1, f);
    fwrite(&e_shoff, 8, 1, f);
    fwrite(&e_flags, 4, 1, f);
    fwrite(&e_ehsize, 2, 1, f);
    fwrite(&e_phentsize, 2, 1, f);
    fwrite(&e_phnum, 2, 1, f);
    fwrite(&e_shentsize, 2, 1, f);
    fwrite(&e_shnum, 2, 1, f);
    fwrite(&e_shstrndx, 2, 1, f);

    // Program Header (56-byte)
    uint32_t p_type = 1; // PT_LOAD
    uint32_t p_flags = 5; // R | X
    uint64_t p_offset = 0;
    uint64_t p_vaddr = 0x400000;
    uint64_t p_paddr = 0x400000;
    uint64_t p_filesz = 0x78 + 31; // header + code
    uint64_t p_memsz = 0x78 + 31;
    uint64_t p_align = 0x1000;

    fwrite(&p_type, 4, 1, f);
    fwrite(&p_flags, 4, 1, f);
    fwrite(&p_offset, 8, 1, f);
    fwrite(&p_vaddr, 8, 1, f);
    fwrite(&p_paddr, 8, 1, f);
    fwrite(&p_filesz, 8, 1, f);
    fwrite(&p_memsz, 8, 1, f);
    fwrite(&p_align, 8, 1, f);

    // Padding to reach entry point (optional if entry point matches offset)
    // Here 64 + 56 = 120 (0x78).
    
    // Code: x86_64 syscalls for "Hello\n"
    // mov rax, 1 (write)
    // mov rdi, 1 (stdout)
    // mov rsi, msg
    // mov rdx, 6 (len)
    // syscall
    // mov rax, 60 (exit)
    // xor rdi, rdi
    // syscall
    // msg: db 'Hello\n'
    
    uint8_t code[] = {
        0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1 (off 0)
        0x48, 0xc7, 0xc7, 0x01, 0x00, 0x00, 0x00, // mov rdi, 1 (off 7)
        0x48, 0x8d, 0x35, 0x15, 0x00, 0x00, 0x00, // lea rsi, [rip+0x15] (off 14, ends 21, target 42)
        0x48, 0xc7, 0xc2, 0x06, 0x00, 0x00, 0x00, // mov rdx, 6 (off 21)
        0x0f, 0x05,                               // syscall (off 28)
        0x48, 0xc7, 0xc0, 0x3c, 0x00, 0x00, 0x00, // mov rax, 60 (off 30)
        0x48, 0x31, 0xff,                         // xor rdi, rdi (off 37)
        0x0f, 0x05,                               // syscall (off 40)
        'H', 'e', 'l', 'l', 'o', '\n'             // msg (off 42)
    };
    fwrite(code, 1, sizeof(code), f);

    fclose(f);
}

int main() {
    generate_elf_hello("hello_bin");
    return 0;
}
