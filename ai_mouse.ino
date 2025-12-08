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
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <BLEHIDDevice.h>

// ==================== Configuration ====================

// Pin definitions
#define MPU6050_SDA 8
#define MPU6050_SCL 9
#define ADXL335_X A0
#define ADXL335_Y A1
#define ADXL335_Z A2

// MPU6050 I2C address and registers
#define MPU6050_ADDR 0x68
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_GYRO_CONFIG  0x1B
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_GYRO_XOUT_H  0x43

// Mouse sensitivity settings
#define MOUSE_SENSITIVITY 0.5
#define MOUSE_DEAD_ZONE 0.5

// Gesture detection thresholds
#define CLICK_ACCEL_THRESHOLD 2.0  // g-force for click detection
#define SCROLL_TILT_THRESHOLD 30.0 // degrees for scroll detection
#define GESTURE_COOLDOWN 500       // ms between gestures

// ==================== Data Structures ====================

struct SensorData {
  float x, y, z;
  SensorData() : x(0), y(0), z(0) {}
  SensorData(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

enum GestureType {
  GESTURE_NONE = 0,
  GESTURE_CLICK_LEFT,
  GESTURE_CLICK_RIGHT,
  GESTURE_SCROLL_UP,
  GESTURE_SCROLL_DOWN
};

struct Gesture {
  GestureType type;
  float confidence;
  Gesture() : type(GESTURE_NONE), confidence(0.0) {}
  Gesture(GestureType _type, float _conf) : type(_type), confidence(_conf) {}
};

// ==================== BLE HID Mouse ====================

// HID Report Descriptor for Mouse
static const uint8_t MOUSE_REPORT_DESCRIPTOR[] = {
  0x05, 0x01, 0x09, 0x02, 0xA1, 0x01, 0x09, 0x01, 0xA1, 0x00, 0x05, 0x09,
  0x19, 0x01, 0x29, 0x03, 0x15, 0x00, 0x25, 0x01, 0x95, 0x03, 0x75, 0x01,
  0x81, 0x02, 0x95, 0x01, 0x75, 0x05, 0x81, 0x01, 0x05, 0x01, 0x09, 0x30,
  0x09, 0x31, 0x09, 0x38, 0x15, 0x81, 0x25, 0x7F, 0x75, 0x08, 0x95, 0x03,
  0x81, 0x06, 0xC0, 0xC0
};

class BLEMouse {
  BLEHIDDevice* hid;
  BLECharacteristic* inputMouse;
  bool connected;
  uint8_t buttons;
  
  class Callbacks : public BLEServerCallbacks {
    BLEMouse* mouse;
  public:
    Callbacks(BLEMouse* m) : mouse(m) {}
    void onConnect(BLEServer* s) { mouse->connected = true; Serial.println("BLE Mouse connected!"); }
    void onDisconnect(BLEServer* s) { mouse->connected = false; Serial.println("BLE disconnected!"); BLEDevice::startAdvertising(); }
  };
  
public:
  BLEMouse() : connected(false), buttons(0) {}
  
  void begin(const char* name) {
    BLEDevice::init(name);
    BLEServer* server = BLEDevice::createServer();
    server->setCallbacks(new Callbacks(this));
    
    hid = new BLEHIDDevice(server);
    inputMouse = hid->inputReport(1);
    hid->manufacturer()->setValue("AI Mouse");
    hid->pnp(0x02, 0xe502, 0xa111, 0x0210);
    hid->hidInfo(0x00, 0x01);
    
    BLESecurity* sec = new BLESecurity();
    sec->setAuthenticationMode(ESP_LE_AUTH_BOND);
    
    hid->reportMap((uint8_t*)MOUSE_REPORT_DESCRIPTOR, sizeof(MOUSE_REPORT_DESCRIPTOR));
    hid->startServices();
    
    BLEAdvertising* adv = server->getAdvertising();
    adv->setAppearance(HID_MOUSE);
    adv->addServiceUUID(hid->hidService()->getUUID());
    adv->start();
    hid->setBatteryLevel(100);
    
    Serial.println("BLE Mouse started");
  }
  
  bool isConnected() { return connected; }
  
  void move(int8_t x, int8_t y) {
    if (!connected) return;
    uint8_t report[4] = {buttons, (uint8_t)x, (uint8_t)y, 0};
    inputMouse->setValue(report, 4);
    inputMouse->notify();
  }
  
  void scroll(int8_t amount) {
    if (!connected) return;
    uint8_t report[4] = {buttons, 0, 0, (uint8_t)amount};
    inputMouse->setValue(report, 4);
    inputMouse->notify();
  }
  
  void click(uint8_t btn) {
    if (!connected) return;
    buttons |= btn;
    uint8_t report[4] = {buttons, 0, 0, 0};
    inputMouse->setValue(report, 4);
    inputMouse->notify();
    delay(50);
    buttons &= ~btn;
    report[0] = buttons;
    inputMouse->setValue(report, 4);
    inputMouse->notify();
  }
};

// ==================== MPU6050 Sensor ====================

class MPU6050 {
  float gyroOffsetX, gyroOffsetY, gyroOffsetZ;
  float accelOffsetX, accelOffsetY, accelOffsetZ;
  
  uint8_t readReg(uint8_t reg) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDR, (uint8_t)1);
    return Wire.read();
  }
  
