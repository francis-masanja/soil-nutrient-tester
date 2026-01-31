/**
 * Soil Nutrient Tester - ESP32/ESP8266 Version
 * 
 * A soil nutrient testing device that measures pH, moisture, and NPK levels
 * with WiFi connectivity and web interface for data logging.
 * 
 * Project Information:
 * - Author: Francis Masanja
 * - Email: masanjafrancis5@gmail.com
 * - Username: francis-masanja
 * - Version: 1.0.0
 * 
 * Hardware:
 * - ESP32 or ESP8266
 * - Soil pH sensor (analog pin)
 * - Soil moisture sensor (analog pin)
 * - NPK sensor (analog pin)
 * - LCD display 16x2 (I2C)
 * 
 * Features:
 * - Real-time pH measurement
 * - Real-time moisture measurement
 * - Real-time NPK measurement
 * - WiFi connectivity
 * - Web interface for data logging
 * - Real-time data display on web
 * 
 * License: MIT
 * Copyright (c) 2025 Francis Masanja
 */

// Include ESP32 or ESP8266 specific headers
#ifdef ESP32
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPUpdateServer.h>
WebServer server(80);
HTTPUpdateServer httpUpdater;
#else  // ESP8266
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPUpdateServer.h>
ESP8266WebServer server(80);
ESP8266HTTPUpdateServer httpUpdater;
#endif

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// WiFi Configuration - UPDATE THESE VALUES
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";

// Initialize LCD (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pin definitions (adjust based on your wiring)
#ifdef ESP32
#define PH_SENSOR_PIN 34
#define MOISTURE_SENSOR_PIN 35
#define NPK_SENSOR_PIN 32
#else  // ESP8266
#define PH_SENSOR_PIN A0
#define MOISTURE_SENSOR_PIN A0
#define NPK_SENSOR_PIN A0
#endif

// Calibration values (adjust based on your sensors)
#define PH_OFFSET 0.0
#define PH_FACTOR 1.0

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

// Display state
int displayState = 0;

// Data logging
String sensorDataLog = "";
int logEntryCount = 0;
const int MAX_LOG_ENTRIES = 100;

