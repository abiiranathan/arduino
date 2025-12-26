# Arduino Blink - Pure C with CMake

A minimal blink program for Arduino (ATmega328P) written in pure C without the Arduino IDE or libraries.

## Hardware

- **Target**: Arduino Uno, Arduino Nano, or any ATmega328P-based board
- **LED**: Built-in LED on Digital Pin 13 (PB5)

## Prerequisites

### Linux/macOS

```bash
# Debian/Ubuntu
sudo apt-get install gcc-avr avr-libc avrdude cmake

# macOS (Homebrew)
brew install avr-gcc avrdude cmake
brew tap osx-cross/avr
brew install avr-gcc
```

### Windows

1. Install [WinAVR](https://sourceforge.net/projects/winavr/) or AVR toolchain from Microchip
2. Install [CMake](https://cmake.org/download/)
3. Install [avrdude](https://github.com/avrdudes/avrdude/releases)
4. Add all to PATH

### Verify Installation

```bash
avr-gcc --version
avrdude -?
cmake --version
```

## Project Structure

```
.
├── CMakeLists.txt    # Build configuration
├── main.c            # Blink program source
└── README.md         # This file
```

## Building

### 1. Configure Build

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..
```

### 2. Compile

```bash
# Build the project
cmake --build .

# Or use make directly
make
```

This generates:
- `avr_blink.elf` - ELF executable with debug symbols
- `avr_blink.hex` - Intel HEX file for flashing
- `avr_blink.eep` - EEPROM contents (if any)
- `avr_blink.map` - Linker map file

## Flashing

### Configure Programmer Settings

Edit `CMakeLists.txt` or override via command line:

```bash
# Arduino Uno (Linux)
cmake .. -DAVRDUDE_PROGRAMMER=arduino -DAVRDUDE_PORT=/dev/ttyACM0 -DAVRDUDE_BAUD=115200

# Arduino Nano (Linux)
cmake .. -DAVRDUDE_PROGRAMMER=arduino -DAVRDUDE_PORT=/dev/ttyUSB0 -DAVRDUDE_BAUD=57600

# Arduino Uno (macOS)
cmake .. -DAVRDUDE_PROGRAMMER=arduino -DAVRDUDE_PORT=/dev/cu.usbmodem14101

# Windows (adjust COM port)
cmake .. -DAVRDUDE_PROGRAMMER=arduino -DAVRDUDE_PORT=COM3

# USBasp programmer
cmake .. -DAVRDUDE_PROGRAMMER=usbasp -DAVRDUDE_PORT=usb
```

### Flash to Arduino

```bash
# Flash using CMake target
cmake --build . --target flash

# Or use make
make flash
```

### Manual Flash (if needed)

```bash
# Arduino Uno
avrdude -c arduino -p atmega328p -P /dev/ttyACM0 -b 115200 -U flash:w:avr_blink.hex:i

# Arduino Nano
avrdude -c arduino -p atmega328p -P /dev/ttyUSB0 -b 57600 -U flash:w:avr_blink.hex:i

# USBasp
avrdude -c usbasp -p atmega328p -U flash:w:avr_blink.hex:i
```

## Troubleshooting

### Permission Denied (Linux)

Add your user to the `dialout` group:

```bash
sudo usermod -a -G dialout $USER
# Log out and back in for changes to take effect
```

Or use `sudo`:

```bash
sudo cmake --build . --target flash
```

### Port Not Found

List available ports:

```bash
# Linux
ls /dev/tty*

# macOS
ls /dev/cu.*

# Windows
mode
```

### Wrong Programmer Type

Common programmer values for `AVRDUDE_PROGRAMMER`:
- `arduino` - Arduino bootloader (most common)
- `usbasp` - USBasp programmer
- `usbtiny` - USBtinyISP
- `avrisp2` - AVRISP mkII
- `stk500v2` - STK500 v2

### Baud Rate Issues

Arduino Nano clones often use old bootloaders with 57600 baud instead of 115200. If flashing fails, try:

```bash
cmake .. -DAVRDUDE_BAUD=57600
```

## Customization

### Change Blink Speed

Edit `main.c`:

```c
#define BLINK_DELAY_MS 1000  /* Change to desired milliseconds */
```

### Different Pin

Edit `main.c`:

```c
#define LED_PIN PB3        /* e.g., PB3 = Digital Pin 11 */
#define LED_PORT PORTB
#define LED_DDR DDRB
```

### Different MCU

Edit `CMakeLists.txt`:

```cmake
set(MCU atmega2560)      # For Arduino Mega
set(F_CPU 16000000UL)    # Adjust if different clock
```

## Size Information

After building, you'll see output like:

```
AVR Memory Usage
Device: atmega328p

Program:     174 bytes (0.5% Full)
Data:          0 bytes (0.0% Full)
EEPROM:        0 bytes (0.0% Full)
```

## Fuse Bits (Advanced)

**WARNING**: Incorrect fuse settings can brick your Arduino!

Default Arduino Uno fuses:
```bash
make fuses  # Use with extreme caution
```

- Low Fuse (0xFF): 16MHz external crystal
- High Fuse (0xDE): Bootloader enabled, 512 bytes
- Extended Fuse (0xFD): Brown-out detection at 2.7V

## License

Public domain / MIT - use as you wish.