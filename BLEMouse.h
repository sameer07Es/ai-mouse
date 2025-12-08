/*
 * BLEMouse.h
 * 
 * BLE HID Mouse implementation for ESP32
 * Based on BLE HID specification
 */

#ifndef BLE_MOUSE_H
#define BLE_MOUSE_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <BLEHIDDevice.h>

class BLEMouse {
public:
  BLEMouse(String deviceName = "AI Air Mouse", String deviceManufacturer = "AI Mouse", uint8_t batteryLevel = 100);
  ~BLEMouse(); // Destructor
  void begin(void);
  void end(void);
  bool isConnected(void);
  void setBatteryLevel(uint8_t level);
  
  void move(int8_t x, int8_t y);
  void scroll(int8_t amount);
  void click(uint8_t button = MOUSE_LEFT);
  void press(uint8_t button = MOUSE_LEFT);
  void release(uint8_t button = MOUSE_LEFT);
  
  static const uint8_t MOUSE_LEFT = 1;
  static const uint8_t MOUSE_RIGHT = 2;
  static const uint8_t MOUSE_MIDDLE = 4;
  
protected:
  virtual void onStarted(BLEServer *pServer) { };
  
private:
  String deviceName;
  String deviceManufacturer;
  uint8_t batteryLevel;
  bool connected;
  
  BLEHIDDevice* hid;
  BLECharacteristic* inputMouse;
  
  uint8_t _buttons;
  
  void sendReport();
  
  // Connection callbacks
  class MyCallbacks : public BLEServerCallbacks {
  public:
    MyCallbacks(BLEMouse* mouse) : _mouse(mouse) {}
    void onConnect(BLEServer* pServer);
    void onDisconnect(BLEServer* pServer);
  private:
    BLEMouse* _mouse;
  };
  
  MyCallbacks* callbacks; // Store pointer for cleanup
};

#endif // BLE_MOUSE_H
