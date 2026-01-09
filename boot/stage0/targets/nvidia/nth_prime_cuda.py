#!/usr/bin/env python3
"""
Nth Prime Supercompilation Demo - Python + CUDA
Demonstrates Futamura's first projection with GPU execution

Install: pip install pycuda numpy
Run: python nth_prime_cuda.py 38
"""

import sys
import time
import numpy as np

try:
    import pycuda.driver as cuda
    import pycuda.autoinit
    from pycuda.compiler import SourceModule
    CUDA_AVAILABLE = True
except ImportError:
    CUDA_AVAILABLE = False
    print("⚠️  PyCUDA not available - install with: pip install pycuda")
    print("   Continuing with CPU-only demo\n")

def is_prime(n):
    """Check if n is prime"""
    if n < 2:
        return False
    if n == 2:
        return True
    if n % 2 == 0:
        return False
    for i in range(3, int(n**0.5) + 1, 2):
        if n % i == 0:
            return False
    return True

def nth_prime(n):
    """Compute the Nth prime number (partial evaluation)"""
    count = 0
    candidate = 2
    
    while count < n:
        if is_prime(candidate):
            count += 1
            if count == n:
                return candidate
        candidate += 1
    
    return candidate

def generate_generic_cuda_kernel():
    """Generate CUDA kernel for generic prime computation"""
    kernel_code = """
    __device__ int is_prime_gpu(int n) {
        if (n < 2) return 0;
        if (n == 2) return 1;
        if (n % 2 == 0) return 0;
        
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) return 0;
        }
        return 1;
    }
    
    __global__ void nth_prime_generic(int *result, int n) {
        int count = 0;
        int candidate = 2;
        
        while (count < n) {
            if (is_prime_gpu(candidate)) {
                count++;
                if (count == n) {
                    *result = candidate;
                    return;
                }
            }
            candidate++;
        }
    }
    """
    return kernel_code

def generate_specialized_cuda_kernel(n, precomputed_result):
    """Generate CUDA kernel with pre-computed result (supercompiled)"""
    kernel_code = f"""
    __global__ void nth_prime_specialized(int *result) {{
        // Supercompiled: nth_prime({n}) pre-computed = {precomputed_result}
        *result = {precomputed_result};
    }}
    """
    return kernel_code

def run_cuda_demo(n):
    """Run GPU demo with PyCUDA"""
    if not CUDA_AVAILABLE:
        return None, None
    
    try:
        # Step 1: Partial evaluation (compile-time)
        precomputed = nth_prime(n)
        
        # Step 2: Compile CUDA kernels
        generic_code = generate_generic_cuda_kernel()
        specialized_code = generate_specialized_cuda_kernel(n, precomputed)
        
        mod_generic = SourceModule(generic_code)
        mod_specialized = SourceModule(specialized_code)
        
        generic_kernel = mod_generic.get_function("nth_prime_generic")
        specialized_kernel = mod_specialized.get_function("nth_prime_specialized")
        
        # Allocate GPU memory
        result_generic = np.zeros(1, dtype=np.int32)
        result_specialized = np.zeros(1, dtype=np.int32)
        
        # Run generic kernel
        start = time.time()
        generic_kernel(cuda.Out(result_generic), np.int32(n), block=(1,1,1), grid=(1,1))
        cuda.Context.synchronize()
        generic_time = (time.time() - start) * 1000
        
        # Run specialized kernel
        start = time.time()
        specialized_kernel(cuda.Out(result_specialized), block=(1,1,1), grid=(1,1))
        cuda.Context.synchronize()
        specialized_time = (time.time() - start) * 1000
        
        return {
            'generic_result': int(result_generic[0]),
            'generic_time': generic_time,
            'specialized_result': int(result_specialized[0]),
            'specialized_time': specialized_time,
            'precomputed': precomputed,
            'generic_code_size': len(generic_code),
            'specialized_code_size': len(specialized_code)
        }
    
    except Exception as e:
        print(f"⚠️  CUDA execution error: {e}")
        return None

def main():
    if len(sys.argv) < 2:
        print("Usage: python nth_prime_cuda.py <N>")
        print("Example: python nth_prime_cuda.py 38")
        sys.exit(1)
    
    n = int(sys.argv[1])
    
    print("╔════════════════════════════════════════════════════════════╗")
    print("║  TITI Nth Prime Supercompilation - Python + CUDA          ║")
    print("╚════════════════════════════════════════════════════════════╝")
    print()
    print(f"Target: Find the {n}th prime number")
    print()
    
    # Step 1: Partial Evaluation (CPU)
    print("━━━ Step 1: Partial Evaluation (Compile-Time) ━━━")
    start = time.time()
    precomputed = nth_prime(n)
    pe_time = (time.time() - start) * 1000
    
    print(f"  Computing nth_prime({n})...")
    print(f"  Result: {precomputed}")
    print(f"  Time:   {pe_time:.3f} ms")
    print()
    
    # Step 2: GPU Execution
    if CUDA_AVAILABLE:
        print("━━━ Step 2: GPU Execution ━━━")
        cuda_results = run_cuda_demo(n)
        
        if cuda_results:
            print(f"  Generic kernel:")
            print(f"    Result: {cuda_results['generic_result']}")
            print(f"    Time:   {cuda_results['generic_time']:.6f} ms")
            print()
            print(f"  Specialized kernel:")
            print(f"    Result: {cuda_results['specialized_result']}")
            print(f"    Time:   {cuda_results['specialized_time']:.6f} ms")
            print()
            
            # Verification
            if (cuda_results['generic_result'] == cuda_results['specialized_result'] == 
                cuda_results['precomputed']):
                print("✅ VERIFICATION PASSED")
                print(f"   All three methods computed: {precomputed}")
                
                if cuda_results['specialized_time'] > 0:
                    speedup = cuda_results['generic_time'] / cuda_results['specialized_time']
                    print(f"   GPU Speedup: {speedup:.1f}×")
            else:
                print("❌ VERIFICATION FAILED")
            
            print()
            print("━━━ Code Size Comparison ━━━")
            generic_size = cuda_results['generic_code_size']
            specialized_size = cuda_results['specialized_code_size']
            reduction = 100 * (1 - specialized_size / generic_size)
            
            print(f"  Generic code:     {generic_size} bytes")
            print(f"  Specialized code: {specialized_size} bytes")
            print(f"  Reduction:        {reduction:.1f}%")
    
    print()
    print("━━━ Supercompilation Summary ━━━")
    print(f"  Original:      nth_prime({n}) → compute with algorithm")
    print(f"  Supercompiled: nth_prime({n}) → return {precomputed}")
    print("  Transformation: Full algorithm → Pre-computed constant")
    print("  Futamura projection: First (program specialization)")
    print()
    
    if not CUDA_AVAILABLE:
        print("💡 Install PyCUDA to see GPU acceleration:")
        print("   pip install pycuda")

if __name__ == "__main__":
    main()
