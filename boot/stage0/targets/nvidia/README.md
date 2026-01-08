# Titi NVIDIA RTX Target - Stage 0 Bootstrap

This directory contains the Stage 0 bootstrap implementation for NVIDIA GPUs. It enables Titi to utilize available RTX hardware early in the boot sequence without requiring a full CUDA installation.

## Components

1.  **synthesis_cuda.c**: A minimal "synthesis" engine that generates PTX (Parallel Thread Execution) code. In Stage 0, this translates Titi's intermediate representations directly into PTX strings.
2.  **titi_cuda_run.c**: A lean C runner that uses the **CUDA Driver API** (`libcuda.so`) to:
    *   Initialize the GPU.
    *   JIT-compile the PTX source at runtime.
    *   Allocate GPU memory.
    *   Launch the kernel and retrieve results.
3.  **titi-cuda-cc**: A supercompiling compiler that demonstrates GPU-accelerated program optimization using Futamura projections.
4.  **nvidia_boot.bnf**: The grammatical definition of the bootstrap sequence.

## Why Driver API?

By using the Driver API via `dlopen` and `dlsym`, we avoid dependencies on:
*   `nvcc` (The NVIDIA CUDA Compiler)
*   `ptxas` (The PTX Assembler)
*   The CUDA Toolkit headers and libraries

This follows the Titi philosophy of bootstrapping from minimal "Genesis" tools.

## Usage

### Basic RTX Bootstrap

From the root of the repository:

```bash
make -C boot/stage0 nboot
```

Or directly from this directory:

```bash
make run
```

This will:
1. Compile the Stage 0 BNF parser (`bnf_boot`).
2. Build the NVIDIA targets.
3. Execute the `nvidia_bootstrap` rule defined in `grammars/nvidia_boot.bnf`.

**Expected Output:**
```
# Launching Titi CUDA Kernel...
# GPU Boot Message: TITI: - .. - ..
# TITI RTX BOOT SUCCESSFUL!
```

### GPU Supercompilation Demo

Run the supercompilation demonstration:

```bash
make demo
```

Or:

```bash
./titi-cuda-cc --demo
```

**Expected Output:**
```
╔════════════════════════════════════════════════════════════╗
║  TITI-CUDA-CC: GPU Supercompilation Demonstration         ║
║  Futamura First Projection on RTX 2050                    ║
╚════════════════════════════════════════════════════════════╝

📝 Original Program:
   fact(5)

⚡ Supercompiled Program:
   120

🔧 Generated PTX Code Comparison:
   Generic:     557 bytes
   Specialized: 311 bytes (44.2% reduction)

🚀 Executing on GPU...

   Generic Kernel Result:     120
   Specialized Kernel Result: 120

✅ Verification: PASSED (both compute 5! = 120)

💡 Supercompilation Benefits:
   • Compile-time evaluation eliminates runtime loops
   • Smaller code size reduces memory pressure
   • Direct constant loading is faster than computation
   • Demonstrates Futamura's First Projection
```

## Supercompilation Theory

### Futamura Projections

The **Futamura projections** describe how partial evaluation can be used to derive compilers:

1. **First Projection**: `specialize(interpreter, program) = compiled_program`
   - Specializing an interpreter with a fixed program produces compiled code
   - **Demo**: Our factorial(5) example pre-computes 120 at compile-time

2. **Second Projection**: `specialize(specializer, interpreter) = compiler`
   - Specializing a specializer with an interpreter produces a compiler

3. **Third Projection**: `specialize(specializer, specializer) = compiler_generator`
   - Specializing a specializer with itself produces a compiler generator

### GPU Implementation

**titi-cuda-cc** implements the first Futamura projection by:

1. **Parsing** expressions into an AST (Abstract Syntax Tree)
2. **Partial Evaluation**: Computing constant subexpressions at compile-time
3. **PTX Generation**: Producing optimized GPU kernels
4. **Execution**: Running both generic and specialized versions for comparison

The demonstration shows:
- **Generic Kernel**: Performs factorial computation with loops on GPU
- **Specialized Kernel**: Pre-computed result loaded as a constant
- **Code Size Reduction**: 44.2% smaller specialized code
- **Correctness**: Both produce identical results (120)

## Architecture

```
┌─────────────────┐
│  Input Program  │  fact(5)
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Partial Eval    │  Futamura First Projection
│ (Supercompile)  │  Compute: 5! = 120
└────────┬────────┘
         │
    ┌────┴────┐
    ▼         ▼
┌────────┐ ┌──────────┐
│Generic │ │Optimized │
│  PTX   │ │   PTX    │
└───┬────┘ └────┬─────┘
    │           │
    └─────┬─────┘
          ▼
    ┌──────────┐
    │ RTX 2050 │  CUDA Driver API
    │   GPU    │  JIT Compilation
    └─────┬────┘
          │
          ▼
       Result: 120
```

## Files

- `synthesis_cuda.c` - Basic PTX generator for bootstrap
- `titi_cuda_run.c` - CUDA Driver API runtime
- `titi_cuda_cc.c` - Supercompiling compiler (NEW)
- `check_gpu.c` - GPU detection utility
- `Makefile` - Build configuration
- `README.md` - This file

## References

- [CUDA Driver API](https://docs.nvidia.com/cuda/cuda-driver-api/index.html)
- [CUDA Binary Utilities](https://docs.nvidia.com/cuda/pdf/CUDA_Binary_Utilities.pdf)
- [Futamura Projections](https://en.wikipedia.org/wiki/Partial_evaluation#Futamura_projections)
- [Supercompilation](https://en.wikipedia.org/wiki/Supercompilation)

