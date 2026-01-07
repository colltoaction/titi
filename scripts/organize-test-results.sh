#!/bin/bash

# Script to organize YAML test suite results for titi parser
# Creates separate directories for valid and invalid YAML based on test results

TITI=${1:-./titi}
DATA_DIR=${2:-tests/yaml-test-suite/data}
OUTPUT_DIR=${3:-tests/yaml-test-suite/titi-results}

if [ ! -d "$DATA_DIR" ]; then
    echo "Error: Data directory $DATA_DIR not found."
    exit 1
fi

if [ ! -x "$TITI" ]; then
    echo "Error: titi binary not found or not executable at $TITI"
    exit 1
fi

# Create output directories
mkdir -p "$OUTPUT_DIR/valid-yaml"
mkdir -p "$OUTPUT_DIR/invalid-yaml"
mkdir -p "$OUTPUT_DIR/titi-passing"
mkdir -p "$OUTPUT_DIR/titi-failing"

echo "Organizing YAML Test Suite results..."
echo "Output directory: $OUTPUT_DIR"
echo ""

total=0
valid_yaml=0
invalid_yaml=0
titi_pass=0
titi_fail=0

# Process each test
for f in $(find "$DATA_DIR" -name "in.yaml" | sort); do
    total=$((total+1))
    d=$(dirname "$f")
    test_name=$(basename "$d")
    parent_dir=$(basename "$(dirname "$d")")
    
    # Handle nested test directories (e.g., 2G84/00)
    if [ "$parent_dir" != "data" ]; then
        test_name="${parent_dir}/${test_name}"
    fi
    
    # Determine if this is valid or invalid YAML
    if [ -f "$d/error" ]; then
        # Invalid YAML (should error)
        invalid_yaml=$((invalid_yaml+1))
        yaml_category="invalid-yaml"
    else
        # Valid YAML (should parse)
        valid_yaml=$((valid_yaml+1))
        yaml_category="valid-yaml"
    fi
    
    # Test with titi
    if [ -f "$d/error" ]; then
        # Should error
        if ! "$TITI" "$f" > /dev/null 2>&1; then
            titi_pass=$((titi_pass+1))
            titi_category="titi-passing"
        else
            titi_fail=$((titi_fail+1))
            titi_category="titi-failing"
            echo "FAIL (should error): $test_name"
        fi
    else
        # Should parse
        if "$TITI" "$f" > /dev/null 2>&1; then
            titi_pass=$((titi_pass+1))
            titi_category="titi-passing"
        else
            titi_fail=$((titi_fail+1))
            titi_category="titi-failing"
            echo "FAIL (should parse): $test_name"
        fi
    fi
    
    # Create symlinks in appropriate directories
    # Handle nested directories
    if [[ "$test_name" == *"/"* ]]; then
        parent=$(dirname "$test_name")
        mkdir -p "$OUTPUT_DIR/$yaml_category/$parent"
        mkdir -p "$OUTPUT_DIR/$titi_category/$parent"
    fi
    
    ln -sf "$(realpath "$d")" "$OUTPUT_DIR/$yaml_category/$test_name"
    ln -sf "$(realpath "$d")" "$OUTPUT_DIR/$titi_category/$test_name"
done

echo ""
echo "=========================================="
echo "Organization Complete!"
echo "=========================================="
echo "Total tests: $total"
echo ""
echo "By YAML Validity:"
echo "  Valid YAML:   $valid_yaml"
echo "  Invalid YAML: $invalid_yaml"
echo ""
echo "By Titi Results:"
echo "  Passing: $titi_pass"
echo "  Failing: $titi_fail"
echo ""
echo "Pass rate: $titi_pass/$total ($((titi_pass * 100 / total))%)"
echo ""
echo "Results organized in:"
echo "  $OUTPUT_DIR/valid-yaml/     - Tests with valid YAML"
echo "  $OUTPUT_DIR/invalid-yaml/   - Tests with invalid YAML (should error)"
echo "  $OUTPUT_DIR/titi-passing/   - Tests titi handles correctly"
echo "  $OUTPUT_DIR/titi-failing/   - Tests titi handles incorrectly"
