# Soil Nutrient Tester - Arduino Wiring Diagram

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **Version**: 1.0.0

## Overview

This document provides the wiring diagram and connections for the Soil Nutrient Tester using Arduino.

## Components Required

| Component | Quantity | Description |
|-----------|----------|-------------|
| Arduino Uno/Nano | 1 | Main microcontroller |
| Soil pH Sensor | 1 | Analog pH probe with circuit |
| Soil Moisture Sensor | 1 | Capacitive or resistive type |
| NPK Sensor | 1 | Analog NPK sensor |
| LCD Display 16x2 | 1 | With I2C interface |
| Breadboard | 1 | For prototyping |
| Jumper Wires | 20+ | Male-to-male and male-to-female |
| 5V Power Supply | 1 | Arduino USB or external |

## Pin Connections

### Arduino Uno Pin Diagram

```
          Arduino Uno
              _____
         [|]  USB  [|]
              _____
     []      |      []
     []      |      []
     []      |      []
     []      |      []
 GND[]      |      []13 - SCK (LED)
  5V[]      |      []12 - MISO
  GND[]     |      []~11 - PWM
  Vin[]     |      []~10 - PWM
     []     |      []~9  - PWM
     [] A0  |      []8
     [] A1  |      []7
     [] A2  |      []~6  - PWM
     [] A3  |      []~5  - PWM
     [] A4/SDA |    []4
     [] A5/SCL |    []~3  - PWM
     []      |      []2
     []      |      []1 - TX
     []      |      []0 - RX
              -----
```

### Sensor Pin Assignments

| Sensor | Arduino Pin | Wire Color | Notes |
|--------|-------------|------------|-------|
| pH Sensor VCC | 5V | Red | |
| pH Sensor GND | GND | Black | |
| pH Sensor Output | A0 | Yellow/White | Analog output |
| Moisture Sensor VCC | 5V | Red | |
| Moisture Sensor GND | GND | Black | |
| Moisture Sensor Output | A1 | Yellow/White | Analog output |
| NPK Sensor VCC | 5V | Red | Some need 12V |
| NPK Sensor GND | GND | Black | |
| NPK Sensor Output | A2 | Yellow/White | Analog output |

### LCD Display (I2C) Connections

| LCD Pin | Arduino Pin | Wire Color | Notes |
|---------|-------------|------------|-------|
| VCC | 5V | Red | Power |
| GND | GND | Black | Ground |
| SDA | A4 | Green | I2C Data |
| SCL | A5 | Blue | I2C Clock |

## Complete Wiring Diagram

```
                        Arduino Uno
                       +----------+
    USB <------------->|          |<---------> PC/Debug
                       |          |
    pH Sensor          |          |
    +----------+       |          |
    |          |       |    A0 <--+-------- pH Sensor Output
    |  Circuit |       |          |
    |          |       |    A1 <--+-------- Moisture Sensor
    +---+------+       |          |
        |              |    A2 <--+-------- NPK Sensor Output
        |              |          |
    5V --+------------>| 5V       |
   GND --+------------>| GND      |
                       |          |
    LCD I2C            |          |
    +----------+       |          |
    |          |       |    A4 ---+---> SDA (LCD)
    | Display  |       |          |
    |          |       |    A5 ---+---> SCL (LCD)
    +---+------+       |          |
        |              |          |
    5V --+------------>| 5V       |
   GND --+------------>| GND      |
                       +----------+
```

## Detailed Connection Steps

### 1. Power Connections
1. Connect Arduino 5V pin to breadboard 5V rail
2. Connect Arduino GND pin to breadboard GND rail
3. All sensor VCC pins → 5V rail
4. All sensor GND pins → GND rail

### 2. Sensor Connections

#### pH Sensor
- VCC → 5V
- GND → GND
- OUT → Arduino A0

#### Soil Moisture Sensor
- VCC → 5V
- GND → GND
- OUT → Arduino A1

#### NPK Sensor
- VCC → 5V (or 12V if required by your sensor)
- GND → GND
- OUT → Arduino A2

### 3. LCD Connections (I2C)
- VCC → 5V
- GND → GND
- SDA → Arduino A4
- SCL → Arduino A5

## Troubleshooting Connections

### No Reading on LCD
- [ ] Check I2C address (default 0x27)
- [ ] Verify SDA/SCL connections
- [ ] Check LCD power LED is on

### Sensor Reading Issues
- [ ] Verify analog pin connections
- [ ] Check sensor is getting proper power
- [ ] Ensure sensors are not connected to same pin

### Interference Issues
- [ ] Use twisted pair wires for sensor cables
- [ ] Keep sensor cables away from power cables
- [ ] Add 100nF capacitor near sensor VCC-GND if needed

## Safety Precautions

1. **Power**: Always disconnect power before making connections
2. **Water**: Keep electronics away from water
3. **Polarity**: Never reverse power connections
4. **Grounding**: Ensure all grounds are connected together

## Author

**Francis Masanja**  
Email: masanjafrancis5@gmail.com  
GitHub: @francis-masanja

---

Last updated: January 2025