  void writeReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
  }
  
  int16_t read16(uint8_t reg) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDR, (uint8_t)2);
    return (Wire.read() << 8) | Wire.read();
  }
  
  float gyroToDPS(int16_t raw) { return (float)raw / 65.5; }
  float accelToG(int16_t raw) { return (float)raw / 8192.0; }
  
public:
  MPU6050() : gyroOffsetX(0), gyroOffsetY(0), gyroOffsetZ(0), accelOffsetX(0), accelOffsetY(0), accelOffsetZ(0) {}
  
  bool begin() {
    writeReg(MPU6050_PWR_MGMT_1, 0x00);
    delay(100);
    writeReg(MPU6050_GYRO_CONFIG, 0x08);  // ±500°/s
    writeReg(MPU6050_ACCEL_CONFIG, 0x08); // ±4g
    
    if (readReg(0x75) != 0x68) return false;
    
    // Calibrate
    Serial.println("Calibrating MPU6050... Keep still!");
    float sumGX=0, sumGY=0, sumGZ=0, sumAX=0, sumAY=0, sumAZ=0;
    for (int i = 0; i < 100; i++) {
      sumGX += gyroToDPS(read16(MPU6050_GYRO_XOUT_H));
      sumGY += gyroToDPS(read16(MPU6050_GYRO_XOUT_H + 2));
      sumGZ += gyroToDPS(read16(MPU6050_GYRO_XOUT_H + 4));
      sumAX += accelToG(read16(MPU6050_ACCEL_XOUT_H));
      sumAY += accelToG(read16(MPU6050_ACCEL_XOUT_H + 2));
      sumAZ += accelToG(read16(MPU6050_ACCEL_XOUT_H + 4));
      delay(10);
    }
    gyroOffsetX = sumGX / 100;
    gyroOffsetY = sumGY / 100;
    gyroOffsetZ = sumGZ / 100;
    accelOffsetX = sumAX / 100;
    accelOffsetY = sumAY / 100;
    accelOffsetZ = (sumAZ / 100) - 1.0;
    Serial.println("MPU6050 calibrated!");
    return true;
  }
  
  SensorData readGyro() {
    SensorData d;
    d.x = gyroToDPS(read16(MPU6050_GYRO_XOUT_H)) - gyroOffsetX;
    d.y = gyroToDPS(read16(MPU6050_GYRO_XOUT_H + 2)) - gyroOffsetY;
    d.z = gyroToDPS(read16(MPU6050_GYRO_XOUT_H + 4)) - gyroOffsetZ;
    return d;
  }
  
  SensorData readAccel() {
    SensorData d;
    d.x = accelToG(read16(MPU6050_ACCEL_XOUT_H)) - accelOffsetX;
    d.y = accelToG(read16(MPU6050_ACCEL_XOUT_H + 2)) - accelOffsetY;
    d.z = accelToG(read16(MPU6050_ACCEL_XOUT_H + 4)) - accelOffsetZ;
    return d;
  }
};

