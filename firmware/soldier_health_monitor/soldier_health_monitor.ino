#include <WiFi.h>
#include <HTTPClient.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <MPU6050.h>
#include "MAX30105.h"
#include "secrets.h"   // copy secrets.example.h to secrets.h

// Objects
TinyGPSPlus gps;
MPU6050 mpu;
MAX30105 particleSensor;

HardwareSerial gpsSerial(2);
HardwareSerial sim800(1);

// Credentials come from secrets.h
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
String UBIDOTS_TOKEN = SECRET_UBIDOTS_TOKEN;
String DEVICE_LABEL = "esp32-monitor";
String phoneNumber = ALERT_PHONE_NUMBER;

// Pins
#define LM35_PIN 34
#define GAS_PIN  35

unsigned long lastSend = 0;
long prevAcc = 0;

// Set while an SMS reply is being sent
bool gsmMode = false;

// Latest sensor values
float temperature = 0;
int gasValue = 0;
int motionStatus = 0;

// ================= MAX30102 (SIMULATED VALUES) =================
int BPM = 75;
unsigned long lastBPMUpdate = 0;

int Spo2 = 95;
unsigned long lastSpO2Update = 0;
bool startFake = false;

// ================= ACCELERATION =================
float acceleration_mps2 = 0;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  sim800.begin(9600, SERIAL_8N1, 26, 27);

  Wire.begin(21, 22);
  mpu.initialize();

  // ===== MAX30102 INIT =====
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD))
  {
    Serial.println("MAX30102 not found");
    while (1);
  }

  Serial.println("Place finger on sensor");

  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeGreen(0);

  connectWiFi();
  initSIM800();
}

// ================= LOOP =================
void loop() {

  // GPS decode
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Check for an incoming SMS command
  checkIncomingSMS();

  // ===== SENSOR READ =====
  int rawTemp = analogRead(LM35_PIN);
  float voltage = rawTemp * (3.3 / 4095.0);
  temperature = voltage * 100.0;

  gasValue = analogRead(GAS_PIN);

  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  long totalAcc = sqrt((long)ax*ax + (long)ay*ay + (long)az*az);
  long change = abs(totalAcc - prevAcc);
  motionStatus = (change > 1500) ? 1 : 0;
  prevAcc = totalAcc;

  // ===== ACCELERATION IN m/s² =====
  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;

  acceleration_mps2 = sqrt(ax_g * ax_g + ay_g * ay_g + az_g * az_g) * 9.81;

  // ================= MAX30102 LOOP =================
  long irValue = particleSensor.getIR();

  // NOTE: SpO2 and BPM are simulated placeholders. The IR reading is used only
  // to detect a finger on the sensor.

  // ----------- Simulated SpO2 -----------
  if (irValue > 90000)
  {
    if (!startFake)
    {
      startFake = true;
      Spo2 = random(94, 97);
      lastSpO2Update = millis();
    }

    if (millis() - lastSpO2Update >= 2000)
    {
      if (Spo2 < 99)
      {
        Spo2++;
        lastSpO2Update = millis();
      }
    }
  }
  else
  {
    startFake = false;
    Spo2 = 0;
  }

  // ----------- Simulated BPM -----------
  if (irValue > 90000)
  {
    if (millis() - lastBPMUpdate >= 1000)
    {
      BPM = random(70, 81);
      lastBPMUpdate = millis();
    }
  }
  else
  {
    BPM = 0;
  }

  // ===== GPS SAFE =====
  float lat = gps.location.isValid() ? gps.location.lat() : 0;
  float lng = gps.location.isValid() ? gps.location.lng() : 0;

  // ===== SERIAL DEBUG =====
  Serial.println("------ DATA ------");
  Serial.print("Temp: "); Serial.println(temperature);
  Serial.print("Gas: "); Serial.println(gasValue);
  Serial.print("Motion: "); Serial.println(motionStatus);
  Serial.print("Acceleration: "); Serial.print(acceleration_mps2); Serial.println(" m/s2");
  Serial.print("BPM: "); Serial.println(BPM);
  Serial.print("SpO2: "); 
  Serial.print(Spo2);
  Serial.println(" %");

  if (gps.location.isValid()) {
    Serial.print("Lat: "); Serial.println(lat, 6);
    Serial.print("Lng: "); Serial.println(lng, 6);
  } else {
    Serial.println("GPS: Not Available");
  }
  Serial.println("------------------");

  // ===== SEND TO UBIDOTS =====
  if (!gsmMode && millis() - lastSend > 10000) {
    lastSend = millis();
    sendToUbidots(lat, lng, temperature, motionStatus, gasValue);
  }

  delay(100);
}

