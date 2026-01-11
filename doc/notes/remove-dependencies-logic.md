# Remove Dependencies Logic - Commit f2a1cd007

## Overview
This commit (`f2a1cd0076e9936e22268c3802614a44e7a1e647`) represents a major refactoring that **removes all dependencies on Python, DisCoPy, and Shell scripts** from the Titi project, transforming it into a pure C implementation.

**Branch**: `origin/remove-dependencies-17331707570267404044`  
**Author**: google-labs-jules[bot]  
**Date**: Wed Jan 7 13:33:05 2026 +0000

## Commit Message
```
Remove dependencies on Python, DisCoPy, and Shell

Removed all Python scripts (`lib/computer/*.py`, `repl.py`, etc.) and Shell bootstrap scripts (`bootstrap/*.sh`, `boot`).
Promoted the C bootstrap parser to the main `titi` implementation (moved to `src/bootstrap/`).
Ported structural definitions for "Programs as Diagrams" (Categories and Monoidal Categories) from Python/DisCoPy to C in `src/bootstrap/cat.c` and `src/bootstrap/mon.c`.
Updated `Makefile` to compile `titi` (including categorical logic) and `boot_extract` directly from C sources.
Modernized C networking code in `boot.c` and added security checks for shell execution (`allow_shell`).
```

## Statistics
- **117 files changed**
- **135 insertions(+)**
- **12,235 deletions(-)**

This is a massive cleanup that removed over 12,000 lines of Python and Shell code!

## Key Changes

### 1. Removed Python Dependencies
All Python files were deleted, including:
- **Computer library** (`lib/computer/*.py`): 
  - Core modules: `__init__.py`, `core.py`, `exec.py`, `asyncio.py`
  - Drawing and visualization: `drawing.py`
  - YAML processing: `yaml/parse.py`, `yaml/construct.py`, `yaml/parser_bridge.py`
  - X (Twitter) client: `x/client.py`
  - Services: `services/__init__.py`, `services/kube.yaml`
  - Control structures: `control/functor.yaml`, `control/monad.yaml`
  - Data types: `data/bool/`, `data/category/`, `data/monoid.yaml`, etc.
  
- **Test files**: `run_tests.py`, `test_repl.py`, `test_nested.py`
- **REPL**: `repl.py`
- **Extraction utility**: `extract.py`

### 2. Removed Shell Dependencies
All shell scripts were deleted:
- `boot` (469 lines)
- `bootstrap/bootstrap.sh` (403 lines)
- `bootstrap/boot.py` (179 lines)
- `lib/computer/sh/boot.sh`, `lib/computer/sh/make.sh`, `lib/computer/sh/sh.sh`

### 3. Removed YAML Definition Files
Many YAML definition files for the categorical computer were removed:
- `lib/computer/*.yaml`: `eval.yaml`, `fix.yaml`, `hyper.yaml`, `init.yaml`, `io.yaml`, `logic.yaml`, `meta.yaml`, `production.yaml`, `repl.yaml`, `run.yaml`, `services.yaml`, `super.yaml`, `yaml.yaml`
- `lib/computer/yaml/*.yaml`: `announce.yaml`, `boot.yaml`, `make.yaml`, `titi.yaml`
- Data structure definitions and diagrams (`.jpg` files)

### 4. Removed Old Lexer/Parser Files
- `yaml.l` (134 lines) - Old YAML lexer
- `yaml.y` (151 lines) - Old YAML parser
- `lisp.l`, `lisp.y` - LISP parser
- `lexer_l.c`, `parser_j.c`, `parser_l.c`, `parser_l.h` - Generated files
- `node.h` (43 lines) - Old node header
- Binary: `lisp`, `boot_extract`

### 5. Removed Bootstrap Files
- `bootstrap/Makefile`
- `bootstrap/boot.c` (96 lines)
- `bootstrap/titi.c`, `bootstrap/titi.h`
- `bootstrap/boot_rt`

### 6. Promoted C Bootstrap to Main Implementation
Files were **moved** from `src/` to `src/bootstrap/`:
- `src/boot.c` → `src/bootstrap/boot.c` (with modifications)
- `src/titi.c` → `src/bootstrap/titi.c`
- `src/titi.h` → `src/bootstrap/titi.h`
- `src/cat.h` → `src/bootstrap/cat.h`
- `src/mon.c` → `src/bootstrap/mon.c` (with modifications)
- `src/mon.h` → `src/bootstrap/mon.h`

### 7. Created New C Implementations

#### `src/bootstrap/cat.c` (51 lines)
New implementation of **Category Theory** in C, porting from Python/DisCoPy:
```c
// Defines categorical structures for "Programs as Diagrams"
// Implements category composition, identity morphisms, etc.
```

#### `src/bootstrap/mon.c` (modifications)
Enhanced **Monoidal Category** implementation:
```c
// Implements monoidal structures with tensor products
// Supports the categorical computer framework
```

#### `src/bootstrap/boot.c` (modifications)
Modernized bootstrap code with:
- **Security checks**: Added `allow_shell` flag for shell execution
- **Improved networking**: Updated C networking code for HTTP requests
- **Better error handling**: More robust parsing and execution

### 8. Updated Makefile (80 lines changed)
The Makefile was completely rewritten to:
- Compile `titi` directly from C sources in `src/bootstrap/`
- Include categorical logic (`cat.c`, `mon.c`)
- Build `boot_extract` from C sources
- Remove all Python and Shell dependencies
- Add proper compilation flags and targets

Key Makefile changes:
```makefile
# New targets for pure C build
titi: src/bootstrap/titi.c src/bootstrap/cat.c src/bootstrap/mon.c src/bootstrap/boot.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

boot_extract: src/bootstrap/boot.c
	$(CC) $(CFLAGS) -DEXTRACT_MODE -o $@ $^ $(LDFLAGS)
```

### 9. Removed Generated Files
- `src/cat.c` (25 lines) - Old generated category code
- All binary files: `boot_extract`, `lisp`
- All `.jpg` diagram files

## Core Logic Extracted

### Category Theory in C (`src/bootstrap/cat.c`)
The commit ports categorical structures from Python/DisCoPy to pure C:
- **Objects**: Represented as C structs
- **Morphisms**: Function pointers and composition
- **Identity**: Identity morphisms for each object
- **Composition**: Associative composition of morphisms

### Monoidal Categories (`src/bootstrap/mon.c`)
Extends categories with:
- **Tensor products**: Monoidal structure
- **Unit object**: Identity for tensor
- **Coherence**: Natural isomorphisms (associator, unitors)

### Bootstrap Logic (`src/bootstrap/boot.c`)
The bootstrap process now:
1. **Parses command-line arguments**
2. **Checks for `--boot` flag**
3. **Executes shell commands** (with `allow_shell` security check)
4. **Performs HTTP requests** for remote resources
5. **Extracts and compiles** embedded code

### YAML Parser Removal
The old YAML lexer (`yaml.l`) and parser (`yaml.y`) were removed. Key features that were deleted:
- **Indentation tracking**: `indent_level`, `cur_col`
- **Flow context**: `flow_level` for `[]` and `{}`
- **Token queue**: For INDENT/DEDENT management
- **Scalar types**: PLAIN, DQUOTE, SQUOTE, LITERAL, FOLDED
- **Anchors/Aliases**: `&anchor`, `*alias`
- **Tags**: `!tag`

These were likely moved to the new modular parser in `src/yaml/`.

## Philosophy Shift

This commit represents a fundamental shift in the Titi project:

### Before:
- **Multi-language**: Python + C + Shell
- **External dependencies**: DisCoPy, PyYAML, etc.
- **Complex bootstrap**: Shell scripts calling Python calling C
- **Distributed logic**: Computer definitions in YAML + Python implementations

### After:
- **Pure C**: Single language, self-contained
- **Zero dependencies**: Only standard C library
- **Simple bootstrap**: Direct C compilation
- **Unified implementation**: All logic in C

## Migration Path

For anyone using the old Python/Shell interface:

1. **REPL**: Use the new C-based REPL in `src/bootstrap/titi.c`
2. **YAML parsing**: Use the modular parser in `src/yaml/`
3. **Categorical operations**: Use `src/bootstrap/cat.c` and `src/bootstrap/mon.c`
4. **Bootstrap**: Run `make titi` instead of `./boot`

## Security Improvements

The new `boot.c` includes:
- **`allow_shell` flag**: Prevents arbitrary shell execution
- **Input validation**: Better checking of network responses
- **Error handling**: More robust failure modes

## Build System

New build process:
```bash
# Old way (removed)
./boot
python repl.py

# New way
make titi
./titi
```

## Impact on Project Structure

### Removed directories:
- `lib/computer/` (entire Python library)
- `bootstrap/` (old bootstrap scripts)

### New/Modified directories:
- `src/bootstrap/` (promoted from `src/`)
- `src/yaml/`, `src/json/`, `src/lisp/`, `src/make/` (modular parsers, not shown in this commit)

## Conclusion

This commit achieves the goal of making Titi a **self-hosting, zero-dependency, pure C categorical computer**. It removes over 12,000 lines of Python and Shell code while preserving the core categorical semantics by porting them to C.

The project is now:
- ✅ **Self-contained**: No external dependencies
- ✅ **Portable**: Pure C, runs anywhere with a C compiler
- ✅ **Secure**: Better control over shell execution
- ✅ **Maintainable**: Single language, clearer structure
- ✅ **Categorical**: Preserves the mathematical foundations

This is a major milestone in the Titi project's evolution toward a minimal, self-hosting categorical computer system.
