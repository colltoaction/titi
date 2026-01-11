# Ututo Target for Titi

This directory contains the build configuration and scripts to bootstrap Ututo (x86_64) using Titi.

## Directory Structure

- `src/`: Build scripts (shell scripts from Ututo project).
- `config/`: Configuration files (kernel config, apt sources, etc.).
- `build/`: Output directory for build artifacts (created during build).

## Building

1. **Prerequisites**:
   - `sudo` access (required for `debootstrap`, `chroot`, mounting).
   - `qemu-system-x86` for running the ISO.
   - `curl`, `wget`, `make`.

2. **Generate ISO**:
   The ISO generation defaults to using the provided scripts.
   ```bash
   cd src
   sudo ./04-gochroot.sh  # Script names may vary based on original package
   ```
   *Note: The current Makefile target `make build` simulates the environment setup but does not run the full root-required build automatically.*

3. **Chroot Compilation**:
   The `make chroot` target is configured to copy the Titi supercompiler binary into the build environment to recompile packages.

## Running

```bash
make run
```
This will launch QEMU with the built ISO.
