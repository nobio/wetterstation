#ifndef CONFIG_H
#define CONFIG_H

// ============================================
// WiFi Configuration
// ============================================
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// ============================================
// MQTT Configuration
// ============================================
#define MQTT_BROKER "192.168.1.100"  // Your MQTT broker IP or hostname
#define MQTT_PORT 1883
#define MQTT_USER ""                  // Leave empty if no authentication required
#define MQTT_PASSWORD ""
#define MQTT_CLIENT_ID "esp32_weatherstation_01"

// MQTT Topics
#define MQTT_TOPIC_TEMPERATURE "weather/temperature"
#define MQTT_TOPIC_HUMIDITY "weather/humidity"
#define MQTT_TOPIC_PRESSURE "weather/pressure"
#define MQTT_TOPIC_STATUS "weather/status"

// ============================================
// BME280 Sensor Configuration
// ============================================
// I2C address: 0x76 or 0x77 (depends on SDO pin connection)
// Standard: 0x77 (SDO connected to GND via external pull-down)
//           0x76 (SDO connected to VCC or open with internal pull-up)
#define BME280_I2C_ADDRESS 0x77

// ============================================
// ESP32 Hardware Pin Configuration
// ============================================
// BME280 uses I2C bus:
#define I2C_SDA 21     // GPIO21 - Data line
#define I2C_SCL 22     // GPIO22 - Clock line
#define I2C_FREQUENCY 100000  // 100 kHz I2C clock

// ============================================
// Sleep Configuration
// ============================================
// Deep sleep duration between measurements (in microseconds)
// 15 minutes = 15 * 60 * 1,000,000 = 900,000,000 microseconds
#define SLEEP_DURATION_US (15 * 60 * 1000000ULL)

// Time to wait for WiFi/MQTT connection before going to sleep anyway
#define WIFI_TIMEOUT_MS 20000  // 20 seconds
#define MQTT_TIMEOUT_MS 5000   // 5 seconds

// ============================================
// Debug & Logging
// ============================================
#define DEBUG_ENABLED 1
#define SERIAL_BAUD 115200

#if DEBUG_ENABLED
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINTF(...) Serial.printf(__VA_ARGS__)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINTF(...)
#endif

// ============================================
// Sensor Reading Configuration
// ============================================
// Sample count for averaging measurements
#define SENSOR_SAMPLES 5
#define SAMPLE_INTERVAL_MS 100

// Temperature calibration offset (in °C)
#define TEMP_OFFSET 0.0

// Humidity calibration offset (in %)
#define HUMIDITY_OFFSET 0.0

// Pressure calibration offset (in hPa)
#define PRESSURE_OFFSET 0.0

#endif
