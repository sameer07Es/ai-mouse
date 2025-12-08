/*
 * MouseController.cpp
 * 
 * Implementation of BLE HID Mouse controller
 */

#include "MouseController.h"

MouseController::MouseController() 
  : bleMouse(nullptr), initialized(false) {
}

MouseController::~MouseController() {
  if (bleMouse != nullptr) {
    bleMouse->end();
    delete bleMouse;
    bleMouse = nullptr;
  }
}

bool MouseController::begin(const char* deviceName) {
  // Create BLE mouse instance
  bleMouse = new BLEMouse(String(deviceName), "AI Mouse", 100);
  
  if (bleMouse == nullptr) {
    return false;
  }
  
  // Start BLE service
  bleMouse->begin();
  
  initialized = true;
  Serial.print("BLE Mouse initialized as: ");
  Serial.println(deviceName);
  
  return true;
}

bool MouseController::isConnected() {
  if (!initialized || bleMouse == nullptr) {
    return false;
  }
  
  return bleMouse->isConnected();
}

void MouseController::move(int8_t x, int8_t y) {
  if (!isConnected()) {
    return;
  }
  
  bleMouse->move(x, y);
}

void MouseController::click(uint8_t button) {
  if (!isConnected()) {
    return;
  }
  
  bleMouse->click(button);
}

void MouseController::press(uint8_t button) {
  if (!isConnected()) {
    return;
  }
  
  bleMouse->press(button);
}

void MouseController::release(uint8_t button) {
  if (!isConnected()) {
    return;
  }
  
  bleMouse->release(button);
}

void MouseController::scroll(int8_t amount) {
  if (!isConnected()) {
    return;
  }
  
  bleMouse->scroll(amount);
}
