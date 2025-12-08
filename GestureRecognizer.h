/*
 * GestureRecognizer.h
 * 
 * AI-based gesture recognition for mouse controls
 */

#ifndef GESTURE_RECOGNIZER_H
#define GESTURE_RECOGNIZER_H

#include <Arduino.h>
#include "SensorTypes.h"

// Gesture detection states
enum GestureState {
  STATE_IDLE,
  STATE_DETECTING,
  STATE_CONFIRMED
};

class GestureRecognizer {
public:
  GestureRecognizer();
  
  // Initialize the gesture recognizer
  void begin();
  
  // Update with new sensor data
  void update(const SensorData& gyro, const SensorData& accel);
  
  // Detect gesture from accumulated data
  Gesture detectGesture();
  
  // Reset the recognizer state
  void reset();
  
private:
  // State variables
  GestureState state;
  unsigned long gestureStartTime;
  unsigned long lastGestureTime;
  
  // Sensor data buffers (for pattern recognition)
  static const int BUFFER_SIZE = 20;
  SensorData gyroBuffer[BUFFER_SIZE];
  SensorData accelBuffer[BUFFER_SIZE];
  int bufferIndex;
  
  // Gesture cooldown to prevent double-triggers
  static const unsigned long GESTURE_COOLDOWN = 500; // ms
  
  // Gesture detection thresholds
  const float CLICK_ACCEL_THRESHOLD = 2.0;  // g-force for click detection
  const float CLICK_DURATION_MIN = 50;      // ms
  const float CLICK_DURATION_MAX = 300;     // ms
  
  const float SCROLL_TILT_THRESHOLD = 30.0; // degrees for scroll detection
  const float SCROLL_DURATION_MIN = 200;    // ms
  
  // Detection helper functions
  Gesture detectClickGesture();
  Gesture detectScrollGesture();
  
  // Calculate tilt angle from accelerometer data
  float calculateTiltX(const SensorData& accel);
  float calculateTiltY(const SensorData& accel);
  
  // Calculate average magnitude of acceleration
  float calculateAccelMagnitude(int startIdx, int endIdx);
  
  // Check if enough time has passed since last gesture
  bool canDetectGesture();
};

#endif // GESTURE_RECOGNIZER_H
