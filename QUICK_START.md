# ⚡ Quick Reference Card

## Before You Start (30 seconds)
1. Find your MQTT broker IP address
2. Know your WiFi network name and password

## Three Commands to Get Started

```bash
# 1. CONFIGURE - Edit with your WiFi & MQTT details
nano include/config.h

# 2. BUILD & UPLOAD - Connect ESP32 via USB first!
pio run --target upload

# 3. MONITOR - Watch sensor readings in real-time
pio device monitor --baud 115200
```

---

## Must-Edit Configuration

**File:** `include/config.h`

```cpp
// Lines 8-9: Your WiFi
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// Lines 14-15: Your MQTT Broker
#define MQTT_BROKER "192.168.1.100"  // Change to your broker IP
#define MQTT_USER ""                  // Leave empty or add username
#define MQTT_PASSWORD ""              // Leave empty or add password
```

**That's it!** Everything else has sensible defaults.

---

## Hardware Connections (4 wires)

```
BME280          →  ESP32
─────────────────────────
VCC (red)       →  3.3V
GND (black)     →  GND
SDA (green)     →  GPIO 21
SCL (yellow)    →  GPIO 22
```

---

## Expected Behavior

✅ **Boots and reads sensor** (2 seconds)
✅ **Connects WiFi** (up to 20 seconds)
✅ **Publishes to MQTT** (1-2 seconds)
✅ **Sleeps for 15 minutes** (~50 µA - barely any power)
✅ **Repeats** every 15 minutes forever

---

## Verify It Works

### 1. Check Serial Monitor
```bash
pio device monitor --baud 115200
```
Look for: `[Sensor] Temperature: XX.XXC`

### 2. Check MQTT Publish
```bash
mosquitto_sub -h 192.168.1.100 -t "weather/#"
```
Look for: `22.45` `45.23` `1013.25`

---

## Common Changes

### Sleep 30 Minutes Instead of 15
```cpp
// In config.h, line 41:
#define SLEEP_DURATION_US (30 * 60 * 1000000ULL)
```

### Reduce Power Consumption
```cpp
// In config.h:
#define SENSOR_SAMPLES 2        // 5 → 2
#define WIFI_TIMEOUT_MS 10000   // 20000 → 10000
```

### Add Sensor Calibration
```cpp
// In config.h (if readings seem off):
#define TEMP_OFFSET -2.0        // If reads 2°C too high
#define HUMIDITY_OFFSET -5.0    // If reads 5% too high
```

---

## Emergency Commands

```bash
# Clean build (if stuck)
pio run --target clean && pio run

# Full rebuild
rm -rf .pio && pio run --target upload

# Check compiler errors
pio run -v | head -100

# Monitor with timestamps
pio device monitor --baud 115200 --filter=time
```

---

## MQTT Topics Published

Every 15 minutes:
```
weather/temperature  →  "22.45"
weather/humidity     →  "45.23"
weather/pressure     →  "1013.25"
weather/status       →  "Weather Station online"
```

---

## I2C Troubleshooting

If BME280 not detected:

1. Try this first (wrong address):
   ```cpp
   #define BME280_I2C_ADDRESS 0x76  // Change from 0x77
   ```

2. Check connections - verify all 4 wires
3. Add pull-ups (10kΩ resistor from SDA to 3.3V and SCL to 3.3V)

---

## Battery Life

- 3000mAh LiPo battery
- Measuring every 15 minutes
- **Estimated:** 100+ days per charge ⚡

---

## Debug Output Locations

```
Main logic           → src/main.cpp (lines 70-115)
Sensor reading       → src/sensor.cpp (lines 38-65)
MQTT publishing      → src/mqtt.cpp (lines 56-95)
Configuration        → include/config.h (edit here!)
```

---

## Full Documentation

- 📖 **[README.md](README.md)** - Everything explained
- 🔌 **[HARDWARE_GUIDE.md](HARDWARE_GUIDE.md)** - Detailed wiring diagrams
- 🐛 **[DEBUGGING_GUIDE.md](DEBUGGING_GUIDE.md)** - Troubleshooting tips
- ✨ **[IMPLEMENTATION_COMPLETE.md](IMPLEMENTATION_COMPLETE.md)** - Full feature list

---

## Support

**Serial Monitor** (most helpful):
```bash
pio device monitor --baud 115200
```

**Check hardware:**
See [HARDWARE_GUIDE.md](HARDWARE_GUIDE.md) section "Verification & Testing"

**Check software:**
See [DEBUGGING_GUIDE.md](DEBUGGING_GUIDE.md) section "Troubleshooting"

---

## Quick Checklist Before Deployment

- [ ] WiFi SSID & password in config.h
- [ ] MQTT broker IP in config.h
- [ ] BME280 soldered/connected to GPIO 21, 22
- [ ] Build successful: `pio run`
- [ ] Upload successful: `pio run --target upload`
- [ ] Serial output shows sensor readings
- [ ] MQTT topics receiving data
- [ ] Device goes to sleep after ~8 seconds

---

**You're ready to go! 🚀**

Questions? Check the main README.md or HARDWARE_GUIDE.md

*Enjoy your weather station!* 🌤️
