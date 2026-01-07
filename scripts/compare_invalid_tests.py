#!/usr/bin/env python3
"""Compare titi's invalid test results with PyYAML reference parser"""

import yaml
import subprocess
import sys
from pathlib import Path

def test_with_pyyaml(yaml_file):
    """Test if PyYAML can parse the file"""
    try:
        with open(yaml_file, 'r') as f:
            yaml.safe_load(f)
        return True  # Successfully parsed
    except yaml.YAMLError as e:
        return False  # Parse error
    except Exception as e:
        return None  # Other error

def test_with_titi(yaml_file, titi_path='./titi'):
    """Test if titi can parse the file"""
    try:
        result = subprocess.run(
            [titi_path, yaml_file],
            capture_output=True,
            timeout=2
        )
        return result.returncode == 0
    except subprocess.TimeoutExpired:
        return None
    except Exception as e:
        return None

def main():
    data_dir = Path('tests/yaml-test-suite/data')
    
    # Find all tests with error files (should be invalid)
    invalid_tests = []
    for error_file in data_dir.rglob('error'):
        test_dir = error_file.parent
        in_yaml = test_dir / 'in.yaml'
        if in_yaml.exists():
            invalid_tests.append((test_dir.name, in_yaml))
    
    print(f"Testing {len(invalid_tests)} invalid tests...")
    print("=" * 80)
    
    mismatches = []
    for test_name, yaml_file in sorted(invalid_tests[:20]):  # Test first 20
        pyyaml_ok = test_with_pyyaml(yaml_file)
        titi_ok = test_with_titi(yaml_file)
        
        # Both should reject (return False)
        if pyyaml_ok is False and titi_ok is True:
            # PyYAML rejects but titi accepts - we need to fix this
            with open(yaml_file.parent / '===', 'r') as f:
                desc = f.read().strip()
            mismatches.append((test_name, desc, 'TITI_ACCEPTS'))
            print(f"❌ {test_name}: {desc}")
            print(f"   PyYAML: REJECT, titi: ACCEPT")
        elif pyyaml_ok is True and titi_ok is False:
            # PyYAML accepts but titi rejects - maybe overly strict?
            with open(yaml_file.parent / '===', 'r') as f:
                desc = f.read().strip()
            mismatches.append((test_name, desc, 'TITI_REJECTS'))
            print(f"⚠️  {test_name}: {desc}")
            print(f"   PyYAML: ACCEPT, titi: REJECT")
        elif pyyaml_ok is False and titi_ok is False:
            print(f"✓ {test_name}: Both reject")
    
    print("=" * 80)
    print(f"Mismatches: {len(mismatches)}")
    
    if mismatches:
        print("\nSummary:")
        for test, desc, status in mismatches:
            print(f"  {test} ({status}): {desc}")

if __name__ == '__main__':
    main()
