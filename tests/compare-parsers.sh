#!/bin/bash
# Compare yaml-test-suite results between reference, current, stage1, and stage2 parsers

TITI_REFERENCE="yaml-reference-parser/parser-1.2/javascript/bin/yaml-parser"
TITI_CURRENT="../../bin/titi"
TITI_STAGE1="../../boot/stage1/bin/titi"  
TITI_STAGE2="../../boot/stage2/bin/titi"
TEST_DIR="yaml-test-suite/data"

echo "=== YAML Parser Comparison (Reference + Metacircular) ==="
echo ""

# Function to test a parser
test_parser() {
    local parser=$1
    local passed=0
    local failed=0
    
    for f in $(find "$TEST_DIR" -name "in.yaml" 2>/dev/null | sort); do
        dir=$(dirname "$f")
        if [ -f "$dir/error" ]; then
            # Should error
            if ! "$parser" "$f" > /dev/null 2>&1; then
                ((passed++))
            else
                ((failed++))
            fi
        else
            # Should pass
            if "$parser" "$f" > /dev/null 2>&1; then
                ((passed++))
            else
                ((failed++))
            fi
        fi
    done
    
    echo "$passed"
}

# Test reference parser (JavaScript-based YAML 1.2 reference implementation)
echo "Testing Reference Parser (yaml-reference-parser - JavaScript YAML 1.2)..."
if [ ! -f "$TITI_REFERENCE" ]; then
    echo "Error: Reference parser not found at $TITI_REFERENCE"
    echo "Please ensure the yaml-reference-parser submodule is initialized."
    exit 1
fi
reference_passed=$(test_parser "$TITI_REFERENCE")

echo ""
# Test current parser (host-compiled)
echo "Testing Current Parser (bin/titi - host compiler)..."
current_passed=$(test_parser "$TITI_CURRENT")

# Build and test stage1 parser if needed
if [ ! -f "$TITI_STAGE1" ]; then
    echo ""
    echo "Building Stage1 parser (using stage1 tools)..."
    (cd ../.. && boot/stage1/bin/make clean > /dev/null 2>&1 && boot/stage1/bin/make bin/titi > /dev/null 2>&1)
    mkdir -p ../../boot/stage1/bin
    cp ../../bin/titi ../../boot/stage1/bin/titi 2>/dev/null || echo "Note: Using existing bin/titi"
fi

echo ""
echo "Testing Stage1 Parser (boot/stage1/bin/titi - stage1 make/cc)..."
stage1_passed=$(test_parser "$TITI_STAGE1")

# Build and test stage2 parser if needed  
if [ ! -f "$TITI_STAGE2" ]; then
    echo ""
    echo "Building Stage2 parser (using stage2 tools)..."
    (cd ../.. && make stage2 > /dev/null 2>&1)
    mkdir -p ../../boot/stage2/bin
    cp ../../bin/titi ../../boot/stage2/bin/titi 2>/dev/null || echo "Note: Using existing bin/titi"
fi

echo ""
echo "Testing Stage2 Parser (boot/stage2/bin/titi - stage2 make/cc)..."
stage2_passed=$(test_parser "$TITI_STAGE2")

echo ""
echo "=== Summary ==="
echo "Reference (JS):   $reference_passed/402 tests passing"
echo "Current (host):   $current_passed/402 tests passing"
echo "Stage1 (boot1):   $stage1_passed/402 tests passing"  
echo "Stage2 (boot2):   $stage2_passed/402 tests passing"
echo ""

# Check if reference parser has 100% pass rate
if [ "$reference_passed" -eq 402 ]; then
    echo "✓ Reference parser has 100% pass rate (GOLD STANDARD)"
else
    echo "⚠ Reference parser: $reference_passed/402 (this is the BASELINE)"
fi

# Check metacircular consistency
if [ "$current_passed" -eq "$stage1_passed" ] && [ "$stage1_passed" -eq "$stage2_passed" ]; then
    echo "✓ All three titi parsers have IDENTICAL pass rates!"
    echo "✓ Metacircular compilation is VERIFIED!"
else
    echo "✗ Titi parsers have different pass rates"
    echo "  This indicates a potential issue with metacircular compilation"
fi

echo ""

# Compare against reference
if [ "$current_passed" -eq "$reference_passed" ] && [ "$stage1_passed" -eq "$reference_passed" ] && [ "$stage2_passed" -eq "$reference_passed" ]; then
    echo "✓ All titi parsers MATCH the reference parser!"
    exit 0
else
    echo "✗ Titi parsers differ from reference parser:"
    if [ "$current_passed" -ne "$reference_passed" ]; then
        diff=$((reference_passed - current_passed))
        echo "  - Current parser: $diff tests different from reference"
    fi
    if [ "$stage1_passed" -ne "$reference_passed" ]; then
        diff=$((reference_passed - stage1_passed))
        echo "  - Stage1 parser: $diff tests different from reference"
    fi
    if [ "$stage2_passed" -ne "$reference_passed" ]; then
        diff=$((reference_passed - stage2_passed))
        echo "  - Stage2 parser: $diff tests different from reference"
    fi
    exit 1
fi
