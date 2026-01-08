# ✅ USB/IP Tools Installed Successfully!

You're now ready to connect your iCE40 FPGA to WSL2.

## Next Steps

### 1. Attach Your FPGA (Windows Side)

Open **PowerShell as Administrator** on Windows and run:

```powershell
# List all USB devices
usbipd list
```

You should see output like:
```
BUSID  VID:PID    DEVICE                           STATE
2-3    0403:6010  USB Serial Converter A           Not attached
2-3    0403:6010  USB Serial Converter B           Not attached
```

Look for your FPGA device (usually FTDI or Lattice).

```powershell
# Bind the device (one-time setup)
usbipd bind --busid 2-3

# Attach to WSL2
usbipd attach --wsl --busid 2-3
```

### 2. Verify in WSL2

Back in your WSL2 terminal:

```bash
# Check if device is attached
lsusb | grep -i ftdi

# Check for serial devices
ls -l /dev/ttyUSB*
```

You should see `/dev/ttyUSB0` and `/dev/ttyUSB1`.

### 3. Run the TITI Sequence!

Choose your path:

#### Option A: Quick Start (Interactive)
```bash
./quickstart.sh
```

This will guide you through the options.

#### Option B: Direct UART Control
```bash
# Build the controller
make titi_uart_blink

# Run the sequence
./titi_uart_blink /dev/ttyUSB1
```

#### Option C: Full FPGA Synthesis
```bash
# For iCEStick
make synth-icestick
make flash

# For HX8K board
make synth-hx8k
make flash
```

## What You'll See

The TITI sequence displays in Morse code:

```
T    I    T    I
-    ..   -    ..
```

**Timing:**
- **DASH (T)**: All 4 LEDs on for 750ms
- **DOT (I)**: LEDs blink in pairs for 250ms each
- **Gaps**: 250ms between symbols, 750ms between letters

## Troubleshooting

### "Permission denied" on /dev/ttyUSB*
```bash
sudo chmod 666 /dev/ttyUSB*
# Or add yourself to dialout group:
sudo usermod -a -G dialout $USER
```

### Device disconnects
```powershell
# In Windows PowerShell (Admin):
usbipd detach --busid 2-3
usbipd attach --wsl --busid 2-3
```

### No USB devices in Windows
Make sure:
1. FPGA is plugged into USB
2. Drivers are installed (FTDI drivers for most boards)
3. Device shows up in Windows Device Manager

## Files Created

```
targets/ice40/
├── titi_blink.v              # Verilog hardware module
├── titi_uart_blink.c         # UART controller
├── uart_term.c               # Interactive terminal
├── synthesis_boot.c          # Bitstream generator
├── titi_blink_tb.v          # Simulation testbench
├── titi_blink_icestick.pcf  # Pin constraints (iCEStick)
├── titi_blink_hx8k.pcf      # Pin constraints (HX8K)
├── synthesize.sh            # Synthesis script
├── quickstart.sh            # Interactive setup
├── WSL2_SETUP.md            # Detailed guide
├── README.md                # Documentation
└── Makefile                 # Build system
```

## Need Help?

- **Full WSL2 setup**: See `WSL2_SETUP.md`
- **iCE40 documentation**: See `README.md`
- **Stage 0 overview**: See `../../README.md`

## Quick Reference

```bash
# Build everything
make

# Run TITI sequence
make titi

# Open UART terminal
make term

# Synthesize for iCEStick
make synth-icestick

# Synthesize for HX8K
make synth-hx8k

# Flash to FPGA
make flash

# Clean build artifacts
make clean
```

---

**You're all set!** 🎉

Run `./quickstart.sh` to get started, or jump straight to `make titi` if your FPGA is already attached.
