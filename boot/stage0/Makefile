# Titi Stage 0 Makefile - FPGA Chainloader

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I.

ALL = bnf_boot synthesis_boot uart_term

all: $(ALL)

bnf_boot: bnf_boot.c automata.c
	$(CC) $(CFLAGS) $^ -o $@

synthesis_boot: synthesis_boot.c
	$(CC) $(CFLAGS) $^ -o $@

uart_term: uart_term.c
	$(CC) $(CFLAGS) $^ -o $@

# Dummy target for flashing - requires iceprog or similar for now
flash: synthesis_boot bnf_boot
	./bnf_boot grammars/verilog.bnf
	./synthesis_boot blink.bin
	@echo "# To flash the board, run: iceprog blink.bin"

clean:
	rm -f $(ALL) *.bin
