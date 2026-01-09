#!/bin/bash
# Verification Script for Prime Sieve Runtime Benchmark
# This script compiles and runs both generic and specialized versions
# to verify the performance claims in the benchmark report

set -e

echo "╔════════════════════════════════════════════════════════════╗"
echo "║  Runtime Benchmark Verification Script                    ║"
echo "║  Prime Sieve: Generic vs Specialized                      ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

# Compile both versions
echo "📦 Compiling verification programs..."
gcc -O2 verify_generic.c -o verify_generic
gcc -O2 verify_specialized.c -o verify_specialized
echo "   ✓ Compiled successfully"
echo ""

# Test cases
LIMITS=(100 500 1000 5000)

echo "Running benchmarks for problem sizes: ${LIMITS[@]}"
echo ""
echo "════════════════════════════════════════════════════════════"
echo ""

for limit in "${LIMITS[@]}"; do
    echo "─────────────────────────────────────────────────────────────"
    echo "TEST: Finding primes up to $limit"
    echo "─────────────────────────────────────────────────────────────"
    echo ""
    
    echo "🔄 Running GENERIC version..."
    ./verify_generic $limit
    echo ""
    
    echo "⚡ Running SPECIALIZED version..."
    ./verify_specialized $limit
    echo ""
    
    echo "════════════════════════════════════════════════════════════"
    echo ""
done

echo "✅ Verification complete!"
echo ""
echo "📊 How to interpret results:"
echo ""
echo "   GENERIC times should increase with problem size (O(n√n))"
echo "   SPECIALIZED times should remain constant (~0.001 ms or less)"
echo ""
echo "   Expected generic times (approximate CPU baseline):"
echo "     N=100:  ~0.05-0.15 ms"
echo "     N=500:  ~0.3-0.5 ms"
echo "     N=1000: ~1.0-2.0 ms"
echo "     N=5000: ~20-40 ms"
echo ""
echo "   Expected specialized times: ~0.001 ms (constant)"
echo ""
echo "   Speedup factor: (generic_time / specialized_time)"
echo ""
echo "💡 Note: GPU times would be different but show same O(n) vs O(1) scaling"
