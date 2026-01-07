#!/bin/bash

TITI=${1:-./titi}
DATA_DIR=${2:-tests/yaml-test-suite/data}

if [ ! -d "$DATA_DIR" ]; then
    echo "Error: Data directory $DATA_DIR not found."
    exit 1
fi

echo "Running YAML Test Suite..."
total=0
passed=0
fail_list=""

for f in $(find "$DATA_DIR" -name "in.yaml" | sort); do
    total=$((total+1))
    d=$(dirname "$f")
    if [ -f "$d/error" ]; then
        if ! "$TITI" "$f" > /dev/null 2>&1; then
            passed=$((passed+1))
        else
            echo "Failed (Should have errored): $f"
            fail_list="$fail_list $f"
        fi
    else
        if "$TITI" "$f" > /dev/null 2>&1; then
            passed=$((passed+1))
        else
            echo "Failed: $f"
            fail_list="$fail_list $f"
        fi
    fi
done

echo "Passed $passed/$total tests."
