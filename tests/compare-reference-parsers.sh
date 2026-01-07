#!/bin/bash
# Test all reference parser implementations to verify baseline consistency

TEST_DIR="yaml-test-suite/data"
PERL_PARSER="yaml-reference-parser/parser-1.2/perl/bin/yaml-parser"
JS_PARSER="yaml-reference-parser/parser-1.2/javascript/bin/yaml-parser"
COFFEE_PARSER="yaml-reference-parser/parser-1.2/coffeescript/bin/yaml-parser"

echo "=== Reference Parser Implementation Comparison ==="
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
            if ! "$parser" < "$f" > /dev/null 2>&1; then
                ((passed++))
            else
                ((failed++))
            fi
        else
            # Should pass
            if "$parser" < "$f" > /dev/null 2>&1; then
                ((passed++))
            else
                ((failed++))
            fi
        fi
    done
    
    echo "$passed"
}

# Test Perl parser
echo "Testing Perl reference parser..."
perl_passed=$(test_parser "$PERL_PARSER")

# Test JavaScript parser
echo "Testing JavaScript reference parser..."
js_passed=$(test_parser "$JS_PARSER")

# Test CoffeeScript parser
echo "Testing CoffeeScript reference parser..."
coffee_passed=$(test_parser "$COFFEE_PARSER")

echo ""
echo "=== Summary ==="
echo "Perl:         $perl_passed/402 tests passing"
echo "JavaScript:   $js_passed/402 tests passing"
echo "CoffeeScript: $coffee_passed/402 tests passing"
echo ""

if [ "$perl_passed" -eq "$js_passed" ] && [ "$js_passed" -eq "$coffee_passed" ]; then
    echo "✓ All reference parser implementations have IDENTICAL pass rates!"
    echo "✓ Baseline is consistent across all implementations: $perl_passed/402"
    exit 0
else
    echo "✗ Reference parser implementations have different pass rates"
    echo "  This indicates implementation differences in the reference parsers"
    exit 1
fi
