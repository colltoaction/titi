# Titi Stage 0 - Grammar-Driven Bootstrap

Stage 0 is the foundational bootstrap layer for the Titi system, implementing a grammar-driven approach to system initialization and hardware integration.

## Directory Structure

```
stage0/
├── core/                    # Core bootstrap utilities
│   ├── bnf_boot.c          # BNF-driven bootstrap engine
│   ├── automata.c          # NFA/DFA automata engine
│   ├── gen_elf.c           # ELF binary generator
│   └── isa_config.h        # ISA configuration
├── targets/                 # Target-specific implementations
│   └── ice40/              # iCE40 FPGA target
│       ├── titi_blink.v    # Verilog LED sequence module
│       ├── titi_uart_blink.c  # UART LED controller
│       ├── uart_term.c     # UART terminal
│       ├── synthesis_boot.c   # Bitstream synthesizer
│       └── README.md       # iCE40-specific documentation
├── grammars/               # BNF grammar definitions
│   ├── ice40.bnf          # iCE40 bitstream grammar
│   ├── verilog.bnf        # Verilog RTL grammar
│   ├── elf.bnf            # ELF binary format grammar
│   └── ...
└── Makefile               # Top-level build system
```

## Philosophy

Stage 0 follows the principle of **grammar-driven bootstrapping**:

1. **Everything is a grammar** - From hardware bitstreams to binary formats
2. **Automata-based execution** - NFA/DFA engines drive the boot process
3. **Target independence** - Core logic separated from platform-specific code
4. **Minimal dependencies** - Only POSIX C and standard tools

## Build System

### Build Everything
```bash
make all
```

This builds:
- **Core utilities**: `core/bnf_boot` - The grammar-driven bootstrap engine
- **iCE40 target**: All FPGA-related tools

### Build Specific Targets
```bash
make core    # Build only core bootstrap utilities
make ice40   # Build only iCE40 FPGA tools
```

### Run the TITI Sequence
```bash
make titi    # Run the TITI LED blinking sequence on connected iCE40
```

## Core Components

### BNF Boot (`core/bnf_boot`)
The heart of Stage 0 - a grammar-driven bootstrap engine that:
- Parses BNF grammar definitions
- Builds NFA/DFA automata
- Executes grammar-driven actions
- Supports multiple target platforms

Usage:
```bash
./core/bnf_boot grammars/verilog.bnf
```

### Automata Engine (`core/automata.c`)
Implements NFA (Non-deterministic Finite Automaton) matching:
- Thompson's construction for regex-to-NFA
- Epsilon closure computation
- Capture group support
- Action resolution

## Target Platforms

### iCE40 FPGA (`targets/ice40/`)
Complete toolchain for iCE40 FPGA integration:

- **TITI LED Sequence**: Morse code pattern (T I T I) on 4 LEDs
- **UART Communication**: 115200 baud serial interface
- **Verilog RTL**: Hardware description for LED state machine
- **Bitstream Synthesis**: Grammar-driven bitstream generation

See [`targets/ice40/README.md`](targets/ice40/README.md) for details.

## Adding New Targets

To add a new target platform:

1. Create directory: `targets/<platform>/`
2. Add platform-specific code
3. Create `targets/<platform>/Makefile`
4. Update `stage0/Makefile` with new target
5. Add grammar definitions to `grammars/`

Example structure:
```
targets/riscv/
├── Makefile
├── README.md
├── boot.c
└── grammars/
    └── riscv.bnf
```

## Grammar Files

All grammars are in BNF (Backus-Naur Form):

- `ice40.bnf` - iCE40 bitstream physical layer
- `verilog.bnf` - Verilog RTL subset
- `elf.bnf` - ELF binary format
- `bootstrap.bnf` - Bootstrap sequence definition
- `run.bnf` - Run language (Dusko Pavlovic's formalism)

## Boot Sequence

The Stage 0 boot sequence is decomposed into granular, verifiable steps located in `boot/stages/`. These stages drive the grammar‑driven bootstrap engine.

### Logical Steps

| Step | File | Description |
|------|------|-------------|
| 01 | `01_env_setup.yaml` | Environment initialization and directory creation |
| 02 | `02_source_load.yaml` | Loading Meta-Grammar definitions |
| 03 | `03_core_utils.yaml` | Compiling core bootstrap binaries |
| 04 | `04_pcf_parser.yaml` | Generating PCF (Physical Constraint) parser |
| 05 | `05_verilog_synthesis.yaml` | Synthesizing Verilog RTL for the target |
| 06 | `06_fpga_flash.yaml` | Flashing the bitstream to hardware |
| 07 | `07_uart_session.yaml` | Opening UART communication session |

### Stage 1 & 2 (Self-Hosting)

The process continues through `stage1` (building the Titi compiler using the bootstrap tools) and `stage2` (full system self-rebuild).

```yaml
composition:
  - stage0: [01_env, 02_load, 03_core, 04_pcf, 05_synth, 06_flash, 07_uart]
  - stage1: [11_prep, 12_gen, 13_cc, 14_make, 15_titi]
  - stage2: [21_verify]
```

## Development

### Clean Build
```bash
make clean
```

### Debug Mode
```bash
TITI_DEBUG=1 ./core/bnf_boot grammars/bootstrap.bnf
```

### Testing
```bash
# Test UART connection
cd targets/ice40
./uart_term /dev/ttyUSB1

# Test LED sequence
./titi_uart_blink /dev/ttyUSB1 3  # Run 3 iterations
```

## Dependencies

- **C Compiler**: GCC or Clang with C11 support
- **POSIX System**: Linux, macOS, or BSD
- **UART Device**: For hardware targets (e.g., `/dev/ttyUSB*`)
- **Optional**: `iceprog` for FPGA flashing

## References

- [BNF Grammar Notation](https://en.wikipedia.org/wiki/Backus%E2%80%93Naur_form)
- [Thompson's Construction](https://en.wikipedia.org/wiki/Thompson%27s_construction)
- [iCE40 FPGA Family](http://www.latticesemi.com/iCE40)
- [POSIX Standards](https://pubs.opengroup.org/onlinepubs/9699919799/)

## License

Public Domain (CC0) - See LICENSE file in repository root.
