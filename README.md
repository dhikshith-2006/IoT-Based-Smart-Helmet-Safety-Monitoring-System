# 🪖 IoT-Based Smart Helmet Safety Monitoring System

An IoT-enabled Smart Helmet Safety Monitoring System designed to enhance worker safety in industrial and hazardous environments. The system continuously monitors environmental conditions such as combustible gas leakage, fire hazards, temperature, and humidity while verifying helmet usage. It is powered by an ESP32 microcontroller and features a custom-designed two-layer PCB created using KiCad.

The helmet provides real-time alerts through an active buzzer, displays sensor information on a 16×2 I2C LCD, and hosts a wireless web dashboard using the ESP32 SoftAP mode for local monitoring.

---

# 📸 Project Images

## Physical Prototype

<p align="center">
  <img src="Images/Smart_Helmet_Physical.jpg" width="500">
</p>

## KiCad Schematic

<p align="center">
  <img src="Images/Schematic.jpg" width="700">
</p>

## KiCad 2D PCB Layout

<p align="center">
  <img src="Images/PCB_Layout.jpg" width="700">
</p>

## KiCad 3D PCB Render

<p align="center">
  <img src="Images/PCB_3D_Render.png" width="700">
</p>

---

# 🚀 Features

- 🪖 Helmet wear detection using an IR sensor
- 🔥 Flame detection for fire hazard monitoring
- ⛽ MQ-6 gas sensor for combustible gas leak detection
- 🌡️ Temperature and humidity monitoring using DHT11
- 📟 16×2 I2C LCD for real-time status display
- 📶 ESP32 SoftAP-based wireless monitoring dashboard
- 🔊 Active buzzer alarm using a 2N2222 transistor driver
- ⚡ Custom-designed 2-layer PCB developed in KiCad 8

---

# 🛠 Hardware Components

| Component | Purpose |
|-----------|---------|
| ESP32 Dev Board | Main Controller |
| MQ-6 Gas Sensor | Gas Leak Detection |
| Flame Sensor | Fire Detection |
| IR Sensor | Helmet Wear Detection |
| DHT11 | Temperature & Humidity Monitoring |
| 16×2 LCD (I2C) | Display |
| Active Buzzer | Audio Alert |
| 2N2222 NPN Transistor | Buzzer Driver |
| Resistors | Pull-up & Current Limiting |
| Custom PCB | Designed using KiCad |

---

# ⚙️ Software & Tools

- Arduino IDE
- ESP32 Board Package
- KiCad 8.0
- Embedded C++
- HTML
- CSS
- JavaScript
- WiFi Library
- WebServer Library
- DHT Library
- LiquidCrystal_I2C Library

---

# 📂 Project Structure

```text
IoT-Based-Smart-Helmet-Safety-Monitoring-System/
│
├── Firmware/
│   └── Smart_Helmet.ino
│
├── Hardware/
│   ├── Smart_Helmet.kicad_sch
│   ├── Smart_Helmet.kicad_pcb
│   └── Gerber/
│
├── Images/
│   ├── Smart_Helmet_Physical.jpg
│   ├── Schematic.jpg
│   ├── PCB_Layout.jpg
│   └── PCB_3D_Render.png
│
└── README.md
```

---

# 📡 System Overview

The ESP32 continuously reads data from all connected sensors.

- IR Sensor verifies helmet usage.
- MQ-6 detects combustible gases.
- Flame Sensor detects nearby fire.
- DHT11 measures temperature and humidity.
- LCD displays live sensor values.
- ESP32 hosts a local Wi-Fi network.
- Users can monitor sensor data through a web browser.
- Buzzer activates whenever hazardous conditions are detected.

---

# 💻 Installation

## 1. Install Arduino IDE

Download and install Arduino IDE 2.x.

---

## 2. Install ESP32 Board

Open

```
Boards Manager
```

Search

```
ESP32
```

Install

```
Espressif ESP32
```

---

## 3. Install Required Libraries

Install the following libraries from the Library Manager:

- DHT Sensor Library
- Adafruit Unified Sensor
- LiquidCrystal_I2C

The following are included with the ESP32 package:

- WiFi.h
- WebServer.h

---

# ▶ Upload the Firmware

1. Open

```
Firmware/Smart_Helmet.ino
```

2. Select

```
ESP32 Dev Module
```

3. Choose the correct COM Port.

4. Click

```
Upload
```

---

# 🌐 Access the Web Dashboard

Power the ESP32.

Connect to

```
SSID:
Smart_Helmet_AP

Password:
12345678
```

Open your browser and visit

```
http://192.168.4.1
```

The dashboard displays real-time monitoring information.

---

# 🖥 PCB Design

The custom PCB was designed using **KiCad 8.0**.

Features include:

- Two-layer PCB
- Through-hole component footprints
- Sensor connector headers
- ESP32 header sockets
- Dedicated buzzer driver circuit
- Mounting holes for enclosure integration

---

# 📦 PCB Manufacturing

Generate the Gerber files from KiCad and upload the compressed Gerber ZIP file to any PCB fabrication service such as:

- JLCPCB
- PCBWay
- Seeed Studio Fusion

Recommended specifications:

- 2 Layers
- FR-4 Material
- 1.6 mm Thickness
- 1 oz Copper
- HASL Surface Finish

---

# 🔮 Future Improvements

- Cloud-based IoT monitoring
- GPS location tracking
- GSM emergency notifications
- Battery level monitoring
- Mobile application support
- OTA firmware updates
- Industrial-grade sensors

---

# 👨‍💻 Author

**Dhikshith**

B.E. Electronics and Communication Engineering  
Rajalakshmi Institute of Technology

---

# 📄 License

This project is intended for educational and research purposes.

---
