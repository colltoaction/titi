# Rapidhash Supercompilation Module

This directory contains the Titi implementation and supercompilation suite for `rapidhash` (v3), optimized for NVIDIA RTX GPUs and high-performance C execution.

## 📂 Organization

- **`rapidhash.h`**: The core header containing the ported hashing logic.
- **`supercompiler/`**:
  - `ptx_gen.c`: Generates specialized PTX kernels for constant strings (O(1) on GPU).
  - `c_gen.c`: Generates specialized C code for fixed-length inputs (loop unrolling & branch elimination).
- **`bench/`**:
  - `spec.yaml`: Formal benchmark specification.
  - `results.yaml`: Last recorded validation results.
  - `validate.py`: Automated verification script.
  - `upstream/`: The official `rapidhash` benchmark suite integrated with Titi.
- **`tests/`**:
  - `validator.c`: High-precision micro-benchmarking tool.
- **`gpu_demo.c`**: Unified demonstration of GPU supercompilation.

## 🚀 Usage

### Build Everything
```bash
make
```

### Run Validation Suite
```bash
make test
```

### Run GPU Demo
```bash
make demo
```

### Run Upstream Benchmarks
```bash
make bench
```

## 💡 Supercompilation Benefits
By specializing the hashing algorithm for specific input parameters (length or constant value), the Titi supercompiler achieves:
1. **Branch-free execution**: All size-based `if/else` ladders are eliminated.
2. **Infinite speedup**: Constant strings are pre-computed and stored as constants in the binary/PTX.
3. **Optimized Loop Unrolling**: Fixed-length loops are fully unrolled to maximize instruction throughput.
