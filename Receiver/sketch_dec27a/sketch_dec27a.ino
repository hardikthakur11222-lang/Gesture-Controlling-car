#include <WiFi.h>
#include <WebServer.h>

// WiFi Credentials
const char* ssid = "Enter the SSID";//example hardikthakur
const char* password = "Enter the Password";//example 12345

// Motor Driver Pins
#define IN1 16
#define IN2 17
#define IN3 18
#define IN4 19
#define ENA 5
#define ENB 4

WebServer server(80);

void setup() {
  Serial.begin(115200);
  
  // Set motor pins as output
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi!");
  Serial.print("ESP32 Receiver IP Address: ");
  Serial.println(WiFi.localIP());  // Display IP Address in Serial Monitor

  // Setup Web Server Routes
  server.on("/", []() {
    server.send(200, "text/plain", "ESP32 Car Controller");
  });

  server.on("/forward", []() { moveForward(); server.send(200, "text/plain", "Moving Forward"); });
  server.on("/backward", []() { moveBackward(); server.send(200, "text/plain", "Moving Backward"); });
  server.on("/left", []() { turnLeft(); server.send(200, "text/plain", "Turning Left"); });
  server.on("/right", []() { turnRight(); server.send(200, "text/plain", "Turning Right"); });
  server.on("/stop", []() { stopCar(); server.send(200, "text/plain", "Stopped"); });

  server.begin();
}

void loop() {
  server.handleClient();
}

// Movement Functions
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);  // Full speed
  analogWrite(ENB, 255);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}