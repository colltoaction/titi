#!/bin/bash
# Identify specific tests where titi parser differs from reference

TITI_REFERENCE="yaml-reference-parser/parser-1.2/javascript/bin/yaml-parser"
TITI_CURRENT="../../bin/titi"
TEST_DIR="yaml-test-suite/data"

echo "=== Identifying Test Discrepancies ==="
echo ""

ref_pass_titi_fail=()
ref_fail_titi_pass=()
both_pass=()
both_fail=()

for f in $(find "$TEST_DIR" -name "in.yaml" 2>/dev/null | sort); do
    dir=$(dirname "$f")
    test_id=$(basename "$dir")
    
    # Test reference parser
    if "$TITI_REFERENCE" < "$f" > /dev/null 2>&1; then
        ref_result="PASS"
    else
        ref_result="FAIL"
    fi
    
    # Test titi parser
    if "$TITI_CURRENT" "$f" > /dev/null 2>&1; then
        titi_result="PASS"
    else
        titi_result="FAIL"
    fi
    
    # Categorize
    if [ "$ref_result" = "PASS" ] && [ "$titi_result" = "FAIL" ]; then
        ref_pass_titi_fail+=("$test_id")
    elif [ "$ref_result" = "FAIL" ] && [ "$titi_result" = "PASS" ]; then
        ref_fail_titi_pass+=("$test_id")
    elif [ "$ref_result" = "PASS" ] && [ "$titi_result" = "PASS" ]; then
        both_pass+=("$test_id")
    else
        both_fail+=("$test_id")
    fi
done

echo "=== Summary ==="
echo "Both pass: ${#both_pass[@]}"
echo "Both fail: ${#both_fail[@]}"
echo "Reference passes, Titi fails: ${#ref_pass_titi_fail[@]}"
echo "Reference fails, Titi passes: ${#ref_fail_titi_pass[@]}"
echo ""

if [ ${#ref_pass_titi_fail[@]} -gt 0 ]; then
    echo "=== Tests where Reference PASSES but Titi FAILS (need fixing) ==="
    for test_id in "${ref_pass_titi_fail[@]}"; do
        echo "  $test_id"
    done | head -20
    if [ ${#ref_pass_titi_fail[@]} -gt 20 ]; then
        echo "  ... and $((${#ref_pass_titi_fail[@]} - 20)) more"
    fi
    echo ""
fi

if [ ${#ref_fail_titi_pass[@]} -gt 0 ]; then
    echo "=== Tests where Reference FAILS but Titi PASSES (investigate) ==="
    for test_id in "${ref_fail_titi_pass[@]}"; do
        echo "  $test_id"
    done | head -20
    if [ ${#ref_fail_titi_pass[@]} -gt 20 ]; then
        echo "  ... and $((${#ref_fail_titi_pass[@]} - 20)) more"
    fi
fi
