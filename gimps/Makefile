# GIMPS + TITI Supercompilation Makefile
# TITI Toolchain
TITI_BIN = ../bin
CC = $(TITI_BIN)/cc
SHELL = /bin/bash
MAKE = $(TITI_BIN)/make

# Build Configuration
CFLAGS = -O3 -Wall -Wextra
TARGET = mprime
WRAPPER = mprime_wrapper.c
GPU_TARGET = lucas_lehmer_gpu
GPU_DIR = ../boot/stage0/targets/nvidia
BUILD_DIR = mprime-build
LDFLAGS = -lcuda -lgmp -ldl

# Binaries
MPRIME_ORIG = mprime.original
MPRIME_GPU = mprime
LUCAS_LEHMER_GPU = $(GPU_DIR)/lucas_lehmer_gpu

.PHONY: all clean supercompile test test-gpu help

all: help

help:
	@echo "╔════════════════════════════════════════════════════════════╗"
	@echo "║         GIMPS + TITI Supercompilation Makefile            ║"
	@echo "╚════════════════════════════════════════════════════════════╝"
	@echo ""
	@echo "Targets:"
	@echo "  make supercompile    - Recompile mprime with GPU integration"
	@echo "  make test-gpu        - Test supercompiled Lucas-Lehmer GPU"
	@echo "  make test-known      - Test against known Mersenne primes"
	@echo "  make clean           - Remove build artifacts"
	@echo "  make help            - Show this help"
	@echo ""

# Build supercompiled lucas_lehmer_gpu
$(LUCAS_LEHMER_GPU): $(GPU_DIR)/lucas_lehmer_gpu.c
	@echo "[BUILD] Compiling supercompiled Lucas-Lehmer GPU..."
	@cd $(GPU_DIR) && $(MAKE) lucas_lehmer_gpu

# Create integrated mprime binary
supercompile: $(LUCAS_LEHMER_GPU)
	@echo ""
	@echo "╔════════════════════════════════════════════════════════════╗"
	@echo "║  Recompiling mprime with Supercompiled Lucas-Lehmer GPU   ║"
	@echo "╚════════════════════════════════════════════════════════════╝"
	@echo ""
	@echo "[1/4] Creating build directory..."
	@mkdir -p $(BUILD_DIR)
	@echo "[2/4] Copying mprime wrapper source..."
	@cp mprime_wrapper.c $(BUILD_DIR)/
	@echo "[3/4] Compiling wrapper binary..."
	@cd $(BUILD_DIR) && $(CC) $(CFLAGS) mprime_wrapper.c -o mprime-gpu || \
		(echo "  ✗ Failed to compile wrapper"; exit 1)
	@echo "  ✓ Wrapper compiled"
	@echo "[4/4] Installing supercompiled mprime..."
	@if [ -f $(MPRIME_GPU) ] && [ ! -f $(MPRIME_ORIG) ]; then \
		echo "  Backing up original mprime → mprime.original"; \
		cp $(MPRIME_GPU) $(MPRIME_ORIG); \
	fi
	@cp $(BUILD_DIR)/mprime-gpu $(MPRIME_GPU)
	@chmod +x $(MPRIME_GPU)
	@echo "  ✓ Installed as ./mprime"
	@echo ""
	@echo "✓ Build complete!"
	@echo ""
	@echo "Installation:"
	@echo "  Original mprime:  ./mprime.original"
	@echo "  New mprime:       ./mprime (with GPU support)"
	@echo "  GPU binary:       ../boot/stage0/targets/nvidia/lucas_lehmer_gpu"
	@echo ""
	@echo "Usage:"
	@echo "  ./mprime                    # Standard mprime operation"
	@echo "  ./mprime --gpu-test 31      # GPU-accelerated test for M(31)"
	@echo "  ./mprime --gpu-info         # Show GPU capabilities"
	@echo ""

# Test the GPU binary directly
test-gpu: $(LUCAS_LEHMER_GPU)
	@echo "Testing supercompiled Lucas-Lehmer GPU..."
	@$(LUCAS_LEHMER_GPU) 31

# Test against known Mersenne primes
test-known: $(LUCAS_LEHMER_GPU)
	@echo "╔════════════════════════════════════════════════════════════╗"
	@echo "║         Testing Known Mersenne Primes                     ║"
	@echo "╚════════════════════════════════════════════════════════════╝"
	@echo ""
	@echo "Testing M(31) - Expected: PRIME"
	@$(LUCAS_LEHMER_GPU) 31 | grep -E "(PRIME|COMPOSITE)"
	@echo ""
	@echo "Testing M(127) - Expected: PRIME"
	@$(LUCAS_LEHMER_GPU) 127 | grep -E "(PRIME|COMPOSITE)"
	@echo ""
	@echo "Testing M(11) - Expected: COMPOSITE"
	@$(LUCAS_LEHMER_GPU) 11 | grep -E "(PRIME|COMPOSITE)"
	@echo ""

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)
	@echo "✓ Clean complete"

# Deep clean - also restore original mprime
distclean: clean
	@echo "Restoring original mprime..."
	@if [ -f $(MPRIME_ORIG) ]; then \
		mv $(MPRIME_ORIG) $(MPRIME_GPU); \
		echo "✓ Original mprime restored"; \
	else \
		echo "No backup found - skipping restore"; \
	fi
