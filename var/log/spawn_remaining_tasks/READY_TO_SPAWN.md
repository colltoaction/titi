# Task Spawning Complete - Ready for Jules

## Summary

✅ **6 tasks created** and ready to spawn to jules.google.com  
✅ **Environment setup script** created (`jules_env_setup.sh`)  
✅ **All tasks** configured to start with `bin/titi-sh`  
✅ **Task 0** added as preparatory refactoring  
✅ **Dependencies** properly configured  

## Task Execution Order

```
┌─────────────────────────────────────┐
│  Task 0: Refactor Common Patterns   │  ← Execute FIRST (2-3 hours)
│  Creates utilities for Tasks 1-5    │
└─────────────────────────────────────┘
                 │
                 ├──────────────┬──────────────┬──────────────┬──────────────┐
                 ▼              ▼              ▼              ▼              ▼
         ┌──────────────┐ ┌──────────────┐ ┌──────────────┐ ┌──────────────┐ ┌──────────────┐
         │   Task 1     │ │   Task 2     │ │   Task 3     │ │   Task 5     │ │   Task 4     │
         │  Grammar     │ │  Execution   │ │  Tools       │ │  ChyP        │ │  Stage 2     │
         │  (4-6h)      │ │  (3-5h)      │ │  (3-4h)      │ │  (3-4h)      │ │  (4-6h)      │
         └──────────────┘ └──────────────┘ └──────────────┘ └──────────────┘ └──────────────┘
                                   │                                               │
                                   └───────────────────────────────────────────────┘
                                              (Task 4 also depends on Task 2)
```

## Files Created

### Task Definitions
- `.agent/tasks/jules_task_0_refactor_common.yaml` - Preparatory refactoring ⭐
- `.agent/tasks/jules_task_1_run_language_grammar.yaml` - Categorical grammar
- `.agent/tasks/jules_task_2_run_language_execution.yaml` - Action execution
- `.agent/tasks/jules_task_3_stage1_tools.yaml` - lex/yacc tools
- `.agent/tasks/jules_task_4_stage2_selfhost.yaml` - Self-hosting
- `.agent/tasks/jules_task_5_chyp_integration.yaml` - ChyP integration

### Documentation
- `.agent/tasks/README_JULES_TASKS.md` - Full documentation
- `.agent/tasks/SPAWN_REFERENCE.md` - Quick reference
- `.agent/tasks/jules_env_setup.sh` - Environment setup script

### Logs
- `var/log/spawn_remaining_tasks/log.yaml` - Conversation log
- `var/log/spawn_remaining_tasks/INTEGRATION_SUMMARY.md` - Integration summary

## How to Spawn

### Option 1: GitHub Issues (Recommended)

```bash
# Spawn Task 0 first
gh issue create \
  --repo titi-org/titi \
  --title "Task 0: Refactor Common Patterns" \
  --body-file .agent/tasks/jules_task_0_refactor_common.yaml \
  --label jules \
  --label critical

# After Task 0 completes, spawn Tasks 1-5 in parallel
for i in 1 2 3 5; do
  gh issue create \
    --repo titi-org/titi \
    --title "$(grep '^title:' .agent/tasks/jules_task_${i}_*.yaml | cut -d'"' -f2)" \
    --body-file .agent/tasks/jules_task_${i}_*.yaml \
    --label jules
done

# Spawn Task 4 after Task 2 completes
gh issue create \
  --repo titi-org/titi \
  --title "Task 4: Complete Stage 2 Self-Hosting Bootstrap" \
  --body-file .agent/tasks/jules_task_4_stage2_selfhost.yaml \
  --label jules
```

### Option 2: Manual GitHub Issues

1. Go to https://github.com/titi-org/titi/issues/new
2. Copy content from each task YAML file
3. Add label: `jules`
4. Create in order: Task 0, then Tasks 1-5

## Environment Setup

Each Jules session will run:
```bash
./.agent/tasks/jules_env_setup.sh
```

This ensures:
- ✅ `bin/titi` and `bin/titi-sh` are built
- ✅ Stage 1 tools are ready
- ✅ Environment variables set
- ✅ **Jules starts in `titi-sh` shell**

## Expected Outcomes

After all tasks complete:

1. **Task 0**: Common utilities created
   - `src/core/exec_util.c` - Command execution
   - `src/core/ast_util.c` - AST manipulation
   - `src/core/parser_registry.c` - Parser framework
   - `src/core/error_util.c` - Error handling
   - `src/core/build_util.c` - Build helpers

2. **Task 1**: Run Language parses categorical diagrams
   - `./bin/titi boot/boot.yaml` works

3. **Task 2**: Actions execute (not just print)
   - Shell commands run
   - Make targets invoke
   - Titi processes execute

4. **Task 3**: Stage 1 has complete toolchain
   - `bin/lex` generates lexers
   - `bin/yacc` generates parsers

5. **Task 4**: Self-hosting verified
   - `make stage2` completes
   - System rebuilds itself

6. **Task 5**: ChyP integrated
   - Categorical proofs verify
   - YAML-based theorem proving

## Total Effort

- Task 0: 2-3 hours (critical path)
- Tasks 1-5: 17-25 hours (parallel)
- **Total**: 19-28 hours across 6 sessions

With 5 parallel Jules sessions after Task 0:
- **Wall time**: ~6-9 hours

## Current Repository State

**Branch**: `main`  
**Commit**: `026d022` - feat(sh): integrate chroot command from jules-fix-env branch

**Ready to spawn**: ✅ All tasks defined and documented

### Integrated Branches (Status: ✅ MERGED)
- `run-language-parser`
- `jules-rewrite-code-above-stage-0`
- `improve-boot-sh`
- `improve-titi-sh-boot`
- `jules-fix-env-titi-sh` (integrated chroot)
- `chyp-implementation`
- `tasks/jules-spawn`

### Pending Integration (Status: ⌛ EVALUATING)
- `remove-dependencies` (Significant refactor, avoiding for now)
- `jules-metacircular-implementation` (Unrelated histories)

## Next Steps

1. **Push to GitHub**:
   ```bash
   git push origin main
   ```

2. **Spawn Task 0** to Jules (wait for completion)

3. **Spawn Tasks 1-5** in parallel (after Task 0)

4. **Monitor progress** via GitHub issues

5. **Review and merge** PRs as they complete

## Success Criteria

All tasks complete when:
- ✅ Code duplication reduced by >50%
- ✅ `./bin/titi boot/boot.yaml` parses and executes
- ✅ `make stage2` completes successfully
- ✅ ChyP can verify categorical properties
- ✅ All tests pass
- ✅ Documentation updated

---

**Status**: 🟢 Ready to spawn to jules.google.com  
**Date**: 2026-01-08  
**Prepared by**: Antigravity AI
