# Titi Stage 0 Makefile - Modular Bootstrap System
# Organized by boot stages and target platforms

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I. -Icore -Itargets/ice40 -Igen
LEX = flex
YACC = bison

# Generated files directory
# PCF Parser (generated from grammars)
PCF_LEX = $(GEN_DIR)/pcf.lex.c
PCF_YACC = $(GEN_DIR)/pcf.tab.c
PCF_YACC_H = $(GEN_DIR)/pcf.tab.h

$(PCF_LEX): grammars/pcf.l $(PCF_YACC_H) | $(GEN_DIR)
	$(LEX) -o $@ $<

$(PCF_YACC) $(PCF_YACC_H): grammars/pcf.y | $(GEN_DIR)
	$(YACC) -d $< -o $(PCF_YACC)

# Shell Parser (generated)
SH_LEX = $(GEN_DIR)/sh.lex.c
SH_YACC = $(GEN_DIR)/sh.tab.c
SH_YACC_H = $(GEN_DIR)/sh.tab.h

$(SH_LEX): grammars/sh.l $(SH_YACC_H) | $(GEN_DIR)
	$(LEX) -o $@ $<

$(SH_YACC) $(SH_YACC_H): grammars/sh.y | $(GEN_DIR)
	$(YACC) -d $< -o $(SH_YACC) --name-prefix=sh_

# Core bootstrap utilities
CORE_DIR = core
CORE_BINS = $(CORE_DIR)/bnf_boot

# Target-specific builds
ICE40_DIR = targets/ice40
ICE40_BINS = $(ICE40_DIR)/synthesis_boot $(ICE40_DIR)/uart_term $(ICE40_DIR)/titi_uart_blink

QEMU_DIR = targets/qemu
QEMU_BINS = $(QEMU_DIR)/titi_qemu.bin

NVIDIA_DIR = targets/nvidia
NVIDIA_BINS = $(NVIDIA_DIR)/synthesis_cuda $(NVIDIA_DIR)/titi_cuda_run

ALL_BINS = $(CORE_BINS) $(ICE40_BINS) $(QEMU_BINS) $(NVIDIA_BINS)

.PHONY: all core ice40 qemu nvidia titi flash clean

all: core ice40 qemu nvidia

# Core bootstrap stage
core: $(CORE_BINS)

$(CORE_DIR)/bnf_boot: $(CORE_DIR)/bnf_boot.c $(CORE_DIR)/automata.c
	$(CC) $(CFLAGS) $^ -o $@

# iCE40 FPGA target
ice40: $(ICE40_BINS)

# Parser object files
PCF_OBJS = $(GEN_DIR)/pcf.tab.o $(GEN_DIR)/pcf.lex.o $(CORE_DIR)/pcf_util.o
VL_OBJS  = $(GEN_DIR)/verilog.tab.o $(GEN_DIR)/verilog.lex.o $(CORE_DIR)/verilog_util.o

# PCF Parser Rules
$(GEN_DIR)/pcf.tab.o: $(PCF_YACC) | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(GEN_DIR)/pcf.lex.o: $(PCF_LEX) | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(CORE_DIR)/pcf_util.o: $(CORE_DIR)/pcf_util.c $(CORE_DIR)/pcf_util.h | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Verilog Parser Rules
VL_LEX = $(GEN_DIR)/verilog.lex.c
VL_YACC = $(GEN_DIR)/verilog.tab.c
VL_YACC_H = $(GEN_DIR)/verilog.tab.h

$(VL_LEX): grammars/verilog.l $(VL_YACC_H) | $(GEN_DIR)
	$(LEX) -o $@ $<

$(VL_YACC) $(VL_YACC_H): grammars/verilog.y | $(GEN_DIR)
	$(YACC) -d $< -o $(VL_YACC)

