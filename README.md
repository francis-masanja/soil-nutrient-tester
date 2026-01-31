# Soil Nutrient Tester (Basic)

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **Version**: 1.0.0

## Overview

A helpful tool for home gardeners and small farms. This device provides basic measurements of soil pH, moisture, and approximate NPK levels using analog sensors, with data logged to a web interface.

## Features

- Measures pH, moisture, NPK
- Analog sensors
- Web readings log (ESP version)
- Improves plant health
- Real-time monitoring
- Data logging capabilities

## Tech Stack

- **Microcontroller**: Arduino (Uno/Nano) or ESP32/ESP8266
- **Sensors**:
  - Soil pH sensor
  - Soil moisture sensor
  - NPK (Nitrogen, Phosphorus, Potassium) sensor
- **Display**: LCD 16x2 or OLED display
- **Connectivity**: WiFi (ESP version) for web interface

## Hardware Requirements

- Arduino Uno/Nano or ESP32/ESP8266 development board
- Soil pH sensor (analog)
- Soil moisture sensor (capacitive or resistive)
- NPK sensor (analog)
- LCD display (16x2 I2C recommended)
- Breadboard and jumper wires
- 5V power supply
- Resistors and capacitors (as per sensor specifications)

## Software Requirements

- Arduino IDE (for Arduino version)
- PlatformIO (for ESP version)
- Required libraries:
  - `LiquidCrystal` (for LCD)
  - `WiFi` and `WebServer` (for ESP version)

## Installation

### Arduino Version

1. Open Arduino IDE
2. Navigate to `src/Arduino/`
3. Open `soil-nutrient-tester.ino`
4. Select your board type (Arduino Uno/Nano)
5. Select the correct COM port
6. Upload the code to your Arduino board

### ESP Version

1. Open PlatformIO or Arduino IDE
2. Navigate to `src/ESP/`
3. Open `main.cpp` (PlatformIO) or `soil-nutrient-tester-esp.ino` (Arduino IDE)
4. Configure WiFi credentials in `config.h` or at the top of the file
5. Build and upload to your ESP32/ESP8266 board

## Usage

1. Connect the sensors to the appropriate pins as shown in the wiring diagrams
2. Power on the device
3. The LCD will display current readings
4. For ESP version, access the web interface at `http://<device-ip>/`
5. Monitor soil conditions and take appropriate action

## Project Structure

```
soil-nutrient-tester/
├── README.md
├── TODO.md
├── LICENSE
├── .gitattributes
├── src/
│   ├── Arduino/
│   │   └── soil-nutrient-tester.ino
│   └── ESP/
│       ├── main.cpp
│       ├── platformio.ini
│       └── config.h
└── docs/
    ├── Arduino/
    │   ├── wiring-diagram.md
    │   └── user-guide.md
    └── ESP/
        ├── wiring-diagram.md
        ├── user-guide.md
        └── config-guide.md
```

## Calibration

### pH Sensor Calibration
1. Prepare pH 4.0 and pH 7.0 calibration solutions
2. Insert pH probe into pH 7.0 solution
3. Adjust offset until reading shows 7.0
4. Rinse probe and insert into pH 4.0 solution
5. Note the slope factor (should be close to -59.16 mV/pH at 25°C)

### Moisture Sensor Calibration
1. Take dry soil reading (minimum value)
2. Take saturated soil reading (maximum value)
3. Map readings to percentage (0-100%)

## Troubleshooting

### No Reading on LCD
- Check all connections
- Verify power supply
- Check sensor pins in code match hardware

### Inaccurate Readings
- Recalibrate sensors
- Check sensor condition
- Verify power supply stability

### ESP Not Connecting to WiFi
- Verify WiFi credentials
- Check antenna connection
- Ensure WiFi network is 2.4GHz (ESP8266/ESP32)

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## Support

For support, please contact:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: github.com/francis-masanja

## Acknowledgments

- Thanks to the open-source community for sensor libraries
- Inspiration from various soil monitoring projects
- Special thanks to all contributors

---

**Author**: Francis Masanja  
**Email**: masanjafrancis5@gmail.com  
**GitHub**: @francis-masanja

Last updated: January 2025

