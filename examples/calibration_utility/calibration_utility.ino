/*
 * Calibration Utility for AI Air Mouse
 * 
 * This utility helps you:
 * 1. Test sensor connections
 * 2. Calibrate sensors
 * 3. View real-time sensor data
 * 4. Test gesture detection
 * 
 * Upload this to your ESP32-C3 for sensor testing and calibration
 */

#include <Wire.h>
#include "../../MPU6050Manager.h"
#include "../../ADXL335Manager.h"
#include "../../GestureRecognizer.h"

// Pin definitions
#define MPU6050_SDA 8
#define MPU6050_SCL 9
#define ADXL335_X A0
#define ADXL335_Y A1
#define ADXL335_Z A2

MPU6050Manager mpu6050;
ADXL335Manager adxl335;
GestureRecognizer gestureRecognizer;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n========================================");
  Serial.println("AI Air Mouse - Calibration Utility");
  Serial.println("========================================\n");
  
  // Initialize I2C
  Wire.begin(MPU6050_SDA, MPU6050_SCL);
  
  // Test and initialize MPU6050
  Serial.println("Testing MPU6050...");
  if (mpu6050.begin()) {
    Serial.println("✓ MPU6050 initialized successfully");
  } else {
    Serial.println("✗ MPU6050 initialization failed!");
    Serial.println("  Check wiring:");
    Serial.println("  - VCC to 3.3V");
    Serial.println("  - GND to GND");
    Serial.println("  - SDA to GPIO 8");
    Serial.println("  - SCL to GPIO 9");
    while (1) delay(10);
  }
  
  // Test and initialize ADXL335
  Serial.println("\nTesting ADXL335...");
  if (adxl335.begin(ADXL335_X, ADXL335_Y, ADXL335_Z)) {
    Serial.println("✓ ADXL335 initialized successfully");
  } else {
    Serial.println("✗ ADXL335 initialization failed!");
    Serial.println("  Check wiring:");
    Serial.println("  - VCC to 3.3V");
    Serial.println("  - GND to GND");
    Serial.println("  - X-OUT to A0");
    Serial.println("  - Y-OUT to A1");
    Serial.println("  - Z-OUT to A2");
    while (1) delay(10);
  }
  
  // Initialize gesture recognizer
  gestureRecognizer.begin();
  Serial.println("✓ Gesture Recognizer initialized\n");
  
  // Print menu
  printMenu();
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    
    switch (command) {
      case '1':
        testMPU6050();
        break;
      case '2':
        testADXL335();
        break;
      case '3':
        testBothSensors();
        break;
      case '4':
        testGestures();
        break;
      case '5':
        calibrateSensors();
        break;
      case 'm':
      case 'M':
        printMenu();
        break;
      default:
        break;
    }
  }
}

void printMenu() {
  Serial.println("\n========================================");
  Serial.println("Menu:");
  Serial.println("========================================");
  Serial.println("1 - Test MPU6050 (Gyro + Accel)");
  Serial.println("2 - Test ADXL335 (Accel)");
  Serial.println("3 - Test Both Sensors");
  Serial.println("4 - Test Gesture Recognition");
  Serial.println("5 - Recalibrate Sensors");
  Serial.println("M - Show this menu");
  Serial.println("========================================\n");
  Serial.println("Enter command:");
}

void testMPU6050() {
  Serial.println("\n--- MPU6050 Test (Press any key to stop) ---\n");
  Serial.println("Format: Gyro(X,Y,Z) | Accel(X,Y,Z)");
  
  while (!Serial.available()) {
    SensorData gyro = mpu6050.readGyro();
    SensorData accel = mpu6050.readAccel();
    
    Serial.print("Gyro: ");
    Serial.print(gyro.x, 2); Serial.print(", ");
    Serial.print(gyro.y, 2); Serial.print(", ");
    Serial.print(gyro.z, 2);
    Serial.print(" °/s | Accel: ");
    Serial.print(accel.x, 2); Serial.print(", ");
    Serial.print(accel.y, 2); Serial.print(", ");
    Serial.print(accel.z, 2);
    Serial.println(" g");
    
    delay(100);
  }
  
  // Clear serial buffer
  while (Serial.available()) Serial.read();
  printMenu();
}

