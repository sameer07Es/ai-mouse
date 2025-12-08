/*
 * BLEMouse.cpp
 * 
 * Implementation of BLE HID Mouse
 */

#include "BLEMouse.h"

// HID Report Descriptor for Mouse
static const uint8_t MOUSE_REPORT_DESCRIPTOR[] = {
  0x05, 0x01,        // Usage Page (Generic Desktop)
  0x09, 0x02,        // Usage (Mouse)
  0xA1, 0x01,        // Collection (Application)
  0x09, 0x01,        //   Usage (Pointer)
  0xA1, 0x00,        //   Collection (Physical)
  0x05, 0x09,        //     Usage Page (Button)
  0x19, 0x01,        //     Usage Minimum (Button 1)
  0x29, 0x03,        //     Usage Maximum (Button 3)
  0x15, 0x00,        //     Logical Minimum (0)
  0x25, 0x01,        //     Logical Maximum (1)
  0x95, 0x03,        //     Report Count (3)
  0x75, 0x01,        //     Report Size (1)
  0x81, 0x02,        //     Input (Data, Variable, Absolute)
  0x95, 0x01,        //     Report Count (1)
  0x75, 0x05,        //     Report Size (5)
  0x81, 0x01,        //     Input (Constant)
  0x05, 0x01,        //     Usage Page (Generic Desktop)
  0x09, 0x30,        //     Usage (X)
  0x09, 0x31,        //     Usage (Y)
  0x09, 0x38,        //     Usage (Wheel)
  0x15, 0x81,        //     Logical Minimum (-127)
  0x25, 0x7F,        //     Logical Maximum (127)
  0x75, 0x08,        //     Report Size (8)
  0x95, 0x03,        //     Report Count (3)
  0x81, 0x06,        //     Input (Data, Variable, Relative)
  0xC0,              //   End Collection
  0xC0               // End Collection
};

BLEMouse::BLEMouse(String deviceName, String deviceManufacturer, uint8_t batteryLevel) 
  : deviceName(deviceName), deviceManufacturer(deviceManufacturer), 
    batteryLevel(batteryLevel), connected(false), _buttons(0), callbacks(nullptr) {
}

BLEMouse::~BLEMouse() {
  end();
  if (callbacks != nullptr) {
    delete callbacks;
    callbacks = nullptr;
  }
}

void BLEMouse::begin(void) {
  BLEDevice::init(deviceName.c_str());
  BLEServer* pServer = BLEDevice::createServer();
  callbacks = new MyCallbacks(this);
  pServer->setCallbacks(callbacks);
  
  hid = new BLEHIDDevice(pServer);
  inputMouse = hid->inputReport(1); // Report ID 1
  
  hid->manufacturer()->setValue(deviceManufacturer.c_str());
  hid->pnp(0x02, 0xe502, 0xa111, 0x0210);
  hid->hidInfo(0x00, 0x01);
  
  BLESecurity* pSecurity = new BLESecurity();
  pSecurity->setAuthenticationMode(ESP_LE_AUTH_BOND);
  
  hid->reportMap((uint8_t*)MOUSE_REPORT_DESCRIPTOR, sizeof(MOUSE_REPORT_DESCRIPTOR));
  hid->startServices();
  
  onStarted(pServer);
  
  BLEAdvertising* pAdvertising = pServer->getAdvertising();
  pAdvertising->setAppearance(HID_MOUSE);
  pAdvertising->addServiceUUID(hid->hidService()->getUUID());
  pAdvertising->start();
  
  hid->setBatteryLevel(batteryLevel);
  
  Serial.println("BLE Mouse started, waiting for connection...");
}

void BLEMouse::end(void) {
  BLEDevice::deinit(true);
}

bool BLEMouse::isConnected(void) {
  return connected;
}

void BLEMouse::setBatteryLevel(uint8_t level) {
  batteryLevel = level;
  if (hid != nullptr) {
    hid->setBatteryLevel(level);
  }
}

void BLEMouse::move(int8_t x, int8_t y) {
  if (!connected) return;
  
  uint8_t report[4];
  report[0] = _buttons;
  report[1] = x;
  report[2] = y;
  report[3] = 0; // No scroll
  
  inputMouse->setValue(report, sizeof(report));
  inputMouse->notify();
}

void BLEMouse::scroll(int8_t amount) {
  if (!connected) return;
  
  uint8_t report[4];
  report[0] = _buttons;
  report[1] = 0; // No X movement
  report[2] = 0; // No Y movement
  report[3] = amount;
  
  inputMouse->setValue(report, sizeof(report));
  inputMouse->notify();
}

void BLEMouse::click(uint8_t button) {
  if (!connected) return;
  
  const int CLICK_DURATION_MS = 50; // Duration to hold button for click
  press(button);
  delay(CLICK_DURATION_MS);
  release(button);
}

void BLEMouse::press(uint8_t button) {
  if (!connected) return;
  
  _buttons |= button;
  sendReport();
}

void BLEMouse::release(uint8_t button) {
  if (!connected) return;
  
  _buttons &= ~button;
  sendReport();
}

void BLEMouse::sendReport() {
  uint8_t report[4];
  report[0] = _buttons;
  report[1] = 0; // No X movement
  report[2] = 0; // No Y movement
  report[3] = 0; // No scroll
  
  inputMouse->setValue(report, sizeof(report));
  inputMouse->notify();
}

void BLEMouse::MyCallbacks::onConnect(BLEServer* pServer) {
  _mouse->connected = true;
  Serial.println("BLE Mouse connected!");
}

void BLEMouse::MyCallbacks::onDisconnect(BLEServer* pServer) {
  _mouse->connected = false;
  Serial.println("BLE Mouse disconnected!");
  
  // Restart advertising
  BLEDevice::startAdvertising();
}
