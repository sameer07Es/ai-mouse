/*
 * ADXL335Manager.h
 * 
 * Manages the ADXL335 3-axis analog accelerometer
 */

#ifndef ADXL335_MANAGER_H
#define ADXL335_MANAGER_H

#include <Arduino.h>
#include "SensorTypes.h"

class ADXL335Manager {
public:
  ADXL335Manager();
  
  // Initialize the ADXL335
  bool begin(int pinX, int pinY, int pinZ);
  
  // Read accelerometer data (g-force)
  SensorData readData();
  
  // Calibrate the sensor
  void calibrate();
  
private:
  int _pinX, _pinY, _pinZ;
  
  // Calibration offsets (zero-g voltage level)
  float offsetX, offsetY, offsetZ;
  
  // Scale factor (typically 300mV/g for ADXL335)
  const float SCALE_FACTOR = 0.3; // V/g
  const float SUPPLY_VOLTAGE = 3.3; // 3.3V for ESP32
  const int ADC_RESOLUTION = 4096; // 12-bit ADC
  
  // Convert ADC reading to voltage
  float adcToVoltage(int adcValue);
  
  // Convert voltage to g-force
  float voltageToG(float voltage, float offset);
};

#endif // ADXL335_MANAGER_H