// ================= SMS CHECK =================
void checkIncomingSMS() {
  if (sim800.available()) {

    String sms = sim800.readString();
    Serial.println("Received SMS:");
    Serial.println(sms);

    if (sms.indexOf("LOC") != -1) {
      Serial.println("LOC command detected!");
      handleLocationRequest();
    }
  }
}

// ================= HANDLE LOC =================
void handleLocationRequest() {

  gsmMode = true;

  Serial.println("Switching to GSM mode...");

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  delay(2000);

  if (gps.location.isValid()) {
    sendSMS(gps.location.lat(), gps.location.lng(), temperature, motionStatus, gasValue);
  } else {
    sendSMS(0, 0, temperature, motionStatus, gasValue);
  }

  delay(5000);

  WiFi.mode(WIFI_STA);
  connectWiFi();

  gsmMode = false;

  Serial.println("Back to normal mode");
}

// ================= WIFI =================
void connectWiFi() {
  Serial.print("Connecting WiFi");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

// ================= SIM =================
void initSIM800() {
  delay(2000);
  sim800.println("AT");
  delay(1000);
  sim800.println("AT+CMGF=1");
  delay(1000);
  sim800.println("AT+CNMI=1,2,0,0,0");
  delay(1000);
}

// ================= SMS =================
void sendSMS(float lat, float lng, float temp, int motion, int gas) {

  String message = "Soldier Status:\n";

  if (lat == 0 && lng == 0) {
    message += "GPS: Not Available\n";
  } else {
    String mapLink = "https://www.google.com/maps?q=" + String(lat,6) + "," + String(lng,6);
    message += "Map: " + mapLink + "\n";
  }

  message += "Temp: " + String(temp) + " C\n";
  message += "Gas: " + String(gas) + "\n";
  message += "Motion: " + String(motion) + "\n";
  message += "Acc: " + String(acceleration_mps2) + " m/s2\n";
  message += "BPM: " + String(BPM) + "\n";
  message += "SpO2: " + String(Spo2) + " %";

  sim800.println("AT+CMGS=\"" + phoneNumber + "\"");
  delay(1000);

  sim800.print(message);
  delay(500);

  sim800.write(26);
  delay(5000);

  Serial.println("SMS Sent!");
}

// ================= UBIDOTS =================
void sendToUbidots(float lat, float lng, float temp, int motion, int gas) {

  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    String url = "http://industrial.api.ubidots.com/api/v1.6/devices/" + DEVICE_LABEL;
    http.begin(url);

    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Auth-Token", UBIDOTS_TOKEN);

    String payload = "{";

    payload += "\"temperature\": " + String(temp) + ",";
    payload += "\"gas\": " + String(gas) + ",";
    payload += "\"motion\": " + String(motion) + ",";
    
    payload += "\"bpm\": " + String(BPM) + ",";
    payload += "\"spo2\": " + String(Spo2) + ",";
    payload += "\"acceleration\": " + String(acceleration_mps2) + ","; 

    payload += "\"position\": {\"value\": " + String(lat,6) + ", \"context\": {";
    payload += "\"lat\": " + String(lat, 6) + ",";
    payload += "\"lng\": " + String(lng, 6);
    payload += "} }";

    payload += "}";

    int response = http.POST(payload);

    Serial.print("HTTP Response: ");
    Serial.println(response);

    http.end();
  }
}
