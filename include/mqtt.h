#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>
#include <WiFiClient.h>

class MQTTManager {
private:
  WiFiClient espClient;
  PubSubClient client;
  bool connected;
  
  static const int RECONNECT_ATTEMPTS = 3;
  static const int RECONNECT_DELAY_MS = 1000;
  
public:
  MQTTManager();
  
  /**
   * Connect to WiFi network
   * @param ssid WiFi network name
   * @param password WiFi password
   * @param timeout_ms Maximum time to wait for connection
   * @return true if connected, false otherwise
   */
  bool connectWiFi(const char* ssid, const char* password, unsigned long timeout_ms);
  
  /**
   * Connect to MQTT broker
   * @param broker_address IP or hostname of MQTT broker
   * @param port MQTT port (default 1883)
   * @param client_id MQTT client ID
   * @param username MQTT username (optional)
   * @param password MQTT password (optional)
   * @return true if connected, false otherwise
   */
  bool connectMQTT(const char* broker_address, uint16_t port, const char* client_id,
                   const char* username = "", const char* password = "");
  
  /**
   * Check if connected to MQTT broker
   * @return true if connected
   */
  bool isConnected();
  
  /**
   * Publish sensor data to MQTT topics
   * @param temperature Temperature value
   * @param humidity Humidity value
   * @param pressure Pressure value
   * @return true if all messages published successfully
   */
  bool publishSensorData(float temperature, float humidity, float pressure);
  
  /**
   * Check WiFi connection status
   * @return true if connected to WiFi
   */
  bool isWiFiConnected();
  
  /**
   * Disconnect from MQTT and WiFi
   */
  void disconnect();
  
  /**
   * Get WiFi signal strength
   * @return RSSI value (signal strength in dBm)
   */
  int32_t getWiFiRSSI();
  
  /**
   * Get WiFi MAC address
   * @return MAC address as string
   */
  String getWiFiMACAddress();
};

#endif
