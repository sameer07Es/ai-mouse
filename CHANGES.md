# Simplification to Single-File Structure

## What Changed

**Before:** 11 separate files (1144 lines total)
- ai_mouse.ino
- MPU6050Manager.h / .cpp
- ADXL335Manager.h / .cpp  
- GestureRecognizer.h / .cpp
- BLEMouse.h / .cpp
- MouseController.h / .cpp
- SensorTypes.h
- examples/calibration_utility/

**After:** 1 file (456 lines)
- ai_mouse.ino (everything included)

## Benefits

✅ **Simpler** - Single file to open and edit
✅ **Familiar** - Traditional Arduino project structure
✅ **Easier to share** - Just one file to distribute
✅ **Less overhead** - No need to manage multiple files
✅ **Clearer configuration** - All settings at top of file
✅ **Same functionality** - All features preserved

## Configuration

All settings are now `#define` statements at the top of `ai_mouse.ino`:

```cpp
// Pin definitions
#define MPU6050_SDA 8
#define MPU6050_SCL 9
#define ADXL335_X A0
#define ADXL335_Y A1
#define ADXL335_Z A2

// Mouse sensitivity
#define MOUSE_SENSITIVITY 0.5
#define MOUSE_DEAD_ZONE 0.5

// Gesture thresholds
#define CLICK_ACCEL_THRESHOLD 2.0
#define SCROLL_TILT_THRESHOLD 30.0
#define GESTURE_COOLDOWN 500
```

## Code Organization

The single file is organized into clear sections:

1. **Configuration** - Pin assignments and tunable parameters
2. **Data Structures** - SensorData, Gesture types
3. **BLE HID Mouse** - Bluetooth mouse implementation
4. **MPU6050 Sensor** - Gyroscope/accelerometer driver
5. **ADXL335 Sensor** - Analog accelerometer driver
6. **Gesture Recognizer** - AI pattern detection
7. **Main Functions** - setup() and loop()

Each section is clearly marked with comments for easy navigation.
