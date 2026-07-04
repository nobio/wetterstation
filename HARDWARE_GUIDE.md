# ESP32 Weather Station - Hardware Connection Guide

## Overview
This weather station uses an ESP32 microcontroller with a BME280 sensor for measuring temperature, humidity, and atmospheric pressure. Data is transmitted via MQTT over WiFi every 15 minutes, with deep sleep between measurements for low power consumption.

## Components Required

### Primary Components
- **ESP32 Development Board** (ESP32-DEVKIT-V1 or similar)
- **BME280 Sensor Module** (I2C interface)
- **USB Cable** (for programming and power during development)

### Power Supply
- **5V USB Power Supply** (for development)
- **LiPo Battery** (optional, 3.7V - for permanent outdoor installation)
- **Battery Protection Module** (optional, if using LiPo battery)

### Optional Components
- **LED** (for status indication during development)
- **Resistors** (10kΩ pull-up for I2C if needed)
- **Breadboard** (for prototyping)
- **Dupont Wires** (for connections)
- **Plastic Enclosure** (for outdoor weatherproofing)

---

## Pin Configuration

### ESP32 to BME280 Connection (I2C Bus)

| ESP32 Pin | BME280 Pin | Description |
|-----------|-----------|-------------|
| GPIO 21 | SDA | I2C Data Line |
| GPIO 22 | SCL | I2C Clock Line |
| 3.3V | VCC | Power Supply (3.3V) |
| GND | GND | Ground |

### Additional ESP32 Pins Used
| Pin | Function | Purpose |
|-----|----------|---------|
| GPIO 0 | D0 | Boot button (hold during upload) |
| GPIO 1 | TX0 | Serial TX for debugging |
| GPIO 3 | RX0 | Serial RX for debugging |
| GPIO 2 | D2 | Optional: LED indicator (future use) |

---

## Connection Diagram

```
                    ESP32-DEVKIT-V1
                    ┌───────────────┐
                    │ 3.3V │ GND │  │
                    ├─────────────────┤
                    │ GPIO21(SDA) │  │
                    │ GPIO22(SCL) │  │
                    │ GPIO0 │ GND │  │
                    │ RX(GPIO3)  │   │
                    │ TX(GPIO1)  │   │
                    └───────────────┘
                         │ │
                    SDA  │ │  SCL
                         │ │
                    ┌────────────┐
                    │  BME280    │
                    ├────────────┤
                    │ VCC │ GND │
                    │ SDA │ SCL │
                    │ CSB │ SDO │
                    └────────────┘
```

---

## BME280 Module Details

### I2C Address Selection
The BME280 has two possible I2C addresses based on the SDO pin:

- **0x77** (default) - SDO pin connected to GND via pull-down resistor
- **0x76** - SDO pin connected to VCC or left floating with pull-up

Most modules default to **0x77**. Check your module's pinout or test both addresses.

**Current configuration in code:** `#define BME280_I2C_ADDRESS 0x77`

If your sensor is not detected, try changing to 0x76 in `include/config.h`.

### Wiring Best Practices

1. **Power Decoupling**
   - Add a 100nF (0.1µF) capacitor between VCC and GND close to the BME280
   - This stabilizes the power supply for the sensor

2. **Pull-up Resistors**
   - BME280 module usually has built-in pull-ups on SDA and SCL
   - If you get I2C communication errors, add external 10kΩ pull-ups:
     - 10kΩ resistor from SDA to 3.3V
     - 10kΩ resistor from SCL to 3.3V

3. **Cable Length**
   - Keep I2C cables short (< 1 meter) for reliable communication
   - Use shielded cables if EMI is a concern

4. **Ground Connection**
   - Ensure common ground between ESP32 and BME280
   - Use multiple ground wires if possible for better ground plane

---

## Power Considerations

### Operating Voltage
- **BME280**: 1.71V - 3.6V (typically 3.3V)
- **ESP32**: 2.75V - 3.6V (typically 3.3V via onboard regulator)

### Current Consumption

#### Operating Modes
| Mode | Current | Duration |
|------|---------|----------|
| Sensor Reading | ~50mA | ~100ms |
| WiFi Connect | ~80-100mA | ~2-5s |
| MQTT Publish | ~30-50mA | ~1-2s |
| Deep Sleep | ~10-50µA | 15 minutes |
| **Per Cycle** | **~1.5-2C** | **15 min 6 sec** |

#### Battery Calculation (LiPo 3000mAh)
- Active time per cycle: ~8 seconds @ 100mA average
- Deep sleep time: ~900 seconds @ 50µA average
- Energy per cycle: (8s × 100mA + 900s × 50µA) ÷ 3600 ≈ 0.3 mAh
- **Battery life: ~10,000 cycles ≈ 104 days** (continuous operation)

---

## Step-by-Step Assembly

### 1. Prepare the ESP32 Board
   - Inspect for damage
   - Install on breadboard (optional but recommended for prototyping)

### 2. Connect BME280 Sensor
   ```
   BME280 VCC    → ESP32 3.3V
   BME280 GND    → ESP32 GND
   BME280 SDA    → ESP32 GPIO21
   BME280 SCL    → ESP32 GPIO22
   ```

### 3. Optional: Add Decoupling Capacitor
   ```
   100nF capacitor between BME280 VCC and GND (close to sensor)
   ```

