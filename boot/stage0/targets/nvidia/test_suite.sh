#!/bin/bash
# Comprehensive test suite for titi-cuda-cc

echo "╔════════════════════════════════════════════════════════════╗"
echo "║       TITI-CUDA-CC Comprehensive Test Suite               ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

failed=0

# Test 1: GPU Detection
echo "Test 1: GPU Detection"
echo "----------------------"
if ./check_gpu | grep -q "RTX 2050"; then
    echo "✅ PASSED: RTX 2050 detected"
else
    echo "❌ FAILED: GPU not detected"
    failed=$((failed + 1))
fi
echo ""

# Test 2: Basic RTX Bootstrap
echo "Test 2: Basic RTX Bootstrap"
echo "----------------------------"
./synthesis_cuda titi.ptx > /dev/null 2>&1
if ./titi_cuda_run titi.ptx | grep -q "TITI RTX BOOT SUCCESSFUL"; then
    echo "✅ PASSED: RTX bootstrap successful"
else
    echo "❌ FAILED: RTX bootstrap failed"
    failed=$((failed + 1))
fi
echo ""

# Test 3: titi-cuda-cc Demo
echo "Test 3: GPU Supercompilation Demo"
echo "-----------------------------------"
if ./titi-cuda-cc --demo | grep -q "Verification: PASSED"; then
    echo "✅ PASSED: Supercompilation demo successful"
    # Extract and show key metrics
    ./titi-cuda-cc --demo 2>&1 | grep -E "(Original Program|Supercompiled Program|PTX Code|Kernel Result|Verification)"
else
    echo "❌ FAILED: Supercompilation demo failed"
    failed=$((failed + 1))
fi
echo ""

# Summary
echo "════════════════════════════════════════════════════════════"
if [ $failed -eq 0 ]; then
    echo "✅ ALL TESTS PASSED (3/3)"
    echo "════════════════════════════════════════════════════════════"
    exit 0
else
    echo "❌ SOME TESTS FAILED ($failed/3)"
    echo "════════════════════════════════════════════════════════════"
    exit 1
fi
