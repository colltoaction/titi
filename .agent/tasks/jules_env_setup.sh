#!/bin/sh
# Jules Environment Setup for Titi Bootstrap Tasks
# This script prepares the environment for Jules to work on bootstrap tasks

set -e

echo "=== Titi Jules Environment Setup ==="

# 1. Verify we're in the titi repository
if [ ! -f "Makefile" ] || [ ! -d "boot" ]; then
    echo "Error: Not in titi repository root"
    exit 1
fi

# 2. Build bin/titi-sh if not present
if [ ! -f "bin/titi-sh" ]; then
    echo "Building bin/titi-sh..."
    make bin/titi-sh
fi

# 3. Build bin/titi if not present
if [ ! -f "bin/titi" ]; then
    echo "Building bin/titi..."
    make bin/titi
fi

# 4. Verify Stage 1 tools
echo "Verifying Stage 1 tools..."
make stage1-make stage1-cc

# 5. Create task workspace
mkdir -p var/log/jules_sessions
mkdir -p var/tmp

# 6. Set up environment variables
export TITI_ROOT="$(pwd)"
export PATH="$TITI_ROOT/bin:$TITI_ROOT/boot/stage1/bin:$PATH"
export SHELL="$TITI_ROOT/bin/titi-sh"

# 7. Verify titi-sh works
echo "Testing titi-sh..."
echo "echo 'titi-sh ready'" | ./bin/titi-sh -c "cat"

# 8. Display environment
echo ""
echo "=== Environment Ready ==="
echo "TITI_ROOT: $TITI_ROOT"
echo "SHELL: $SHELL"
echo "PATH: $PATH"
echo ""
echo "Available tools:"
ls -1 bin/ boot/stage1/bin/ 2>/dev/null | sort -u | sed 's/^/  - /'
echo ""
echo "=== Starting titi-sh ==="
echo ""

# 9. Start titi-sh for Jules
exec ./bin/titi-sh
