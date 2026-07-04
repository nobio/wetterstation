#ifndef SENSOR_H
#define SENSOR_H

#include <Adafruit_BME280.h>

struct SensorReadings {
  float temperature;
  float humidity;
  float pressure;
  bool valid;
  const char* error_message;
};

class Sensor {
private:
  Adafruit_BME280 bme;
  bool initialized;
  
public:
  Sensor();
  
  /**
   * Initialize BME280 sensor
   * @return true if successful, false otherwise
   */
  bool begin();
  
  /**
   * Read sensor values with averaging
   * @return SensorReadings structure with measurements
   */
  SensorReadings readSensor();
  
  /**
   * Check if sensor is initialized and responsive
   * @return true if sensor is ready
   */
  bool isHealthy();
};

#endif