/**
 * HTML page for web interface
 */
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>Soil Nutrient Tester</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta charset="UTF-8">
  <style>
    body {
      font-family: Arial, sans-serif;
      margin: 20px;
      background-color: #f5f5f5;
    }
    h1 {
      color: #2e7d32;
      text-align: center;
    }
    .card {
      background: white;
      border-radius: 10px;
      padding: 20px;
      margin: 10px 0;
      box-shadow: 0 2px 5px rgba(0,0,0,0.1);
    }
    .sensor-value {
      font-size: 24px;
      font-weight: bold;
      color: #1565c0;
    }
    .unit {
      font-size: 14px;
      color: #666;
    }
    .label {
      font-size: 12px;
      color: #888;
      text-transform: uppercase;
    }
    .ph { border-left: 4px solid #ff9800; }
    .moisture { border-left: 4px solid #2196f3; }
    .npk { border-left: 4px solid #4caf50; }
    table {
      width: 100%;
      border-collapse: collapse;
      margin-top: 10px;
    }
    th, td {
      padding: 8px;
      text-align: left;
      border-bottom: 1px solid #ddd;
    }
    th {
      background-color: #4caf50;
      color: white;
    }
    .status {
      padding: 10px;
      border-radius: 5px;
      text-align: center;
      margin-bottom: 20px;
    }
    .connected {
      background-color: #c8e6c9;
      color: #2e7d32;
    }
    .refresh-btn {
      background-color: #4caf50;
      color: white;
      border: none;
      padding: 10px 20px;
      border-radius: 5px;
      cursor: pointer;
      font-size: 16px;
      margin-top: 10px;
    }
    .refresh-btn:hover {
      background-color: #388e3c;
    }
    .author {
      text-align: center;
      margin-top: 30px;
      color: #666;
      font-size: 12px;
    }
  </style>
</head>
<body>
  <h1>🌱 Soil Nutrient Tester</h1>
  
  <div class="status connected">
    ✅ System Online - Data refreshing every 2 seconds
  </div>
  
  <div class="card ph">
    <div class="label">Soil pH</div>
    <div class="sensor-value" id="phValue">--</div>
    <div class="unit">pH (0-14)</div>
  </div>
  
  <div class="card moisture">
    <div class="label">Soil Moisture</div>
    <div class="sensor-value" id="moistureValue">--</div>
    <div class="unit">Percentage (%)</div>
  </div>
  
  <div class="card npk">
    <div class="label">NPK Level</div>
    <div class="sensor-value" id="npkValue">--</div>
    <div class="unit">Parts Per Million (ppm)</div>
  </div>
  
  <div class="card">
    <div class="label">Sensor Raw Values</div>
    <table>
      <tr>
        <th>Sensor</th>
        <th>Raw Value</th>
      </tr>
      <tr>
        <td>pH Sensor</td>
        <td id="phRaw">--</td>
      </tr>
      <tr>
        <td>Moisture Sensor</td>
        <td id="moistureRaw">--</td>
      </tr>
      <tr>
        <td>NPK Sensor</td>
        <td id="npkRaw">--</td>
      </tr>
    </table>
  </div>
  
  <div class="card">
    <div class="label">Data Log (Last 10 Entries)</div>
    <table id="logTable">
      <tr>
        <th>Time</th>
        <th>pH</th>
        <th>Moisture</th>
        <th>NPK</th>
      </tr>
    </table>
  </div>
  
  <div style="text-align: center;">
    <button class="refresh-btn" onclick="refreshData()">🔄 Refresh Data</button>
  </div>
  
  <div class="author">
    <p>Author: Francis Masanja | Email: masanjafrancis5@gmail.com</p>
    <p>Version 1.0.0</p>
  </div>

<script>
function refreshData() {
  fetch('/data').then(response => response.json()).then(data => {
    document.getElementById('phValue').innerText = data.ph.toFixed(2);
    document.getElementById('moistureValue').innerText = data.moisture.toFixed(0);
    document.getElementById('npkValue').innerText = data.npk.toFixed(0);
    document.getElementById('phRaw').innerText = data.phRaw;
    document.getElementById('moistureRaw').innerText = data.moistureRaw;
    document.getElementById('npkRaw').innerText = data.npkRaw;
    
    // Update log table
    var logTable = document.getElementById('logTable');
    // Keep header, remove old rows
    while (logTable.rows.length > 1) {
      logTable.deleteRow(1);
    }
    // Add new rows
    data.log.forEach(function(entry) {
      var row = logTable.insertRow();
      row.insertCell(0).innerText = entry.time;
      row.insertCell(1).innerText = entry.ph;
      row.insertCell(2).innerText = entry.moisture + '%';
      row.insertCell(3).innerText = entry.npk + ' ppm';
    });
  });
}

// Auto-refresh every 2 seconds
setInterval(refreshData, 2000);

// Initial load
refreshData();
</script>
</body>
</html>
)rawliteral";

/**
 * Setup function - runs once at startup
 */
void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println(F("========================================"));
  Serial.println(F("  Soil Nutrient Tester - ESP Version"));
  Serial.println(F("========================================"));
  Serial.println();
  Serial.println(F("Project Information:"));
  Serial.println(F("- Author: Francis Masanja"));
  Serial.println(F("- Email: masanjafrancis5@gmail.com"));
  Serial.println(F("- Username: francis-masanja"));
  Serial.println(F("- Version: 1.0.0"));
  Serial.println();
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  
  // Display welcome message
  lcd.setCursor(0, 0);
  lcd.print(F("Soil Nutrient"));
  lcd.setCursor(0, 1);
  lcd.print(F("Tester ESP"));
  
  // Set sensor pins as input
  pinMode(PH_SENSOR_PIN, INPUT);
  pinMode(MOISTURE_SENSOR_PIN, INPUT);
  pinMode(NPK_SENSOR_PIN, INPUT);
  
  // Connect to WiFi
  Serial.print(F("Connecting to WiFi"));
  WiFi.begin(wifi_ssid, wifi_password);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Connecting WiFi"));
  
  int connectionAttempts = 0;
  while (WiFi.status() != WL_CONNECTED && connectionAttempts < 20) {
    delay(500);
    Serial.print(F("."));
    lcd.print(F("."));
    connectionAttempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println(F("WiFi Connected!"));
    Serial.print(F("IP Address: "));
    Serial.println(WiFi.localIP());
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("WiFi Connected"));
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP().toString());
  } else {
    Serial.println();
    Serial.println(F("WiFi Connection Failed!"));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("WiFi Failed"));
  }
  
  // Setup web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);
  
  // Setup HTTP update server
  httpUpdater.setup(&server);
  
  // Start server
  server.begin();
  Serial.println(F("HTTP Server Started"));
  Serial.println(F("Open your browser and navigate to the IP address above"));
  
  delay(2000);
}

/**
 * Main loop function - runs continuously
 */
