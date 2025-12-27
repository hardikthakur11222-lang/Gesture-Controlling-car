#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <MPU6050.h>

const char* ssid = "Enter the SSID";         // Your WiFi SSID
const char* password = "Enter the Password"; // Your WiFi Password
const char* serverIP = "192.168.105.9";      // ESP32 Receiver IP Address

MPU6050 mpu;
int16_t ax, ay, az, gx, gy, gz;

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConnected to WiFi!");
  Serial.print("ESP32 Transmitter IP Address: ");
  Serial.println(WiFi.localIP());  // Show IP in Serial Monitor

  // Initialize MPU6050
  Wire.begin();
  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }
  Serial.println("MPU6050 connected!");
}

void loop() {
  mpu.getAcceleration(&ax, &ay, &az);
  
  if (ax > 10000) {
    sendCommand("/forward");
  } else if (ax < -10000) {
    sendCommand("/backward");
  } else if (ay > 10000) {
    sendCommand("/left");
  } else if (ay < -10000) {
    sendCommand("/right");
  } else {
    sendCommand("/stop");
  }
  
  delay(200);  // Delay to prevent flooding requests
}

void sendCommand(String command) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://" + String(serverIP) + command;
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println("Command Sent: " + command);
    } else {
      Serial.println("Failed to send command");
    }
    http.end();
  } else {
    Serial.println("WiFi Disconnected!");
  }
}