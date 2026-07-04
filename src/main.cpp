#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "mqtt.h"

// Global objects
Sensor sensor;
MQTTManager mqtt_manager;

// RTC memory to track boot count
RTC_DATA_ATTR uint32_t bootCount = 0;

/**
 * Print ESP32 wake-up reason
 */
void printWakeupReason() {
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
  
  switch (wakeup_reason) {
    case ESP_SLEEP_WAKEUP_EXT0:
      DEBUG_PRINTLN("[Boot] Woke up from ext0");
      break;
    case ESP_SLEEP_WAKEUP_EXT1:
      DEBUG_PRINTLN("[Boot] Woke up from ext1");
      break;
    case ESP_SLEEP_WAKEUP_TIMER:
      DEBUG_PRINTLN("[Boot] Woke up from timer");
      break;
    case ESP_SLEEP_WAKEUP_TOUCHPAD:
      DEBUG_PRINTLN("[Boot] Woke up from touchpad");
      break;
    case ESP_SLEEP_WAKEUP_ULP:
      DEBUG_PRINTLN("[Boot] Woke up from ULP program");
      break;
    default:
      DEBUG_PRINTF("[Boot] Woke up from unknown source: %d\n", wakeup_reason);
      break;
  }
}

/**
 * Print ESP32 system information
 */
void printSystemInfo() {
  DEBUG_PRINTLN("\n=== ESP32 Weather Station ===");
  DEBUG_PRINTF("[Boot] Boot count: %u\n", bootCount);
  printWakeupReason();
  DEBUG_PRINTF("[System] Free Heap: %u bytes\n", ESP.getFreeHeap());
  DEBUG_PRINTF("[System] Free PSRAM: %u bytes\n", ESP.getFreePsram());
  DEBUG_PRINTF("[System] Chip ID: 0x%llX\n", ESP.getEfuseMac());
  DEBUG_PRINTF("[System] SDK Version: %s\n", ESP.getSdkVersion());
  DEBUG_PRINTLN("");
}

/**
 * Setup function - called once on boot
 */
void setup() {
  // Initialize serial for debugging
  Serial.begin(SERIAL_BAUD);
  delay(500);  // Wait for serial to stabilize
  
  // Increment boot counter
  bootCount++;
  
  // Print system info
  printSystemInfo();
  
  // Initialize sensor
  if (!sensor.begin()) {
    DEBUG_PRINTLN("[ERROR] Failed to initialize sensor! Entering deep sleep...");
    delay(1000);
    esp_deep_sleep_start();
  }
  
  // Check sensor health
  if (!sensor.isHealthy()) {
    DEBUG_PRINTLN("[ERROR] Sensor not responding! Entering deep sleep...");
    delay(1000);
    esp_deep_sleep_start();
  }
  
  DEBUG_PRINTLN("[Main] Sensor initialized successfully!");
}

/**
 * Main loop - executed once per wake-up
 */
void loop() {
  DEBUG_PRINTLN("[Main] === Starting measurement cycle ===");
  
  // Read sensor data
  SensorReadings readings = sensor.readSensor();
  
  if (!readings.valid) {
    DEBUG_PRINTF("[ERROR] Sensor read failed: %s\n", readings.error_message);
    DEBUG_PRINTLN("[Main] Entering deep sleep anyway...");
    delay(500);
    
    // Configure wake-up timer for next cycle
    esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
    DEBUG_PRINTF("[Sleep] Sleeping for %llu seconds\n", SLEEP_DURATION_US / 1000000ULL);
    
    esp_deep_sleep_start();
  }
  
  // Display readings
  DEBUG_PRINTLN("\n[Main] ===== Current Readings =====");
  DEBUG_PRINTF("[Main] Temperature: %.2f°C\n", readings.temperature);
  DEBUG_PRINTF("[Main] Humidity: %.2f%%\n", readings.humidity);
  DEBUG_PRINTF("[Main] Pressure: %.2f hPa\n", readings.pressure);
  DEBUG_PRINTLN("[Main] ================================\n");
  
  // Connect to WiFi
  DEBUG_PRINTLN("[Main] Connecting to WiFi...");
  if (!mqtt_manager.connectWiFi(WIFI_SSID, WIFI_PASSWORD, WIFI_TIMEOUT_MS)) {
    DEBUG_PRINTLN("[ERROR] WiFi connection failed! Going to sleep without publishing.");
    delay(500);
    
    // Configure wake-up timer for next cycle
    esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
    DEBUG_PRINTF("[Sleep] Sleeping for %llu seconds\n", SLEEP_DURATION_US / 1000000ULL);
    
    esp_deep_sleep_start();
  }
  
  // Connect to MQTT broker
  DEBUG_PRINTLN("[Main] Connecting to MQTT broker...");
  if (!mqtt_manager.connectMQTT(MQTT_BROKER, MQTT_PORT, MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD)) {
    DEBUG_PRINTLN("[ERROR] MQTT connection failed! Published data may not reach broker.");
  }
  
  // Publish sensor data
  if (mqtt_manager.isConnected()) {
    if (!mqtt_manager.publishSensorData(readings.temperature, readings.humidity, readings.pressure)) {
      DEBUG_PRINTLN("[ERROR] Failed to publish some sensor data!");
    }
  } else {
    DEBUG_PRINTLN("[ERROR] MQTT connection lost before publishing!");
  }
  
  // Disconnect to save power
  DEBUG_PRINTLN("[Main] Disconnecting from network...");
  mqtt_manager.disconnect();
  delay(100);
  
  // Print heap memory stats before sleep
  DEBUG_PRINTF("[System] Free Heap before sleep: %u bytes\n", ESP.getFreeHeap());
  DEBUG_PRINTF("[System] Memory used: %u bytes\n", 320000 - ESP.getFreeHeap());
  
  // Configure wake-up timer for next cycle
  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
  DEBUG_PRINTF("[Sleep] Configured sleep timer for %llu seconds (15 minutes)\n", SLEEP_DURATION_US / 1000000ULL);
  DEBUG_PRINTLN("[Main] Entering deep sleep...\n");
  
  // Final flush before sleep
  delay(500);
  
  // Enter deep sleep - this will pause the device until timer wakes it
  // Current draw in deep sleep: ~10-50 µA (very low power)
  esp_deep_sleep_start();
  
  // Note: Code after esp_deep_sleep_start() will not execute
  // The device will wake up and restart from setup()
}
