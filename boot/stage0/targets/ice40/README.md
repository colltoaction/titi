# Titi iCE40 LED Blinking Sequence

This directory contains the integration for displaying the **TITI** blinking LED sequence on an iCE40 FPGA via UART.

## Overview

The TITI sequence is displayed in **Morse code**:
- **T** = `-` (dash) = 750ms LED on
- **I** = `..` (dot dot) = 250ms LED on, 250ms gap, 250ms LED on

### Pattern
```
T    I    T    I
-    ..   -    ..
```

## Hardware Setup

### Requirements
- iCE40 FPGA board (e.g., iCE40-HX8K Breakout Board, Lattice iCEStick, or EDU-FPGA)
- USB cable for UART connection
- 4 LEDs connected to the FPGA GPIO pins

### Connection
The FPGA should be connected via USB, typically appearing as `/dev/ttyUSB1` (Channel B for EDU-FPGA boards).

To check your device:
```bash
ls -l /dev/ttyUSB*
```

## Software Components

### 1. Verilog Module (`titi_blink.v`)
Hardware description for the LED sequence state machine:
- Implements Morse code timing
- Controls 4 LEDs with different patterns for dots and dashes
- Includes UART TX for debugging output
- Runs on 12 MHz clock (standard for iCE40)

**LED Patterns:**
- **Dash (T)**: All 4 LEDs on (`1111`)
- **Dot 1 (I)**: LEDs 0-1 on (`0011`)
- **Dot 2 (I)**: LEDs 2-3 on (`1100`)

### 2. UART Controller (`titi_uart_blink.c`)
C program to send LED control commands via UART:
- Connects to iCE40 at 115200 baud
- Sends timed LED on/off commands
- Displays Morse pattern on console
- Supports infinite loop or fixed repetitions

### 3. UART Terminal (`uart_term.c`)
Bidirectional UART terminal for debugging:
- Monitor FPGA output
- Send commands interactively
- Useful for development and testing

## Usage

### Build Everything
```bash
cd boot/stage0
make
```

### Run the TITI Sequence
```bash
# Using the Makefile target (infinite loop)
make titi

# Or run directly with custom port
./titi_uart_blink /dev/ttyUSB1

# Run with limited repetitions (e.g., 5 times)
./titi_uart_blink /dev/ttyUSB1 5
```

### Interactive UART Terminal
```bash
./uart_term /dev/ttyUSB1
```

## Timing Specifications

Based on standard Morse code timing with a dot duration of 250ms:

| Element | Duration | Description |
|---------|----------|-------------|
| Dot | 250ms | Short LED pulse |
| Dash | 750ms | Long LED pulse (3× dot) |
| Symbol gap | 250ms | Gap between dots/dashes in same letter |
| Letter gap | 750ms | Gap between letters (T and I) |
| Word gap | 1750ms | Gap before repeating TITI |

## Example Output

```
# Titi LED Sequence Controller
# Connecting to /dev/ttyUSB1 at 115200 baud
# Connected successfully
# Morse Code: T=dash, I=dot-dot
# Pattern: T I T I (repeating)
# Press Ctrl+C to exit

[Iteration 1] 
--- TITI Sequence Start ---
T-I..T-I..
--- TITI Sequence Complete ---

[Iteration 2] 
--- TITI Sequence Start ---
T-I..T-I..
--- TITI Sequence Complete ---
```

## Integration with Boot Sequence

The TITI sequence is part of the iCE40 boot process defined in `titi_boot_ice40.yaml`:

```yaml
boot:
  stage0:
    - initialize_automata
    - load_meta_grammar
    - compile_verilog_target    # Compiles titi_blink.v
    - generate_bitstream        # Creates FPGA bitstream
    - flash_fpga                # Programs the iCE40
    - start_uart_session        # Runs titi_uart_blink
```

## Troubleshooting

### Permission Denied on /dev/ttyUSB*
Add your user to the `dialout` group:
```bash
sudo usermod -a -G dialout $USER
# Log out and back in for changes to take effect
```

### Device Not Found
Check which USB device your FPGA is using:
```bash
dmesg | grep tty
ls -l /dev/ttyUSB*
```

Then specify the correct device:
```bash
./titi_uart_blink /dev/ttyUSB0
```

### No LED Response
1. Verify UART connection is working:
   ```bash
   ./uart_term /dev/ttyUSB1
   ```
2. Check FPGA is programmed with compatible firmware
3. Verify baud rate matches (115200)
4. Check LED connections to GPIO pins

## Future Enhancements

- [ ] Add support for custom messages in Morse code
- [ ] Implement bidirectional communication protocol
- [ ] Add FPGA synthesis automation (Yosys + nextpnr)
- [ ] Create automated bitstream generation from Verilog
- [ ] Add support for different iCE40 board variants
- [ ] Implement error checking and acknowledgment protocol

## References

- [iCE40 FPGA Documentation](http://www.latticesemi.com/iCE40)
- [Morse Code Timing Standards](https://en.wikipedia.org/wiki/Morse_code)
- [UART Protocol](https://en.wikipedia.org/wiki/Universal_asynchronous_receiver-transmitter)
- Titi Boot Sequence: `titi_boot_ice40.yaml`
- iCE40 Bitstream Grammar: `grammars/ice40.bnf`
