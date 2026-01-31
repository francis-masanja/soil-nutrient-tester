/**
 * Soil Nutrient Tester - Arduino Version
 * 
 * A basic soil nutrient testing device that measures pH, moisture, and NPK levels.
 * 
 * Project Information:
 * - Author: Francis Masanja
 * - Email: masanjafrancis5@gmail.com
 * - Username: francis-masanja
 * - Version: 1.0.0
 * 
 * Hardware:
 * - Arduino Uno/Nano
 * - Soil pH sensor (analog pin A0)
 * - Soil moisture sensor (analog pin A1)
 * - NPK sensor (analog pin A2)
 * - LCD display 16x2 (I2C)
 * 
 * Features:
 * - Real-time pH measurement
 * - Real-time moisture measurement
 * - Real-time NPK measurement
 * - LCD display output
 * 
 * License: MIT
 * Copyright (c) 2025 Francis Masanja
 */

#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// Initialize LCD (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pin definitions
#define PH_SENSOR_PIN A0
#define MOISTURE_SENSOR_PIN A1
#define NPK_SENSOR_PIN A2

// Calibration values (adjust based on your sensors)
#define PH_OFFSET 0.0      // pH sensor offset
#define PH_FACTOR 1.0      // pH sensor factor

// Sensor reading variables
int phRawValue = 0;
int moistureRawValue = 0;
int npkRawValue = 0;

float phValue = 0.0;
float moistureValue = 0.0;
float npkValue = 0.0;

// Timing variables
unsigned long previousMillis = 0;
const long interval = 2000;  // Update interval (2 seconds)

// Display state (0: pH, 1: moisture, 2: NPK)
int displayState = 0;

/**
 * Setup function - runs once at startup
 */
void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println(F("Soil Nutrient Tester Starting..."));
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  
  // Display welcome message
  lcd.setCursor(0, 0);
  lcd.print(F("Soil Nutrient"));
  lcd.setCursor(0, 1);
  lcd.print(F("Tester v1.0"));
  
  delay(2000);
  
  // Set sensor pins as input
  pinMode(PH_SENSOR_PIN, INPUT);
  pinMode(MOISTURE_SENSOR_PIN, INPUT);
  pinMode(NPK_SENSOR_PIN, INPUT);
  
  Serial.println(F("Setup complete!"));
  Serial.println(F("Author: Francis Masanja"));
  Serial.println(F("Email: masanjafrancis5@gmail.com"));
}

/**
 * Main loop function - runs continuously
 */
void loop() {
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    // Read sensors
    readSensors();
    
    // Update display
    updateDisplay();
    
    // Print to serial for debugging
    printSerialData();
  }
}

/**
 * Read all sensor values
 */
void readSensors() {
  // Read pH sensor (average of 10 readings)
  long phSum = 0;
  for (int i = 0; i < 10; i++) {
    phSum += analogRead(PH_SENSOR_PIN);
    delay(10);
  }
  phRawValue = phSum / 10;
  
  // Read moisture sensor (average of 10 readings)
  long moistureSum = 0;
  for (int i = 0; i < 10; i++) {
    moistureSum += analogRead(MOISTURE_SENSOR_PIN);
    delay(10);
  }
  moistureRawValue = moistureSum / 10;
  
  // Read NPK sensor (average of 10 readings)
  long npkSum = 0;
  for (int i = 0; i < 10; i++) {
    npkSum += analogRead(NPK_SENSOR_PIN);
    delay(10);
  }
  npkRawValue = npkSum / 10;
  
  // Convert raw values to actual measurements
  
  // pH calculation (assuming pH sensor outputs 0-5V for pH 0-14)
  // Arduino ADC: 10-bit (0-1023), so 5V/1023 ≈ 4.88mV per step
  // pH = 7 + (voltage offset - Vout) / slope
  // Typical slope: -59.16mV/pH at 25°C
  float voltage = (phRawValue * 5.0) / 1023.0;
  phValue = 7.0 + ((2.5 - voltage) / 0.05916) * PH_FACTOR + PH_OFFSET;
  
  // Moisture calculation (0-100%)
  moistureValue = map(moistureRawValue, 0, 1023, 0, 100);
  moistureValue = constrain(moistureValue, 0, 100);
  
  // NPK calculation (approximate ppm)
  // This is a simplified calculation - actual NPK requires specific sensor calibration
  npkValue = (npkRawValue * 100.0) / 1023.0;  // Approximate NPK in ppm
}

/**
 * Update LCD display with current readings
 */
void updateDisplay() {
  lcd.clear();
  
  switch (displayState) {
    case 0:  // Display pH
      lcd.setCursor(0, 0);
      lcd.print(F("Soil pH:"));
      lcd.setCursor(8, 0);
      lcd.print(phValue, 2);
      
      lcd.setCursor(0, 1);
      lcd.print(F("Raw:"));
      lcd.setCursor(5, 1);
      lcd.print(phRawValue);
      break;
      
    case 1:  // Display moisture
      lcd.setCursor(0, 0);
      lcd.print(F("Moisture:"));
      lcd.setCursor(10, 0);
      lcd.print(moistureValue, 0);
      lcd.setCursor(14, 0);
      lcd.print(F("%"));
      
      lcd.setCursor(0, 1);
      lcd.print(F("Raw:"));
      lcd.setCursor(5, 1);
      lcd.print(moistureRawValue);
      break;
      
    case 2:  // Display NPK
      lcd.setCursor(0, 0);
      lcd.print(F("NPK:"));
      lcd.setCursor(5, 0);
      lcd.print(npkValue, 0);
      lcd.setCursor(10, 0);
      lcd.print(F("ppm"));
      
      lcd.setCursor(0, 1);
      lcd.print(F("Raw:"));
      lcd.setCursor(5, 1);
      lcd.print(npkRawValue);
      break;
  }
  
  // Move to next display state
  displayState = (displayState + 1) % 3;
}

/**
 * Print sensor data to serial monitor
 */
void printSerialData() {
  Serial.println(F("========== Sensor Readings =========="));
  Serial.print(F("pH:        "));
  Serial.println(phValue, 2);
  Serial.print(F("Moisture:  "));
  Serial.print(moistureValue, 0);
  Serial.println(F("%"));
  Serial.print(F("NPK:       "));
  Serial.print(npkValue, 0);
  Serial.println(F(" ppm"));
  Serial.println(F("====================================="));
}

