#!/bin/bash
# Quick Start Script for TITI on iCE40 FPGA (WSL2)

set -e

echo "========================================="
echo "  TITI LED Sequence - iCE40 Quick Start"
echo "========================================="
echo ""

# Check if running in WSL2
if grep -qi microsoft /proc/version; then
    echo "✓ Running in WSL2"
    WSL2=true
else
    echo "✗ Not running in WSL2"
    WSL2=false
fi

echo ""
echo "Step 1: Checking for USB devices..."
if ls /dev/ttyUSB* >/dev/null 2>&1; then
    echo "✓ Found USB serial devices:"
    ls -l /dev/ttyUSB*
    USB_FOUND=true
else
    echo "✗ No USB devices found"
    USB_FOUND=false
    
    if [ "$WSL2" = true ]; then
        echo ""
        echo "To attach your FPGA to WSL2:"
        echo "1. Open PowerShell as Administrator on Windows"
        echo "2. Run: usbipd list"
        echo "3. Find your FPGA device (FTDI or Lattice)"
        echo "4. Run: usbipd attach --wsl --busid <BUSID>"
        echo ""
        echo "See WSL2_SETUP.md for detailed instructions"
    fi
fi

echo ""
echo "Step 2: Checking for iCE40 toolchain..."
TOOLS_FOUND=true

if command -v yosys >/dev/null 2>&1; then
    echo "✓ yosys found: $(yosys -V | head -1)"
else
    echo "✗ yosys not found"
    TOOLS_FOUND=false
fi

if command -v nextpnr-ice40 >/dev/null 2>&1; then
    echo "✓ nextpnr-ice40 found"
else
    echo "✗ nextpnr-ice40 not found"
    TOOLS_FOUND=false
fi

if command -v iceprog >/dev/null 2>&1; then
    echo "✓ iceprog found"
else
    echo "✗ iceprog not found"
    TOOLS_FOUND=false
fi

if [ "$TOOLS_FOUND" = false ]; then
    echo ""
    echo "To install the iCE40 toolchain, see WSL2_SETUP.md"
    echo "Or use Docker: docker pull hdlc/impl:ice40"
fi

echo ""
echo "Step 3: Checking simulation tools..."
if command -v iverilog >/dev/null 2>&1; then
    echo "✓ Icarus Verilog found"
    SIMULATE=true
else
    echo "✗ Icarus Verilog not found (optional for simulation)"
    echo "  Install with: sudo apt install iverilog gtkwave"
    SIMULATE=false
fi

echo ""
echo "========================================="
echo "  What would you like to do?"
echo "========================================="
echo ""
echo "1. Run UART controller (requires USB device)"
echo "2. Simulate in software (no hardware needed)"
echo "3. Synthesize bitstream for iCEStick"
echo "4. Synthesize bitstream for HX8K board"
echo "5. Flash bitstream to FPGA"
echo "6. Show setup instructions"
echo "7. Exit"
echo ""
read -p "Enter choice [1-7]: " choice

case $choice in
    1)
        if [ "$USB_FOUND" = false ]; then
            echo "Error: No USB devices found. Attach your FPGA first."
            exit 1
        fi
        echo "Building UART controller..."
        make titi_uart_blink
        echo ""
        echo "Starting TITI sequence..."
        ./titi_uart_blink /dev/ttyUSB1
        ;;
    2)
        if [ "$SIMULATE" = false ]; then
            echo "Error: Icarus Verilog not installed"
            echo "Install with: sudo apt install iverilog gtkwave"
            exit 1
        fi
        echo "Running simulation..."
        make simulate
        ;;
    3)
        if [ "$TOOLS_FOUND" = false ]; then
            echo "Error: iCE40 toolchain not installed"
            exit 1
        fi
        echo "Synthesizing for iCEStick..."
        make synth-icestick
        ;;
    4)
        if [ "$TOOLS_FOUND" = false ]; then
            echo "Error: iCE40 toolchain not installed"
            exit 1
        fi
        echo "Synthesizing for HX8K..."
        make synth-hx8k
        ;;
    5)
        if [ ! -f "titi_blink.bin" ]; then
            echo "Error: No bitstream found. Run synthesis first (option 3 or 4)"
            exit 1
        fi
        if [ "$USB_FOUND" = false ]; then
            echo "Error: No USB devices found. Attach your FPGA first."
            exit 1
        fi
        echo "Flashing to FPGA..."
        make flash
        ;;
    6)
        cat WSL2_SETUP.md
        ;;
    7)
        echo "Goodbye!"
        exit 0
        ;;
    *)
        echo "Invalid choice"
        exit 1
        ;;
esac

echo ""
echo "Done!"
