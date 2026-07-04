#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "mqtt.h"

MQTTManager::MQTTManager() : client(espClient), connected(false) {
  client.setServer(MQTT_BROKER, MQTT_PORT);
}

bool MQTTManager::connectWiFi(const char* ssid, const char* password, unsigned long timeout_ms) {
  DEBUG_PRINTF("[WiFi] Connecting to %s...\n", ssid);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  unsigned long start_time = millis();
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    DEBUG_PRINT(".");
    
    if (millis() - start_time > timeout_ms) {
      DEBUG_PRINTLN("\n[WiFi] Connection timeout!");
      return false;
    }
  }
  
  DEBUG_PRINTLN("\n[WiFi] Connected!");
  DEBUG_PRINTF("[WiFi] IP Address: %s\n", WiFi.localIP().toString().c_str());
  DEBUG_PRINTF("[WiFi] RSSI: %d dBm\n", WiFi.RSSI());
  DEBUG_PRINTF("[WiFi] MAC: %s\n", WiFi.macAddress().c_str());
  
  return true;
}

bool MQTTManager::connectMQTT(const char* broker_address, uint16_t port, const char* client_id,
                              const char* username, const char* password) {
  DEBUG_PRINTF("[MQTT] Connecting to %s:%d...\n", broker_address, port);
  
  client.setServer(broker_address, port);
  
  // Try to connect with authentication if provided
  bool mqtt_connected = false;
  
  if (strlen(username) > 0 && strlen(password) > 0) {
    DEBUG_PRINTLN("[MQTT] Using authentication");
    mqtt_connected = client.connect(client_id, username, password);
  } else {
    DEBUG_PRINTLN("[MQTT] No authentication");
    mqtt_connected = client.connect(client_id);
  }
  
  if (mqtt_connected) {
    connected = true;
    DEBUG_PRINTLN("[MQTT] Connected successfully!");
    
    // Publish a status message
    String status_msg = String("Weather Station ") + client_id + " online";
    client.publish(MQTT_TOPIC_STATUS, status_msg.c_str());
    
    return true;
  } else {
    DEBUG_PRINTF("[MQTT] Connection failed! Error code: %d\n", client.state());
    connected = false;
    return false;
  }
}

bool MQTTManager::isConnected() {
  return client.connected();
}

bool MQTTManager::isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}

bool MQTTManager::publishSensorData(float temperature, float humidity, float pressure) {
  if (!client.connected()) {
    DEBUG_PRINTLN("[MQTT] Not connected! Cannot publish data.");
    return false;
  }
  
  DEBUG_PRINTLN("[MQTT] Publishing sensor data...");
  
  // Prepare JSON payload with all data
  char payload_temp[32];
  char payload_humidity[32];
  char payload_pressure[32];
  
  // Format: {"value": X.XX, "unit": "C", "timestamp": XXXX}
  snprintf(payload_temp, sizeof(payload_temp), "%.2f", temperature);
  snprintf(payload_humidity, sizeof(payload_humidity), "%.2f", humidity);
  snprintf(payload_pressure, sizeof(payload_pressure), "%.2f", pressure);
  
  bool success = true;
  
  // Publish temperature
  if (!client.publish(MQTT_TOPIC_TEMPERATURE, payload_temp)) {
    DEBUG_PRINTF("[MQTT] Failed to publish temperature: %s\n", payload_temp);
    success = false;
  } else {
    DEBUG_PRINTF("[MQTT] Temperature published: %s°C\n", payload_temp);
  }
  
  // Publish humidity
  if (!client.publish(MQTT_TOPIC_HUMIDITY, payload_humidity)) {
    DEBUG_PRINTF("[MQTT] Failed to publish humidity: %s\n", payload_humidity);
    success = false;
  } else {
    DEBUG_PRINTF("[MQTT] Humidity published: %s%%\n", payload_humidity);
  }
  
  // Publish pressure
  if (!client.publish(MQTT_TOPIC_PRESSURE, payload_pressure)) {
    DEBUG_PRINTF("[MQTT] Failed to publish pressure: %s\n", payload_pressure);
    success = false;
  } else {
    DEBUG_PRINTF("[MQTT] Pressure published: %s hPa\n", payload_pressure);
  }
  
  return success;
}

void MQTTManager::disconnect() {
  DEBUG_PRINTLN("[MQTT] Disconnecting...");
  client.disconnect();
  WiFi.disconnect(true);  // Disconnect and turn off WiFi radio
  connected = false;
}

int32_t MQTTManager::getWiFiRSSI() {
  return WiFi.RSSI();
}

String MQTTManager::getWiFiMACAddress() {
  return WiFi.macAddress();
}
