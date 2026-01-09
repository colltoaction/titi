#!/bin/bash
# GIMPS Quick Start - Interactive mprime launcher
# No automation - just helper commands for manual use

GIMPS_DIR="$HOME/GitHub/titi-org/titi/gimps"
cd "$GIMPS_DIR" || exit 1

echo "╔════════════════════════════════════════════════════════════╗"
echo "║         GIMPS Quick Start - mprime + TITI GPU              ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""
echo "  1) Configure mprime (accounts, work preferences)"
echo "  2) Start mprime (run tests)"
echo "  3) Check status"
echo "  4) View work queue"
echo "  5) View results"
echo "  6) View activity log"
echo "  7) Add custom Mersenne test"
echo "  8) Compare CPU vs GPU (small exponents)"
echo "  9) Read documentation"
echo " 10) Recompile mprime with GPU supercompilation"
echo "  0) Exit"
echo ""
read -rp "Enter choice [0-10]: " choice

case "$choice" in
    1)
        echo ""
        echo "Starting mprime configuration menu..."
        echo ""
        ./mprime -m
        ;;
    2)
        echo ""
        echo "Starting mprime in interactive mode..."
        echo "Press Ctrl+C to stop gracefully"
        echo ""
        ./mprime
        ;;
    3)
        echo ""
        echo "Current mprime status:"
        echo ""
        ./mprime -s
        ;;
    4)
        echo ""
        echo "Work queue (worktodo.txt):"
        echo ""
        if [ -f worktodo.txt ]; then
            cat worktodo.txt
        else
            echo "No work queue file yet. Run configuration first (option 1)."
        fi
        ;;
    5)
        echo ""
        echo "Results (results.txt):"
        echo ""
        if [ -f results.txt ]; then
            cat results.txt
        else
            echo "No results yet."
        fi
        ;;
    6)
        echo ""
        echo "Activity log (last 50 lines):"
        echo ""
        if [ -f prime.log ]; then
            tail -50 prime.log
        else
            echo "No log file yet. mprime hasn't run."
        fi
        ;;
    7)
        echo ""
        read -rp "Enter exponent to test (e.g., 79610191): " exponent
        if [[ "$exponent" =~ ^[0-9]+$ ]]; then
            echo "Test=Manual_80M,$exponent,74,0" > worktodo.txt
            echo ""
            echo "Added M($exponent) to work queue."
            echo "Start mprime (option 2) to begin testing."
        else
            echo "Invalid exponent. Must be a number."
        fi
        ;;
    8)
        echo ""
        echo "Comparing mprime (CPU) vs TITI GPU implementation"
        echo ""
        read -rp "Enter exponent to test (recommend < 10000 for GPU demo): " exponent
        if [[ "$exponent" =~ ^[0-9]+$ ]]; then
            echo ""
            echo "=== GPU Result (TITI Supercompiled) ==="
            cd ../boot/stage0/targets/nvidia || exit 1
            
            # Auto-compile if needed
            if [ ! -x lucas_lehmer_gpu ]; then
                echo "Compiling supercompiled lucas_lehmer_gpu..."
                make lucas_lehmer_gpu 2>&1 | grep -E "(gcc|Compiling|Error)" || true
                echo ""
            fi
            
            if [ -x lucas_lehmer_gpu ]; then
                ./lucas_lehmer_gpu "$exponent"
            else
                echo "Error: GPU binary compilation failed."
                echo "Requires: libgmp-dev, CUDA driver"
                echo "Install with: sudo apt-get install libgmp-dev"
            fi
            
            echo ""
            echo "=== CPU Result (mprime) ==="
            echo "Note: mprime is optimized for large exponents (millions)"
            echo "For small exponents, it may not show meaningful comparison."
            echo ""
            echo "Add Test=Compare,$exponent,74,0 to worktodo.txt and run mprime"
        else
            echo "Invalid exponent. Must be a number."
        fi
        ;;
    9)
        echo ""
        echo "Opening documentation..."
        echo ""
        if command -v less &>/dev/null; then
            less GIMPS_SETUP_GUIDE.md
        else
            cat GIMPS_SETUP_GUIDE.md
        fi
        ;;
    10)
        echo ""
        echo "╔════════════════════════════════════════════════════════════╗"
        echo "║  Recompiling mprime with Supercompiled Lucas-Lehmer GPU   ║"
        echo "╚════════════════════════════════════════════════════════════╝"
        echo ""
        read -rp "Continue? [y/N]: " confirm
        if [[ "$confirm" =~ ^[Yy]$ ]]; then
            make supercompile
        else
            echo "Aborted."
        fi
        ;;
    0)
        echo ""
        echo "Exiting. Read GIMPS_SETUP_GUIDE.md for detailed instructions."
        echo ""
        exit 0
        ;;
    *)
        echo ""
        echo "Invalid choice. Run this script again."
        exit 1
        ;;
esac
