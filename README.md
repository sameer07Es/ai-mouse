# AI Air Mouse

An intelligent air mouse system running on ESP32-C3 that combines data from MPU6050 gyroscope and ADXL335 accelerometer to provide precise mouse control with AI-based gesture recognition.

## Features

- **Precise Mouse Control**: Combines gyroscope and accelerometer data for smooth, accurate cursor movement
- **AI Gesture Recognition**: 
  - Left/Right Click detection via tap gestures
  - Scroll Up/Down via tilt gestures
- **Wireless Connectivity**: BLE HID interface for universal compatibility
- **Dual Sensor Fusion**: MPU6050 and ADXL335 data fusion for enhanced accuracy
- **Auto-Calibration**: Automatic sensor calibration on startup

## Hardware Requirements

- ESP32-C3 Development Board
- MPU6050 6-axis Gyroscope/Accelerometer Module (GY-521)
- ADXL335 3-axis Analog Accelerometer Module
- Connecting wires
- Power source (USB or 3.7V LiPo battery)

## Wiring

### MPU6050 to ESP32-C3
| MPU6050 | ESP32-C3 |
|---------|----------|
| VCC     | 3.3V     |
| GND     | GND      |
| SDA     | GPIO 8   |
| SCL     | GPIO 9   |

### ADXL335 to ESP32-C3
| ADXL335 | ESP32-C3 |
|---------|----------|
| VCC     | 3.3V     |
| GND     | GND      |
| X-OUT   | A0 (GPIO0) |
| Y-OUT   | A1 (GPIO1) |
| Z-OUT   | A2 (GPIO2) |

See [CIRCUIT.md](CIRCUIT.md) for detailed wiring diagrams.

## Software Setup

### Prerequisites

1. **Arduino IDE** (version 1.8.x or 2.x)
2. **ESP32 Board Support**:
   - Open Arduino IDE
   - Go to File → Preferences
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to Tools → Board → Boards Manager
   - Search for "esp32" and install "esp32 by Espressif Systems"

3. **Required Libraries**:
   - Wire (built-in)
   - ESP32 BLE libraries (included with ESP32 board support)

### Installation

1. Clone this repository:
   ```bash
   git clone https://github.com/sameer07Es/ai-mouse.git
   cd ai-mouse
   ```

2. Open `ai_mouse.ino` in Arduino IDE

3. Select your ESP32-C3 board:
   - Tools → Board → ESP32 Arduino → ESP32C3 Dev Module

4. Configure board settings:
   - Upload Speed: 921600
   - CPU Frequency: 160MHz
   - Flash Size: 4MB
   - Partition Scheme: Default

5. Upload the code to ESP32-C3

## Usage

### Initial Setup

1. **Power on** the ESP32-C3
2. **Keep the device still** during the first 2-3 seconds for calibration
3. Wait for the Serial output: "AI Air Mouse Ready!"
4. The device will start advertising as "AI Air Mouse"

### Pairing

1. Open Bluetooth settings on your computer
2. Look for "AI Air Mouse" in the list of available devices
3. Connect to the device
4. The mouse should now be ready to use

### Gestures

- **Mouse Movement**: Move the device in the air to control cursor
- **Left Click**: Quick forward tap motion
- **Right Click**: Quick backward tap motion
- **Scroll Up**: Tilt the device forward (hold for ~0.5s)
- **Scroll Down**: Tilt the device backward (hold for ~0.5s)

### Tips for Best Performance

1. **Calibration**: Always keep the device still during startup
2. **Smooth Movements**: Use gentle, controlled motions for cursor movement
3. **Click Gestures**: Make sharp, quick tap motions for reliable click detection
4. **Scroll**: Hold the tilt position for a moment to trigger scroll
5. **Sensitivity Tuning**: Edit `MOUSE_SENSITIVITY`, `MOUSE_DEAD_ZONE`, and gesture thresholds at the top of `ai_mouse.ino`

## Configuration

You can adjust sensitivity and gesture thresholds at the top of `ai_mouse.ino`:

```cpp
// Mouse sensitivity settings
#define MOUSE_SENSITIVITY 0.5    // Cursor speed (0.1-2.0)
#define MOUSE_DEAD_ZONE 0.5      // Drift prevention

// Gesture detection thresholds  
#define CLICK_ACCEL_THRESHOLD 2.0   // g-force for clicks
#define SCROLL_TILT_THRESHOLD 30.0  // degrees for scroll
#define GESTURE_COOLDOWN 500        // ms between gestures
```

See [CONFIG.md](CONFIG.md) for detailed configuration options.

## Architecture

The entire project is contained in a single `ai_mouse.ino` file for simplicity:

- **BLE HID Mouse**: Handles Bluetooth communication
- **MPU6050**: Manages gyroscope and accelerometer sensor
- **ADXL335**: Manages analog accelerometer sensor  
- **GestureRecognizer**: AI-based pattern detection for gestures
- **Main Loop**: Sensor fusion and mouse control

All code is in one file, making it easy to understand and modify.

## How It Works

1. **Sensor Fusion**: Data from both MPU6050 and ADXL335 accelerometers are combined using weighted averaging for improved accuracy

2. **Mouse Movement**: Gyroscope data (angular velocity) is converted to cursor movement:
   - Gyro Y-axis → Mouse X movement
   - Gyro X-axis → Mouse Y movement

3. **Gesture Recognition**: AI-based pattern detection analyzes:
   - Acceleration spikes for click detection
   - Sustained tilt angles for scroll detection
   - Temporal patterns to distinguish gestures

4. **BLE Communication**: Custom BLE HID mouse profile for universal compatibility with any device supporting BLE mice

## Troubleshooting

### Device won't connect
- Ensure Bluetooth is enabled on your computer
- Try forgetting and re-pairing the device
- Check if ESP32 is powered and Serial shows "waiting for connection"

### Cursor moves erratically
- Recalibrate by resetting the device while keeping it still
- Adjust `DEAD_ZONE` in code to filter small movements
- Check for loose connections

### Gestures not detected
- Adjust gesture thresholds in `GestureRecognizer.h`
- Make more pronounced gesture motions
- Check Serial output for gesture detection messages

### Compilation errors
- Ensure ESP32 board support is installed
- Verify all files are in the same directory
- Check that board is set to ESP32C3 Dev Module

## Development

### Debugging

Enable Serial output (115200 baud) to see:
- Initialization status
- Calibration progress
- BLE connection status
- Detected gestures
- Sensor readings (add debug prints as needed)

### Customization

- **Add new gestures**: Extend `GestureRecognizer` class
- **Adjust sensitivity**: Modify threshold constants
- **Change pin assignments**: Update pin definitions in `ai_mouse.ino`
- **Battery monitoring**: Add battery level reporting to `MouseController`

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- ESP32 Arduino Core team
- Contributors to BLE HID specifications
- Sensor manufacturers (InvenSense, Analog Devices)

## Future Enhancements

- [ ] Double-click gesture
- [ ] Drag and drop gesture
- [ ] Customizable gesture profiles
- [ ] Sleep mode for power saving
- [ ] Battery level indicator
- [ ] Multiple sensitivity modes
- [ ] Gesture training mode
- [ ] Mobile app for configuration 
