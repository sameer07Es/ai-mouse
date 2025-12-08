# Project Summary - AI Air Mouse

## Overview
This repository contains a complete implementation of an AI-powered air mouse system that runs on ESP32-C3 with dual sensor support (MPU6050 and ADXL335). The system provides wireless mouse control via Bluetooth Low Energy with AI-based gesture recognition.

## Features Implemented

### ✅ Core Functionality
- **Mouse Movement Control**: Real-time cursor control using gyroscope data
- **Dual Sensor Fusion**: Combines MPU6050 and ADXL335 accelerometer data for improved accuracy
- **BLE HID Mouse**: Full Bluetooth Low Energy HID mouse implementation
- **Auto-Calibration**: Automatic sensor calibration on startup

### ✅ AI Gesture Recognition
The system recognizes the following gestures:
- **Left Click**: Quick forward tap motion (detects sudden positive X acceleration)
- **Right Click**: Quick backward tap motion (detects sudden negative X acceleration)
- **Scroll Up**: Sustained forward tilt (negative pitch > 30°)
- **Scroll Down**: Sustained backward tilt (positive pitch > 30°)

Gesture detection includes:
- Confidence scoring (0-100%)
- Cooldown period to prevent double-triggers (500ms)
- Pattern analysis over time windows
- Sustained gesture verification

### ✅ Hardware Support
- **ESP32-C3**: Main microcontroller with BLE
- **MPU6050**: 6-axis gyroscope/accelerometer (I2C)
  - Gyro range: ±500°/s
  - Accel range: ±4g
  - I2C address: 0x68
- **ADXL335**: 3-axis analog accelerometer
  - Range: ±3g
  - Sensitivity: 300mV/g
  - 12-bit ADC resolution

## File Structure

```
ai-mouse/
├── ai_mouse.ino              # Main application entry point
├── MPU6050Manager.h/cpp      # MPU6050 sensor driver
├── ADXL335Manager.h/cpp      # ADXL335 sensor driver
├── GestureRecognizer.h/cpp   # AI gesture detection engine
├── BLEMouse.h/cpp            # BLE HID mouse implementation
├── MouseController.h/cpp     # High-level mouse control interface
├── SensorTypes.h             # Common data structures
├── library.json              # PlatformIO library metadata
├── README.md                 # User guide and overview
├── INSTALL.md                # Detailed installation instructions
├── CONFIG.md                 # Configuration and tuning guide
├── CIRCUIT.md                # Wiring diagrams and hardware info
└── examples/
    └── calibration_utility/  # Sensor testing and calibration tool
```

## Technical Details

### Sensor Data Flow
1. **Read** sensor data at 100Hz (10ms intervals)
2. **Fuse** MPU6050 and ADXL335 accelerometer data (weighted average: 30% MPU, 70% ADXL)
3. **Process** gyroscope data for mouse movement
4. **Analyze** accelerometer data for gesture patterns
5. **Send** BLE HID reports to connected device

### Gesture Detection Algorithm
- **Click Detection**: Analyzes 10-sample window for acceleration spikes > 2.0g
- **Scroll Detection**: Checks for sustained tilt > 30° across 5 consecutive samples
- Uses circular buffer (20 samples) for pattern history
- Calculates tilt angles using atan2 for pitch/roll

### BLE HID Implementation
- Custom HID report descriptor for 3-button mouse with scroll wheel
- 4-byte reports: [buttons, x_delta, y_delta, scroll]
- Supports left, right, middle button clicks
- Relative movement (-127 to +127 per axis)
- Automatic reconnection on disconnect

## Configuration

Key parameters that can be tuned:

**Mouse Movement:**
- `SENSITIVITY`: 0.5 (controls cursor speed)
- `DEAD_ZONE`: 0.5°/s (prevents drift)

**Gesture Detection:**
- `CLICK_ACCEL_THRESHOLD`: 2.0g
- `CLICK_DURATION_MIN/MAX`: 50-300ms
- `SCROLL_TILT_THRESHOLD`: 30°
- `SCROLL_DURATION_MIN`: 200ms
- `GESTURE_COOLDOWN`: 500ms

## Pin Configuration

### ESP32-C3 Pin Assignments
| Function | Pin | Description |
|----------|-----|-------------|
| MPU SDA  | GPIO 8 | I2C Data |
| MPU SCL  | GPIO 9 | I2C Clock |
| ADXL X   | GPIO 0 (A0) | Analog X-axis |
| ADXL Y   | GPIO 1 (A1) | Analog Y-axis |
| ADXL Z   | GPIO 2 (A2) | Analog Z-axis |
| VCC      | 3.3V | Power supply |
| GND      | GND | Ground |

## Dependencies

**Required:**
- Arduino IDE 1.8.x or 2.x
- ESP32 board support (v2.0.0+)
- Wire library (built-in)
- ESP32 BLE libraries (built-in)

**No external libraries needed!**

## Usage

### Quick Start
1. Wire sensors according to CIRCUIT.md
2. Upload `ai_mouse.ino` to ESP32-C3
3. Keep device still for 2-3 seconds (calibration)
4. Pair via Bluetooth: "AI Air Mouse"
5. Move device to control mouse

### Testing
Upload `examples/calibration_utility/calibration_utility.ino` to:
- Test sensor connections
- View real-time sensor data
- Test gesture recognition
- Recalibrate sensors

## Performance Characteristics

- **Update Rate**: 100Hz (10ms cycle time)
- **BLE Latency**: ~10-20ms (typical)
- **Gesture Response**: 50-500ms
- **Power Consumption**: ~50-80mA @ 3.3V (active)
- **Range**: 10-30m (typical BLE range)

## Code Quality

- ✅ No memory leaks (proper destructors)
- ✅ Proper floating-point math (fabs instead of abs)
- ✅ Named constants (no magic numbers)
- ✅ Correct gravity compensation in calibration
- ✅ Clean separation of concerns
- ✅ No security vulnerabilities (CodeQL verified)

## Future Enhancements

Potential features for future versions:
- [ ] Double-click gesture
- [ ] Drag and drop gesture
- [ ] Sleep mode with wake on motion
- [ ] Battery level monitoring
- [ ] Multiple sensitivity profiles
- [ ] Calibration persistence (EEPROM)
- [ ] Over-the-air (OTA) updates
- [ ] Mobile app for configuration

## License

MIT License - See LICENSE file for details

## Support

For issues, questions, or contributions:
1. Check INSTALL.md for troubleshooting
2. Review CONFIG.md for configuration help
3. Open an issue on GitHub with:
   - Hardware configuration
   - Serial monitor output
   - Steps to reproduce

## Acknowledgments

Built with:
- ESP32 Arduino Core by Espressif
- BLE HID specification
- Community feedback and testing