// ==================== ADXL335 Sensor ====================

class ADXL335 {
  int pinX, pinY, pinZ;
  float offsetX, offsetY, offsetZ;
  const float SCALE = 0.3;
  const float VOLTAGE = 3.3;
  const int ADC_RES = 4096;
  
  float adcToVolt(int adc) { return ((float)adc / ADC_RES) * VOLTAGE; }
  float voltToG(float v, float off) { return (v - off) / SCALE; }
  
public:
  ADXL335() : pinX(-1), pinY(-1), pinZ(-1), offsetX(VOLTAGE/2), offsetY(VOLTAGE/2), offsetZ(VOLTAGE/2) {}
  
  bool begin(int px, int py, int pz) {
    pinX = px; pinY = py; pinZ = pz;
    pinMode(pinX, INPUT);
    pinMode(pinY, INPUT);
    pinMode(pinZ, INPUT);
    analogReadResolution(12);
    
    // Calibrate
    Serial.println("Calibrating ADXL335... Keep still!");
    float sumX=0, sumY=0, sumZ=0;
    for (int i = 0; i < 100; i++) {
      sumX += adcToVolt(analogRead(pinX));
      sumY += adcToVolt(analogRead(pinY));
      sumZ += adcToVolt(analogRead(pinZ));
      delay(10);
    }
    offsetX = sumX / 100;
    offsetY = sumY / 100;
    offsetZ = (sumZ / 100) - (1.0 * SCALE);
    Serial.println("ADXL335 calibrated!");
    return true;
  }
  
  SensorData read() {
    SensorData d;
    d.x = voltToG(adcToVolt(analogRead(pinX)), offsetX);
    d.y = voltToG(adcToVolt(analogRead(pinY)), offsetY);
    d.z = voltToG(adcToVolt(analogRead(pinZ)), offsetZ);
    return d;
  }
};

// ==================== Gesture Recognizer ====================

class GestureRecognizer {
  static const int BUFFER_SIZE = 20;
  SensorData gyroBuffer[BUFFER_SIZE];
  SensorData accelBuffer[BUFFER_SIZE];
  int bufferIndex;
  unsigned long lastGestureTime;
  
  float calcTiltY(const SensorData& a) {
    return atan2(-a.x, sqrt(a.y*a.y + a.z*a.z)) * 180.0 / PI;
  }
  
  bool canDetect() {
    return (millis() - lastGestureTime) >= GESTURE_COOLDOWN;
  }
  
public:
  GestureRecognizer() : bufferIndex(0), lastGestureTime(0) {}
  
  void begin() {
    for (int i = 0; i < BUFFER_SIZE; i++) {
      gyroBuffer[i] = SensorData();
      accelBuffer[i] = SensorData();
    }
  }
  
  void update(const SensorData& gyro, const SensorData& accel) {
    gyroBuffer[bufferIndex] = gyro;
    accelBuffer[bufferIndex] = accel;
    bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
  }
  
  Gesture detect() {
    if (!canDetect()) return Gesture();
    
    // Check for click gesture (acceleration spike)
    const int window = 10;
    int start = (bufferIndex - window + BUFFER_SIZE) % BUFFER_SIZE;
    float maxAX = -1000, minAX = 1000;
    
    for (int i = 0; i < window; i++) {
      int idx = (start + i) % BUFFER_SIZE;
      float ax = accelBuffer[idx].x;
      if (ax > maxAX) maxAX = ax;
      if (ax < minAX) minAX = ax;
    }
    
    if (maxAX > CLICK_ACCEL_THRESHOLD && maxAX > fabs(minAX)) {
      lastGestureTime = millis();
      return Gesture(GESTURE_CLICK_LEFT, maxAX / (CLICK_ACCEL_THRESHOLD * 2));
    }
    
    if (fabs(minAX) > CLICK_ACCEL_THRESHOLD && fabs(minAX) > maxAX) {
      lastGestureTime = millis();
      return Gesture(GESTURE_CLICK_RIGHT, fabs(minAX) / (CLICK_ACCEL_THRESHOLD * 2));
    }
    
    // Check for scroll gesture (sustained tilt)
    int cur = (bufferIndex - 1 + BUFFER_SIZE) % BUFFER_SIZE;
    float tilt = calcTiltY(accelBuffer[cur]);
    
    if (fabs(tilt) > SCROLL_TILT_THRESHOLD) {
      int sustained = 0;
      for (int i = 0; i < 5; i++) {
        int idx = (bufferIndex - 1 - i + BUFFER_SIZE) % BUFFER_SIZE;
        float t = calcTiltY(accelBuffer[idx]);
        if ((tilt > 0 && t > SCROLL_TILT_THRESHOLD) || (tilt < 0 && t < -SCROLL_TILT_THRESHOLD))
          sustained++;
      }
      
      if (sustained >= 4) {
        lastGestureTime = millis();
        GestureType type = (tilt < 0) ? GESTURE_SCROLL_UP : GESTURE_SCROLL_DOWN;
        return Gesture(type, fabs(tilt) / (SCROLL_TILT_THRESHOLD * 2));
      }
    }
    
    return Gesture();
  }
};

