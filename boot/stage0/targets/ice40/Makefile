# iCE40 FPGA Target Makefile
# Part of Titi Stage 0 Bootstrap

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I.

# RISC-V Cross Compiler
RVCC = riscv64-unknown-elf-gcc
RVOBJCOPY = riscv64-unknown-elf-objcopy
RV_CFLAGS = -march=rv32i -mabi=ilp32 -mcmodel=medany -ffreestanding -nostartfiles -nodefaultlibs \
            -Os -ffunction-sections -fdata-sections \
            -I../qemu/include -I../../core -I../../../../src/core -I../../gen -DICE40

# Firmware Objects
# FW_SRCS = start.S ../qemu/kernel.c ../../core/sh_grammar.c ../../core/automata.c ../../core/mini_libc.c
# Using Static Shell Runtime (Supercompiled)
FW_SRCS = start.S ../qemu/kernel.c ../../core/sh_static_runtime.c ../../core/mini_libc.c

.PHONY: all titi clean synthesis_boot fw synth-soc flash-soc

all: uart_term synthesis_boot fw synth-soc

# Firmware Rules
fw: titi_ice40.hex

titi_ice40.elf: $(FW_SRCS) linker.ld
	$(RVCC) $(RV_CFLAGS) -Wl,--gc-sections -T linker.ld -o $@ $(FW_SRCS) -lgcc

titi_ice40.bin: titi_ice40.elf
	$(RVOBJCOPY) -O binary $< $@

titi_ice40.hex: titi_ice40.bin
	# Convert binary to hex 32-bit words for Verilog $readmemh
	hexdump -v -e '1/4 "%08x" "\n"' $< > $@

synthesis_boot:
	$(MAKE) -C ../.. targets/ice40/synthesis_boot

uart_term: uart_term.c
	$(CC) $(CFLAGS) $^ -o $@

# Run the standard TITI REPL on EDU-FPGA
edu-titi: uart_term
	@echo "# Starting standard TITI REPL on EDU-FPGA"
	@echo "# Make sure your EDU-FPGA is connected and flashed with titi_blink.bin"
	./uart_term /dev/ttyUSB1

# FPGA Synthesis targets
SOC_SRCS = titi_soc.v cpu/riscv_core.v cpu/soc_memory.v

synth-soc: $(SOC_SRCS) titi_blink_edu_fpga.pcf titi_ice40.hex
	@echo "# Synthesizing Titi SoC for EDU-FPGA..."
	# We rely on soc_memory.v having $readmemh("titi_ice40.hex", ram) which we will add.
	yosys -p "read_verilog $(SOC_SRCS); synth_ice40 -top titi_soc -json titi_soc.json"
	nextpnr-ice40 --hx4k --package tq144 --json titi_soc.json --pcf titi_blink_edu_fpga.pcf --asc titi_soc.asc
	icepack titi_soc.asc titi_soc.bin

# Flash bitstream to FPGA
flash: titi_blink.bin
	iceprog titi_blink.bin

flash-soc: titi_soc.bin
	iceprog titi_soc.bin

clean:
	rm -f uart_term synthesis_boot *.bin *.bit *.asc *.blif *.json titi_blink_tb *.vcd *.hex *.elf *.o
