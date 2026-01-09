# GIMPS Submission - Quick Reference

## TL;DR: How to Contribute to 80M Milestone

**No recompilation needed!** Prebuilt mprime/Prime95 auto-detects optimal CPU features (AVX2/AVX-512).

### One-Command Setup

```bash
./scripts/setup_gimps.sh
```

### Manual Steps

```bash
# Download mprime
cd ~/gimps
wget https://www.mersenne.org/ftp_root/gimps/p95v308b17.linux64.tar.gz
tar -xzf p95v308b17.linux64.tar.gz
cd mprime

# Configure (first run)
./mprime -m
# Enter user ID, select "Double-check" work, request 79.6M-80M range

# Start contributing
./mprime
```

## Why No Recompilation?

- **Auto-optimized**: Prebuilt binaries detect AVX/AVX2/AVX-512 at runtime
- **Production-ready**: Official builds use optimal compiler flags
- **GPU support**: Use cudalucas/gpuowl for GPU (separate programs)

## TITI's Role

Our tools are **educational/demonstration**:
- `lucas_lehmer.c` - understand the algorithm
- `nth_prime_demo` - supercompilation examples
- **NOT for production GIMPS work**

Use Prime95/mprime for actual contributions!

## Resources

- **Setup**: `/scripts/setup_gimps.sh`
- **Guide**: `/wiki/GIMPS_Submission_Guide.md`
- **Algorithm**: `/wiki/GIMPS_Mersenne_Primes.yaml`
- **Forum**: https://mersenneforum.org

## Current Milestone (2026-01-09)

- **Target**: 80,000,000 
- **Verified**: 79,610,189
- **Remaining**: **102 exponents**
- **Your contribution**: Each test ≈ 1-2 hours

**Start contributing:** `cd ~/gimps/mprime && ./mprime`
