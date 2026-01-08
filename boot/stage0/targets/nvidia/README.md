# Titi NVIDIA RTX Target - Stage 0 Bootstrap

This directory contains the Stage 0 bootstrap implementation for NVIDIA GPUs. It enables Titi to utilize available RTX hardware early in the boot sequence without requiring a full CUDA installation.

## Components

1.  **synthesis_cuda.c**: A minimal "synthesis" engine that generates PTX (Parallel Thread Execution) code. In Stage 0, this translates Titi's intermediate representations directly into PTX strings.
2.  **titi_cuda_run.c**: A lean C runner that uses the **CUDA Driver API** (`libcuda.so`) to:
    *   Initialize the GPU.
    *   JIT-compile the PTX source at runtime.
    *   Allocate GPU memory.
    *   Launch the kernel and retrieve results.
3.  **nvidia_boot.bnf**: The grammatical definition of the bootstrap sequence.

## Why Driver API?

By using the Driver API via `dlopen` and `dlsym`, we avoid dependencies on:
*   `nvcc` (The NVIDIA CUDA Compiler)
*   `ptxas` (The PTX Assembler)
*   The CUDA Toolkit headers and libraries

This follows the Titi philosophy of bootstrapping from minimal "Genesis" tools.

## Usage

From the root of the repository:

```bash
make -C boot/stage0 nboot
```

This will:
1. Compile the Stage 0 BNF parser (`bnf_boot`).
2. Build the NVIDIA targets.
3. Execute the `nvidia_bootstrap` rule defined in `grammars/nvidia_boot.bnf`.

## Result

If everything is working correctly, you should see:
```
# Launching Titi CUDA Kernel...
# Result: 40 + 2 = 42
# TITI RTX BOOTSTRAP SUCCESSFUL!
```

## References

- [CUDA Driver API](https://docs.nvidia.com/cuda/cuda-driver-api/index.html)
- [CUDA Binary Utilities](https://docs.nvidia.com/cuda/pdf/CUDA_Binary_Utilities.pdf)
