/*
 * MPU6050Manager.h
 * 
 * Manages the MPU6050 gyroscope and accelerometer sensor
 */

#ifndef MPU6050_MANAGER_H
#define MPU6050_MANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include "SensorTypes.h"

// MPU6050 I2C address
#define MPU6050_ADDR 0x68

// MPU6050 registers
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_GYRO_CONFIG  0x1B
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_GYRO_XOUT_H  0x43

class MPU6050Manager {
public:
  MPU6050Manager();
  
  // Initialize the MPU6050
  bool begin();
  
  // Read gyroscope data (degrees per second)
  SensorData readGyro();
  
  // Read accelerometer data (g-force)
  SensorData readAccel();
  
  // Calibrate the sensor
  void calibrate();
  
private:
  // Calibration offsets
  float gyroOffsetX, gyroOffsetY, gyroOffsetZ;
  float accelOffsetX, accelOffsetY, accelOffsetZ;
  
  // Read a register from MPU6050
  uint8_t readRegister(uint8_t reg);
  
  // Write to a register
  void writeRegister(uint8_t reg, uint8_t value);
  
  // Read 16-bit signed value from two registers
  int16_t read16bit(uint8_t regHigh);
  
  // Convert raw gyro value to degrees per second
  float gyroToDPS(int16_t raw);
  
  // Convert raw accel value to g-force
  float accelToG(int16_t raw);
};

#endif // MPU6050_MANAGER_H
