# GIMPS Setup Guide - Interactive mprime for 80M Milestone

## Overview

This guide shows you how to use the official GIMPS `mprime` software to contribute to finding Mersenne primes, specifically targeting the **80M milestone** (80 million digit exponent).

## Current GIMPS Status (2026-01-09)

- **Verified below:** 79,610,189
- **Target:** 80,000,000
- **Remaining:** ~102 prime exponents to test

## mprime Binary

Location: `~/GitHub/titi-org/titi/gimps/mprime`

The binary is ready to use. No compilation needed.

## Interactive Setup

### Step 1: Initial Configuration

Run mprime in menu mode to configure it:

```bash
cd ~/GitHub/titi-org/titi/gimps
./mprime -m
```

You'll be prompted with options. Here's what to select:

#### First Run Menu

1. **Join GIMPS? (Y/N):** Type `Y` if you want to officially contribute and potentially discover a prime
   - This requires creating a free account at https://www.mersenne.org/
   - **Alternative:** Type `N` for local testing without uploading results

2. **Use PrimeNet? (Y/N):** Type `Y` to get automatic work assignments
   - **Alternative:** Type `N` to manually specify exponents to test

3. **Your choice:**
   - **Option 1 (Test/Primenet):** Automatic first-time primality tests (recommended for 80M milestone)
   - **Option 4 (Advanced/Test):** Manual testing - you specify the exponents

### Step 2: Configure for 80M Milestone

If you chose manual mode, you can specify the exponent range:

1. From the main menu, select: **Test → Advanced → Manual Testing**

2. Specify exponent to test, for example:
   ```
   Test=N/A,79610191,74,1
   ```
   Format: `Test=Assignment_ID,Exponent,BitLevel,TestsCompleted`

3. Edit the `worktodo.txt` file directly:
   ```bash
   nano worktodo.txt
   ```

### Step 3: Running mprime

#### Interactive Mode (Recommended for monitoring)

```bash
cd ~/GitHub/titi-org/titi/gimps
./mprime
```

This runs mprime in the foreground with live progress updates.

**Controls:**
- Press `Ctrl+C` to pause
- Type `./mprime -m` to access menu
- Type `./mprime -s` to check status

#### Background Daemon Mode

```bash
cd ~/GitHub/titi-org/titi/gimps
./mprime -d &
```

The `-d` flag runs with detailed logging.

#### Check Status

```bash
./mprime -s
```

This shows:
- Current exponent being tested
- Percent complete
- Time remaining
- Throughput (iterations/sec)

### Step 4: Manual Exponent Testing

To test a specific exponent near the 80M milestone:

1. Stop mprime if running: `Ctrl+C`

2. Edit `worktodo.txt`:
   ```bash
   cd ~/GitHub/titi-org/titi/gimps
   nano worktodo.txt
   ```

3. Add your test (example for testing M(79610191)):
   ```
   Test=Manual_80M,79610191,74,0
   ```

4. Restart mprime:
   ```bash
   ./mprime
   ```

### Step 5: Configuration Files

mprime creates these files in the `gimps/` directory:

- **`prime.txt`**: Main configuration (worker threads, memory, etc.)
- **`local.txt`**: PrimeNet settings (user ID, computer ID)
- **`worktodo.txt`**: Queue of exponents to test
- **`results.txt`**: Completed test results
- **`prime.log`**: Detailed activity log

## Integration with TITI GPU Supercompilation

Your TITI system has GPU-accelerated Lucas-Lehmer implementations. Here's how to use them alongside mprime:

### Workflow: CPU mprime + GPU Verification

1. **Let mprime handle work assignment:**
   ```bash
   cd ~/GitHub/titi-org/titi/gimps
   ./mprime -d
   ```

2. **Extract exponent being tested:**
   ```bash
   grep "Testing M" prime.log | tail -1
   ```

3. **Verify with GPU (if exponent is small enough for demo):**
   ```bash
   cd ~/GitHub/titi-org/titi/boot/stage0/targets/nvidia
   ./lucas_lehmer_gpu 79610191
   ```

4. **Compare results** between CPU (mprime) and GPU (TITI)

### GPU Advantage

mprime uses highly optimized CPU FFT. Your GPU implementation demonstrates:
- **Posit arithmetic** for better precision distribution
- **Supercompilation** potential (pre-compute results, O(1) verification)
- **Novel approach** to GIMPS contribution

## GIMPS Contribution Strategy

### For Official Discovery

1. **Register at** https://www.mersenne.org/
2. **Get credentials** (user ID, computer ID)
3. **Configure mprime** with PrimeNet enabled
4. **Focus on** 79,610,189 to 80,000,000 range
5. **Let mprime run** continuously (CPU-based testing)
6. **If you find a prime**, GIMPS will verify and credit you!

### For Parallel GPU Research

1. **Run mprime normally** (official GIMPS contribution)
2. **Simultaneously develop** your GPU supercompilation approach
3. **Use results from mprime** to validate your GPU implementation
4. **Document the comparison** for research/publication

## Quick Reference Commands

```bash
# Check current status
./mprime -s

# Access configuration menu
./mprime -m

# Run with detailed logging
./mprime -d

# Stop gracefully (from menu)
./mprime -m
# Then select: Test → Stop

# View recent activity
tail -f prime.log

# Check what's in the work queue
cat worktodo.txt

# See completed results
cat results.txt
```

## Example: Testing a Specific Exponent

Let's test M(79610191) - one of the candidates near 80M:

```bash
cd ~/GitHub/titi-org/titi/gimps

# Create work assignment
echo "Test=Manual_80M,79610191,74,0" > worktodo.txt

# Start testing
./mprime

# Monitor progress (in another terminal)
tail -f prime.log
```

**Note:** Testing a ~80M exponent on CPU will take **days to weeks** depending on your hardware!

## Tips for Success

1. **Start small**: Test known primes (e.g., M(521), M(607)) to verify setup
2. **Monitor temperature**: Mersenne testing is CPU-intensive
3. **Save progress**: mprime saves checkpoints automatically (every ~30 min)
4. **Be patient**: Large exponents take time
5. **Join community**: https://mersenneforum.org/ for discussion

## Next Steps for TITI Integration

Your wiki mentions several todos. Here's the priority path:

1. ✅ **Set up mprime** (this guide)
2. ⏭️ **Complete modular arithmetic** in `posit32.cuh`
3. ⏭️ **Full GPU kernels** for Lucas-Lehmer
4. ⏭️ **Batch verification** of mprime results using GPU
5. ⏭️ **Research paper** on posit arithmetic + supercompilation for GIMPS

## Supercompilation Opportunity

Your TITI approach is novel:
- **mprime**: O(p²) traditional Lucas-Lehmer on CPU (proven, reliable)
- **TITI**: Pre-compute results, O(1) GPU verification (research, innovative)

Both can coexist:
- **mprime** contributes to GIMPS officially
- **TITI** demonstrates supercompilation benefits
- **Comparison** makes excellent research material

---

**Ready to start?** 

Run this to begin your GIMPS journey:

```bash
cd ~/GitHub/titi-org/titi/gimps
./mprime -m
```

Follow the prompts, and you'll be contributing to finding the next Mersenne prime! 🚀
