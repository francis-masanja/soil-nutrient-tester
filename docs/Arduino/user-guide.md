# Soil Nutrient Tester - Arduino User Guide

## Project Information
- **Author**: Francis Masanja
- **Email**: masanjafrancis5@gmail.com
- **Username**: francis-masanja
- **Version**: 1.0.0

## Overview

This guide provides detailed instructions for setting up and using the Soil Nutrient Tester with Arduino.

## Table of Contents

1. [Introduction](#introduction)
2. [Hardware Requirements](#hardware-requirements)
3. [Software Requirements](#software-requirements)
4. [Assembly Instructions](#assembly-instructions)
5. [Software Installation](#software-installation)
6. [Calibration](#calibration)
7. [Operation](#operation)
8. [Maintenance](#maintenance)
9. [Troubleshooting](#troubleshooting)

## Introduction

The Soil Nutrient Tester is a compact, affordable solution for monitoring soil health. It measures three key parameters:

- **pH Level**: Indicates soil acidity/alkalinity (scale 0-14)
- **Moisture Content**: Shows water saturation percentage (0-100%)
- **NPK Levels**: Approximate Nitrogen, Phosphorus, and Potassium in ppm

## Hardware Requirements

### Main Components

| Component | Recommended Model | Quantity |
|-----------|-------------------|----------|
| Microcontroller | Arduino Uno or Nano | 1 |
| pH Sensor | DFRobot pH Sensor Kit | 1 |
| Moisture Sensor | Capacitive Soil Moisture v2.0 | 1 |
| NPK Sensor | Analog NPK Sensor | 1 |
| Display | LCD 16x2 with I2C | 1 |
| Breadboard | 400-point | 1 |
| Jumper Wires | Male-to-male, Male-to-female | 20+ |
| Power Supply | USB 5V | 1 |

### Optional Components
- 3D printed enclosure
- PCB for permanent installation
- Voltage regulator (if using external power)
- Capacitors (100nF) for noise filtering

## Software Requirements

- **Arduino IDE** (version 1.8.0 or higher)
- **LiquidCrystal_I2C Library** (version 1.1.2 or higher)

## Assembly Instructions

### Step 1: Prepare Your Workspace

1. Clear a clean, well-lit workspace
2. Gather all components
3. Have the wiring diagram handy
4. Ground yourself (touch metal object)

### Step 2: Install the LCD Display

1. Solder header pins to LCD I2C module (if not pre-soldered)
2. Connect LCD to breadboard
3. Wire connections:
   - LCD VCC → Arduino 5V
   - LCD GND → Arduino GND
   - LCD SDA → Arduino A4
   - LCD SCL → Arduino A5

### Step 3: Connect Sensors

#### pH Sensor
1. Connect the pH sensor circuit
2. Connect probe to circuit
3. Wire output to Arduino A0
4. Connect VCC and GND

#### Moisture Sensor
1. Insert sensor into desired location
2. Connect wires to Arduino A1
3. Connect VCC and GND

#### NPK Sensor
1. Follow sensor-specific wiring
2. Connect output to Arduino A2
3. Connect power (5V or 12V as required)

### Step 4: Final Connections

1. Double-check all connections
2. Ensure no loose wires
3. Verify polarity on all connections

## Software Installation

### Step 1: Install Arduino IDE

1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install following platform-specific instructions
3. Launch Arduino IDE

### Step 2: Install Required Libraries

1. Open Arduino IDE
2. Go to **Sketch** → **Include Library** → **Manage Libraries**
3. Search for "LiquidCrystal I2C"
4. Click Install on "LiquidCrystal I2C by Frank de Brabander"

### Step 3: Upload the Code

1. Open `soil-nutrient-tester.ino` from `src/Arduino/`
2. Select **Tools** → **Board** → **Arduino Uno** (or your board)
3. Select **Tools** → **Port** → (your Arduino port)
4. Click **Upload** button (→)
5. Wait for "Upload complete" message

## Calibration

### pH Sensor Calibration

**Materials needed:**
- pH 7.0 calibration solution
- pH 4.0 calibration solution
- Small container

**Procedure:**
1. Prepare both solutions
2. Clean probe with distilled water
3. Insert into pH 7.0 solution
4. Wait 1-2 minutes for stable reading
5. Note offset needed in code (`PH_OFFSET`)
6. Rinse and dry probe
7. Insert into pH 4.0 solution
8. Wait 1-2 minutes
9. Note slope if needed

### Moisture Sensor Calibration

**Procedure:**
1. Note reading in completely dry soil (MIN_VALUE)
2. Note reading in fully saturated soil (MAX_VALUE)
3. Update map() function in code

### NPK Sensor Calibration

**Note:** NPK sensors vary significantly. Follow manufacturer's calibration procedure and adjust `npkRawValue` calculation accordingly.

## Operation

### Power On

1. Connect Arduino via USB
2. LCD displays "Soil Nutrient Tester v1.0"
3. System initializes sensors

### Reading Display

The system cycles through three displays:

**Display 1: pH**
- Shows current pH value
- Shows raw sensor value

**Display 2: Moisture**
- Shows moisture percentage
- Shows raw sensor value

**Display 3: NPK**
- Shows NPK in ppm
- Shows raw sensor value

### Interpreting Results

#### pH Levels
| pH Range | Description | Action |
|----------|-------------|--------|
| < 5.5 | Too acidic | Add lime |
| 5.5 - 6.5 | Ideal for most plants | None needed |
| 6.5 - 7.5 | Neutral | None needed |
| > 7.5 | Too alkaline | Add sulfur |

#### Moisture Levels
| Moisture % | Description | Action |
|------------|-------------|--------|
| 0-20% | Very dry | Water immediately |
| 20-40% | Dry | Water soon |
| 40-60% | Optimal | Maintain |
| 60-80% | Moist | Reduce watering |
| 80-100% | Saturated | Stop watering |

#### NPK Levels (ppm)
| Level | Description |
|-------|-------------|
| < 50 | Low |
| 50-200 | Medium |
| 200-500 | Good |
| > 500 | High |

## Maintenance

### Daily
- [ ] Check sensor readings
- [ ] Verify LCD display
- [ ] Check power connection

### Weekly
- [ ] Clean sensor probes
- [ ] Check for corrosion
- [ ] Verify calibration

### Monthly
- [ ] Recalibrate pH sensor
- [ ] Check all connections
- [ ] Update firmware if available

### Sensor Care
- **pH Probe**: Store in pH 4 solution, never let dry
- **Moisture Sensor**: Clean with soft brush, avoid scratching
- **NPK Sensor**: Follow manufacturer guidelines

## Troubleshooting

### LCD Not Displaying

**Possible causes:**
- I2C address mismatch
- Loose connections
- LCD defective

**Solutions:**
1. Check I2C address (default 0x27)
2. Verify all wire connections
3. Test LCD with simple example code
4. Check LCD backlight LED

### No Sensor Readings

**Possible causes:**
- Sensor not powered
- Wrong analog pin
- Sensor defective

**Solutions:**
1. Verify sensor VCC/GND
2. Check analog pin assignment in code
3. Test sensor with multimeter
4. Replace sensor if defective

### Erratic Readings

**Possible causes:**
- Power supply issues
- Electromagnetic interference
- Loose connections

**Solutions:**
1. Use stable power supply
2. Add capacitors near sensors
3. Use shielded cables
4. Secure all connections

### pH Reading Stuck

**Possible causes:**
- Probe not in solution
- Probe damaged
- Calibration issue

**Solutions:**
1. Ensure probe in liquid
2. Recalibrate sensor
3. Replace probe if damaged

## Support

For questions or issues:
- **Email**: masanjafrancis5@gmail.com
- **GitHub**: github.com/francis-masanja

## License

This project is licensed under the MIT License.

## Author

**Francis Masanja**  
Email: masanjafrancis5@gmail.com  
GitHub: @francis-masanja

---

Last updated: January 2025

