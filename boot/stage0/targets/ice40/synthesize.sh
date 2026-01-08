#!/bin/bash
# FPGA Synthesis Script for TITI Blink
# Supports iCEStick and iCE40-HX8K boards

set -e

BOARD=${1:-icestick}
TOP_MODULE="titi_blink"
VERILOG_SRC="titi_blink.v"

echo "# Synthesizing TITI blink for $BOARD"

# Select PCF based on board
case $BOARD in
    icestick)
        PCF="titi_blink_icestick.pcf"
        DEVICE="hx1k"
        PACKAGE="tq144"
        ;;
    hx8k)
        PCF="titi_blink_hx8k.pcf"
        DEVICE="hx8k"
        PACKAGE="ct256"
        ;;
    edu-fpga)
        PCF="titi_blink_edu_fpga.pcf"
        DEVICE="hx4k"
        PACKAGE="tq144"
        ;;
    *)
        echo "Error: Unknown board '$BOARD'"
        echo "Usage: $0 [icestick|hx8k]"
        exit 1
        ;;
esac

echo "# Board: $BOARD"
echo "# Device: $DEVICE"
echo "# PCF: $PCF"

# Check if tools are installed
if ! command -v yosys &> /dev/null; then
    echo "Error: yosys not found. Please install the iCE40 toolchain."
    echo "See WSL2_SETUP.md for installation instructions."
    exit 1
fi

# Step 1: Synthesis with Yosys
echo "# Step 1: Running Yosys synthesis..."
yosys -p "synth_ice40 -top $TOP_MODULE -json ${TOP_MODULE}.json" $VERILOG_SRC

# Step 2: Place & Route with nextpnr
echo "# Step 2: Running nextpnr place & route..."
nextpnr-ice40 --${DEVICE} --package ${PACKAGE} \
    --json ${TOP_MODULE}.json \
    --pcf $PCF \
    --asc ${TOP_MODULE}.asc

# Step 3: Generate bitstream with icepack
echo "# Step 3: Generating bitstream..."
icepack ${TOP_MODULE}.asc ${TOP_MODULE}.bin

echo "# Success! Bitstream generated: ${TOP_MODULE}.bin"
echo "# To flash: iceprog ${TOP_MODULE}.bin"
echo "# Or use: make flash"
