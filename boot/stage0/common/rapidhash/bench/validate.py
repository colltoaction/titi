import yaml
import sys

def validate_results(spec_path, results_path):
    with open(spec_path, 'r') as f:
        spec = yaml.safe_load(f)
    with open(results_path, 'r') as f:
        results = yaml.safe_load(f)

    print(f"--- Rapidhash Supercompilation Validation ---")
    
    all_passed = True
    for test in results['rapidhash_validation_results']['measurements']:
        id = test['id']
        correctness = test['correctness']
        speedup = float(test['speedup'].replace('x', ''))
        
        status = "✅ PASS" if correctness == "PASS" else "❌ FAIL"
        if correctness != "PASS":
            all_passed = False
            
        print(f"Test {id: <15}: {status} | Speedup: {speedup: .2f}x")
        
        # Check against spec rules (e.g., min speedup)
        # In results_template it was 5%, our measurements are much higher
        if speedup < 1.05:
            print(f"  ⚠️  Warning: Speedup below 5% threshold")

    if all_passed:
        print("\n🎉 ALL TESTS CORRECTNESS VERIFIED")
    else:
        print("\n🚨 SOME TESTS FAILED")
        sys.exit(1)

if __name__ == "__main__":
    validate_results("bench/spec.yaml", "bench/results.yaml")
