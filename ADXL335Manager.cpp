/*
 * ADXL335Manager.cpp
 * 
 * Implementation of ADXL335 sensor manager
 */

#include "ADXL335Manager.h"

ADXL335Manager::ADXL335Manager() 
  : _pinX(-1), _pinY(-1), _pinZ(-1),
    offsetX(SUPPLY_VOLTAGE / 2), offsetY(SUPPLY_VOLTAGE / 2), offsetZ(SUPPLY_VOLTAGE / 2) {
}

bool ADXL335Manager::begin(int pinX, int pinY, int pinZ) {
  _pinX = pinX;
  _pinY = pinY;
  _pinZ = pinZ;
  
  // Configure ADC pins
  pinMode(_pinX, INPUT);
  pinMode(_pinY, INPUT);
  pinMode(_pinZ, INPUT);
  
  // Set ADC resolution to 12 bits
  analogReadResolution(12);
  
  // Perform calibration
  calibrate();
  
  return true;
}

SensorData ADXL335Manager::readData() {
  SensorData data;
  
  // Read ADC values
  int rawX = analogRead(_pinX);
  int rawY = analogRead(_pinY);
  int rawZ = analogRead(_pinZ);
  
  // Convert to voltage
  float voltX = adcToVoltage(rawX);
  float voltY = adcToVoltage(rawY);
  float voltZ = adcToVoltage(rawZ);
  
  // Convert to g-force
  data.x = voltageToG(voltX, offsetX);
  data.y = voltageToG(voltY, offsetY);
  data.z = voltageToG(voltZ, offsetZ);
  
  return data;
}

void ADXL335Manager::calibrate() {
  const int samples = 100;
  float sumX = 0, sumY = 0, sumZ = 0;
  
  Serial.println("Calibrating ADXL335... Keep sensor still!");
  
  for (int i = 0; i < samples; i++) {
    int rawX = analogRead(_pinX);
    int rawY = analogRead(_pinY);
    int rawZ = analogRead(_pinZ);
    
    sumX += adcToVoltage(rawX);
    sumY += adcToVoltage(rawY);
    sumZ += adcToVoltage(rawZ);
    
    delay(10);
  }
  
  offsetX = sumX / samples;
  offsetY = sumY / samples;
  // For Z-axis, we need to account for 1g due to gravity
  // The offset should be at 1g above the zero-g voltage
  offsetZ = (sumZ / samples) - SCALE_FACTOR;
  
  Serial.println("ADXL335 calibration complete!");
}

float ADXL335Manager::adcToVoltage(int adcValue) {
  return ((float)adcValue / ADC_RESOLUTION) * SUPPLY_VOLTAGE;
}

float ADXL335Manager::voltageToG(float voltage, float offset) {
  return (voltage - offset) / SCALE_FACTOR;
}