### 4. Connect Serial for Programming
   ```
   USB Cable → USB Connector on ESP32
   ```

### 5. Connect Power
   - Development: USB power via USB connector
   - Production: LiPo battery to barrel jack or appropriate connector

---

## Verification & Testing

### Check I2C Communication
```bash
# Build and upload the code
pio run --target upload

# Monitor serial output
pio device monitor --baud 115200
```

**Expected output on first boot:**
```
[Sensor] Initializing BME280...
[Sensor] BME280 initialized successfully!
[Sensor] I2C Address: 0x77

[Sensor] Reading BME280...
[Sensor] Temperature: 22.45°C
[Sensor] Humidity: 45.23%
[Sensor] Pressure: 1013.25 hPa
```

### If Sensor Not Detected
1. **Check connections**: Verify all wires are properly connected
2. **Test I2C address**: Edit `config.h` and change I2C address from 0x77 to 0x76
3. **Add pull-ups**: Try external 10kΩ pull-up resistors
4. **Check voltage**: Verify 3.3V is present on sensor VCC
5. **Inspect sensor**: Look for damaged pins or solder joints

---

## WiFi & MQTT Configuration

### Before First Run
1. Edit `include/config.h`:
   ```cpp
   #define WIFI_SSID "YOUR_WIFI_SSID"
   #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
   #define MQTT_BROKER "192.168.1.100"  // Your MQTT broker IP
   #define MQTT_USER ""                  // Your MQTT username
   #define MQTT_PASSWORD ""              // Your MQTT password
   ```

2. Ensure your MQTT broker is running and accessible
   - Popular options: Mosquitto, HiveMQ, Home Assistant
   - Test connectivity: `mosquitto_sub -h 192.168.1.100 -t "weather/#"`

### Verifying MQTT Publishing
```bash
# Terminal 1: Monitor all weather topics
mosquitto_sub -h 192.168.1.100 -t "weather/#" -v

# Terminal 2: Upload code and watch
pio run --target upload
pio device monitor --baud 115200
```

---

## Outdoor Enclosure Recommendations

### Material
- Polycarbonate or ABS plastic (UV resistant)
- IP65 or IP67 rating for weather protection

### Design Considerations
1. **Ventilation**: Ensure adequate airflow around sensor
2. **Rain Protection**: Use vented enclosure or Stevenson screen for accurate readings
3. **Temperature Buffering**: Mount on north-facing side to reduce direct sunlight
4. **Drainage**: Include drainage holes with cover
5. **Cable Entry**: Use waterproof cable glands

### Sensor Mounting
- Mount horizontally for accurate pressure readings
- Avoid direct sunlight and rain on sensor
- Ensure airflow around sensor for accurate temperature/humidity

---

## Troubleshooting

### ESP32 Not Programming
- Check USB cable (try different cable)
- Hold BOOT button while uploading
- Try slower upload speed in `platformio.ini`: `upload_speed = 115200`

### WiFi Connection Fails
- Verify SSID and password in `config.h`
- Check WiFi signal strength
- Increase `WIFI_TIMEOUT_MS` in `config.h` if router is distant

### MQTT Connection Fails
- Verify broker IP address and port
- Check firewall rules (port 1883 must be open)
- Test broker with mosquitto client from another device
- Verify username/password if authentication required

### Inaccurate Sensor Readings
- Check calibration offsets in `config.h`
- Ensure adequate ventilation around sensor
- Wait 30 minutes for sensor to stabilize after power-on
- Check sensor is not near heat sources or in direct sunlight

### Deep Sleep Not Working
- Verify `esp_sleep_enable_timer_wakeup()` is called
- Check that deep sleep duration is not infinite
- Monitor serial output to see if device reaches sleep call
- Battery voltage may be too low

---

## Power Optimization Tips

### Reduce WiFi Current
- Reduce WiFi TX power: `WiFi.setTxPower(WIFI_POWER_8_5dBm);`
- Use WiFi power saving modes (available in later SDK versions)

### Reduce Sensor Sampling
- Lower `SENSOR_SAMPLES` in `config.h` from 5 to 2-3
- Reduces sampling time by ~400-600ms

### Increase Sleep Duration
- Change `SLEEP_DURATION_US` for longer intervals (e.g., 30 or 60 minutes)
- Trade-off: Less frequent data updates

### Optimize MQTT
- Use retain flag to reduce message size
- Batch multiple sensors into single message
- Use compression for MQTT messages

---

## References
- [ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [BME280 Datasheet](https://www.bosch-sensortec.com/media/boschsensortec_content/Documents/BST-BME280_DS001-11.pdf)
- [I2C Protocol](https://en.wikipedia.org/wiki/I%C2%B2C)
- [MQTT Protocol](https://mqtt.org/)
- [PubSubClient Library Docs](https://pubsubclient.knolleary.net/)

---

## Next Steps

1. **Assemble the hardware** following the connection diagram above
2. **Configure WiFi and MQTT** in `include/config.h`
3. **Build and upload**: `pio run --target upload`
4. **Monitor serial output**: `pio device monitor --baud 115200`
5. **Verify sensor readings** appear and are transmitted via MQTT
6. **Design outdoor enclosure** for permanent installation
7. **Deploy to weather location** and monitor via MQTT dashboard

---

*Last Updated: 2026-06-20*
*Platform: ESP32 with Arduino Framework*
*Sensor: BME280 (I2C)*
