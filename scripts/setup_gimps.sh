#!/bin/bash
# GIMPS Setup Script for Contributing to 80M Milestone
# This script downloads and configures mprime for GIMPS participation

set -e

echo "╔════════════════════════════════════════════════════════════╗"
echo "║         GIMPS Setup - Contribute to 80M Milestone          ║"
echo "╚════════════════════════════════════════════════════════════╝"
echo ""

# Create GIMPS directory
GIMPS_DIR="$HOME/gimps"
mkdir -p "$GIMPS_DIR"
cd "$GIMPS_DIR"

echo "📥 Downloading mprime (GIMPS software)..."
MPRIME_VERSION="p95v308b17.linux64.tar.gz"
DOWNLOAD_URL="https://www.mersenne.org/ftp_root/gimps/$MPRIME_VERSION"

if [ ! -f "$MPRIME_VERSION" ]; then
    wget "$DOWNLOAD_URL"
    tar -xzf "$MPRIME_VERSION"
    echo "✅ mprime downloaded and extracted"
else
    echo "✅ mprime already downloaded"
fi

cd mprime || { echo "❌ mprime directory not found"; exit 1; }

echo ""
echo "📋 GIMPS Status (2026-01-09):"
echo "  • Verified below: 79,610,189"
echo "  • Target: 80,000,000"
echo "  • Remaining: 102 exponents"
echo ""

echo "⚙️  Next Steps:"
echo ""
echo "1. Create GIMPS account (if you haven't):"
echo "   Visit: https://www.mersenne.org/"
echo "   Click 'Join GIMPS' and register"
echo ""
echo "2. Configure mprime:"
echo "   cd $GIMPS_DIR/mprime"
echo "   ./mprime -m"
echo ""
echo "3. Select work preference:"
echo "   • Choose 'Double-check' for 80M milestone"
echo "   • Request exponent range: 79610189-80000000"
echo ""
echo "4. Start contributing:"
echo "   ./mprime"
echo "   (Runs in foreground - press Ctrl+C to stop)"
echo ""
echo "5. Advanced: Manual assignments"
echo "   Visit: https://www.mersenne.org/assignments/"
echo "   Request specific exponents in 79.6M-80M range"
echo ""

echo "💡 Tips:"
echo "  • mprime runs at lowest priority (won't slow your system)"
echo "  • Results auto-submit when online"
echo "  • Each ~80M exponent takes 1-2 hours on modern CPU"
echo "  • You directly contribute to the 80 million milestone!"
echo ""

echo "✅ Setup complete! mprime is ready in: $GIMPS_DIR/mprime"
echo ""
echo "Run: cd $GIMPS_DIR/mprime && ./mprime -m"
