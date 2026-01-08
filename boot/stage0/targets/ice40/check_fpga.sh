#!/bin/bash
# Check FPGA Connection Status

echo "========================================="
echo "  FPGA Connection Status Check"
echo "========================================="
echo ""

# Check for USB devices
echo "📋 USB Devices in WSL2:"
lsusb
echo ""

# Check for FTDI devices specifically
if lsusb | grep -qi ftdi; then
    echo "✅ FTDI device found!"
    lsusb | grep -i ftdi
else
    echo "❌ No FTDI device found"
fi
echo ""

# Check for serial devices
echo "📋 Serial Devices:"
if ls /dev/ttyUSB* 2>/dev/null; then
    echo "✅ Found USB serial devices:"
    ls -l /dev/ttyUSB*
else
    echo "❌ No /dev/ttyUSB* devices found"
fi
echo ""

# Check if usbip is installed
echo "📋 USB/IP Status:"
if command -v usbip >/dev/null 2>&1; then
    echo "✅ usbip installed: $(usbip version)"
else
    echo "❌ usbip not installed"
fi
echo ""

echo "========================================="
echo "  Next Steps"
echo "========================================="
echo ""

if ! lsusb | grep -qi ftdi && ! ls /dev/ttyUSB* 2>/dev/null; then
    echo "Your FPGA is not yet attached to WSL2."
    echo ""
    echo "To attach it:"
    echo ""
    echo "1. Open PowerShell as Administrator on Windows"
    echo ""
    echo "2. Run these commands:"
    echo "   PS> usbipd list"
    echo "   (Look for your FPGA - usually FTDI or Lattice)"
    echo ""
    echo "   PS> usbipd bind --busid X-Y"
    echo "   (Replace X-Y with the BUSID from the list)"
    echo ""
    echo "   PS> usbipd attach --wsl --busid X-Y"
    echo ""
    echo "3. Then run this script again to verify"
    echo ""
    echo "See WSL2_SETUP.md for detailed instructions."
else
    echo "✅ Your FPGA appears to be connected!"
    echo ""
    echo "You can now:"
    echo "  • Run the TITI sequence: make titi"
    echo "  • Open UART terminal: make term"
    echo "  • Run quick start: ./quickstart.sh"
fi
echo ""