void loop() {
  // Handle web server requests
  server.handleClient();
  
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    // Read sensors
    readSensors();
    
    // Update display
    updateDisplay();
    
    // Log data
    logData();
    
    // Print to serial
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
#ifdef ESP32
    phSum += analogRead(PH_SENSOR_PIN);
#else
    phSum += analogRead(A0);
#endif
    delay(10);
  }
  phRawValue = phSum / 10;
  
  // Read moisture sensor (average of 10 readings)
  long moistureSum = 0;
  for (int i = 0; i < 10; i++) {
#ifdef ESP32
    moistureSum += analogRead(MOISTURE_SENSOR_PIN);
#else
    moistureSum += analogRead(A0);
#endif
    delay(10);
  }
  moistureRawValue = moistureSum / 10;
  
  // Read NPK sensor (average of 10 readings)
  long npkSum = 0;
  for (int i = 0; i < 10; i++) {
#ifdef ESP32
    npkSum += analogRead(NPK_SENSOR_PIN);
#else
    npkSum += analogRead(A0);
#endif
    delay(10);
  }
  npkRawValue = npkSum / 10;
  
  // Convert raw values
  float voltage = (phRawValue * 3.3) / 4095.0;  // ESP32 is 12-bit ADC
  phValue = 7.0 + ((2.5 - voltage) / 0.05916) * PH_FACTOR + PH_OFFSET;
  
  moistureValue = map(moistureRawValue, 0, 4095, 0, 100);
  moistureValue = constrain(moistureValue, 0, 100);
  
  npkValue = (npkRawValue * 100.0) / 4095.0;
}

/**
 * Update LCD display
 */
void updateDisplay() {
  lcd.clear();
  
  switch (displayState) {
    case 0:
      lcd.setCursor(0, 0);
      lcd.print(F("pH:"));
      lcd.setCursor(4, 0);
      lcd.print(phValue, 2);
      lcd.setCursor(0, 1);
      lcd.print(F("WiFi:"));
      if (WiFi.status() == WL_CONNECTED) {
        lcd.print(F("OK"));
      } else {
        lcd.print(F("FAIL"));
      }
      break;
      
    case 1:
      lcd.setCursor(0, 0);
      lcd.print(F("Moist:"));
      lcd.setCursor(6, 0);
      lcd.print(moistureValue, 0);
      lcd.print(F("%"));
      lcd.setCursor(0, 1);
      lcd.print(WiFi.localIP().toString());
      break;
      
    case 2:
      lcd.setCursor(0, 0);
      lcd.print(F("NPK:"));
      lcd.setCursor(5, 0);
      lcd.print(npkValue, 0);
      lcd.print(F("ppm"));
      lcd.setCursor(0, 1);
      lcd.print(F("Entries:"));
      lcd.setCursor(8, 1);
      lcd.print(logEntryCount);
      break;
  }
  
  displayState = (displayState + 1) % 3;
}

/**
 * Log sensor data
 */
void logData() {
  String entry = String(phValue, 2) + "," + 
                 String(moistureValue, 0) + "," + 
                 String(npkValue, 0);
  
  sensorDataLog = entry + ";" + sensorDataLog;
  
  // Keep only last MAX_LOG_ENTRIES
  int semicolons = 0;
  for (int i = 0; i < sensorDataLog.length(); i++) {
    if (sensorDataLog[i] == ';') semicolons++;
  }
  
  // Remove old entries if over limit
  while (semicolons > MAX_LOG_ENTRIES) {
    int lastSemicolon = sensorDataLog.lastIndexOf(';');
    if (lastSemicolon > 0) {
      sensorDataLog = sensorDataLog.substring(0, lastSemicolon);
    }
    semicolons--;
  }
  
  logEntryCount = min(semicolons, MAX_LOG_ENTRIES);
}

/**
 * Print sensor data to serial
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
  Serial.print(F("WiFi: "));
  Serial.println(WiFi.localIP().toString());
  Serial.println(F("====================================="));
}

/**
 * Handle root URL request
 */
void handleRoot() {
  server.send(200, F("text/html"), INDEX_HTML);
}

/**
 * Handle data request (JSON)
 */
void handleData() {
  String json = "{";
  json += "\"ph\":" + String(phValue, 2) + ",";
  json += "\"moisture\":" + String(moistureValue, 0) + ",";
  json += "\"npk\":" + String(npkValue, 0) + ",";
  json += "\"phRaw\":" + String(phRawValue) + ",";
  json += "\"moistureRaw\":" + String(moistureRawValue) + ",";
  json += "\"npkRaw\":" + String(npkRawValue) + ",";
  json += "\"log\":[";
  
  // Parse log entries
  int entryCount = 0;
  int start = 0;
  for (int i = 0; i < sensorDataLog.length() && entryCount < 10; i++) {
    if (sensorDataLog[i] == ';' && i > 0) {
      String entry = sensorDataLog.substring(start, i);
      entry.trim();
      if (entry.length() > 0) {
        int comma1 = entry.indexOf(',');
        int comma2 = entry.indexOf(',', comma1 + 1);
        
        if (comma1 > 0 && comma2 > 0) {
          if (entryCount > 0) json += ",";
          json += "{\"time\":\"" + String(millis()/1000) + "s\",\"ph\":\"" + 
                  entry.substring(0, comma1) + "\",\"moisture\":\"" + 
                  entry.substring(comma1 + 1, comma2) + "\",\"npk\":\"" + 
                  entry.substring(comma2 + 1) + "\"}";
          entryCount++;
        }
      }
      start = i + 1;
    }
  }
  
  json += "]}";
  server.send(200, F("application/json"), json);
}

