# Quick Reference: Spawning Tasks to Jules

## 5 Tasks Ready for jules.google.com

### Prerequisites
- Repository: `titi-org/titi`
- Branch: `main`
- Commit: `7d3d31a` (or later)

### Task Files Location
```
.agent/tasks/
├── jules_env_setup.sh              # Environment setup script (run first!)
├── jules_task_1_run_language_grammar.yaml
├── jules_task_2_run_language_execution.yaml
├── jules_task_3_stage1_tools.yaml
├── jules_task_4_stage2_selfhost.yaml
├── jules_task_5_chyp_integration.yaml
└── README_JULES_TASKS.md           # Full documentation
```

## Spawning Methods

### Method 1: GitHub Issues with `jules` Label

```bash
# For each task (1-5):
gh issue create \
  --repo titi-org/titi \
  --title "$(head -n 2 .agent/tasks/jules_task_N_*.yaml | tail -n 1 | cut -d'"' -f2)" \
  --body-file .agent/tasks/jules_task_N_*.yaml \
  --label jules \
  --label bootstrap \
  --label high-priority
```

### Method 2: Direct Task Assignment

Create issues manually at: https://github.com/titi-org/titi/issues/new

Copy-paste content from each task YAML file and add label: `jules`

### Method 3: Batch Spawn Script

```bash
#!/bin/sh
for task in .agent/tasks/jules_task_*.yaml; do
    title=$(grep '^title:' "$task" | cut -d'"' -f2)
    gh issue create \
      --repo titi-org/titi \
      --title "$title" \
      --body-file "$task" \
      --label jules
    sleep 2
done
```

## Task Execution Order

### Parallel Sessions (Start simultaneously):
- **Session 1**: Task 1 - Run Language Grammar
- **Session 2**: Task 2 - Run Language Execution  
- **Session 3**: Task 3 - Stage 1 Tools
- **Session 5**: Task 5 - ChyP Integration

### Sequential Session (Start after Task 2):
- **Session 4**: Task 4 - Stage 2 Self-Hosting (depends on Task 2)

## Environment Setup (CRITICAL)

Each Jules session MUST start with:

```bash
cd /path/to/titi
./.agent/tasks/jules_env_setup.sh
```

This ensures Jules works in `titi-sh` with proper environment.

## Monitoring Progress

### Check Task Status
```bash
# View all Jules issues
gh issue list --label jules --repo titi-org/titi

# View specific task
gh issue view <issue-number> --repo titi-org/titi
```

### Check Commits
```bash
# Jules commits will have author: google-labs-jules[bot]
git log --author="google-labs-jules" --oneline
```

### Check Branches
```bash
# Jules creates branches like: origin/task-name-<hash>
git branch -r | grep origin/ | grep -v main
```

## Success Criteria

All tasks complete when:
- ✅ `./bin/titi boot/boot.yaml` parses successfully
- ✅ Bootstrap actions execute (not just print)
- ✅ `make stage2` completes without errors
- ✅ ChyP integration merged
- ✅ All tests pass

## Task Summary

| # | Task | Priority | Effort | Dependencies |
|---|------|----------|--------|--------------|
| 1 | Run Language Grammar | High | 4-6h | None |
| 2 | Run Language Execution | High | 3-5h | None |
| 3 | Stage 1 Tools | Medium | 3-4h | None |
| 4 | Stage 2 Self-Hosting | High | 4-6h | Task 2 |
| 5 | ChyP Integration | Medium | 3-4h | None |

**Total Estimated Effort**: 17-25 hours across 5 parallel sessions

## Contact & Coordination

- **Task Logs**: `var/log/spawn_remaining_tasks/`
- **Integration Summary**: `var/log/spawn_remaining_tasks/INTEGRATION_SUMMARY.md`
- **Current State**: All parsers integrated, Run Language working on simple sequences

## Notes

- Each task is self-contained with detailed instructions
- Test cases and acceptance criteria included
- Reference files documented
- Jules will create PRs for each completed task
- Review and merge PRs as they complete
