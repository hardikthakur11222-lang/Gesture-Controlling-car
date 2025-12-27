# 🚗 ESP32 Gesture Controlled Car – Receiver Module

This repository contains the **receiver-side implementation** of a **Gesture Controlled Car** using **ESP32**, **WiFi**, and the **L298N Motor Driver**.  
The ESP32 works as a **WiFi-based HTTP server** that receives control commands and drives the motors accordingly.

---

## 📌 Project Overview

- ESP32 connects to a WiFi network
- Hosts a Web Server on port 80
- Receives control commands via HTTP requests
- Controls two DC motors using L298N
- Designed for gesture-based control (ESP32 + MPU6050 transmitter)

---

## ⚙️ Working Principle (Receiver)

1. ESP32 connects to the configured WiFi network
2. ESP32 prints its IP address on the Serial Monitor
3. Client sends HTTP requests to the ESP32
4. ESP32 decodes the request
5. Motor driver receives control signals
6. Motors move according to received command

---

## 🔌 Hardware Components

- ESP32 Dev Module  
- L298N Motor Driver Module  
- 2 × DC Motors  
- 7–12V Battery  
- Jumper Wires  
- Robot Car Chassis (optional)

---

## 🔗 Pin Connections (MATCHES CODE EXACTLY)

### ESP32 → L298N

| ESP32 GPIO | L298N Pin | Function |
|----------|----------|----------|
| GPIO 16 | IN1 | Motor A Direction |
| GPIO 17 | IN2 | Motor A Direction |
| GPIO 18 | IN3 | Motor B Direction |
| GPIO 19 | IN4 | Motor B Direction |
| GPIO 5  | ENA | Motor A Speed (PWM) |
| GPIO 4  | ENB | Motor B Speed (PWM) |
| GND | GND | Common Ground |

---

### L298N → Motors

| L298N Output | Motor |
|-------------|------|
| OUT1 & OUT2 | Left DC Motor |
| OUT3 & OUT4 | Right DC Motor |

---

## 🔋 Power Supply

- Battery + (7–12V) → L298N `+12V`
- Battery – → L298N `GND`
- ESP32 `GND` → L298N `GND` (Common Ground mandatory)
- ESP32 powered via USB or 5V pin

⚠️ Remove **ENA & ENB jumper caps** on L298N for PWM control.

---

## 🌐 WiFi Configuration

Update WiFi credentials in the code if required:

```cpp
const char* ssid = "Enter the SSID";
const char* password = "Enter the Password";

## 👤 Author

**Hardik Thakur**  
B.Tech Computer Science Engineering (CSE)  
Specialization: IoT & Embedded Systems  
Chandigarh University  