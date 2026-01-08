# TITI on iCE40 FPGA - WSL2 Setup Guide

## WSL2 USB Passthrough Setup

WSL2 doesn't natively support USB devices. You need to use **usbipd-win** to attach USB devices to WSL2.

### Step 1: Install usbipd-win (Windows Side)

On your **Windows host**, install usbipd-win:

```powershell
# Using winget (Windows 11)
winget install --interactive --exact dorssel.usbipd-win

# Or download from: https://github.com/dorssel/usbipd-win/releases
```

### Step 2: Install USB/IP Tools (WSL2 Side)

In your **WSL2 terminal**:

```bash
sudo apt update
sudo apt install linux-tools-generic hwdata
sudo update-alternatives --install /usr/local/bin/usbip usbip /usr/lib/linux-tools/*-generic/usbip 20
```

### Step 3: Attach Your iCE40 FPGA

#### On Windows (PowerShell as Administrator):

```powershell
# List all USB devices
usbipd list

# Find your FPGA (look for FTDI or Lattice device)
# Example output:
# BUSID  VID:PID    DEVICE                    STATE
# 2-3    0403:6010  USB Serial Converter A    Not attached

# Bind the device (one-time setup)
usbipd bind --busid 2-3

# Attach to WSL2
usbipd attach --wsl --busid 2-3
```

#### Verify in WSL2:

```bash
# Check if device is visible
lsusb | grep -i ftdi

# Check for serial devices
ls -l /dev/ttyUSB*
```

You should see `/dev/ttyUSB0` and `/dev/ttyUSB1` (FTDI chips have 2 channels).

### Step 4: Set Permissions

```bash
# Add yourself to dialout group
sudo usermod -a -G dialout $USER

# Or use sudo for testing
sudo chmod 666 /dev/ttyUSB*
```

## Quick Start: Run TITI Sequence

Once your FPGA is attached to WSL2:

```bash
cd boot/stage0/targets/ice40

# Build the UART controller
make titi_uart_blink

# Run the sequence (adjust device if needed)
./titi_uart_blink /dev/ttyUSB1

# Or use the Makefile target
make titi
```

## Option 1: UART-Controlled LEDs (No Synthesis Needed)

If your iCE40 already has firmware that responds to UART commands, you can use the UART controller directly:

```bash
./titi_uart_blink /dev/ttyUSB1 10  # Run 10 iterations
```

## Option 2: Full FPGA Synthesis (Using Native Titi Toolchain)

### Install Dependencies

Install the required system packages:

```bash
sudo apt update
sudo apt install -y build-essential bison flex libftdi-dev git
```
> **Note:** We previously required `yosys`, `nextpnr`, and `fpga-icestorm`. These have been replaced by Titi's native `synthesis_boot` toolchain!

# Install Yosys (synthesis)
git clone https://github.com/YosysHQ/yosys.git
cd yosys
make -j$(nproc)
sudo make install
cd ..

# Install nextpnr (place & route)
git clone https://github.com/YosysHQ/nextpnr.git
cd nextpnr
cmake -DARCH=ice40 -DCMAKE_INSTALL_PREFIX=/usr/local .
make -j$(nproc)
sudo make install
cd ..

# Install icestorm (bitstream tools)
git clone https://github.com/YosysHQ/icestorm.git
cd icestorm
make -j$(nproc)
sudo make install
cd ..
```

### Synthesize the TITI Bitstream

```bash
cd boot/stage0/targets/ice40

# Synthesize for your board (choose one):
make synth-icestick   # For Lattice iCEStick
make synth-hx8k       # For iCE40-HX8K Breakout

# Flash to FPGA
make flash
```

## Option 3: Docker-Based Synthesis (Easiest)

Use a pre-built Docker image with all tools:

```bash
# Pull the image
docker pull hdlc/impl:ice40

# Run synthesis
docker run --rm -v $(pwd):/work hdlc/impl:ice40 \
  sh -c "yosys -p 'synth_ice40 -top titi_blink -json titi.json' titi_blink.v && \
         nextpnr-ice40 --hx8k --json titi.json --pcf titi_blink_hx8k.pcf --asc titi.asc && \
         icepack titi.asc titi.bin"

# Flash (requires USB passthrough)
iceprog titi.bin
```

## Troubleshooting WSL2 + USB

### Device Not Showing Up

```bash
# In Windows PowerShell (Admin):
usbipd list
usbipd attach --wsl --busid <BUSID>

# In WSL2:
dmesg | tail -20  # Check kernel messages
lsusb             # List USB devices
```

### Permission Denied

```bash
# Quick fix (temporary)
sudo chmod 666 /dev/ttyUSB*

# Permanent fix
sudo usermod -a -G dialout $USER
# Then log out and back in
```

### USB Device Disconnects

WSL2 USB passthrough can be unstable. If device disconnects:

```powershell
# In Windows PowerShell (Admin):
usbipd detach --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```

### Auto-Attach on Boot

Create a Windows scheduled task or startup script:

```powershell
# save as attach-fpga.ps1
usbipd attach --wsl --busid 2-3
```

## Alternative: Use Windows Tools

If WSL2 USB passthrough is too problematic, you can:

1. **Synthesize in WSL2** (using Docker or native tools)
2. **Copy bitstream to Windows** (`/mnt/c/Users/YourName/Desktop/`)
3. **Flash from Windows** using [APIO](https://github.com/FPGAwars/apio) or Lattice iCEcube2

```bash
# In WSL2 - build bitstream
cd boot/stage0/targets/ice40
make synth-icestick

# Copy to Windows
cp titi.bin /mnt/c/Users/$USER/Desktop/

# In Windows - install APIO
pip install apio
apio install ice40
apio upload titi.bin
```

## Testing Without Hardware

Use Icarus Verilog for simulation:

```bash
sudo apt install iverilog gtkwave

# Create and run testbench
cd boot/stage0/targets/ice40
make simulate
```

## Expected Behavior

Once programmed, your iCE40 should display:

1. **DASH** (T): All 4 LEDs on for 750ms
2. **GAP**: 250ms
3. **DOT** (I): LEDs 0-1 on for 250ms
4. **GAP**: 250ms  
5. **DOT** (I): LEDs 2-3 on for 250ms
6. **GAP**: 750ms
7. **DASH** (T): All 4 LEDs on for 750ms
8. **GAP**: 250ms
9. **DOT** (I): LEDs 0-1 on for 250ms
10. **GAP**: 250ms
11. **DOT** (I): LEDs 2-3 on for 250ms
12. **PAUSE**: 1750ms, then repeat

## Next Steps

1. Attach your FPGA to WSL2 using usbipd
2. Verify `/dev/ttyUSB*` devices appear
3. Choose synthesis method (native, Docker, or Windows)
4. Build and flash the bitstream
5. Watch the TITI sequence blink!

## References

- [usbipd-win GitHub](https://github.com/dorssel/usbipd-win)
- [WSL USB Support](https://learn.microsoft.com/en-us/windows/wsl/connect-usb)
- [IceStorm Project](https://github.com/YosysHQ/icestorm)
- [Yosys Documentation](https://yosyshq.net/yosys/)
