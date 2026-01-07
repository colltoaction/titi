#!/bin/bash
# Debug script to trace parser behavior

echo "=== Testing single item (works) ==="
printf -- "- a\n" | ../bin/titi 2>&1
echo ""

echo "=== Testing two items (fails) ==="
printf -- "- a\n- b\n" | ../bin/titi 2>&1
echo ""

echo "=== Testing with explicit document marker (test) ==="
printf -- "---\n- a\n- b\n" | ../bin/titi 2>&1
echo ""

echo "=== Testing nested (works) ==="
printf -- "-\n  x: 1\n-\n  y: 2\n" | ../bin/titi 2>&1
echo ""

echo "=== Testing simple scalars on same line ==="
printf -- "- a\n" | ../bin/titi 2>&1
echo ""
printf -- "- a" | ../bin/titi 2>&1
echo ""
