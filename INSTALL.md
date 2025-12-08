# Installation and Setup Guide

This guide will walk you through the complete setup process for the AI Air Mouse.

## Table of Contents
1. [Hardware Assembly](#hardware-assembly)
2. [Software Installation](#software-installation)
3. [Uploading the Code](#uploading-the-code)
4. [Testing and Calibration](#testing-and-calibration)
5. [Troubleshooting](#troubleshooting)

## Hardware Assembly

### Required Components

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32-C3 Dev Board | 1 | Any ESP32-C3 development board |
| MPU6050 Module | 1 | GY-521 board recommended |
| ADXL335 Module | 1 | 3.3V compatible |
| Jumper Wires | 10+ | Male-to-female recommended |
| USB Cable | 1 | For programming and power |
| Optional: Battery | 1 | 3.7V LiPo, 500-1000mAh |

### Wiring Steps

1. **Connect MPU6050 to ESP32-C3:**
   ```
   MPU6050 VCC  → ESP32-C3 3.3V
   MPU6050 GND  → ESP32-C3 GND
   MPU6050 SDA  → ESP32-C3 GPIO8
   MPU6050 SCL  → ESP32-C3 GPIO9
   ```

2. **Connect ADXL335 to ESP32-C3:**
   ```
   ADXL335 VCC  → ESP32-C3 3.3V
   ADXL335 GND  → ESP32-C3 GND
   ADXL335 X    → ESP32-C3 GPIO0 (A0)
   ADXL335 Y    → ESP32-C3 GPIO1 (A1)
   ADXL335 Z    → ESP32-C3 GPIO2 (A2)
   ```

3. **Power Connection:**
   - For testing: Connect ESP32-C3 to computer via USB
   - For portable use: Connect LiPo battery to battery connector (if available)

### Assembly Tips

- Use different colored wires for VCC (red), GND (black), and signal lines
- Keep wires as short as possible to reduce noise
- Double-check connections before powering on
- Secure sensors to prevent movement during operation

## Software Installation

### Step 1: Install Arduino IDE

1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install version 1.8.19 or newer (2.x recommended)
3. Launch Arduino IDE

### Step 2: Add ESP32 Board Support

1. Open Arduino IDE
2. Go to **File → Preferences**
3. In "Additional Board Manager URLs", add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Click **OK**
5. Go to **Tools → Board → Boards Manager**
6. Search for "esp32"
7. Install **"esp32" by Espressif Systems** (version 2.0.0 or newer)
8. Wait for installation to complete

### Step 3: Install Required Drivers (Windows only)

If your ESP32-C3 uses CH340/CH341 USB chip:
1. Download CH340 driver from manufacturer
2. Install the driver
3. Restart computer

### Step 4: Clone or Download Project

**Option A: Using Git**
```bash
git clone https://github.com/sameer07Es/ai-mouse.git
cd ai-mouse
```

**Option B: Download ZIP**
1. Go to repository page
2. Click "Code" → "Download ZIP"
3. Extract to a folder
4. Navigate to the folder

## Uploading the Code

### Step 1: Open Project

1. Open Arduino IDE
2. Go to **File → Open**
3. Navigate to the project folder
4. Open `ai_mouse.ino`

### Step 2: Configure Board Settings

1. Go to **Tools → Board → ESP32 Arduino**
2. Select **"ESP32C3 Dev Module"**

3. Configure these settings:
   - **USB CDC On Boot:** "Enabled"
   - **CPU Frequency:** "160MHz (WiFi)"
   - **Flash Frequency:** "80MHz"
   - **Flash Mode:** "QIO"
   - **Flash Size:** "4MB (32Mb)"
   - **Partition Scheme:** "Default 4MB with spiffs"
   - **Upload Speed:** "921600"

### Step 3: Select Port

1. Connect ESP32-C3 to computer via USB
2. Go to **Tools → Port**
3. Select the port showing "USB Serial" or "COM" (Windows) or "/dev/ttyUSB" (Linux) or "/dev/cu.usbserial" (Mac)

### Step 4: Compile and Upload

1. Click the **Verify** button (checkmark) to compile
2. Wait for compilation to complete (should show "Done compiling")
3. Click the **Upload** button (arrow)
4. Wait for upload to complete

**Expected output:**
```
Connecting........__
Writing at 0x00000000... (100%)
Wrote 123456 bytes...
Hash of data verified.

Leaving...
Hard resetting via RTS pin...
```

## Testing and Calibration

### Step 1: Open Serial Monitor

1. Go to **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. You should see:
   ```
   AI Air Mouse Starting...
   Calibrating MPU6050... Keep sensor still!
   MPU6050 calibration complete!
   Calibrating ADXL335... Keep sensor still!
   ADXL335 calibration complete!
   ...
   AI Air Mouse Ready!
   ```

### Step 2: Test Sensors

Upload the calibration utility for detailed testing:

1. Open `examples/calibration_utility/calibration_utility.ino`
2. Upload to ESP32-C3
3. Open Serial Monitor
4. Follow on-screen menu to test sensors:
   - Press '1' to test MPU6050
   - Press '2' to test ADXL335
   - Press '3' to test both sensors
   - Press '4' to test gesture recognition
   - Press '5' to recalibrate

### Step 3: Pair with Computer

1. Upload the main `ai_mouse.ino` sketch
2. Wait for "Waiting for BLE connection..." message
3. On your computer:

   **Windows 10/11:**
   - Open Settings → Bluetooth & devices
   - Click "Add device"
   - Select "Bluetooth"
   - Choose "AI Air Mouse" from the list
   - Click "Connect"

   **macOS:**
   - Open System Preferences → Bluetooth
   - Wait for "AI Air Mouse" to appear
   - Click "Connect"

   **Linux:**
   - Open Bluetooth settings
   - Scan for devices
   - Select "AI Air Mouse"
   - Click "Pair"

4. Serial monitor should show: "BLE Mouse connected!"

### Step 4: Test Mouse Functions

1. **Movement Test:**
   - Move ESP32-C3 in the air
   - Cursor should move on screen

2. **Click Test:**
   - Make quick forward tap → Left click
   - Make quick backward tap → Right click

3. **Scroll Test:**
   - Tilt forward and hold → Scroll up
   - Tilt backward and hold → Scroll down

## Troubleshooting

### Upload Issues

**Problem:** "A fatal error occurred: Failed to connect"
- **Solution 1:** Hold BOOT button while clicking upload
- **Solution 2:** Check USB cable (use data cable, not charge-only)
- **Solution 3:** Install CH340 drivers (Windows)
- **Solution 4:** Try different USB port

**Problem:** "Sketch too big"
- **Solution:** Select correct partition scheme (4MB)

### Sensor Issues

**Problem:** "Failed to initialize MPU6050!"
- Check I2C wiring (SDA to GPIO8, SCL to GPIO9)
- Verify 3.3V power supply
- Try different MPU6050 module (may be defective)
- Check I2C address (should be 0x68)

**Problem:** "Failed to initialize ADXL335!"
- Check analog pin connections
- Verify 3.3V power (NOT 5V)
- Ensure good ground connection

**Problem:** Erratic sensor readings
- Keep device still during calibration
- Check for loose connections
- Move away from electromagnetic interference
- Recalibrate sensors (option 5 in calibration utility)

### Bluetooth Issues

**Problem:** Can't find "AI Air Mouse" in Bluetooth devices
- Check Serial Monitor for BLE initialization messages
- Restart ESP32-C3
- Disable and re-enable Bluetooth on computer
- Move closer to computer

**Problem:** Connects but no cursor movement
- Check Serial Monitor for connection status
- Verify BLE HID support on computer
- Try disconnecting and reconnecting
- Restart computer

**Problem:** Connection drops frequently
- Check battery level (if using battery)
- Reduce distance to computer
- Check for Bluetooth interference
- Add USB power stabilization capacitor

### Performance Issues

**Problem:** Cursor moves too fast/slow
- Adjust `SENSITIVITY` constant in `ai_mouse.ino`
- Recommended range: 0.2 - 2.0

**Problem:** Cursor drifts when stationary
- Recalibrate sensors
- Increase `DEAD_ZONE` in `ai_mouse.ino`
- Keep sensors away from heat sources

**Problem:** Gestures not detected
- Make more pronounced gestures
- Adjust thresholds in `GestureRecognizer.h`
- Test with calibration utility option 4

## Next Steps

After successful installation:

1. **Fine-tune settings:** Adjust sensitivity values for comfort
2. **Build enclosure:** Design 3D-printed or custom case
3. **Add battery:** Install LiPo battery for portability
4. **Customize gestures:** Modify gesture detection thresholds
5. **Add features:** Implement additional gestures or functions

## Getting Help

If you encounter issues not covered here:

1. Check Serial Monitor output for error messages
2. Review [CONFIG.md](CONFIG.md) for configuration options
3. Read [CIRCUIT.md](CIRCUIT.md) for wiring details
4. Open an issue on GitHub with:
   - Hardware configuration
   - Serial Monitor output
   - Steps to reproduce the problem
   - Photos of wiring (if applicable)

## Additional Resources

- [ESP32-C3 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/)
- [MPU6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/)
- [ADXL335 Datasheet](https://www.analog.com/en/products/adxl335.html)
- [Arduino ESP32 Guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
