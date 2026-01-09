#!/bin/bash
# GIMPS Work Router - Automatically routes work to GPU or CPU
# Routes small exponents to supercompiled GPU, large ones to CPU

GIMPS_DIR="$HOME/GitHub/titi-org/titi/gimps"
GPU_BINARY="$HOME/GitHub/titi-org/titi/boot/stage0/targets/nvidia/lucas_lehmer_gpu"
WORKTODO="$GIMPS_DIR/worktodo.txt"
RESULTS="$GIMPS_DIR/results.txt"
LOG="$GIMPS_DIR/gpu_router.log"

# Threshold: exponents below this use GPU
GPU_THRESHOLD=100000

cd "$GIMPS_DIR" || exit 1

log() {
    echo "[$(date '+%Y-%m-%d %H:%M:%S')] $*" | tee -a "$LOG"
}

# Parse work assignment and extract exponent
parse_work() {
    local work_line="$1"
    
    # Test=ID,Exponent,... or DoubleCheck=ID,Exponent,...
    if [[ "$work_line" =~ ^(Test|DoubleCheck)=[^,]+,([0-9]+), ]]; then
        echo "${BASH_REMATCH[2]}"
        return
    fi
    
    # PRP=ID,k,b,n,c,... (Mersenne: k=1, b=2 => n is exponent)
    if [[ "$work_line" =~ ^PRP=[^,]+,1,2,([0-9]+), ]]; then
        echo "${BASH_REMATCH[1]}"
        return
    fi
}

# Check if exponent should use GPU
should_use_gpu() {
    local exp=$1
    [ "$exp" -lt "$GPU_THRESHOLD" ]
}

# Run supercompiled test on GPU
run_gpu_test() {
    local exp=$1
    log "Running supercompiled GPU test for M($exp)"
    
    if [ ! -x "$GPU_BINARY" ]; then
        log "ERROR: GPU binary not found, falling back to CPU"
        return 1
    fi
    
    # Run the test and capture result
    local output=$("$GPU_BINARY" "$exp" 2>&1)
    local result=$(echo "$output" | grep -oP "Result: M\($exp\) is \K(PRIME|COMPOSITE)")
    
    if [ -n "$result" ]; then
        # Format result for GIMPS
        local timestamp=$(date '+%a %b %d %H:%M:%S %Y')
        if [ "$result" = "PRIME" ]; then
            echo "LL($exp) PRIME [TITI-GPU-Supercompiled] [$timestamp]" >> "$RESULTS"
            log "✓ M($exp) is PRIME (GPU verified)"
        else
            echo "LL($exp) COMPOSITE [TITI-GPU-Supercompiled] [$timestamp]" >> "$RESULTS"
            log "✓ M($exp) is COMPOSITE (GPU verified)"
        fi
        return 0
    else
        log "ERROR: GPU test failed for M($exp)"
        return 1
    fi
}

# Monitor worktodo.txt and route work
monitor_work() {
    log "╔════════════════════════════════════════════════════════════╗"
    log "║  GIMPS GPU Work Router Started                             ║"
    log "╚════════════════════════════════════════════════════════════╝"
    log "GPU Threshold: exponents < $GPU_THRESHOLD"
    log "Monitoring: $WORKTODO"
    log ""
    
    local last_work=""
    
    while true; do
        if [ -f "$WORKTODO" ]; then
            # Read current work (skip comments and worker markers)
            local current_work=$(grep -v "^#" "$WORKTODO" | grep -v "^\[Worker" | head -1)
            
            if [ -n "$current_work" ] && [ "$current_work" != "$last_work" ]; then
                local exp=$(parse_work "$current_work")
                
                if [ -n "$exp" ]; then
                    log "New work detected: M($exp)"
                    
                    if should_use_gpu "$exp"; then
                        log "→ Routing to GPU (supercompiled)"
                        
                        # Remove from worktodo
                        cp "$WORKTODO" "$WORKTODO.bak"
                        grep -v "^$current_work" "$WORKTODO.bak" > "$WORKTODO"
                        
                        # Run on GPU
                        if run_gpu_test "$exp"; then
                            log "✓ GPU test completed successfully"
                        else
                            # Restore work for CPU processing
                            log "⚠ GPU failed, restoring work for CPU"
                            echo "$current_work" >> "$WORKTODO"
                        fi
                    else
                        log "→ Routing to CPU (mprime) - exponent too large"
                        log "   Running in background..."
                    fi
                    
                    last_work="$current_work"
                fi
            fi
        fi
        
        sleep 5
    done
}

# Main entry point
case "${1:-monitor}" in
    monitor)
        monitor_work
        ;;
    test)
        # Test mode: manually add a small work item
        exp=${2:-31}
        log "Test mode: Adding M($exp) to work queue"
        echo "Test=Manual_Test,$exp,74,0" >> "$WORKTODO"
        log "Work added. Monitor will process it."
        ;;
    status)
        log "=== GPU Router Status ==="
        if pgrep -f "gimps-gpu-router.sh" > /dev/null; then
            log "✓ Router is running"
        else
            log "✗ Router is not running"
        fi
        log ""
        log "Last 10 log entries:"
        tail -10 "$LOG" 2>/dev/null || echo "No log yet"
        ;;
    *)
        echo "Usage: $0 {monitor|test [exponent]|status}"
        echo ""
        echo "  monitor - Start monitoring worktodo.txt (default)"
        echo "  test    - Add test work item"
        echo "  status  - Show router status"
        exit 1
        ;;
esac
