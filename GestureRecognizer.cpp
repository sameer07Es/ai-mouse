/*
 * GestureRecognizer.cpp
 * 
 * Implementation of AI-based gesture recognition
 */

#include "GestureRecognizer.h"
#include <math.h>

GestureRecognizer::GestureRecognizer() 
  : state(STATE_IDLE), gestureStartTime(0), lastGestureTime(0), bufferIndex(0) {
}

void GestureRecognizer::begin() {
  reset();
  Serial.println("Gesture Recognizer initialized");
}

void GestureRecognizer::update(const SensorData& gyro, const SensorData& accel) {
  // Store data in circular buffer
  gyroBuffer[bufferIndex] = gyro;
  accelBuffer[bufferIndex] = accel;
  
  bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
}

Gesture GestureRecognizer::detectGesture() {
  if (!canDetectGesture()) {
    return Gesture(GESTURE_NONE, 0.0);
  }
  
  // Try to detect click gestures first (higher priority)
  Gesture clickGesture = detectClickGesture();
  if (clickGesture.type != GESTURE_NONE) {
    lastGestureTime = millis();
    return clickGesture;
  }
  
  // Try to detect scroll gestures
  Gesture scrollGesture = detectScrollGesture();
  if (scrollGesture.type != GESTURE_NONE) {
    lastGestureTime = millis();
    return scrollGesture;
  }
  
  return Gesture(GESTURE_NONE, 0.0);
}

void GestureRecognizer::reset() {
  state = STATE_IDLE;
  gestureStartTime = 0;
  bufferIndex = 0;
  
  for (int i = 0; i < BUFFER_SIZE; i++) {
    gyroBuffer[i] = SensorData();
    accelBuffer[i] = SensorData();
  }
}

Gesture GestureRecognizer::detectClickGesture() {
  // Look for a quick tap/shake pattern
  // Left click: quick forward tap (positive X acceleration)
  // Right click: quick backward tap (negative X acceleration)
  
  // Analyze recent data for sudden acceleration spike
  const int analysisWindow = 10;
  int startIdx = (bufferIndex - analysisWindow + BUFFER_SIZE) % BUFFER_SIZE;
  
  float avgAccelX = 0;
  float maxAccelX = -1000;
  float minAccelX = 1000;
  
  for (int i = 0; i < analysisWindow; i++) {
    int idx = (startIdx + i) % BUFFER_SIZE;
    float accelX = accelBuffer[idx].x;
    avgAccelX += accelX;
    if (accelX > maxAccelX) maxAccelX = accelX;
    if (accelX < minAccelX) minAccelX = accelX;
  }
  avgAccelX /= analysisWindow;
  
  // Detect left click (quick forward tap)
  if (maxAccelX > CLICK_ACCEL_THRESHOLD && maxAccelX > fabs(minAccelX)) {
    float confidence = (maxAccelX / (CLICK_ACCEL_THRESHOLD * 2));
    if (confidence > 1.0) confidence = 1.0;
    return Gesture(GESTURE_CLICK_LEFT, confidence);
  }
  
  // Detect right click (quick backward tap)
  if (fabs(minAccelX) > CLICK_ACCEL_THRESHOLD && fabs(minAccelX) > maxAccelX) {
    float confidence = (fabs(minAccelX) / (CLICK_ACCEL_THRESHOLD * 2));
    if (confidence > 1.0) confidence = 1.0;
    return Gesture(GESTURE_CLICK_RIGHT, confidence);
  }
  
  return Gesture(GESTURE_NONE, 0.0);
}

Gesture GestureRecognizer::detectScrollGesture() {
  // Detect scroll based on sustained tilt
  // Scroll up: tilt forward (negative pitch)
  // Scroll down: tilt backward (positive pitch)
  
  // Calculate current tilt from most recent accelerometer reading
  int currentIdx = (bufferIndex - 1 + BUFFER_SIZE) % BUFFER_SIZE;
  SensorData currentAccel = accelBuffer[currentIdx];
  
  float tiltY = calculateTiltY(currentAccel);
  
  // Check if tilt exceeds threshold
  if (fabs(tiltY) > SCROLL_TILT_THRESHOLD) {
    // Verify sustained tilt over multiple samples
    int sustainedCount = 0;
    const int checkSamples = 5;
    
    for (int i = 0; i < checkSamples; i++) {
      int idx = (bufferIndex - 1 - i + BUFFER_SIZE) % BUFFER_SIZE;
      float sampleTilt = calculateTiltY(accelBuffer[idx]);
      
      if ((tiltY > 0 && sampleTilt > SCROLL_TILT_THRESHOLD) ||
          (tiltY < 0 && sampleTilt < -SCROLL_TILT_THRESHOLD)) {
        sustainedCount++;
      }
    }
    
    // If tilt is sustained, trigger scroll
    if (sustainedCount >= checkSamples - 1) {
      float confidence = (fabs(tiltY) / (SCROLL_TILT_THRESHOLD * 2));
      if (confidence > 1.0) confidence = 1.0;
      
      if (tiltY < 0) {
        return Gesture(GESTURE_SCROLL_UP, confidence);
      } else {
        return Gesture(GESTURE_SCROLL_DOWN, confidence);
      }
    }
  }
  
  return Gesture(GESTURE_NONE, 0.0);
}

float GestureRecognizer::calculateTiltX(const SensorData& accel) {
  // Calculate roll angle in degrees
  return atan2(accel.y, accel.z) * 180.0 / PI;
}

float GestureRecognizer::calculateTiltY(const SensorData& accel) {
  // Calculate pitch angle in degrees
  return atan2(-accel.x, sqrt(accel.y * accel.y + accel.z * accel.z)) * 180.0 / PI;
}

float GestureRecognizer::calculateAccelMagnitude(int startIdx, int endIdx) {
  float sum = 0;
  int count = 0;
  
  for (int i = startIdx; i != endIdx; i = (i + 1) % BUFFER_SIZE) {
    SensorData accel = accelBuffer[i];
    float magnitude = sqrt(accel.x * accel.x + accel.y * accel.y + accel.z * accel.z);
    sum += magnitude;
    count++;
  }
  
  return count > 0 ? sum / count : 0;
}

bool GestureRecognizer::canDetectGesture() {
  unsigned long currentTime = millis();
  return (currentTime - lastGestureTime) >= GESTURE_COOLDOWN;
}
