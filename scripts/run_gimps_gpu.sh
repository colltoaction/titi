#!/bin/bash
# TITI GIMPS GPU + CPU Launcher
# Runs mprime (CPU) and supercompiled Lucas-Lehmer (GPU) in parallel

set -e

GIMPS_DIR="$HOME/gimps"
TITI_GPU="$HOME/GitHub/titi-org/titi/boot/stage0/targets/nvidia/lucas_lehmer_gpu"

echo "╔════════════════════════════════════════════════════════════╗"
echo "║    TITI + GIMPS: CPU + GPU Mersenne Prime Search           ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

# Check GPU is available
if nvidia-smi &>/dev/null; then
    GPU_NAME=$(nvidia-smi --query-gpu=name --format=csv,noheader)
    echo "✅ GPU Detected: $GPU_NAME"
else
    echo "❌ No NVIDIA GPU detected"
    exit 1
fi

# Check mprime exists
if [ ! -f "$GIMPS_DIR/mprime" ]; then
    echo "❌ mprime not found at $GIMPS_DIR/mprime"
    echo "Run: ./scripts/setup_gimps.sh"
    exit 1
fi

# Check GPU software exists
if [ ! -f "$TITI_GPU" ]; then
    echo "❌ lucas_lehmer_gpu not found"
    echo "Compile: cd boot/stage0/targets/nvidia && make lucas_lehmer_gpu"
    exit 1
fi

echo "✅ mprime: $GIMPS_DIR/mprime"
echo "✅ GPU software: $TITI_GPU"
echo ""

# Create work directories
mkdir -p "$HOME/gimps-gpu-work"

echo "Starting GIMPS work..."
echo ""
echo "Option 1: Run mprime in background (CPU work)"
echo "Option 2: Run GPU supercompiled tests (demonstration)"
echo "Option 3: Run both in parallel"
echo ""

read -p "Select option (1/2/3): " choice

case $choice in
    1)
        echo "Starting mprime (CPU)..."
        cd "$GIMPS_DIR"
        ./mprime
        ;;
    2)
        echo "Running supercompiled Lucas-Lehmer GPU tests..."
        echo ""
        echo "Testing known Mersenne primes:"
        for p in 31 61 89 107 127; do
            echo "Testing M($p)..."
            "$TITI_GPU" $p
            echo ""
        done
        ;;
    3)
        echo "Starting mprime in background..."
        cd "$GIMPS_DIR"
        ./mprime &
        MPRIME_PID=$!
        echo "mprime PID: $MPRIME_PID"
        
        echo ""
        echo "Running GPU supercompiled demonstrations..."
        sleep 2
        
        # Run GPU tests while mprime works in background
        for p in 31 61 89 107; do
            "$TITI_GPU" $p 2>&1 | grep -E "(PRIME|COMPOSITE|Supercompilation|PTX)"
            echo ""
        done
        
        echo "✅ Both CPU and GPU demonstrations running"
        echo ""
        echo "mprime is still running in background (PID: $MPRIME_PID)"
        echo "To stop: kill $MPRIME_PID"
        
        # Keep script running to show status
        wait $MPRIME_PID
        ;;
    *)
        echo "Invalid option"
        exit 1
        ;;
esac

echo ""
echo "GIMPS + GPU session complete!"
