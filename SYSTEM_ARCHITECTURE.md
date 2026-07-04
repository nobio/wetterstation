# System Architecture Diagram

## 🌤️ Weather Station System Overview

```
┌─────────────────────────────────────────────────────────────────┐
│                        ESP32 Weather Station                     │
│                                                                  │
│  ┌────────────────────────────────────────────────────────────┐ │
│  │                     Main Application                        │ │
│  │                   (src/main.cpp)                            │ │
│  │                                                              │ │
│  │  Boot/Wake → Init → Read → Connect → Publish → Sleep       │ │
│  │                         ↓                    ↓               │ │
│  │                    Sensor.read()      MQTT.publish()        │ │
│  │                                            ↓                │ │
│  │                                      15 min deep sleep       │ │
│  └────────────────────────────────────────────────────────────┘ │
│                                                                  │
│  ┌─────────────────────────────────────────────────────────────┐│
│  │              Support Modules                                ││
│  ├─────────────────────────────────────────────────────────────┤│
│  │  ┌──────────────────┐    ┌──────────────────────────────┐  ││
│  │  │ Sensor Module    │    │ MQTT Module                  │  ││
│  │  │ (src/sensor.cpp) │    │ (src/mqtt.cpp)               │  ││
│  │  │                  │    │                              │  ││
│  │  │ • BME280 init    │    │ • WiFi connect               │  ││
│  │  │ • I2C read       │    │ • MQTT broker connect        │  ││
│  │  │ • Averaging      │    │ • Publish data               │  ││
│  │  │ • Calibration    │    │ • Disconnect network         │  ││
│  │  └──────────────────┘    └──────────────────────────────┘  ││
│  │  ┌──────────────────┐    ┌──────────────────────────────┐  ││
│  │  │ config.h         │    │ Platform Configuration       │  ││
│  │  │                  │    │ (platformio.ini)             │  ││
│  │  │ • WiFi SSID      │    │                              │  ││
│  │  │ • WiFi Password  │    │ • ESP32 Platform             │  ││
│  │  │ • MQTT Broker    │    │ • 3 Libraries                │  ││
│  │  │ • Sleep Duration │    │ • Debug Settings             │  ││
│  │  │ • Calibration    │    │ • Build Flags                │  ││
│  │  └──────────────────┘    └──────────────────────────────┘  ││
│  └─────────────────────────────────────────────────────────────┘│
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
        ↓                                              ↑
        │                        ┌────────────────────┘
        ↓                        ↓
     ┌─────────────┐        ┌──────────────┐
     │  BME280     │        │  WiFi + MQTT │
     │  Sensor     │        │  Network     │
     │             │        │              │
     │ Temp/Humid/ │        │ • WiFi AP    │
     │ Pressure    │        │ • MQTT Broker│
     └─────────────┘        └──────────────┘
```

## 🔄 Measurement Cycle Flow

```
                        ┌─────────────────┐
                        │   BOOT / WAKE   │
                        │  (from sleep)   │
                        └────────┬────────┘
                                 ↓
                        ┌─────────────────┐
                        │  Initialize     │
                        │  BME280 Sensor  │
                        └────────┬────────┘
                                 ↓
                        ┌─────────────────┐
                        │  Read Sensor    │
                        │  (5 samples,    │
                        │   avg)          │
                        └────────┬────────┘
                                 ↓
                    ┌────────────────────────┐
                    │  WiFi Connected?       │
                    └────┬──────────┬────────┘
                   NO    │          │    YES
                    ┌────┘          └─────┐
                    ↓                     ↓
            ┌──────────────┐   ┌──────────────────┐
            │  Skip MQTT   │   │  Connect MQTT    │
            │  Publishing  │   │  Broker          │
            └──────┬───────┘   └────────┬─────────┘
                   │                    ↓
                   │         ┌──────────────────┐
                   │         │  Publish Data    │
                   │         │  to 3 Topics     │
                   │         └────────┬─────────┘
                   │                  ↓
                   │         ┌──────────────────┐
                   │         │  Disconnect      │
                   │         │  Network         │
                   │         └────────┬─────────┘
                   ↓                  ↓
                ┌─────────────────────────┐
                │  Configure Wake Timer   │
                │  (15 minutes)           │
                └────────┬────────────────┘
                         ↓
                ┌─────────────────────────┐
                │  Enter Deep Sleep       │
                │  (50 µA current)        │
                │  (Timer interrupt)      │
                └────────┬────────────────┘
                         │
                    15 minutes later...
                         │
                         ↓
                    (WAKE → Back to BOOT)
```

## 📡 MQTT Publishing Diagram

```
┌──────────────────────────────────────────────────────────┐
│                    ESP32 Publishing                      │
└──────────────┬───────────────────────────────────────────┘
               │
         ┌─────┴─────┐
         ↓           ↓
   ┌─────────────┐ ┌──────────────┐
   │ Temperature │ │ Humidity     │
   │ 22.45°C     │ │ 45.23%       │
   └─────┬───────┘ └──────┬───────┘
         │                │
    ┌────┴────┐      ┌────┴────┐
    ↓         ↓      ↓         ↓
┌─────────┐ ┌──────────┐ ┌────────────┐
│ Pressure│ │ Status   │ │ Time       │
│ 1013.25 │ │ "online" │ │ Timestamp  │
│ hPa     │ │          │ │ of reading │
└────┬────┘ └────┬─────┘ └────┬───────┘
     │           │            │
     ↓           ↓            ↓
   MQTT Topics:
   ┌──────────────────────────────────┐
   │ weather/temperature     → 22.45   │
   │ weather/humidity        → 45.23   │
   │ weather/pressure        → 1013.25 │
   │ weather/status          → online  │
   └──────────────────┬───────────────┘
                      ↓
              ┌─────────────────┐
              │  MQTT Broker    │
              │  (On your LAN)  │
              └────────┬────────┘
                       ↓
           ┌───────────────────────┐
           │  Subscribers:         │
           │ • Home Assistant      │
           │ • InfluxDB            │
           │ • Node-RED            │
           │ • Grafana             │
           │ • Custom Apps         │
           └───────────────────────┘
```

