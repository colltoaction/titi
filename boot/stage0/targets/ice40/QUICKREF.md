# 🚀 TITI iCE40 Quick Reference

## Current Status
✅ USB/IP tools installed  
✅ Build system ready  
⏳ **Waiting for FPGA to be attached**

## Attach Your FPGA (Do This First!)

### On Windows (PowerShell as Admin):
```powershell
# Step 1: List USB devices
usbipd list

# Step 2: Find your FPGA (look for FTDI, Lattice, or similar)
# Example output:
# BUSID  VID:PID    DEVICE                    STATE
# 2-3    0403:6010  USB Serial Converter      Not attached

# Step 3: Bind it (one-time setup)
usbipd bind --busid 2-3

# Step 4: Attach to WSL2
usbipd attach --wsl --busid 2-3
```

### Verify in WSL2:
```bash
./check_fpga.sh
```

## Once FPGA is Attached

### Quick Start
```bash
./quickstart.sh          # Interactive menu
```

### Direct Commands
```bash
make titi                # Run TITI LED sequence
make term                # Open UART terminal
make synth-icestick      # Synthesize for iCEStick
make synth-hx8k          # Synthesize for HX8K
make flash               # Flash to FPGA
```

## Expected TITI Pattern

```
T    I    T    I
-    ..   -    ..

DASH (750ms) → DOT (250ms) → DOT (250ms) → DASH (750ms) → DOT (250ms) → DOT (250ms)
```

## Troubleshooting

### "usbipd: command not found" (Windows)
Install usbipd-win:
```powershell
winget install --interactive --exact dorssel.usbipd-win
```

### Permission denied on /dev/ttyUSB*
```bash
sudo chmod 666 /dev/ttyUSB*
```

### Device disconnects
Re-attach in PowerShell:
```powershell
usbipd detach --busid 2-3
usbipd attach --wsl --busid 2-3
```

## Files & Documentation

- `NEXT_STEPS.md` - Detailed getting started guide
- `WSL2_SETUP.md` - Complete WSL2 setup instructions
- `README.md` - Full iCE40 documentation
- `check_fpga.sh` - Check connection status

## Support

Run `./check_fpga.sh` anytime to see connection status and next steps.
