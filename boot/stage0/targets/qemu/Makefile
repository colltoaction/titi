# QEMU Target for Titi (RISC-V)
# Part of Titi Stage 0 Bootstrap

# Toolchain
CC = riscv64-unknown-elf-gcc
LD = riscv64-unknown-elf-ld

# Flags for RV32I (Base Integer Instruction Set)
CFLAGS = -Wall -Wextra -pedantic -std=c11 -ffreestanding -nostdlib -march=rv32i -mabi=ilp32
LDFLAGS = -T riscv.ld -nostdlib

BINS = titi_qemu.elf

.PHONY: all run clean

all: $(BINS)

titi_qemu.elf: riscv_boot.o kernel.o
	$(CC) $(CFLAGS) $(LDFLAGS) riscv_boot.o kernel.o -o $@

riscv_boot.o: riscv_boot.S
	$(CC) $(CFLAGS) -c riscv_boot.S -o $@

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o $@

run: titi_qemu.elf
	@echo "# Booting Titi to QEMU (RISC-V)..."
	qemu-system-riscv32 -machine virt -bios none -kernel titi_qemu.elf -nographic

clean:
	rm -f *.o $(BINS)
