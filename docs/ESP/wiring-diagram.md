# Soil Nutrient Tester - ESP32/ESP8266 Wiring Diagram

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **Version**: 1.0.0

## Overview

This document provides the wiring diagram and connections for the Soil Nutrient Tester using ESP32 or ESP8266 with WiFi connectivity and web interface.

## Components Required

| Component | Quantity | Description |
|-----------|----------|-------------|
| ESP32 DevKit or ESP8266 | 1 | Main microcontroller with WiFi |
| Soil pH Sensor | 1 | Analog pH probe with circuit |
| Soil Moisture Sensor | 1 | Capacitive or resistive type |
| NPK Sensor | 1 | Analog NPK sensor |
| LCD Display 16x2 | 1 | With I2C interface |
| Breadboard | 1 | For prototyping |
| Jumper Wires | 20+ | Male-to-male and male-to-female |
| 5V Power Supply | 1 | USB or external |

## Pin Connections

### ESP32 Pin Diagram

```
                    ESP32 DevKit
                        _____
               3V3 ---|     |--- VIN
               GND ---|     |--- GND
               NC  ---|     |--- GND
               NC  ---|     |---
               NC  ---|     |---
               NC  ---|     |---
               NC  ---|     |--- EN
               NC  ---|     |--- VP (36)
               NC  ---|     |--- VN (39)
         GPIO 0 ---|     |--- 34
         GPIO 1 ---|     |--- 35
   GPIO 2 (LED) ---|     |--- 32
   GPIO 3 ---|     |--- 33
         GPIO 4 ---|     |--- 25
         GPIO 5 ---|     |--- 26
         GPIO 6 ---|     |--- 27
         GPIO 7 ---|     |--- 14
         GPIO 8 ---|     |--- 12
         GPIO 9 ---|     |--- 13
        GPIO 10 ---|     |--- 5V
        GPIO 11 ---|     |--- GND
                        -----
```

### ESP8266 Pin Diagram (NodeMCU)

```
                    NodeMCU ESP8266
                        _____
               3V3 ---|     |--- VIN (5V)
               GND ---|     |--- GND
               EN  ---|     |--- RST
               3.3V ---|     |---
               GPIO 0 ---|     |--- ADC (A0)
               GPIO 1 ---|     |--- GPIO 16
               GPIO 2 ---|     |--- GPIO 14 (D5)
               GPIO 3 ---|     |--- GPIO 12 (D6)
               GPIO 4 ---|     |--- GPIO 13 (D7)
               GPIO 5 ---|     |--- GPIO 15 (D8)
               GND  ---|     |--- GPIO 3 (D9/RX)
               GND  ---|     |--- GPIO 1 (D10/TX)
                        -----
```

### Sensor Pin Assignments (ESP32)

| Sensor | ESP32 Pin | Wire Color | Notes |
|--------|-----------|------------|-------|
| pH Sensor VCC | 3.3V or 5V | Red | |
| pH Sensor GND | GND | Black | |
| pH Sensor Output | GPIO 34 | Yellow | Analog input only |
| Moisture Sensor VCC | 3.3V | Red | |
| Moisture Sensor GND | GND | Black | |
| Moisture Sensor Output | GPIO 35 | Yellow | Analog input only |
| NPK Sensor VCC | 3.3V or 5V | Red | |
| NPK Sensor GND | GND | Black | |
| NPK Sensor Output | GPIO 32 | Yellow | Analog input |

### Sensor Pin Assignments (ESP8266)

| Sensor | ESP8266 Pin | Wire Color | Notes |
|--------|-------------|------------|-------|
| pH Sensor VCC | 3.3V | Red | |
| pH Sensor GND | GND | Black | |
| pH Sensor Output | A0 | Yellow | Only analog pin |
| Moisture Sensor VCC | 3.3V | Red | |
| Moisture Sensor GND | GND | Black | |
| Moisture Sensor Output | A0 | Yellow | Share with pH using multiplex |
| NPK Sensor VCC | 3.3V | Red | |
| NPK Sensor GND | GND | Black | |
| NPK Sensor Output | A0 | Yellow | Share with others |

