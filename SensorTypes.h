/*
 * SensorTypes.h
 * 
 * Common types for sensor data
 */

#ifndef SENSOR_TYPES_H
#define SENSOR_TYPES_H

// Structure to hold 3-axis sensor data
struct SensorData {
  float x;
  float y;
  float z;
  
  SensorData() : x(0), y(0), z(0) {}
  SensorData(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

// Gesture types
enum GestureType {
  GESTURE_NONE = 0,
  GESTURE_CLICK_LEFT,
  GESTURE_CLICK_RIGHT,
  GESTURE_SCROLL_UP,
  GESTURE_SCROLL_DOWN
};

// Gesture structure
struct Gesture {
  GestureType type;
  float confidence;
  
  Gesture() : type(GESTURE_NONE), confidence(0.0) {}
  Gesture(GestureType _type, float _confidence) : type(_type), confidence(_confidence) {}
};

#endif // SENSOR_TYPES_H
