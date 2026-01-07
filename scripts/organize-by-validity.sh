#!/bin/bash

# Script to organize YAML test suite by validity
# Separates valid YAML from invalid YAML (error cases)

DATA_DIR=${1:-data}
OUTPUT_DIR=${2:-.}

if [ ! -d "$DATA_DIR" ]; then
    echo "Error: Data directory $DATA_DIR not found."
    exit 1
fi

# Create output directories
mkdir -p "$OUTPUT_DIR/valid"
mkdir -p "$OUTPUT_DIR/invalid"

echo "Organizing YAML Test Suite by validity..."
echo ""

total=0
valid_count=0
invalid_count=0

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
    
    # Determine if this is valid or invalid YAML based on error file
    if [ -f "$d/error" ]; then
        # Invalid YAML (should error)
        invalid_count=$((invalid_count+1))
        category="invalid"
    else
        # Valid YAML (should parse)
        valid_count=$((valid_count+1))
        category="valid"
    fi
    
    # Create symlinks in appropriate directory
    # Handle nested directories
    if [[ "$test_name" == *"/"* ]]; then
        parent=$(dirname "$test_name")
        mkdir -p "$OUTPUT_DIR/$category/$parent"
    fi
    
    ln -sf "$(realpath "$d")" "$OUTPUT_DIR/$category/$test_name"
done

echo "Organization Complete!"
echo "===================="
echo "Total tests: $total"
echo "Valid YAML:   $valid_count ($(($valid_count * 100 / $total))%)"
echo "Invalid YAML: $invalid_count ($(($invalid_count * 100 / $total))%)"