void testADXL335() {
  Serial.println("\n--- ADXL335 Test (Press any key to stop) ---\n");
  Serial.println("Format: Accel(X,Y,Z)");
  
  while (!Serial.available()) {
    SensorData accel = adxl335.readData();
    
    Serial.print("Accel: ");
    Serial.print(accel.x, 2); Serial.print(", ");
    Serial.print(accel.y, 2); Serial.print(", ");
    Serial.print(accel.z, 2);
    Serial.println(" g");
    
    delay(100);
  }
  
  // Clear serial buffer
  while (Serial.available()) Serial.read();
  printMenu();
}

void testBothSensors() {
  Serial.println("\n--- Both Sensors Test (Press any key to stop) ---\n");
  Serial.println("Format: MPU6050 Gyro | MPU6050 Accel | ADXL335 Accel");
  
  while (!Serial.available()) {
    SensorData gyro = mpu6050.readGyro();
    SensorData mpuAccel = mpu6050.readAccel();
    SensorData adxlAccel = adxl335.readData();
    
    Serial.print("G: [");
    Serial.print(gyro.x, 1); Serial.print(",");
    Serial.print(gyro.y, 1); Serial.print(",");
    Serial.print(gyro.z, 1);
    Serial.print("] | MPU: [");
    Serial.print(mpuAccel.x, 2); Serial.print(",");
    Serial.print(mpuAccel.y, 2); Serial.print(",");
    Serial.print(mpuAccel.z, 2);
    Serial.print("] | ADXL: [");
    Serial.print(adxlAccel.x, 2); Serial.print(",");
    Serial.print(adxlAccel.y, 2); Serial.print(",");
    Serial.print(adxlAccel.z, 2);
    Serial.println("]");
    
    delay(100);
  }
  
  // Clear serial buffer
  while (Serial.available()) Serial.read();
  printMenu();
}

void testGestures() {
  Serial.println("\n--- Gesture Recognition Test (Press any key to stop) ---\n");
  Serial.println("Try these gestures:");
  Serial.println("  - Quick forward tap (Left Click)");
  Serial.println("  - Quick backward tap (Right Click)");
  Serial.println("  - Tilt forward and hold (Scroll Up)");
  Serial.println("  - Tilt backward and hold (Scroll Down)\n");
  
  gestureRecognizer.reset();
  
  while (!Serial.available()) {
    SensorData gyro = mpu6050.readGyro();
    SensorData accel = mpu6050.readAccel();
    SensorData adxlAccel = adxl335.readData();
    
    // Fuse accelerometer data
    SensorData fusedAccel;
    fusedAccel.x = (accel.x * 0.3) + (adxlAccel.x * 0.7);
    fusedAccel.y = (accel.y * 0.3) + (adxlAccel.y * 0.7);
    fusedAccel.z = (accel.z * 0.3) + (adxlAccel.z * 0.7);
    
    // Update gesture recognizer
    gestureRecognizer.update(gyro, fusedAccel);
    
    // Check for gestures
    Gesture gesture = gestureRecognizer.detectGesture();
    
    if (gesture.type != GESTURE_NONE) {
      Serial.print("✓ Gesture Detected: ");
      
      switch (gesture.type) {
        case GESTURE_CLICK_LEFT:
          Serial.print("LEFT CLICK");
          break;
        case GESTURE_CLICK_RIGHT:
          Serial.print("RIGHT CLICK");
          break;
        case GESTURE_SCROLL_UP:
          Serial.print("SCROLL UP");
          break;
        case GESTURE_SCROLL_DOWN:
          Serial.print("SCROLL DOWN");
          break;
        default:
          Serial.print("UNKNOWN");
          break;
      }
      
      Serial.print(" (Confidence: ");
      Serial.print(gesture.confidence * 100, 0);
      Serial.println("%)");
    }
    
    delay(10);
  }
  
  // Clear serial buffer
  while (Serial.available()) Serial.read();
  printMenu();
}

void calibrateSensors() {
  Serial.println("\n--- Sensor Calibration ---\n");
  Serial.println("Place the device on a flat, stable surface.");
  Serial.println("Keep it completely still during calibration.");
  Serial.println("\nPress any key to start calibration...");
  
  // Wait for user input
  while (!Serial.available()) {
    delay(10);
  }
  
  // Clear serial buffer
  while (Serial.available()) Serial.read();
  
  Serial.println("\nCalibrating in 3...");
  delay(1000);
  Serial.println("2...");
  delay(1000);
  Serial.println("1...");
  delay(1000);
  Serial.println("Starting calibration...\n");
  
  // Recalibrate both sensors
  mpu6050.calibrate();
  adxl335.calibrate();
  
  Serial.println("\n✓ Calibration complete!\n");
  
  printMenu();
}
