# iCE40 FPGA Target Makefile
# Part of Titi Stage 0 Bootstrap

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I.

BINS = uart_term titi_uart_blink

.PHONY: all titi clean synthesis_boot

all: $(BINS)

synthesis_boot:
	$(MAKE) -C ../.. targets/ice40/synthesis_boot
	cp ../../targets/ice40/synthesis_boot .

uart_term: uart_term.c
	$(CC) $(CFLAGS) $^ -o $@

titi_uart_blink: titi_uart_blink.c
	$(CC) $(CFLAGS) $^ -o $@

# Run the TITI LED sequence on EDU-FPGA
edu-titi: titi_uart_blink
	@echo "# Starting TITI LED REPL on EDU-FPGA"
	@echo "# Make sure your EDU-FPGA is connected to /dev/ttyUSB1"
	./titi_uart_blink /dev/ttyUSB1

# Interactive UART terminal
# Interactive UART terminal
term: uart_term
	@echo "# Opening UART terminal to /dev/ttyUSB1"
	./uart_term

# FPGA Synthesis targets using Yosys + nextpnr + icepack
synth-edu-fpga: titi_blink.v titi_blink_edu_fpga.pcf
	@echo "# Synthesizing for EDU-FPGA (iCE40-HX4K)"
	yosys -p "synth_ice40 -json titi_blink.json" titi_blink.v
	nextpnr-ice40 --hx4k --package tq144 --json titi_blink.json --pcf titi_blink_edu_fpga.pcf --asc titi_blink.asc
	icepack titi_blink.asc titi_blink.bin

synth-icestick: titi_blink.v titi_blink_icestick.pcf
	@echo "# Synthesizing for iCEStick (iCE40-HX1K)"
	yosys -p "synth_ice40 -json titi_blink.json" titi_blink.v
	nextpnr-ice40 --hx1k --package tq144 --json titi_blink.json --pcf titi_blink_icestick.pcf --asc titi_blink.asc
	icepack titi_blink.asc titi_blink.bin

synth-hx8k: titi_blink.v titi_blink_hx8k.pcf
	@echo "# Synthesizing for iCE40-HX8K Breakout Board"
	yosys -p "synth_ice40 -json titi_blink.json" titi_blink.v
	nextpnr-ice40 --hx8k --package ct256 --json titi_blink.json --pcf titi_blink_hx8k.pcf --asc titi_blink.asc
	icepack titi_blink.asc titi_blink.bin

# Flash bitstream to FPGA
flash: titi_blink.bin
	@echo "# Flashing bitstream to iCE40..."
	@if command -v iceprog >/dev/null 2>&1; then \
		iceprog titi_blink.bin; \
	else \
		echo "Error: iceprog not found. Install icestorm tools."; \
		echo "See WSL2_SETUP.md for instructions."; \
		exit 1; \
	fi

# Simulate with Icarus Verilog
simulate: titi_blink_tb.v titi_blink.v
	@echo "# Running simulation..."
	iverilog -DSIMULATION -o titi_blink_tb titi_blink_tb.v titi_blink.v
	vvp titi_blink_tb
	@echo "# To view waveform: gtkwave titi_blink.vcd"

clean:
	rm -f $(BINS) *.bin *.bit *.asc *.blif *.json titi_blink_tb *.vcd
