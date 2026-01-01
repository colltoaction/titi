#!/usr/bin/env python3
"""
Test nested YAML structures to validate parser capabilities
"""

import subprocess
import sys
from pathlib import Path

def test_yaml(yaml_content, description):
    """Test a YAML snippet and return True if it parses."""
    print(f"Testing: {description}")
    
    result = subprocess.run(
        ['./titi'],
        input=yaml_content.encode('utf-8'),
        capture_output=True,
        timeout=2
    )
    
    if result.returncode == 0:
        print(f"  ✓ PASS")
        return True
    else:
        error = result.stderr.decode('utf-8')
        print(f"  ✗ FAIL")
        print(f"    Error: {error.strip()}")
        return False

def main():
    """Run nested YAML structure tests."""
    print("=" * 70)
    print("NESTED YAML STRUCTURE TESTS")
    print("=" * 70)
    print()
    
    tests = [
        # Flat structure (should work)
        ("""--- !titi
name: test
key1: value1
key2: value2
""", "Flat mapping"),
        
        # Simple nested mapping
        ("""--- !titi
name: test
nested:
  key1: value1
  key2: value2
""", "Simple nested mapping"),
        
        # Nested sequence
        ("""--- !titi
name: test
items:
  - item1
  - item2
  - item3
""", "Nested sequence"),
        
        # Mixed nested structures
        ("""--- !titi
name: test
config:
  setting1: value1
  setting2: value2
items:
  - item1
  - item2
""", "Mixed nested mapping and sequence"),
        
        # Deep nesting
        ("""--- !titi
name: test
level1:
  level2:
    level3: value
""", "Deep nested mapping"),
        
        # Sequence of mappings
        ("""--- !titi
name: test
items:
  - name: item1
    value: 1
  - name: item2
    value: 2
""", "Sequence of mappings"),
        
        # Keys with underscores
        ("""--- !titi
name: test
my_key: value
another_key: value2
""", "Keys with underscores"),
        
        # Keys with hyphens
        ("""--- !titi
name: test
my-key: value
another-key: value2
""", "Keys with hyphens"),
        
        # Literal block scalar
        ("""--- !titi
name: test
description: |
  This is a literal
  block scalar
""", "Literal block scalar"),
        
        # Folded block scalar
        ("""--- !titi
name: test
description: >
  This is a folded
  block scalar
""", "Folded block scalar"),
    ]
    
    passed = 0
    failed = 0
    
    for yaml_content, description in tests:
        if test_yaml(yaml_content, description):
            passed += 1
        else:
            failed += 1
        print()
    
    print("=" * 70)
    print("RESULTS")
    print("=" * 70)
    print(f"Passed: {passed}/{len(tests)}")
    print(f"Failed: {failed}/{len(tests)}")
    print()
    
    if failed == 0:
        print("✓ All nested structure tests passed!")
        return 0
    else:
        print(f"✗ {failed} test(s) failed - parser needs improvement")
        print()
        print("RECOMMENDATIONS:")
        print("- Fix nested mapping support in parser grammar")
        print("- Ensure INDENT/DEDENT tokens work correctly")
        print("- Add support for block scalars")
        return 1

if __name__ == '__main__':
    sys.exit(main())
