# Titi Stage 0 Makefile - Modular Bootstrap System
# Organized by boot stages and target platforms

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I. -Icore -Itargets/ice40 -Igen
LEX = flex
YACC = bison

# Generated files directory
GEN_DIR = gen
$(GEN_DIR):
	mkdir -p $(GEN_DIR)

# PCF Parser (generated from grammars)
PCF_LEX = $(GEN_DIR)/pcf.lex.c
PCF_YACC = $(GEN_DIR)/pcf.tab.c
PCF_YACC_H = $(GEN_DIR)/pcf.tab.h

$(PCF_LEX): grammars/hardware/pcf.l $(PCF_YACC_H) | $(GEN_DIR)
	$(LEX) -o $@ $<

$(PCF_YACC) $(PCF_YACC_H): grammars/hardware/pcf.y | $(GEN_DIR)
	$(YACC) -d $< -o $(PCF_YACC)

# Shell Parser (generated)
SH_LEX = $(GEN_DIR)/sh.lex.c
SH_YACC = $(GEN_DIR)/sh.tab.c
SH_YACC_H = $(GEN_DIR)/sh.tab.h

$(SH_LEX): ../../grammars/sh.l $(SH_YACC_H) | $(GEN_DIR)
	$(LEX) -o $@ $<

$(SH_YACC) $(SH_YACC_H): ../../grammars/sh.y | $(GEN_DIR)
	$(YACC) -d $< -o $(SH_YACC) --name-prefix=sh_

# Core bootstrap utilities
CORE_DIR = core
CORE_BINS = $(CORE_DIR)/bnf_boot

# Target-specific builds
ICE40_DIR = targets/ice40
ICE40_BINS = $(ICE40_DIR)/synthesis_boot $(ICE40_DIR)/uart_term $(ICE40_DIR)/titi_uart_blink

QEMU_DIR = targets/qemu
QEMU_BINS = $(QEMU_DIR)/titi_qemu.bin

UTUTO_DIR = targets/ututo
GWBASIC_DIR = targets/gwbasic

NVIDIA_DIR = targets/nvidia
NVIDIA_BINS = $(NVIDIA_DIR)/synthesis_cuda $(NVIDIA_DIR)/titi_cuda_run

ARM64_DIR = targets/arm64
I386_DIR = targets/i386
X86_64_DIR = targets/x86_64

ALL_BINS = $(CORE_BINS) $(ICE40_BINS) $(QEMU_BINS) $(NVIDIA_BINS)

.PHONY: all core ice40 qemu nvidia ututo gwbasic titi flash clean

all: core ice40 qemu nvidia ututo gwbasic

# Core bootstrap stage
core: $(CORE_BINS)

$(CORE_DIR)/bnf_boot: $(CORE_DIR)/bnf_boot.c $(CORE_DIR)/automata.c
	$(CC) $(CFLAGS) $^ -o $@

# iCE40 FPGA target
ice40: $(CORE_BINS)
	$(MAKE) -C $(ICE40_DIR) all

# QEMU target
qemu: $(CORE_BINS)
	$(MAKE) -C $(QEMU_DIR) all

# NVIDIA Target
nvidia: $(CORE_BINS)
	$(MAKE) -C $(NVIDIA_DIR) all

# Ututo Target
ututo: $(CORE_BINS)
	$(MAKE) -C $(UTUTO_DIR) all

# GW-BASIC Target
gwbasic: $(CORE_BINS)
	$(MAKE) -C $(GWBASIC_DIR) all

# ARM64/M1 Target
arm64: $(CORE_BINS)
	$(MAKE) -C $(ARM64_DIR) all

# i386 Target
i386: $(CORE_BINS)
	$(MAKE) -C $(I386_DIR) all

# x86_64 Target
x86_64: $(CORE_BINS)
	$(MAKE) -C $(X86_64_DIR) all

all_targets: ice40 qemu nvidia arm64 i386 x86_64 ututo gwbasic

# Run Titi in QEMU
qrun: qemu
	$(MAKE) -C $(QEMU_DIR) run

# Grammar-driven boot sequences
qboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/qemu/02_build.yaml

nboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/nvidia/02_build.yaml

iboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/ice40/02_load.yaml

aboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/common/01_env.yaml
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/arm64/03_rapidhash.yaml
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/arm64/02_build.yaml
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/arm64/04_run.yaml

# Granular boot sequence
boot_all: core ice40 qemu nvidia arm64
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../boot.yaml

uboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/ututo/02_build.yaml

gboot: core
	cd $(CORE_DIR) && ./bnf_boot ../grammars/core/run.bnf --input ../../stages/gwbasic/02_build.yaml

# Flash target for FPGA bitstream generation
flash: core ice40
	cd $(CORE_DIR) && ./bnf_boot ../grammars/hardware/verilog.bnf
	cd $(ICE40_DIR) && ./synthesis_boot blink.bin
	@echo "# To flash the board, run: iceprog $(ICE40_DIR)/blink.bin"

# Validations
test-rapidhash-common:
	$(MAKE) -C common/rapidhash run

test-rapidhash-x86_64: x86_64
	$(MAKE) -C $(X86_64_DIR) run

test-rapidhash-arm64: arm64
	$(MAKE) -C $(ARM64_DIR) run

clean:
	rm -f $(ALL_BINS) $(ICE40_DIR)/*.bin $(QEMU_DIR)/*.elf $(QEMU_DIR)/*.bin
	rm -rf $(GEN_DIR) $(CORE_DIR)/*.o
