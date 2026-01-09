#!/bin/bash
# GIMPS Status Monitor - Shows both CPU and GPU work

GIMPS_DIR="$HOME/GitHub/titi-org/titi/gimps"
cd "$GIMPS_DIR" || exit 1

clear
echo "╔════════════════════════════════════════════════════════════╗"
echo "║  GIMPS + TITI GPU Status Monitor                          ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

# CPU Status
echo "=== CPU Status (mprime for GIMPS Discovery) ==="
if pgrep -f "mprime" > /dev/null; then
    ps aux | grep -E "PID|mprime" | grep -v grep | head -2
    echo ""
    echo "Latest work from prime.log:"
    tail -5 prime.log 2>/dev/null || echo "  No log yet"
else
    echo "  ⚠ mprime not running"
    echo "  Start with: ./mprime"
fi

echo ""
echo "=== GPU Status (Supercompiled Lucas-Lehmer) ==="
if [ -x ../boot/stage0/targets/nvidia/lucas_lehmer_gpu ]; then
    echo "  ✓ GPU binary available"
    echo "  Test with: ./mprime --gpu-test <exponent>"
    echo ""
    echo "  Quick test:"
    ./mprime --gpu-test 31 2>&1 | grep -E "(Result:|Time:)" | head -2
else
    echo "  ✗ GPU binary not found"
    echo "  Build with: cd ../boot/stage0/targets/nvidia && make lucas_lehmer_gpu"
fi

echo ""
echo "=== Recent Results ==="
if [ -f results.txt ]; then
    tail -5 results.txt
else
    echo "  No results yet"
fi

echo ""
echo "=== Work Queue ==="
if [ -f worktodo.txt ]; then
    cat worktodo.txt
else
    echo "  No work assigned yet"
fi

echo ""
echo "Press Ctrl+C to exit. Run './mprime -s' for detailed status."
