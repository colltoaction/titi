# QEMU Target for Titi
# Part of Titi Stage 0 Bootstrap

CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -ffreestanding -nostdlib -m32
LD = ld
LDFLAGS = -T linker.ld -m elf_i386

BINS = titi_qemu.bin

.PHONY: all run clean

all: $(BINS)

titi_qemu.bin: boot.o kernel.o
	$(LD) $(LDFLAGS) boot.o kernel.o -o $@

boot.o: boot.S
	$(CC) $(CFLAGS) -c boot.S -o $@

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o $@

run: titi_qemu.bin
	@echo "# Booting Titi to QEMU..."
	qemu-system-i386 -kernel titi_qemu.bin -nographic -serial stdio

clean:
	rm -f *.o $(BINS)
