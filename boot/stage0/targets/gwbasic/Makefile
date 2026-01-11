# GW-BASIC Target Makefile

# Toolchain
CC = gcc
AS = as
LD = ld

# Flags
CFLAGS = -m32 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -fno-builtin -nostdlib
LDFLAGS = -m elf_i386 -T linker.ld

.PHONY: all build run clean

all: titi_gwbasic.bin

titi_gwbasic.bin: boot.S kernel.c linker.ld
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o
	$(CC) $(CFLAGS) -c boot.S -o boot.o
	$(LD) $(LDFLAGS) boot.o kernel.o -o $@

build: titi_gwbasic.bin

run: titi_gwbasic.bin
	@echo "# Booting Titi GW-BASIC in QEMU (x86)..."
	qemu-system-x86_64 -kernel titi_gwbasic.bin -nographic -serial stdio

clean:
	rm -f *.o titi_gwbasic.bin
