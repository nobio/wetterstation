# Wetterstation Debugging Guide

## Project Setup
- **Board**: ESP32 Dev Module
- **Framework**: Arduino
- **Debug Tool**: esp-prog (supports hardware JTAG debugging)

## Features Enabled
✅ Debug symbols included (`-g` flag)
✅ Optimized for debugging (`-O0` flag)
✅ Serial monitoring at 115200 baud
✅ Serial debugging output in code
✅ GDB debugging support

## Quick Start

### 1. Build the Project
```bash
~/.platformio/penv/bin/platformio run
```

Or add this alias to your shell profile:
```bash
alias pio='~/.platformio/penv/bin/platformio'
```

Then use: `pio run`

### 2. Upload to Device
```bash
pio run --target upload
```

Make sure your ESP32 is connected via USB and detected as `/dev/cu.usbserial*`

### 3. Serial Monitoring
Open the serial monitor to view debug output:
```bash
pio device monitor --baud 115200
```

Expected output:
```
=== Wetterstation Starting ===
Initializing LED on pin 2
Setup complete!
LED ON - Blink #1
LED OFF
LED ON - Blink #2
LED OFF
...
```

### 4. VS Code Debugging (with esp-prog hardware)
1. Connect esp-prog JTAG debugger to ESP32
2. Press `F5` or select "Run > Start Debugging"
3. Choose "PIO Debug" configuration
4. Set breakpoints and debug with full GDB support

### 5. Debug Without JTAG Hardware
For serial-based debugging without hardware:
- View `Serial.print()` output via serial monitor (section 3)
- Add debug output to strategic points in code
- Use `Serial.printf()` for formatted output

## Debugging Code Added
The `main.cpp` now includes:
- Serial initialization with 115200 baud
- Startup message
- Blink counter to track cycles
- Debug output for LED state changes

## Troubleshooting

### Upload Fails
- Check USB connection: `ls /dev/cu.usb*`
- Reset ESP32 board (press RST button)
- Try different USB cable
- Check upload_speed setting (currently 460800)

### Serial Monitor Not Responding
- Close all other serial connections to the device
- Verify monitor_speed matches baud rate (115200)
- Check device permissions: `ls -l /dev/cu.usbserial*`

### Debugging Won't Start
- Ensure firmware.elf exists: `.pio/build/esp32dev/firmware.elf`
- Build with debug symbols: `pio run` (using current config)
- Check PlatformIO extension is installed in VS Code

## Configuration Files Modified
- `platformio.ini`: Updated debug tool and build flags
- `src/main.cpp`: Added serial debugging capability

## Next Steps
1. Add more comprehensive logging
2. Implement actual weather station sensor code
3. Add MQTT or HTTP communication
4. Implement deep sleep for power efficiency
