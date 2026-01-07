#!/usr/bin/env python3
"""
Test script for Titi REPL functionality
"""

import subprocess
import sys

def test_c_repl():
    """Test the C-based REPL with piped input."""
    print("Testing C-based REPL...")
    
    test_cases = [
        ("hello: world\n", "hello: world"),
        ("[1, 2, 3]\n", "- 1"),
        ("{a: 1, b: 2}\n", "a: 1"),
        ("--- !titi\nname: test\n", "--- !titi"),
    ]
    
    for input_yaml, expected_output in test_cases:
        result = subprocess.run(
            ['./titi'],
            input=input_yaml.encode('utf-8'),
            capture_output=True,
            timeout=2
        )
        
        output = result.stdout.decode('utf-8')
        
        if expected_output in output:
            print(f"  ✓ Test passed: {input_yaml.strip()[:30]}")
        else:
            print(f"  ✗ Test failed: {input_yaml.strip()[:30]}")
            print(f"    Expected: {expected_output}")
            print(f"    Got: {output[:100]}")
            return False
    
    return True

def test_python_repl():
    """Test the Python REPL with version command."""
    print("\nTesting Python REPL...")
    
    try:
        result = subprocess.run(
            ['./repl.py', '--version'],
            capture_output=True,
            timeout=2
        )
        
        if result.returncode == 0:
            print("  ✓ Python REPL executable")
            return True
        else:
            print("  ✗ Python REPL failed")
            return False
    except Exception as e:
        print(f"  ✗ Python REPL error: {e}")
        return False

def test_repl_config():
    """Test REPL configuration parsing."""
    print("\nTesting REPL configuration...")
    
    result = subprocess.run(
        ['./titi'],
        input=open('repl.yaml', 'rb').read(),
        capture_output=True,
        timeout=2
    )
    
    output = result.stdout.decode('utf-8')
    
    if '--- !titi' in output and 'name: repl' in output:
        print("  ✓ REPL config parsed successfully")
        return True
    else:
        print("  ✗ REPL config parsing failed")
        print(f"    Output: {output[:200]}")
        return False

def main():
    """Run all REPL tests."""
    print("=" * 60)
    print("Titi REPL Test Suite")
    print("=" * 60)
    
    results = []
    
    results.append(("C REPL", test_c_repl()))
    results.append(("Python REPL", test_python_repl()))
    results.append(("REPL Config", test_repl_config()))
    
    print("\n" + "=" * 60)
    print("Test Results:")
    print("=" * 60)
    
    for name, passed in results:
        status = "✓ PASS" if passed else "✗ FAIL"
        print(f"{status}: {name}")
    
    all_passed = all(r[1] for r in results)
    
    print("=" * 60)
    if all_passed:
        print("All tests passed! 🎉")
        return 0
    else:
        print("Some tests failed.")
        return 1

if __name__ == '__main__':
    sys.exit(main())
