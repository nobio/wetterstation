#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor.h"

Sensor::Sensor() : initialized(false) {}

bool Sensor::begin() {
  DEBUG_PRINTLN("[Sensor] Initializing BME280...");
  
  // Initialize I2C bus
  Wire.begin(I2C_SDA, I2C_SCL, I2C_FREQUENCY);
  delay(100);
  
  // Initialize BME280
  if (!bme.begin(BME280_I2C_ADDRESS)) {
    DEBUG_PRINTLN("[Sensor] ERROR: BME280 not found!");
    initialized = false;
    return false;
  }
  
  // Configure BME280 for weather station mode
  // These settings optimize for low power consumption and reasonable accuracy
  bme.setSampling(
    Adafruit_BME280::MODE_NORMAL,        // Operating Mode
    Adafruit_BME280::SAMPLING_X2,        // Temperature Oversampling x2
    Adafruit_BME280::SAMPLING_X16,       // Pressure Oversampling x16
    Adafruit_BME280::SAMPLING_X2,        // Humidity Oversampling x2
    Adafruit_BME280::FILTER_OFF,         // Filter Coefficient
    Adafruit_BME280::STANDBY_MS_0_5      // Standby Time 0.5ms
  );
  
  DEBUG_PRINTLN("[Sensor] BME280 initialized successfully!");
  DEBUG_PRINTF("[Sensor] I2C Address: 0x%02X\n", BME280_I2C_ADDRESS);
  
  initialized = true;
  return true;
}

SensorReadings Sensor::readSensor() {
  SensorReadings readings = {0, 0, 0, false, NULL};
  
  if (!initialized) {
    readings.error_message = "Sensor not initialized";
    return readings;
  }
  
  DEBUG_PRINTLN("[Sensor] Reading BME280...");
  
  // Take multiple samples and average them
  float temp_sum = 0, humidity_sum = 0, pressure_sum = 0;
  
  for (int i = 0; i < SENSOR_SAMPLES; i++) {
    temp_sum += bme.readTemperature();
    humidity_sum += bme.readHumidity();
    pressure_sum += bme.readPressure() / 100.0F;  // Convert Pa to hPa
    
    if (i < SENSOR_SAMPLES - 1) {
      delay(SAMPLE_INTERVAL_MS);
    }
  }
  
  // Calculate averages and apply calibration offsets
  readings.temperature = (temp_sum / SENSOR_SAMPLES) + TEMP_OFFSET;
  readings.humidity = (humidity_sum / SENSOR_SAMPLES) + HUMIDITY_OFFSET;
  readings.pressure = (pressure_sum / SENSOR_SAMPLES) + PRESSURE_OFFSET;
  readings.valid = true;
  
  // Log readings
  DEBUG_PRINTF("[Sensor] Temperature: %.2f°C\n", readings.temperature);
  DEBUG_PRINTF("[Sensor] Humidity: %.2f%%\n", readings.humidity);
  DEBUG_PRINTF("[Sensor] Pressure: %.2f hPa\n", readings.pressure);
  
  return readings;
}

bool Sensor::isHealthy() {
  if (!initialized) {
    return false;
  }
  
  // Try a quick read to verify sensor is responsive
  float temp = bme.readTemperature();
  return !isnan(temp);
}
