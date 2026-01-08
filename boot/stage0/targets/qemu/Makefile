# QEMU Target for Titi (RISC-V)
# Part of Titi Stage 0 Bootstrap

# Toolchain
CC = riscv64-unknown-elf-gcc
LD = riscv64-unknown-elf-ld

# Flags for RV32I (Base Integer Instruction Set)

# Includes
CFLAGS = -Wall -Wextra -pedantic -std=c11 -ffreestanding -nostdlib -march=rv32im \
         -I. -Iinclude -I../../core -mabi=ilp32
LDFLAGS = -T riscv.ld -nostdlib

BINS = titi_qemu.elf

.PHONY: all run clean

all: $(BINS)

# Kernel Sources (Static/Supercompiled)
SRCS = riscv_boot.S kernel_static.c ../../core/sh_static_runtime.c ../../core/mini_libc.c

# Supercompiler Generator
GENERATOR_SRC = ../../supercompiler/generator.c ../../core/automata.c
GENERATOR = ../../supercompiler/generator

$(GENERATOR): $(GENERATOR_SRC)
	$(CC) -O2 -o $@ $(GENERATOR_SRC) -I../../core -I../../../../src/core -I../../gen

sh_static.h: $(GENERATOR)
	$(GENERATOR) > $@

titi_qemu.elf: $(SRCS) sh_static.h riscv.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@

# Old Dynamic Target (Reference)
# SRCS_DYN = riscv_boot.S kernel.c ../../core/sh_grammar.c ../../core/automata.c ../../core/mini_libc.co $@

run: titi_qemu.elf
	@echo "# Booting Titi to QEMU (RISC-V)..."
	qemu-system-riscv32 -machine virt -bios none -kernel titi_qemu.elf -nographic

clean:
	rm -f *.o $(BINS)
