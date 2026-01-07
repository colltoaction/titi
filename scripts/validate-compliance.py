import os
import subprocess
import difflib
import sys

def run_titi_events(input_str):
    try:
        proc = subprocess.run(["./titi", "--events"], input=input_str.encode('utf-8'), capture_output=True, timeout=5)
        if proc.returncode != 0:
            return None, proc.stderr.decode('utf-8')
        return proc.stdout.decode('utf-8'), None
    except subprocess.TimeoutExpired:
        return None, "Timeout"

def run_ref_events(input_str):
    ref_parser = "tests/yaml-reference-parser/parser-1.2/javascript/bin/yaml-parser"
    try:
        proc = subprocess.run(["node", ref_parser, "--events"], input=input_str.encode('utf-8'), capture_output=True, timeout=10)
        if proc.returncode != 0:
            return None, proc.stderr.decode('utf-8')
        return proc.stdout.decode('utf-8'), None
    except subprocess.TimeoutExpired:
        return None, "Timeout"

def validate():
    data_dir = "tests/yaml-test-suite/data"
    passed = 0
    total = 0
    
    # Optional filter from command line
    filter_id = sys.argv[1] if len(sys.argv) > 1 else None
    use_ref = "--ref" in sys.argv
    
    dirs = sorted([d for d in os.listdir(data_dir) if os.path.isdir(os.path.join(data_dir, d))])
    
    for d in dirs:
        if filter_id and filter_id != "--ref" and filter_id not in d:
            continue
            
        test_case_dir = os.path.join(data_dir, d)
        in_yaml = os.path.join(test_case_dir, "in.yaml")
        test_event = os.path.join(test_case_dir, "test.event")
        error_file = os.path.join(test_case_dir, "error")
        
        if not os.path.exists(in_yaml):
            continue
            
        total += 1
        with open(in_yaml, 'r') as f:
            yaml_content = f.read()
            
        expected_events = ""
        if use_ref:
            expected_events, ref_err = run_ref_events(yaml_content)
        elif os.path.exists(test_event):
            with open(test_event, 'r') as f:
                expected_events = f.read().strip()
            
        got_events, err = run_titi_events(yaml_content)
        
        should_fail = os.path.exists(error_file)
        
        if should_fail:
            if got_events is None:
                passed += 1
                if filter_id and filter_id != "--ref": print(f"PASS {d} (Expected error)")
            else:
                print(f"FAIL {d}: Expected error, but got success.")
        else:
            if got_events is None:
                print(f"FAIL {d}: Expected success, but got error: {err}")
            else:
                got_events = got_events.strip()
                if expected_events:
                    expected_events = expected_events.strip()
                    
                if got_events == expected_events:
                    passed += 1
                    if filter_id and filter_id != "--ref": print(f"PASS {d}")
                else:
                    if not expected_events and not use_ref:
                        print(f"FAIL {d}: test.event missing")
                        continue
                        
                    print(f"FAIL {d}: Event mismatch.")
                    # Show diff
                    diff = difflib.unified_diff(
                        expected_events.splitlines() if expected_events else [],
                        got_events.splitlines(),
                        fromfile='expected',
                        tofile='got',
                        lineterm=''
                    )
                    for line in diff:
                        print(line)

                        
    print(f"\nSummary: {passed}/{total} passed.")

if __name__ == "__main__":
    validate()
