
# 🐠 Smart IoT Aquarium System

*An automated real-time monitoring and control solution for intelligent aquarium management.*

---

<p align="center">
  <img src="https://img.shields.io/badge/IoT-ESP32-blue?style=for-the-badge">
  <img src="https://img.shields.io/badge/Platform-Blynk-green?style=for-the-badge">
  <img src="https://img.shields.io/badge/Language-Arduino%20C++-orange?style=for-the-badge">
  <img src="https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge">
</p>

---

## 📌 Project Overview

The **Smart IoT Aquarium System** automates essential aquarium tasks including feeding, lighting, temperature regulation, and water-quality monitoring.
Using an ESP32 microcontroller with cloud connectivity via **Blynk**, users can remotely track real-time data, receive alerts, and override actuators from anywhere.

This project demonstrates a practical smart home IoT application combining hardware, software, and cloud integration.

---

## 🚀 Features

### 🔍 Real-Time Monitoring

Monitors key aquarium parameters:

* **Temperature (DS18B20)**
* **Turbidity (water clarity)**
* **Light intensity (BH1750)**
* **Water level**

### 🍽️ Automated Feeding System

* Servo-controlled food dispenser
* Scheduled feeding times
* Manual override via mobile app

### 💡 Intelligent Lighting Control

* LED strip brightness adjusts based on ambient light
* Maintains natural day-night cycles

### 📲 Remote Monitoring & Alerts

* Live sensor dashboard in the Blynk app
* Push/email notifications for unsafe conditions
* Full control over actuators

### ⚠️ Instant Alerts for:

* Temperature fluctuations
* Low water levels
* High turbidity (dirty water)
* Environmental abnormalities

---

## 🧩 System Architecture

<p align="center">
  <img width="4311" height="3003" alt="IOT_project" src="https://github.com/user-attachments/assets/48f46e4b-cd05-4998-99e1-8d859ace650d" />
</p>

---

## 🔧 Hardware Components

| Component              | Purpose                               |
| ---------------------- | ------------------------------------- |
| **ESP32**              | Data processing + cloud communication |
| **DS18B20**            | Temperature monitoring                |
| **Turbidity Sensor**   | Water clarity detection               |
| **BH1750**             | Light level measurement               |
| **Water Level Sensor** | Level monitoring                      |
| **Servo Motor**        | Automated fish feeder                 |
| **LED Strip**          | Smart lighting                        |
| **LM2596**             | Buck converter for voltage regulation |
| **LM7812**             | Linear regulator                      |
| **IRLZ44N MOSFET**     | LED power control                     |

---

## 🛠️ Software & Tools

* **Arduino IDE** – ESP32 programming
* **Blynk IoT Platform** – Cloud dashboard, alerts, automation
* **C++ (Arduino)** – Firmware
* **IoT Cloud** – Data logging and notifications

---

## 🧪 Methodology

### 1️⃣ Sensor Data Collection

Sensors measure environmental conditions at fixed intervals.

### 2️⃣ Data Transmission

ESP32 pushes all values to the cloud via WiFi.

### 3️⃣ Actuator Response

Decisions made based on real-time conditions:

* Feed fish
* Adjust lighting
* Send alerts

### 4️⃣ User Interaction

Through the Blynk mobile app:

* View live data
* Control devices
* Override feeding and lighting

---

## 📈 Advantages

* ⏱️ Fully automated feeding
* 👁️ Real-time monitoring accessible anywhere
* 🚨 Immediate alerts for anomalies
* 🔁 Replaceable components
* 🌙 Adaptive lighting even in low-light environments
* 🧰 Easily expandable for more sensors/features

---

## ⚠️ Challenges

* Accurate threshold calibration limitations
* Environmental interference during sensor calibration
* Low-quality jumper wires causing connection issues
* System fully offline during power cuts
* Durability issues for submerged sensors

---

## 📸 Project Images

Add your real project photos here:

<p align="center">
```
<img width="852" height="409" alt="image" src="https://github.com/user-attachments/assets/0684a736-297a-45b0-aa62-6f214335e5c1" />
<img width="403" height="270" alt="image" src="https://github.com/user-attachments/assets/e3c1d847-d104-4c61-910b-ea87a5eba372" />
![2](https://github.com/user-attachments/assets/87c46f43-0001-4401-8271-97ea57ffda26)
![3](https://github.com/user-attachments/assets/7e722340-8468-4721-a9fe-df7856d7fa0d)
</p>

```
</p>

<br>


## ⭐ Support the Project

If you found this project useful, consider giving the repo a **⭐ star** to support the team!

---