// ==================== Global Objects ====================

BLEMouse mouse;
MPU6050 mpu6050;
ADXL335 adxl335;
GestureRecognizer gesture;

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 10; // 100Hz

// ==================== Main Functions ====================

void setup() {
  Serial.begin(115200);
  Serial.println("\nAI Air Mouse Starting...");
  
  Wire.begin(MPU6050_SDA, MPU6050_SCL);
  
  if (!mpu6050.begin()) {
    Serial.println("Failed to init MPU6050!");
    while (1) delay(10);
  }
  Serial.println("MPU6050 initialized");
  
  if (!adxl335.begin(ADXL335_X, ADXL335_Y, ADXL335_Z)) {
    Serial.println("Failed to init ADXL335!");
    while (1) delay(10);
  }
  Serial.println("ADXL335 initialized");
  
  mouse.begin("AI Air Mouse");
  gesture.begin();
  
  Serial.println("AI Air Mouse Ready!");
  Serial.println("Waiting for BLE connection...");
}

void loop() {
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();
    
    if (mouse.isConnected()) {
      SensorData gyro = mpu6050.readGyro();
      SensorData mpuAccel = mpu6050.readAccel();
      SensorData adxlAccel = adxl335.read();
      
      // Fuse accelerometer data (70% ADXL, 30% MPU)
      SensorData fusedAccel;
      fusedAccel.x = mpuAccel.x * 0.3 + adxlAccel.x * 0.7;
      fusedAccel.y = mpuAccel.y * 0.3 + adxlAccel.y * 0.7;
      fusedAccel.z = mpuAccel.z * 0.3 + adxlAccel.z * 0.7;
      
      gesture.update(gyro, fusedAccel);
      
      // Check gestures
      Gesture g = gesture.detect();
      if (g.type != GESTURE_NONE) {
        switch (g.type) {
          case GESTURE_CLICK_LEFT:
            Serial.println("Left Click");
            mouse.click(1);
            break;
          case GESTURE_CLICK_RIGHT:
            Serial.println("Right Click");
            mouse.click(2);
            break;
          case GESTURE_SCROLL_UP:
            Serial.println("Scroll Up");
            mouse.scroll(1);
            break;
          case GESTURE_SCROLL_DOWN:
            Serial.println("Scroll Down");
            mouse.scroll(-1);
            break;
        }
      }
      
      // Mouse movement from gyro
      if (fabs(gyro.y) >= MOUSE_DEAD_ZONE || fabs(gyro.x) >= MOUSE_DEAD_ZONE) {
        int8_t dx = (fabs(gyro.y) < MOUSE_DEAD_ZONE) ? 0 : (int8_t)(gyro.y * MOUSE_SENSITIVITY);
        int8_t dy = (fabs(gyro.x) < MOUSE_DEAD_ZONE) ? 0 : (int8_t)(gyro.x * MOUSE_SENSITIVITY);
        if (dx > 127) dx = 127; if (dx < -127) dx = -127;
        if (dy > 127) dy = 127; if (dy < -127) dy = -127;
        if (dx != 0 || dy != 0) mouse.move(dx, dy);
      }
    }
  }
  delay(1);
}
