#include <WiFi.h> 
#include <HTTPClient.h> 
#include <ArduinoJson.h> 
#include <OneWire.h>
#include <DallasTemperature.h>
#include <BlynkSimpleEsp32.h>

// Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* thingspeakAPI = "https://api.thingspeak.com/update"; 
const char* thingspeakKey = "YOUR_API_KEY";
#define BLYNK_TEMPLATE_ID "TMPL_oxytrack" 
#define BLYNK_TEMPLATE_NAME "OxyTrack Pro"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

// Sensor Pins
const int phPin = 34, tempPin = 4, turbidityPin = 35;

// Global Variables
float pHValue, temperature, turbidityValue;
float predictedDO = 0.0;
String speciesRecommendation = "";
unsigned long previousMillis = 0;
const long interval = 30000;

// Virtual Pins 
#define V_PH V0 
#define V_TEMP V1
#define V_TURBIDITY V2 
#define V_DO_PREDICTION V3
#define V_SPECIES_RECOMMENDATION V4
#define V_ALERT_STATUS V5

OneWire oneWire(tempPin); 
DallasTemperature tempSensor(&oneWire);

void setup() { 
  Serial.begin(115200); 
  initializeSensors(); 
  connectToWiFi();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);
}

void loop() {
  Blynk.run();
  if (millis() - previousMillis >= interval) { 
    previousMillis = millis(); 
    readAllSensors();
    if (validateSensorData()) { 
      sendToThingSpeak(); 
      updateBlynkDashboard();
      printSensorData();
    }
  }
}

void initializeSensors() {
  pinMode(phPin, INPUT); 
  pinMode(turbidityPin, INPUT); 
  tempSensor.begin();
}

void readAllSensors() {
  pHValue = readPHSensor(); 
  temperature = readTemperature(); 
  turbidityValue = readTurbidity();
}

float readPHSensor() {
  int analogValue = analogRead(phPin);
  float voltage = analogValue * (3.3 / 4095.0); 
  return (3.5 * voltage); // Simplified calibration
}

float readTemperature() { 
  tempSensor.requestTemperatures(); 
  return tempSensor.getTempCByIndex(0);
}

float readTurbidity() {
  int analogValue = analogRead(turbidityPin);
  float voltage = analogValue * (3.3 / 4095.0); 
  return voltage * 1000.0;
}

bool validateSensorData() {
  return !(pHValue < 0 || pHValue > 14 || temperature < -10 || 
           temperature > 60 || turbidityValue < 0 || turbidityValue > 1000);
}

void connectToWiFi() { 
  WiFi.begin(ssid, password); 
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { 
    delay(1000); 
    Serial.print("."); 
  } 
  Serial.println("\nConnected!");
}

bool sendToThingSpeak() {
  if (WiFi.status() == WL_CONNECTED) { 
    HTTPClient http;
    String url = String(thingspeakAPI) + "?api_key=" + thingspeakKey + 
                 "&field1=" + String(pHValue,2) + "&field2=" + 
                 String(temperature,2) + "&field3=" + String(turbidityValue,2);
    http.begin(url); 
    int httpCode = http.GET(); 
    http.end(); 
    return httpCode == 200;
  } 
  return false;
}

void updateBlynkDashboard() {
  Blynk.virtualWrite(V_PH, pHValue); 
  Blynk.virtualWrite(V_TEMP, temperature);
  Blynk.virtualWrite(V_TURBIDITY, turbidityValue); 
  Blynk.virtualWrite(V_DO_PREDICTION, predictedDO); 
  Blynk.virtualWrite(V_SPECIES_RECOMMENDATION, speciesRecommendation);

  // Alert System
  if (predictedDO < 3.0) { 
    Blynk.virtualWrite(V_ALERT_STATUS, 2); // Critical 
    Blynk.logEvent("critical_oxygen", "Low oxygen detected!");
  } else if (predictedDO < 5.0) { 
    Blynk.virtualWrite(V_ALERT_STATUS, 1); // Warning
  } else {
    Blynk.virtualWrite(V_ALERT_STATUS, 0); // Normal
  }
}

void printSensorData() {
  Serial.print("pH:"); Serial.print(pHValue); 
  Serial.print(" Temp:"); Serial.print(temperature);
  Serial.print(" Turb:"); Serial.println(turbidityValue);
}