$(GEN_DIR)/verilog.tab.o: $(VL_YACC) | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(GEN_DIR)/verilog.lex.o: $(VL_LEX) | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(CORE_DIR)/verilog_util.o: $(CORE_DIR)/verilog_util.c $(CORE_DIR)/verilog_util.h | $(GEN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(ICE40_DIR)/synthesis_boot: $(ICE40_DIR)/synthesis_boot.c $(PCF_OBJS) $(VL_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(ICE40_DIR)/uart_term: $(ICE40_DIR)/uart_term.c
	$(CC) $(CFLAGS) $^ -o $@

$(ICE40_DIR)/titi_uart_blink: $(ICE40_DIR)/titi_uart_blink.c
	$(CC) $(CFLAGS) $^ -o $@

# QEMU target
qemu: $(QEMU_BINS)

# Shell Objects for QEMU
# Using sh_grammar.c (Categorical Grammar) instead of Bison
SH_OBJS = $(CORE_DIR)/sh_grammar.o $(CORE_DIR)/automata.o $(CORE_DIR)/mini_libc.o

QEMU_CFLAGS = -march=rv32im -mabi=ilp32 -mcmodel=medany -ffreestanding -nostartfiles -nodefaultlibs -Itargets/qemu/include -Icore -I../../src/core -Igen

$(CORE_DIR)/sh_grammar.o: $(CORE_DIR)/sh_grammar.c | $(GEN_DIR)
	riscv64-unknown-elf-gcc $(QEMU_CFLAGS) -c $< -o $@

$(CORE_DIR)/automata.o: $(CORE_DIR)/automata.c | $(GEN_DIR)
	riscv64-unknown-elf-gcc $(QEMU_CFLAGS) -c $< -o $@

$(CORE_DIR)/mini_libc.o: $(CORE_DIR)/mini_libc.c | $(GEN_DIR)
	riscv64-unknown-elf-gcc $(QEMU_CFLAGS) -c $< -o $@

$(QEMU_DIR)/titi_qemu.elf: $(QEMU_DIR)/riscv_boot.S $(QEMU_DIR)/kernel.c $(QEMU_DIR)/linker.ld $(SH_OBJS)
	riscv64-unknown-elf-gcc $(QEMU_CFLAGS) -T $(QEMU_DIR)/linker.ld -o $@ \
	$(QEMU_DIR)/riscv_boot.S $(QEMU_DIR)/kernel.c $(SH_OBJS) -lgcc

$(QEMU_DIR)/titi_qemu.bin: $(QEMU_DIR)/titi_qemu.elf
	riscv64-unknown-elf-objcopy -O binary $< $@

# NVIDIA Target
nvidia: $(NVIDIA_BINS)

$(NVIDIA_DIR)/synthesis_cuda: $(NVIDIA_DIR)/synthesis_cuda.c
	$(CC) $(CFLAGS) $^ -o $@

$(NVIDIA_DIR)/titi_cuda_run: $(NVIDIA_DIR)/titi_cuda_run.c
	$(CC) $(CFLAGS) $^ -o $@ -ldl

# Run the TITI LED sequence on connected iCE40
titi: $(ICE40_DIR)/titi_uart_blink
	@echo "# Starting TITI LED sequence (Morse: T I T I)"
	@echo "# Make sure your iCE40 is connected to /dev/ttyUSB1"
	cd $(ICE40_DIR) && ./titi_uart_blink

# Run Titi in QEMU
qrun: qemu
	qemu-system-riscv32 -M virt -bios none -kernel $(QEMU_DIR)/titi_qemu.elf -nographic

# Grammar-driven QEMU boot
qboot: core qemu
	cd $(CORE_DIR) && ./bnf_boot ../grammars/qemu_boot.bnf --exec qemu_bootstrap

# Grammar-driven NVIDIA boot
nboot: core nvidia
	cd $(CORE_DIR) && ./bnf_boot ../grammars/nvidia_boot.bnf --exec nvidia_bootstrap

# Grammar-driven iCE40 boot
iboot: core ice40
	cd $(CORE_DIR) && ./bnf_boot ../grammars/run.bnf --input ../targets/ice40/titi_boot_ice40.yaml

# Flash target for FPGA bitstream generation
flash: core ice40
	cd $(CORE_DIR) && ./bnf_boot ../grammars/verilog.bnf
	cd $(ICE40_DIR) && ./synthesis_boot blink.bin
	@echo "# To flash the board, run: iceprog $(ICE40_DIR)/blink.bin"

clean:
	rm -f $(ALL_BINS) $(ICE40_DIR)/*.bin $(QEMU_DIR)/*.elf $(QEMU_DIR)/*.bin
	rm -rf $(GEN_DIR) $(CORE_DIR)/*.o

