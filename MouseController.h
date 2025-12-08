/*
 * MouseController.h
 * 
 * BLE HID Mouse controller for ESP32
 */

#ifndef MOUSE_CONTROLLER_H
#define MOUSE_CONTROLLER_H

#include <Arduino.h>
#include "BLEMouse.h"

// Mouse button definitions
#define MOUSE_LEFT   BLEMouse::MOUSE_LEFT
#define MOUSE_RIGHT  BLEMouse::MOUSE_RIGHT
#define MOUSE_MIDDLE BLEMouse::MOUSE_MIDDLE

class MouseController {
public:
  MouseController();
  ~MouseController(); // Destructor to clean up resources
  
  // Initialize BLE mouse
  bool begin(const char* deviceName = "AI Air Mouse");
  
  // Check if connected to host
  bool isConnected();
  
  // Move mouse cursor
  void move(int8_t x, int8_t y);
  
  // Click mouse button
  void click(uint8_t button = MOUSE_LEFT);
  
  // Press mouse button (hold)
  void press(uint8_t button = MOUSE_LEFT);
  
  // Release mouse button
  void release(uint8_t button = MOUSE_LEFT);
  
  // Scroll wheel
  void scroll(int8_t amount);
  
private:
  BLEMouse* bleMouse;
  bool initialized;
};

#endif // MOUSE_CONTROLLER_H
