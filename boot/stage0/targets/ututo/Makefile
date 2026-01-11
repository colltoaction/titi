# Ututo Target Makefile

# Configuration
UTUTO_SRC = $(PWD)/src
UTUTO_CONFIG = $(PWD)/config
UTUTO_BUILD = $(PWD)/build

# Toolchain
CC = gcc
AS = as
LD = ld

# Flags
CFLAGS = -m32 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -fno-builtin -nostdlib
LDFLAGS = -m elf_i386 -T linker.ld

# Supercompiler (from bin/titi or build/titi)
TITI_BIN = ../../../../bin/titi/titi
ifeq ($(wildcard $(TITI_BIN)),)
	TITI_BIN = ../../../../build/titi
endif

# Rootfs location (based on 00-config.sh)
ROOTFS = $(UTUTO_BUILD)/UtutoSimusolLibre-x86_64-2017-04/root

.PHONY: all build chroot clean run prep qrun

all: build titi_ututo.bin

$(UTUTO_BUILD):
	mkdir -p $@

titi_ututo.bin: boot.S kernel.c linker.ld
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o
	$(CC) $(CFLAGS) -c boot.S -o boot.o
	$(LD) $(LDFLAGS) boot.o kernel.o -o $@

build: $(UTUTO_BUILD)
	@echo "Starting Ututo Bootstrap..."
	# In a real implementation, 'make prep' would be run first
	# $(MAKE) chroot

prep:
	@echo "Preparing Ututo Base (Downloading Ubuntu ISO)..."
	# This uses the original scripts to download and extract
	cd $(UTUTO_SRC) && ./u1-downsoft.sh
	cd $(UTUTO_SRC) && ./u2-openprev.sh

chroot: $(UTUTO_BUILD)
	@echo "Entering Chroot Build..."
	@if [ -d "$(ROOTFS)" ]; then \
		echo "Using Supercompiler: $(TITI_BIN)"; \
		sudo cp $(TITI_BIN) $(ROOTFS)/bin/titi; \
		sudo cp $(UTUTO_SRC)/titi_build.sh $(ROOTFS)/root/; \
		sudo chmod +x $(ROOTFS)/bin/titi $(ROOTFS)/root/titi_build.sh; \
		sudo chroot $(ROOTFS) /bin/bash /root/titi_build.sh; \
	else \
		echo "Rootfs not found at $(ROOTFS)."; \
		echo "Run 'make prep' first or manually set up $(ROOTFS)."; \
	fi

run:
	@if [ -f "$(UTUTO_BUILD)/ututo.iso" ]; then \
		echo "Booting Ututo ISO in QEMU..."; \
		qemu-system-x86_64 -m 2G -smp 2 -cdrom $(UTUTO_BUILD)/ututo.iso -boot d -vga std -serial stdio; \
	else \
		$(MAKE) qrun; \
	fi

qrun: titi_ututo.bin
	@echo "Booting Titi Ututo Kernel in QEMU..."
	qemu-system-x86_64 -kernel titi_ututo.bin -nographic -serial stdio

clean:
	rm -rf $(UTUTO_BUILD) *.o titi_ututo.bin
