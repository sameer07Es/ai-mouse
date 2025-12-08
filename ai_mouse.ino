/*
 * AI Air Mouse - ESP32C3 with MPU6050 and ADXL335
 * 
 * This project implements an AI-powered air mouse using:
 * - ESP32C3 microcontroller
 * - MPU6050 gyroscope sensor
 * - ADXL335 accelerometer sensor
 * 
 * Features:
 * - Mouse movement control via gyroscope and accelerometer
 * - AI-based gesture recognition for:
 *   - Scroll up/down
 *   - Left/right click
 * - BLE HID mouse interface
 */

#include <Wire.h>
#include "MPU6050Manager.h"
#include "ADXL335Manager.h"
#include "GestureRecognizer.h"
#include "MouseController.h"

// Pin definitions
#define MPU6050_SDA 8
#define MPU6050_SCL 9
#define ADXL335_X A0
#define ADXL335_Y A1
#define ADXL335_Z A2

// Sensor managers
MPU6050Manager mpu6050;
ADXL335Manager adxl335;
GestureRecognizer gestureRecognizer;
MouseController mouseController;

// Timing variables
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 10; // 100Hz update rate

void setup() {
  Serial.begin(115200);
  Serial.println("AI Air Mouse Starting...");
  
  // Initialize I2C for MPU6050
  Wire.begin(MPU6050_SDA, MPU6050_SCL);
  
  // Initialize sensors
  if (!mpu6050.begin()) {
    Serial.println("Failed to initialize MPU6050!");
    while (1) delay(10);
  }
  Serial.println("MPU6050 initialized");
  
  if (!adxl335.begin(ADXL335_X, ADXL335_Y, ADXL335_Z)) {
    Serial.println("Failed to initialize ADXL335!");
    while (1) delay(10);
  }
  Serial.println("ADXL335 initialized");
  
  // Initialize mouse controller (BLE HID)
  if (!mouseController.begin("AI Air Mouse")) {
    Serial.println("Failed to initialize Mouse Controller!");
    while (1) delay(10);
  }
  Serial.println("Mouse Controller initialized");
  
  // Initialize gesture recognizer
  gestureRecognizer.begin();
  Serial.println("Gesture Recognizer initialized");
  
  Serial.println("AI Air Mouse Ready!");
  Serial.println("Waiting for BLE connection...");
}

void loop() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = currentTime;
    
    // Check if mouse is connected
    if (mouseController.isConnected()) {
      // Read sensor data
      SensorData gyroData = mpu6050.readGyro();
      SensorData accelData = mpu6050.readAccel();
      SensorData adxlData = adxl335.readData();
      
      // Fuse sensor data (combine MPU6050 accel with ADXL335 for better accuracy)
      SensorData fusedAccel = fuseSensorData(accelData, adxlData);
      
      // Update gesture recognizer with sensor data
      gestureRecognizer.update(gyroData, fusedAccel);
      
      // Check for gestures
      Gesture detectedGesture = gestureRecognizer.detectGesture();
      
      // Handle detected gestures
      if (detectedGesture.type != GESTURE_NONE) {
        handleGesture(detectedGesture);
      }
      
      // Calculate mouse movement from gyro data
      int8_t deltaX = calculateMouseX(gyroData.y);
      int8_t deltaY = calculateMouseY(gyroData.x);
      
      // Send mouse movement
      if (deltaX != 0 || deltaY != 0) {
        mouseController.move(deltaX, deltaY);
      }
    }
  }
  
  // Small delay to prevent watchdog issues
  delay(1);
}

// Fuse data from both accelerometers
SensorData fuseSensorData(const SensorData& mpu, const SensorData& adxl) {
  SensorData fused;
  // Weighted average with more weight on ADXL335 for static measurements
  fused.x = (mpu.x * 0.3) + (adxl.x * 0.7);
  fused.y = (mpu.y * 0.3) + (adxl.y * 0.7);
  fused.z = (mpu.z * 0.3) + (adxl.z * 0.7);
  return fused;
}

// Calculate mouse X movement from gyro Y axis
int8_t calculateMouseX(float gyroY) {
  // Apply sensitivity and dead zone
  const float SENSITIVITY = 0.5;
  const float DEAD_ZONE = 0.5;
  
  if (fabs(gyroY) < DEAD_ZONE) return 0;
  
  int8_t movement = (int8_t)(gyroY * SENSITIVITY);
  // Clamp to valid range
  if (movement > 127) movement = 127;
  if (movement < -127) movement = -127;
  
  return movement;
}

// Calculate mouse Y movement from gyro X axis
int8_t calculateMouseY(float gyroX) {
  // Apply sensitivity and dead zone
  const float SENSITIVITY = 0.5;
  const float DEAD_ZONE = 0.5;
  
  if (fabs(gyroX) < DEAD_ZONE) return 0;
  
  int8_t movement = (int8_t)(gyroX * SENSITIVITY);
  // Clamp to valid range
  if (movement > 127) movement = 127;
  if (movement < -127) movement = -127;
  
  return movement;
}

// Handle detected gestures
void handleGesture(const Gesture& gesture) {
  Serial.print("Gesture detected: ");
  
  switch (gesture.type) {
    case GESTURE_CLICK_LEFT:
      Serial.println("Left Click");
      mouseController.click(MOUSE_LEFT);
      break;
      
    case GESTURE_CLICK_RIGHT:
      Serial.println("Right Click");
      mouseController.click(MOUSE_RIGHT);
      break;
      
    case GESTURE_SCROLL_UP:
      Serial.println("Scroll Up");
      mouseController.scroll(1);
      break;
      
    case GESTURE_SCROLL_DOWN:
      Serial.println("Scroll Down");
      mouseController.scroll(-1);
      break;
      
    default:
      Serial.println("Unknown");
      break;
  }
}
