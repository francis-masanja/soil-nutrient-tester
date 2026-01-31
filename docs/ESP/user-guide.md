# Soil Nutrient Tester - ESP32/ESP8266 User Guide

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **Version**: 1.0.0

## Overview

This guide provides detailed instructions for setting up and using the Soil Nutrient Tester with ESP32 or ESP8266, featuring WiFi connectivity and a web interface for data logging and remote monitoring.

## Table of Contents

1. [Introduction](#introduction)
2. [Features](#features)
3. [Hardware Requirements](#hardware-requirements)
4. [Software Requirements](#software-requirements)
5. [Assembly Instructions](#assembly-instructions)
6. [WiFi Configuration](#wifi-configuration)
7. [Software Installation](#software-installation)
8. [Web Interface](#web-interface)
9. [Calibration](#calibration)
10. [Operation](#operation)
11. [Maintenance](#maintenance)
12. [Troubleshooting](#troubleshooting)
13. [API Reference](#api-reference)

## Introduction

The ESP version of the Soil Nutrient Tester builds upon the Arduino version by adding:

- **WiFi Connectivity**: Real-time data access from anywhere on the network
- **Web Interface**: Browser-based monitoring and data logging
- **Remote Monitoring**: Check soil conditions without physical access
- **Data Logging**: Store and view historical sensor readings

## Features

### Core Features
- Real-time pH measurement (0-14)
- Real-time moisture measurement (0-100%)
- Real-time NPK measurement (ppm)
- LCD local display

### ESP-Specific Features
- WiFi connectivity (2.4 GHz)
- Web-based monitoring dashboard
- Automatic data logging (up to 100 entries)
- JSON API for integration
- HTTP update capability for firmware updates

### Web Dashboard Features
- Live sensor readings
- Sensor raw values
- Historical data log
- Auto-refresh (2-second intervals)
- Mobile-responsive design

## Hardware Requirements

### Main Components

| Component | Recommended Model | Quantity |
|-----------|-------------------|----------|
| Microcontroller | ESP32 DevKit or NodeMCU ESP8266 | 1 |
| pH Sensor | DFRobot pH Sensor Kit | 1 |
| Moisture Sensor | Capacitive Soil Moisture v2.0 | 1 |
| NPK Sensor | Analog NPK Sensor | 1 |
| Display | LCD 16x2 with I2C | 1 |
| Breadboard | 400-point | 1 |
| Jumper Wires | Male-to-male, Male-to-female | 20+ |
| Power Supply | USB 5V 2A | 1 |

### Optional Components
- 3D printed enclosure
- Voltage regulator (3.3V LDO)
- Capacitors (100nF, 1000uF) for noise filtering
-level shifting (for 5V sensors)

## Software Requirements

### Development Environment Options

#### Option 1: PlatformIO (Recommended)
- **PlatformIO IDE** (VSCode extension) or **CLI**
- Works with both ESP32 and ESP8266
- Automatic library management
- Better dependency handling

#### Option 2: Arduino IDE
- **Arduino IDE** (version 1.8.0 or higher)
- **ESP32 Board Support** or **ESP8266 Board Support**
- Manual library installation

### Required Libraries

| Library | Version | Purpose |
|---------|---------|---------|
| LiquidCrystal_I2C | 1.1.2+ | LCD display control |
| WiFi (built-in) | - | WiFi connectivity |
| WebServer (built-in) | - | HTTP server |

## Assembly Instructions

### Step 1: Prepare Your Workspace

1. Clear a clean, well-lit workspace
2. Gather all components
3. Have the wiring diagram handy
4. Ground yourself (touch metal object)

### Step 2: Install the LCD Display

1. Solder header pins to LCD I2C module
2. Connect LCD to breadboard
3. Wire connections (ESP32):
   - LCD VCC → ESP32 5V or 3.3V
   - LCD GND → ESP32 GND
   - LCD SDA → ESP32 GPIO 21
   - LCD SCL → ESP32 GPIO 22

### Step 3: Connect Sensors (ESP32)

#### pH Sensor
- VCC → ESP32 3.3V or 5V
- GND → ESP32 GND
- OUT → ESP32 GPIO 34

#### Moisture Sensor
- VCC → ESP32 3.3V
- GND → ESP32 GND
- OUT → ESP32 GPIO 35

#### NPK Sensor
- VCC → ESP32 3.3V or 5V
- GND → ESP32 GND
- OUT → ESP32 GPIO 32

### Step 4: Connect Sensors (ESP8266)

**Note:** ESP8266 has only one analog pin (A0). You will need to:
- Use an analog multiplexer (CD4051), or
- Wire sensors with analog switches, or
- Read one sensor at a time

### Step 5: Final Connections

1. Double-check all connections
2. Ensure no loose wires
3. Verify polarity on all connections

## WiFi Configuration

### Network Requirements

- **Frequency**: 2.4 GHz only (ESP8266/ESP32 don't support 5 GHz)
- **Security**: WPA, WPA2, or open network
- **Signal**: Minimum -65 dBm recommended

### Configuration Steps

1. Open `src/ESP/main.cpp`
2. Locate the WiFi configuration section:
   ```cpp
   const char* wifi_ssid = "YOUR_WIFI_SSID";
   const char* wifi_password = "YOUR_WIFI_PASSWORD";
   ```
3. Replace `YOUR_WIFI_SSID` with your network name
4. Replace `YOUR_WIFI_PASSWORD` with your password
5. Save the file

### Troubleshooting WiFi

| Issue | Solution |
|-------|----------|
| Won't connect | Verify 2.4 GHz network |
| Connection timeout | Check password |
| Weak signal | Move closer to router |
| Can't get IP | Check router settings |

## Software Installation

### Option 1: PlatformIO (Recommended)

1. **Install PlatformIO**
   - VSCode: Install "PlatformIO IDE" extension
   - Or use CLI: `pip install platformio`

2. **Create/Open Project**
   - Open PlatformIO Home
   - Click "Open Project"
   - Navigate to `soil-nutrient-tester/src/ESP/`

3. **Build and Upload**
   - Connect ESP32/ESP8266 to USB
   - Select environment (`env:esp32` or `env:esp8266`)
   - Click "Upload" button

4. **Monitor Serial Output**
   - Click "Serial Monitor" icon
   - Set baud rate to 115200
   - Note the IP address when connected

### Option 2: Arduino IDE

1. **Install ESP32/ESP8266 Board Support**
   - Open Arduino IDE
   - Go to **File** → **Preferences**
   - Add board URL:
     - ESP32: `https://dl.espressif.com/dl/package_esp32_index.json`
     - ESP8266: `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
   - Go to **Tools** → **Board** → **Boards Manager**
   - Search and install ESP32 or ESP8266

2. **Install Libraries**
   - **Sketch** → **Include Library** → **Manage Libraries**
   - Install "LiquidCrystal I2C"

3. **Open and Upload**
   - Open `main.cpp` from `src/ESP/`
   - Select **Tools** → **Board** → **ESP32 DevKit** or **NodeMCU 1.0**
   - Select **Tools** → **Port** → (your ESP port)
   - Click **Upload**

## Web Interface

### Accessing the Dashboard

1. After successful connection, note the IP address from serial monitor
2. Open a web browser
3. Navigate to `http://<IP-Address>/`

### Dashboard Features

#### Main Display
- **Soil pH**: Real-time pH reading with trend
- **Soil Moisture**: Percentage with visualization
- **NPK Level**: Parts per million reading

#### Sensor Data
- Raw ADC values for troubleshooting
- Calibration reference

#### Data Log
- Last 10 sensor readings
- Timestamp for each entry
- Historical trend analysis

#### Controls
- **Refresh Data**: Manual update
- Auto-refresh every 2 seconds

### JSON API

Access data programmatically:

```
GET http://<IP-Address>/data
```

**Response:**
```json
{
  "ph": 6.5,
  "moisture": 45,
  "npk": 150,
  "phRaw": 2048,
  "moistureRaw": 1843,
  "npkRaw": 1024,
  "log": [
    {
      "time": "120s",
      "ph": "6.50",
      "moisture": "45",
      "npk": "150"
    }
  ]
}
```

### Firmware Update

1. Navigate to `http://<IP-Address>/update`
2. Select new firmware file (.bin)
3. Click "Update"
4. Wait for completion (do not power off)

## Calibration

### pH Sensor Calibration

**Materials:**
- pH 7.0 calibration solution
- pH 4.0 calibration solution
- Distilled water

**Procedure:**
1. Clean probe with distilled water
2. Insert into pH 7.0 solution
3. Wait 1-2 minutes for stable reading
4. Adjust `PH_OFFSET` in code until display shows 7.0
5. Rinse and dry probe
6. Insert into pH 4.0 solution
7. Verify reading (should show ~4.0)
8. Adjust if necessary

### Moisture Sensor Calibration

1. Note reading in completely dry air (MIN)
2. Note reading when fully submerged in water (MAX)
3. Update the `map()` function in code:
   ```cpp
   moistureValue = map(moistureRawValue, MIN, MAX, 0, 100);
   ```

### NPK Sensor Calibration

NPK sensors require manufacturer-specific calibration. Refer to your sensor's documentation and adjust the `npkValue` calculation accordingly.

## Operation

### Initial Power-On

1. Connect USB power
2. LCD displays "Soil Nutrient Tester ESP"
3. System connects to WiFi
4. LCD shows "WiFi Connected" or "WiFi Failed"
5. After connection, IP address is displayed

### Normal Operation

1. LCD cycles through pH, Moisture, and NPK displays every 2 seconds
2. Web dashboard auto-refreshes every 2 seconds
3. Data is logged continuously (up to 100 entries)
4. Status LED (ESP32 GPIO 2) blinks during WiFi activity

### Reading Interpretation

#### pH Levels
| pH Range | Classification | Recommended Action |
|----------|---------------|-------------------|
| < 5.5 | Very Acidic | Add agricultural lime |
| 5.5 - 6.5 | Ideal | Maintain current practices |
| 6.5 - 7.5 | Neutral | Suitable for most plants |
| > 7.5 | Alkaline | Add sulfur or acid fertilizers |

#### Moisture Levels
| Moisture % | Status | Action |
|------------|--------|--------|
| 0-20 | Dry | Water immediately |
| 20-40 | Low | Water soon |
| 40-60 | Optimal | Maintain schedule |
| 60-80 | High | Reduce watering |
| 80-100 | Saturated | Stop watering |

#### NPK Levels (ppm)
| Level | Interpretation |
|-------|---------------|
| < 50 | Deficient - add fertilizer |
| 50-200 | Low - monitor closely |
| 200-500 | Optimal range |
| 500-1000 | High - reduce fertilization |
| > 1000 | Excess - leaching possible |

## Maintenance

### Daily Checks
- [ ] Verify web interface is accessible
- [ ] Check current readings are reasonable
- [ ] Confirm WiFi connection status

### Weekly Maintenance
- [ ] Clean sensor probes
- [ ] Check for corrosion on connections
- [ ] Verify calibration hasn't drifted
- [ ] Check power supply stability

### Monthly Tasks
- [ ] Full calibration verification
- [ ] Check for firmware updates
- [ ] Review data logs for anomalies
- [ ] Inspect all wiring connections

### Sensor Care

**pH Probe**
- Store in pH 4 storage solution
- Never allow to dry out
- Clean with distilled water after each use
- Replace annually or when readings drift

**Moisture Sensor**
- Clean with soft brush
- Avoid scratching the sensing surface
- Check for corrosion on connections
- Replace if readings become erratic

**NPK Sensor**
- Follow manufacturer's maintenance schedule
- Calibrate according to sensor type
- Protect from extreme temperatures

## Troubleshooting

### Common Issues

#### LCD Not Working
1. Check I2C address (default 0x27)
2. Verify SDA/SCL connections
3. Test with I2C scanner sketch
4. Check LCD backlight

#### No WiFi Connection
1. Verify 2.4 GHz network
2. Check credentials in code
3. Ensure ESP is in range
4. Check antenna connection (if external)

#### Web Interface Not Loading
1. Verify IP address is correct
2. Check firewall settings
3. Ensure device is on same network
4. Try http:// instead of https://

#### Sensor Reading Errors
1. Verify sensor power
2. Check analog pin connections
3. Test with multimeter
4. Recalibrate sensors

#### ESP32 Specific Issues
| Issue | Solution |
|-------|----------|
| ADC2 not working while WiFi on | Use ADC1 pins (36, 37, 38, 39) |
| Brownout resets | Add capacitor at 3.3V line |
| WiFi disconnecting | Check power supply current |

#### ESP8266 Specific Issues
| Issue | Solution |
|-------|----------|
| Only one analog pin | Use analog multiplexer |
| WiFi not connecting | Check antenna (internal vs external) |
| Frequent resets | Add 1000uF capacitor at VIN |

### Error Codes

| Code | Meaning | Action |
|------|---------|--------|
| E001 | WiFi connection timeout | Check credentials, move closer to router |
| E002 | Sensor reading error | Check sensor connections |
| E003 | LCD initialization failed | Check I2C address and connections |
| E004 | Low memory | Reduce data log size |

## API Reference

### HTTP Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main dashboard HTML |
| `/data` | GET | JSON sensor data |
| `/update` | GET/POST | Firmware update page |

### JSON Response Format

```json
{
  "ph": 6.50,
  "moisture": 45,
  "npk": 150,
  "phRaw": 2048,
  "moistureRaw": 1843,
  "npkRaw": 1024,
  "log": [
    {
      "time": "120s",
      "ph": "6.50",
      "moisture": "45",
      "npk": "150"
    }
  ]
}
```

### Pin Configuration Summary

#### ESP32
| Function | Pin | Notes |
|----------|-----|-------|
| pH Sensor | GPIO 34 | ADC1 |
| Moisture Sensor | GPIO 35 | ADC1 |
| NPK Sensor | GPIO 32 | ADC1 |
| LCD SDA | GPIO 21 | |
| LCD SCL | GPIO 22 | |
| Status LED | GPIO 2 | Built-in |

#### ESP8266
| Function | Pin | Notes |
|----------|-----|-------|
| All Sensors | A0 | Use multiplexer |
| LCD SDA | GPIO 4 | D2 |
| LCD SCL | GPIO 5 | D1 |
| Status LED | GPIO 2 | Built-in LED |

## Support

For questions or issues:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: github.com/francis-masanja
- **Issues**: Submit via GitHub Issues

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Author

**Francis Masanja**  
Email: masanjafrancis5@gmail.com  
GitHub: @francis-masanja

---

Last updated: January 2025

