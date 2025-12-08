# Configuration for AI Air Mouse

## Hardware Configuration

### ESP32C3 Pin Assignments
- **MPU6050 (I2C)**
  - SDA: GPIO 8
  - SCL: GPIO 9

- **ADXL335 (Analog)**
  - X-axis: A0
  - Y-axis: A1
  - Z-axis: A2

### Sensor Sensitivity Settings

#### Mouse Movement
- Gyroscope Sensitivity: 0.5
- Dead Zone: 0.5 degrees/second

#### Gesture Detection

**Click Detection**
- Acceleration Threshold: 2.0g
- Duration: 50-300ms
- Left Click: Forward tap (positive X acceleration)
- Right Click: Backward tap (negative X acceleration)

**Scroll Detection**
- Tilt Threshold: 30 degrees
- Minimum Duration: 200ms
- Scroll Up: Forward tilt (negative pitch)
- Scroll Down: Backward tilt (positive pitch)

**Gesture Cooldown**
- Time between gestures: 500ms (prevents double-triggers)

### Sensor Ranges

**MPU6050**
- Gyroscope: ±500 degrees/second
- Accelerometer: ±4g

**ADXL335**
- Range: ±3g
- Sensitivity: 300mV/g
- Supply Voltage: 3.3V

## Software Configuration

### Update Rate
- Sensor Sampling: 100Hz (10ms interval)
- BLE Update: On change

### Calibration
- Both sensors auto-calibrate on startup
- Keep sensors still during initialization
- Calibration samples: 100 readings over 1 second

## Tuning Tips

1. **Mouse Speed**: Adjust `SENSITIVITY` in `ai_mouse.ino`
   - Increase for faster movement
   - Decrease for more precise control

2. **Dead Zone**: Adjust `DEAD_ZONE` in `ai_mouse.ino`
   - Increase to reduce jitter when stationary
   - Decrease for more responsive movement

3. **Click Sensitivity**: Adjust `CLICK_ACCEL_THRESHOLD` in `GestureRecognizer.h`
   - Increase for harder taps required
   - Decrease for easier click detection

4. **Scroll Sensitivity**: Adjust `SCROLL_TILT_THRESHOLD` in `GestureRecognizer.h`
   - Increase for more tilt required
   - Decrease for easier scroll activation
