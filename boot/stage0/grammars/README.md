# Titi Stage 0 Grammars

This directory contains the foundational grammars that drive the Titi bootstrap process. They are organized into logical categories to support a modular and auditable system.

## Directory Structure

- `core/`: Fundamental meta-grammars and bootstrap orchestration.
  - `bnf.bnf`: The grammar of BNF itself.
  - `run.bnf`: The grammar for the categorical "run" language used in bootstrap YAML files.
  - `stages.bnf`: Definition of bootstrap stages.
  - `bootstrap.bnf`: Initial system initialization.
  - `supercompile.bnf`: Rules for the supercompiler's self-specialization.

- `hardware/`: Grammars relating to hardware description and FPGA tools.
  - `ice40/`: iCE40 specialized formats (asc, bitstream).
  - `isa/`: Instruction Set Architectures (RISC-V, x86_64, i386).
  - `verilog.bnf`: Hardware description language.
  - `pcf.bnf`: Physical Constraints File format.

- `lang/`: High-level programming languages and DSLs.
  - `c_subset.bnf`: Minimal C grammar for Stage 1 compiler.
  - `gwbasic.bnf`: Legacy Microsoft GW-BASIC subset.
  - `s_expression.bnf`: Lisp-style structural representation.
  - `hello.bnf`: Demonstrative minimal grammar.

- `system/`: Operating system and toolchain formats.
  - `sh.bnf`: The shell's command language.
  - `linker.bnf`: Linker script grammar.
  - `elf.bnf`: Executable and Linkable Format definition.
  - `assembly.bnf`: Low-level machine assembly.
  - `hex.bnf`: Hexadecimal data representation.
  - `system_io.bnf`: Basic I/O abstractions.

- `target/`: Target-specific boot orchestrations.
  - `qemu/`: RISC-V QEMU boot sequence.
  - `nvidia/`: NVIDIA RTX CUDA boot sequence.

## Usage

These grammars are used by the `bnf_boot` utility in `boot/stage0/core/` to interpret bootstrap YAML files and generate/execute the next stage of the system.
