#!/bin/bash

TITI=${1:-./titi}
DATA_DIR=${2:-tests/yaml-test-suite/data}

if [ ! -d "$DATA_DIR" ]; then
    echo "Error: Data directory $DATA_DIR not found."
    exit 1
fi

echo "Running Reference YAML Test Suite (Event Comparison)..."
total=0
passed=0
fail_list=""

for f in $(find "$DATA_DIR" -name "in.yaml" | sort); do
    total=$((total+1))
    d=$(dirname "$f")
    test_id=$(basename "$d")
    
    # 1. Negative Tests (must fail)
    if [ -f "$d/error" ]; then
        if ! "$TITI" < "$f" > /dev/null 2>&1; then
            passed=$((passed+1))
        else
            echo "Failed $test_id: Should have errored but succeeded"
            fail_list="$fail_list $test_id"
        fi
        continue
    fi

    # 2. Positive Tests (must match event output)
    if [ -f "$d/test.event" ]; then
        # Capture output, ensure it succeeds
        if output=$("$TITI" --events < "$f" 2>/dev/null); then
            # Compare with reference events
            # We ignore trailing whitespace diffs if any, but strict matching is better
            if echo "$output" | diff -u - "$d/test.event" > /dev/null; then
                 passed=$((passed+1))
            else
                 echo "Failed $test_id: Event output mismatch"
                 # echo "$output" | diff -u - "$d/test.event" | head -n 5
                 fail_list="$fail_list $test_id"
            fi
        else
            echo "Failed $test_id: Parser crashed or errored"
            fail_list="$fail_list $test_id"
        fi
    else
        # No event file? Just check for success (basic check)
        if "$TITI" < "$f" > /dev/null 2>&1; then
            passed=$((passed+1))
        else
            echo "Failed $test_id: Basic parse failed"
            fail_list="$fail_list $test_id"
        fi
    fi
done

echo "Passed $passed/$total reference tests."
if [ -n "$fail_list" ]; then
    echo "Pro-tip: Run specific failing tests with: ./titi --events < tests/yaml-test-suite/data/<ID>/in.yaml"
fi