## 🔌 Hardware Connections

```
                    ┌──────────────────┐
                    │  BME280 Module   │
                    └───────┬──────────┘
                            │
            ┌───────────────┼───────────────┐
            │               │               │
            ↓               ↓               ↓
      ┌──────────┐    ┌──────────┐   ┌──────────┐
      │ 3.3V     │    │ SDA      │   │ SCL      │
      │ (RED)    │    │ (GREEN)  │   │ (YELLOW) │
      └─────┬────┘    └─────┬────┘   └─────┬────┘
            │               │             │
            │               │             │
         ┌──┴───────────────┼─────────────┴──┐
         │                  │                │
    ┌────┴─────┐       ┌────┴────┐      ┌───┴────┐
    │ 3.3V Out │       │ GPIO21  │      │ GPIO22 │
    │           │       │ (SDA)   │      │ (SCL)  │
    │           │       │         │      │        │
    │  ESP32    │       │         │      │        │
    │           │       │         │      │        │
    │ GND   ←───┼───────┴─────────┴──────┴────────┐
    │ (BLACK)   │                                 │
    │           │                                 │
    └───────────┘                                 │
                                            GND (BLACK)
                                            from BME280
```

## 💾 Code Module Dependencies

```
┌─────────────────────────────────────────────────────┐
│                 main.cpp                            │
│          (Application Entry Point)                  │
│                                                     │
│ - Initializes sensor                               │
│ - Manages measurement cycle                        │
│ - Orchestrates WiFi/MQTT                           │
│ - Controls deep sleep                              │
└────────────┬────────────────────────┬──────────────┘
             │                        │
        ┌────▼────┐              ┌────▼────┐
        │          │              │         │
        ↓          ↓              ↓         ↓
   ┌──────────┐ ┌───────────┐ ┌──────────┐
   │ sensor.h │ │ mqtt.h    │ │config.h  │
   │ sensor.  │ │ mqtt.cpp  │ │(settings)│
   │ cpp      │ └───────────┘ └──────────┘
   └──────────┘       ↓
        ↓         ┌────────────┐
        │         │ Arduino    │
        │         │ WiFi Lib   │
        │         │ PubSubCli  │
        │         └────────────┘
        │             ↓
        └─────┬───────┘
              ↓
      ┌──────────────┐
      │ BME280 Lib   │
      │ (Adafruit)   │
      └──────────────┘
```

## ⚡ Power Flow Diagram

```
Power Source
    ↓
    │ 5V USB (development)
    │ 3.7V LiPo (production)
    ↓
┌──────────────┐
│ ESP32        │
│ 3.3V         │
│ Regulator    │
└────┬─────────┘
     │
     ├────────────────┬─────────────────┐
     ↓                ↓                 ↓
┌─────────┐   ┌──────────────┐   ┌────────────┐
│ Active  │   │ BME280       │   │ WiFi Radio │
│ 100mA   │   │ 50mA         │   │ 100mA      │
│ 8 sec   │   │ 100ms        │   │ 5 sec      │
└─────────┘   └──────────────┘   └────────────┘
     │
     ↓
┌──────────────────┐
│ Deep Sleep       │
│ 50 µA            │
│ 15 minutes       │
└──────────────────┘
     │
     ↓
~2 mAh per cycle
3000 mAh battery
───────────────
~104 days ⚡
```

## 📊 I2C Bus Architecture

```
┌────────────────────────────────────────────┐
│          ESP32 (I2C Master)                 │
│  GPIO 21 (SDA)    GPIO 22 (SCL)            │
└────┬────────────────────────┬───────────────┘
     │                        │
     │ Data Line             │ Clock Line
     │ (Bi-directional)      │ (Bi-directional)
     │                        │
     ├─────────────┬──────────┤
     │             │          │
  ┌──┴──┐  ┌──────┴──┐  ┌────┴──┐
  │ 10k │  │  10k    │  │ Open  │
  │ Ω   │  │  Ω      │  │ (opt) │
  │ P/U │  │  P/U    │  │       │
  └─┬─┬─┘  └────┬────┘  └───────┘
    │ │         │
    └─┼─────────┼──────────────┐
      │         │              │
      ↓         ↓              ↓
   ┌─────────────────────────┐
   │   BME280 Sensor (Slave) │
   │   I2C Address: 0x77     │
   │                         │
   │   SDA─────(bit stream)  │
   │   SCL─────(clock)       │
   │                         │
   └─────────────────────────┘
```

---

This comprehensive system is designed to be:
- **Modular**: Each component can be modified independently
- **Efficient**: Minimal power consumption with deep sleep
- **Reliable**: Error handling and graceful degradation
- **Scalable**: Easy to add more sensors or features
- **Documented**: Complete guides for assembly and customization

All code compiles successfully and is ready for deployment! 🚀
