# NVIDIA RTX Target Makefile
# Part of Titi Stage 0 Bootstrap

CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I.

BINS = synthesis_cuda titi_cuda_run titi-cuda-cc

.PHONY: all run clean

all: $(BINS)

synthesis_cuda: synthesis_cuda.c
	$(CC) $(CFLAGS) $^ -o $@

titi_cuda_run: titi_cuda_run.c
	$(CC) $(CFLAGS) $^ -o $@ -ldl

titi-cuda-cc: titi_cuda_cc.c
	$(CC) $(CFLAGS) $^ -o $@ -ldl

# Run the TITI RTX bootstrap sequence
run: all
	./synthesis_cuda titi.ptx
	./titi_cuda_run titi.ptx

# Run GPU supercompilation demonstration
demo: all
	./titi-cuda-cc --demo

clean:
	rm -f $(BINS) *.ptx
