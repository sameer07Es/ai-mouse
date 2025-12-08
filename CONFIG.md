# Configuration for AI Air Mouse

All configuration is done by editing the `#define` statements at the top of `ai_mouse.ino`.

## Pin Configuration

Edit these in the "Configuration" section of `ai_mouse.ino`:

```cpp
// Pin definitions
#define MPU6050_SDA 8
#define MPU6050_SCL 9
#define ADXL335_X A0
#define ADXL335_Y A1
#define ADXL335_Z A2
```

## Mouse Sensitivity Settings

Edit these values in `ai_mouse.ino`:

```cpp
#define MOUSE_SENSITIVITY 0.5  // Cursor speed (0.1-2.0)
#define MOUSE_DEAD_ZONE 0.5    // Drift prevention (degrees/sec)
```

## Gesture Detection Thresholds

Edit these values in `ai_mouse.ino`:

```cpp
#define CLICK_ACCEL_THRESHOLD 2.0  // g-force for clicks
#define SCROLL_TILT_THRESHOLD 30.0 // degrees for scroll
#define GESTURE_COOLDOWN 500       // ms between gestures
```

**Click Detection**
- Acceleration Threshold: 2.0g
- Left Click: Forward tap (positive X acceleration)
- Right Click: Backward tap (negative X acceleration)

**Scroll Detection**
- Tilt Threshold: 30 degrees
- Scroll Up: Forward tilt (negative pitch)
- Scroll Down: Backward tilt (positive pitch)

**Gesture Cooldown**
- Time between gestures: 500ms (prevents double-triggers)

## Tuning Tips

All settings can be adjusted at the top of `ai_mouse.ino`:

1. **Mouse Speed**: Adjust `MOUSE_SENSITIVITY`
   - Increase for faster movement
   - Decrease for more precise control

2. **Dead Zone**: Adjust `MOUSE_DEAD_ZONE`
   - Increase to reduce jitter when stationary
   - Decrease for more responsive movement

3. **Click Sensitivity**: Adjust `CLICK_ACCEL_THRESHOLD`
   - Increase for harder taps required
   - Decrease for easier click detection

4. **Scroll Sensitivity**: Adjust `SCROLL_TILT_THRESHOLD`
   - Increase for more tilt required
   - Decrease for easier scroll activation
