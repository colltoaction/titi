# GIMPS Submission Guide

## How to Contribute to GIMPS and the 80M Milestone

### Quick Start

**GIMPS (Great Internet Mersenne Prime Search)** uses distributed computing software to test Mersenne numbers for primality.

### Official GIMPS Software

#### Prime95 (Windows/Linux/macOS)
- **Download**: https://www.mersenne.org/download/
- **Linux version**: `mprime` (command-line)
- **Windows**: Prime95 (GUI)

### Getting Started

#### 1. Download and Install

```bash
# For Linux
cd ~
wget https://www.mersenne.org/ftp_root/gimps/p95v308b17.linux64.tar.gz
tar -xzf p95v308b17.linux64.tar.gz
cd mprime
```

#### 2. Create Account
- Visit: https://www.mersenne.org/
- Click "Join GIMPS"
- Create account (free)
- Get user ID and password

#### 3. Configure mprime

```bash
./mprime -m
# Choose option 1: "Test/Primenet"
# Enter your user ID
# Enter computer name (e.g., "titi-supercompiler")
# Choose work preference
```

#### 4. Select Work Type for 80M Milestone

When configuring, choose work type:
- **"Double-check"** - Verify previous results
- **"First-time tests"** - Test new exponents
- **"100M digit"** - Work on very large Mersenne numbers

For the **80M milestone (102 exponents remaining)**:
- Select "Double-check" work
- Request exponent range: 79,610,189 - 80,000,000
- This helps verify all tests below 80 million

### Manual Assignment (Advanced)

If you want to manually select exponents:

1. Visit: https://www.mersenne.org/assignments/
2. Login with your account
3. Manual testing → Request specific exponents
4. Select range: 79610189 - 80000000
5. Request "Double-check" assignments

### Submitting Results

mprime automatically submits results when connected to internet:
- Results sent to GIMPS servers automatically
- Contributes to milestone progress
- You get credit for verified results

### Using Our Lucas-Lehmer Implementation

Our `lucas_lehmer.c` is for **educational purposes** and demonstration.

For actual GIMPS contribution:
- **Use Prime95/mprime** (highly optimized)
- Our code: learning tool & supercompilation demo
- Prime95: production-ready with FFT optimization

### Why Use Official Software?

1. **Optimized**: FFT-based multiplication, SIMD instructions
2. **Verified**: Results automatically validated
3. **Credit**: Your discoveries tracked on GIMPS website
4. **Coordinated**: Prevents duplicate work

### Contribution Impact

When you complete verification of exponents in 79.6M-80M range:
- Directly contributes to "80 million milestone"
- Countdown decreases (currently 102 remaining)
- Helps confirm prime distribution
- May discover new Mersenne prime!

### Estimated Contribution

With modern CPU:
- Small exponent (~80M): ~1-2 hours per test
- Double-check: faster than first-time test
- Can run 24/7 in background
- Low power consumption

### TITI's Role

While Prime95 does the actual work, TITI demonstrates:
- **Algorithm understanding**: Lucas-Lehmer test implementation
- **Supercompilation potential**: Pre-compute results for known ranges
- **Educational value**: Show the mathematics behind GIMPS

### Resources

- **GIMPS Main**: https://www.mersenne.org/
- **Forum**: https://mersenneforum.org/
- **Milestones**: https://www.mersenne.org/report_milestones/
- **Prime Database**: https://www.mersenne.org/primes/
- **Documentation**: https://www.mersenne.org/freesoft/

## Quick Commands

```bash
# Download mprime (Linux)
wget https://www.mersenne.org/ftp_root/gimps/p95v308b17.linux64.tar.gz

# Extract
tar -xzf p95v308b17.linux64.tar.gz

# Run configuration
cd mprime
./mprime -m

# Start testing
./mprime
```

## Important Notes

⚠️ **Don't submit our test results**:
- Our lucas_lehmer.c is proof-of-concept
- Not optimized for large exponents
- Prime95/mprime required for official submission

✅ **Do contribute**:
- Use official Prime95/mprime software
- Request exponents in 79.6M-80M range
- Help reach the 80 million milestone!