### LCD Display (I2C) Connections

| LCD Pin | ESP32 Pin | ESP8266 Pin | Wire Color | Notes |
|---------|-----------|-------------|------------|-------|
| VCC | 5V or 3.3V | 3.3V | Red | Power |
| GND | GND | GND | Black | Ground |
| SDA | GPIO 21 | GPIO 4 (D2) | Green | I2C Data |
| SCL | GPIO 22 | GPIO 5 (D1) | Blue | I2C Clock |

## Complete Wiring Diagram (ESP32)

```
                        ESP32 DevKit
                       +----------+
                       |          |
    USB <------------->|          |<---------> PC/Debug
                       |          |
    pH Sensor          |          |
    +----------+       |          |
    |          |       |          |
    |  Circuit |       | GPIO 34 -+---> pH Sensor Output
    |          |       |          |
    +---+------+       |          |
        |              | GPIO 35 -+---> Moisture Output
        |              |          |
    3.3V/5V -+-------->| 3.3V/5V  |
   GND -----+--------->| GND      |
                       |          |
    Moisture Sensor    |          |
    +----------+       |          |
    |          |       |          |
    |  Sensor  |       | GPIO 32 -+---> NPK Sensor Output
    |          |       |          |
    +---+------+       |          |
        |              |          |
    3.3V -+---------->| 3.3V     |
   GND -----+--------->| GND      |
                       |          |
    LCD I2C            |          |
    +----------+       |          |
    |          |       | GPIO 21 -+---> SDA (LCD)
    | Display  |       |          |
    |          |       | GPIO 22 -+---> SCL (LCD)
    +---+------+       |          |
        |              |          |
    5V/3.3V-+--------->| 5V/3.3V  |
   GND -----+--------->| GND      |
                       +----------+
```

## WiFi Configuration

### Required Network Requirements

- **Network Type**: 2.4 GHz WiFi (not 5 GHz)
- **Security**: WPA/WPA2 or Open
- **Signal**: Strong signal at installation location

### Configuration Steps

1. Edit `main.cpp` file
2. Update WiFi credentials:
   ```cpp
   const char* wifi_ssid = "YOUR_WIFI_SSID";
   const char* wifi_password = "YOUR_WIFI_PASSWORD";
   ```
3. Upload the code
4. Monitor serial output for IP address
5. Access web interface at http://<IP-Address>/

## Power Considerations

### ESP32 Power
- **Operating Voltage**: 3.3V
- **Input Voltage**: 5V via USB or VIN
- **Current**: ~100-250mA during WiFi operations

### Sensor Power
- All sensors can run on 3.3V or 5V
- Some NPK sensors may require 12V
- Use external power for multiple sensors

### Recommended Power Setup
1. Use USB power bank or adapter (5V 2A)
2. Power ESP32 via USB
3. Power sensors from ESP32 3.3V/5V pins
4. Add 1000uF capacitor near ESP32 for stability

## Troubleshooting Connections

### WiFi Connection Issues
- [ ] Verify WiFi is 2.4 GHz
- [ ] Check password is correct
- [ ] Ensure signal strength is good
- [ ] Try hiding/unhiding WiFi network

### Sensor Reading Issues
- [ ] ESP32 has limited analog pins (36, 39, 34, 35)
- [ ] ESP8266 only has one analog pin (A0)
- [ ] Use analog multiplexer if more sensors needed

### LCD Issues
- [ ] Check I2C address (default 0x27)
- [ ] Verify SDA/SCL connections
- [ ] Enable I2C in code

## Safety Precautions

1. **Power**: Always disconnect power before making connections
2. **Voltage**: Never exceed 3.3V on ESP8266 GPIO pins
3. **Water**: Keep electronics away from water
4. **Polarity**: Never reverse power connections
5. **Grounding**: Ensure all grounds are connected together

## Author

**Francis Masanja**  
Email: masanjafrancis5@gmail.com  
GitHub: @francis-masanja

---

Last updated: January 2025

