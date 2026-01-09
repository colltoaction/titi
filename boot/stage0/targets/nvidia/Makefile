# NVIDIA RTX Target Makefile
# Part of Titi Stage 0 Bootstrap

TITI_BIN = ../../../../bin
CC = $(TITI_BIN)/cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I.

BINS = synthesis_cuda titi_cuda_run titi-cuda-cc
GPU_BINS = lucas_lehmer_gpu lucas_lehmer_posit

.PHONY: all run clean gpu

all: $(BINS)

gpu: $(GPU_BINS)

synthesis_cuda: synthesis_cuda.c
	$(CC) $(CFLAGS) $^ -o $@

titi_cuda_run: titi_cuda_run.c
	$(CC) $(CFLAGS) $^ -o $@ -ldl

titi-cuda-cc: titi_cuda_cc.c
	$(CC) $(CFLAGS) $^ -o $@ -ldl

# Supercompiled Lucas-Lehmer for GPU
lucas_lehmer_gpu: lucas_lehmer_gpu.c
	$(CC) $(CFLAGS) -O3 $^ -o $@ -lgmp -ldl

# Lucas-Lehmer with Posit arithmetic
lucas_lehmer_posit: lucas_lehmer_posit.c
	$(CC) $(CFLAGS) -O3 $^ -o $@ -lgmp -ldl

# Run the TITI RTX bootstrap sequence
run: all
	./synthesis_cuda titi.ptx
	./titi_cuda_run titi.ptx

# Run GPU supercompilation demonstration
demo: all
	./titi-cuda-cc --demo

# Test Lucas-Lehmer GPU
test-ll: lucas_lehmer_gpu
	@echo "Testing supercompiled Lucas-Lehmer on GPU..."
	./lucas_lehmer_gpu 31
	./lucas_lehmer_gpu 127

clean:
	rm -f $(BINS) $(GPU_BINS) *.ptx

