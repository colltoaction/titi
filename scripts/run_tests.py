import os
import glob
import subprocess
import yaml
import sys

TEST_DIR = "tests/yaml-test-suite/src"
PARSER = os.environ.get("PARSER", "./titi")

passed = 0
failed = 0
failures = []
total = 0

print("Running tests...")

files = sorted(glob.glob(os.path.join(TEST_DIR, "*.yaml")))
if len(sys.argv) > 1:
    filter_str = sys.argv[1]
    files = [f for f in files if filter_str in f]

for filepath in files:
    filename = os.path.basename(filepath)
    # Skip if not a file
    if not os.path.isfile(filepath):
        continue
        
    try:
        with open(filepath, 'r') as f:
            # We use safe_load_all because some files might technically be streams
            # But the structure is usually a list of dicts.
            docs = list(yaml.safe_load_all(f))
            if not docs:
                continue
            
            test_def = docs[0]
            if isinstance(test_def, list):
                if not test_def: continue
                test_def = test_def[0]
            
            if 'yaml' not in test_def:
                continue

            yaml_input = test_def['yaml']
            # Replace U+2423 (OPEN BOX) with space, as per test suite convention for visual spacing
            yaml_input = yaml_input.replace('\u2423', ' ')
            
            test_name = test_def.get('name', filename)
            
            total += 1
            
            expected_fail = test_def.get('fail', False)
            
            # Run the parser
            print(f"DEBUG INPUT for {filename}:\n{yaml_input}\n---")
            proc = subprocess.run([PARSER], input=yaml_input.encode('utf-8'), capture_output=True)
            
            if expected_fail:
                if proc.returncode != 0:
                     passed += 1
                else:
                     failed += 1
                     failures.append(f"{filename} (Expected FAIL, got SUCCESS)")
            else:
                if proc.returncode == 0:
                    passed += 1
                    print(f"PASS: {filename}")
                else:
                    failed += 1
                    failures.append(f"{filename} (Expected SUCCESS, got FAIL)")
                    print(f"FAIL: {filename}")
                    print(proc.stderr.decode('utf-8'))

    except Exception as e:
        print(f"Error processing {filename}: {e}")

print(f"Total: {total}")
print(f"Passed: {passed}")
print(f"Failed: {failed}")
if failures:
    print("Example failures:")
    for f in failures[:50]:
        print(f)
