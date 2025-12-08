/*
 * MPU6050Manager.cpp
 * 
 * Implementation of MPU6050 sensor manager
 */

#include "MPU6050Manager.h"

MPU6050Manager::MPU6050Manager() 
  : gyroOffsetX(0), gyroOffsetY(0), gyroOffsetZ(0),
    accelOffsetX(0), accelOffsetY(0), accelOffsetZ(0) {
}

bool MPU6050Manager::begin() {
  // Wake up MPU6050
  writeRegister(MPU6050_PWR_MGMT_1, 0x00);
  delay(100);
  
  // Set gyro range to ±500 degrees/sec
  writeRegister(MPU6050_GYRO_CONFIG, 0x08);
  
  // Set accel range to ±4g
  writeRegister(MPU6050_ACCEL_CONFIG, 0x08);
  
  // Verify connection
  uint8_t whoAmI = readRegister(0x75);
  if (whoAmI != 0x68) {
    return false;
  }
  
  // Perform calibration
  calibrate();
  
  return true;
}

SensorData MPU6050Manager::readGyro() {
  SensorData data;
  
  int16_t rawX = read16bit(MPU6050_GYRO_XOUT_H);
  int16_t rawY = read16bit(MPU6050_GYRO_XOUT_H + 2);
  int16_t rawZ = read16bit(MPU6050_GYRO_XOUT_H + 4);
  
  data.x = gyroToDPS(rawX) - gyroOffsetX;
  data.y = gyroToDPS(rawY) - gyroOffsetY;
  data.z = gyroToDPS(rawZ) - gyroOffsetZ;
  
  return data;
}

SensorData MPU6050Manager::readAccel() {
  SensorData data;
  
  int16_t rawX = read16bit(MPU6050_ACCEL_XOUT_H);
  int16_t rawY = read16bit(MPU6050_ACCEL_XOUT_H + 2);
  int16_t rawZ = read16bit(MPU6050_ACCEL_XOUT_H + 4);
  
  data.x = accelToG(rawX) - accelOffsetX;
  data.y = accelToG(rawY) - accelOffsetY;
  data.z = accelToG(rawZ) - accelOffsetZ;
  
  return data;
}

void MPU6050Manager::calibrate() {
  const int samples = 100;
  const float GRAVITY_G = 1.0; // Standard gravity in g-force
  float sumGyroX = 0, sumGyroY = 0, sumGyroZ = 0;
  float sumAccelX = 0, sumAccelY = 0, sumAccelZ = 0;
  
  Serial.println("Calibrating MPU6050... Keep sensor still!");
  
  for (int i = 0; i < samples; i++) {
    int16_t rawX = read16bit(MPU6050_GYRO_XOUT_H);
    int16_t rawY = read16bit(MPU6050_GYRO_XOUT_H + 2);
    int16_t rawZ = read16bit(MPU6050_GYRO_XOUT_H + 4);
    
    sumGyroX += gyroToDPS(rawX);
    sumGyroY += gyroToDPS(rawY);
    sumGyroZ += gyroToDPS(rawZ);
    
    rawX = read16bit(MPU6050_ACCEL_XOUT_H);
    rawY = read16bit(MPU6050_ACCEL_XOUT_H + 2);
    rawZ = read16bit(MPU6050_ACCEL_XOUT_H + 4);
    
    sumAccelX += accelToG(rawX);
    sumAccelY += accelToG(rawY);
    sumAccelZ += accelToG(rawZ);
    
    delay(10);
  }
  
  gyroOffsetX = sumGyroX / samples;
  gyroOffsetY = sumGyroY / samples;
  gyroOffsetZ = sumGyroZ / samples;
  
  accelOffsetX = sumAccelX / samples;
  accelOffsetY = sumAccelY / samples;
  accelOffsetZ = (sumAccelZ / samples) - GRAVITY_G; // Subtract 1g for gravity
  
  Serial.println("MPU6050 calibration complete!");
}

uint8_t MPU6050Manager::readRegister(uint8_t reg) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, (uint8_t)1);
  return Wire.read();
}

void MPU6050Manager::writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

int16_t MPU6050Manager::read16bit(uint8_t regHigh) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(regHigh);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, (uint8_t)2);
  
  int16_t value = Wire.read() << 8;
  value |= Wire.read();
  
  return value;
}

float MPU6050Manager::gyroToDPS(int16_t raw) {
  // For ±500 degrees/sec range: 65.5 LSB/(degrees/sec)
  return (float)raw / 65.5;
}

float MPU6050Manager::accelToG(int16_t raw) {
  // For ±4g range: 8192 LSB/g
  return (float)raw / 8192.0;
}
