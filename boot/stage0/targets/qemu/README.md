# Titi QEMU Target

This directory contains the integration for booting the **TITI** sequence in a QEMU virtual machine.

## Overview

The QEMU target emulates a minimalist bare-metal environment that prints the TITI Morse sequence to the serial port.

## Requirements

- `qemu-system-i386`
- `gcc` (with i386 support)
- `make`

## Usage

### Build and Run
```bash
cd boot/stage0/targets/qemu
make run
```

### Pattern
The kernel will output the following to the serial console:
```
T    I    T    I
-    ..   -    ..
```

## Implementation Details

- **Bootloader**: Multiboot compliant (tested with QEMU `-kernel`)
- **Architecture**: x86 (i386)
- **Output**: Serial port (COM1 / 0x3f8)
- **Files**:
  - `boot.S`: Entry point and Multiboot header
  - `kernel.c`: Serial driver and main loop
  - `linker.ld`: Memory layout
