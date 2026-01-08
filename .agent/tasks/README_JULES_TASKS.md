# Jules Task Spawning Instructions

This directory contains **6 tasks** (1 preparatory + 5 main tasks) ready to be spawned to jules.google.com sessions.

## ⚠️ IMPORTANT: Execute Task 0 First

**Task 0** is a preparatory refactoring task that creates common utilities and patterns.
It **must be completed before** starting Tasks 1-5, as they depend on the refactored code.

## Environment Setup (REQUIRED)

**Before starting any task**, Jules must run the environment setup script:

```bash
cd /path/to/titi
./.agent/tasks/jules_env_setup.sh
```

This script will:
1. ✅ Build `bin/titi` (multi-parser binary)
2. ✅ Build `bin/titi-sh` (grammar-based shell)
3. ✅ Set up Stage 1 tools (`bin/make`, `bin/cc`)
4. ✅ Configure environment variables (`TITI_ROOT`, `PATH`, `SHELL`)
5. ✅ **Start `titi-sh` as the working shell**

All development work should be done within the `titi-sh` environment to ensure:
- Consistent shell behavior
- Access to bootstrapped tools
- Proper PATH configuration
- Grammar-driven command execution

## Tasks Overview

### Task 0: Refactor Common Patterns (EXECUTE FIRST) ⭐
**File**: `jules_task_0_refactor_common.yaml`  
**Priority**: Critical  
**Effort**: 2-3 hours  
**Dependencies**: None

Extract common patterns and create utility functions that simplify Tasks 1-5:
- Execution utilities (shell, make, titi)
- AST manipulation helpers
- Parser registration framework
- Error handling utilities
- Build system helpers

**Why First**: Reduces code duplication by ~500 lines and provides clean abstractions that make all subsequent tasks 30-50% simpler.

### Task 1: Enhance Run Language Grammar for Categorical Diagrams
**File**: `jules_task_1_run_language_grammar.yaml`  
**Priority**: High  
**Effort**: 4-6 hours  
**Dependencies**: None

Enhance the Run Language parser to handle full categorical diagram syntax (category, objects, morphisms, composition) so it can parse `boot/boot.yaml`.

### Task 2: Implement Action Execution in Run Language
**File**: `jules_task_2_run_language_execution.yaml`  
**Priority**: High  
**Effort**: 3-5 hours  
**Dependencies**: None

Implement actual execution of Run Language actions (shell commands, make targets, titi processes) instead of just printing messages.

### Task 3: Implement Stage 1 Bootstrap Tools (lex, yacc)
**File**: `jules_task_3_stage1_tools.yaml`  
**Priority**: Medium  
**Effort**: 3-4 hours  
**Dependencies**: None

Create `bin/lex` and `bin/yacc` for Stage 1 bootstrap. Can be wrappers or minimal generators.

### Task 4: Complete Stage 2 Self-Hosting Bootstrap
**File**: `jules_task_4_stage2_selfhost.yaml`  
**Priority**: High  
**Effort**: 4-6 hours  
**Dependencies**: Task 2 (execution)

Implement and verify Stage 2 self-hosting where the bootstrapped system rebuilds itself.

### Task 5: Integrate ChyP Theorem Prover with YAML Backend
**File**: `jules_task_5_chyp_integration.yaml`  
**Priority**: Medium  
**Effort**: 3-4 hours  
**Dependencies**: None

Merge the chyp-implementation branch and integrate categorical proof verification into the bootstrap process.

## How to Spawn to Jules

### Option 1: GitHub Issues (Recommended)
1. Create 5 GitHub issues in the titi-org/titi repository
2. Copy the content of each task YAML file into the issue description
3. Add label `jules` to each issue
4. Jules will automatically pick up and work on labeled issues

### Option 2: Direct Task Files
1. Commit these task files to the repository
2. Push to a branch (e.g., `tasks/jules-spawn`)
3. Reference the task files in GitHub issues or PR descriptions
4. Jules can read and execute based on the task specifications

### Option 3: Manual Spawning
For each task file:
```bash
# Create GitHub issue with task content
gh issue create \
  --title "$(yq '.title' jules_task_N_*.yaml)" \
  --body-file jules_task_N_*.yaml \
  --label jules \
  --label bootstrap
```

## Task Execution Order

### Parallel Track (Can run simultaneously):
- Task 1: Run Language Grammar (Session 1)
- Task 2: Run Language Execution (Session 2)
- Task 3: Stage 1 Tools (Session 3)
- Task 5: ChyP Integration (Session 4)

### Sequential Track (Depends on Task 2):
- Task 4: Stage 2 Self-Hosting (Session 5) - Start after Task 2 completes

## Current Repository State

**Branch**: `main`  
**Latest Commit**: `3cb01e7` - feat: verify run language parser execution and update task tracking

**Working Components**:
- ✅ bin/titi with 7 parsers (YAML, JSON, LISP, MAKE, BNF, SH, RUN)
- ✅ Run Language parser (simple sequences only)
- ✅ Stage 1 tools: bin/make, bin/cc
- ✅ Advanced shell grammar with control flow

**Pending Work**:
- ❌ Run Language: Full categorical diagram support
- ❌ Run Language: Action execution
- ❌ Stage 1: bin/lex, bin/yacc
- ❌ Stage 2: Self-hosting verification
- ❌ ChyP: Integration with bootstrap

## Success Criteria

All tasks complete when:
1. `./bin/titi boot/boot.yaml` parses and executes successfully
2. Bootstrap actions execute (not just print)
3. Stage 1 has complete toolchain (make, cc, lex, yacc)
4. `make stage2` completes self-hosting rebuild
5. ChyP can verify categorical properties of bootstrap

## Notes for Jules

- Each task is independent and can be worked on in parallel
- Task files include detailed implementation guidance
- Test cases and acceptance criteria are clearly defined
- Reference files and current state documented
- Follow the existing code patterns in src/*/

## Contact

For questions or coordination:
- Repository: https://github.com/titi-org/titi
- Task logs: var/log/spawn_remaining_tasks/
- Integration summary: var/log/spawn_remaining_tasks/INTEGRATION_SUMMARY.md
