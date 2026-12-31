# Live Soldier Health Monitoring System

An ESP32-based embedded monitoring prototype integrating sensor interfacing, GPS tracking, GSM communication and IoT cloud connectivity.

The system collects environmental and motion-related data, sends sensor information to the Ubidots cloud platform over Wi-Fi, and responds to SMS-based location requests.

**Developed as a Final Year B.E. Electronics and Telecommunication Engineering Project** at P.E.S. Modern College of Engineering, Pune (2025–2026), by a team of three.

---

## Project Overview

The project demonstrates an embedded monitoring system using ESP32 and multiple hardware modules.

The ESP32 acts as the central controller and interfaces with sensors, a GPS receiver and a GSM module. Sensor readings are transmitted to the Ubidots cloud platform, while the SIM800L module provides SMS-based communication.

A web dashboard is also developed to display monitoring information and demonstrate the system interface.

## System Architecture

```mermaid
flowchart TD
    A[ESP32 Microcontroller]

    B[MAX30102]
    C[MPU6050]
    D[LM35]
    E[MQ135]
    F[NEO-6M GPS]
    G[SIM800L GSM]

    B -->|I2C| A
    C -->|I2C| A
    D -->|Analog| A
    E -->|Analog| A
    F -->|UART| A
    G <-->|UART| A

    A -->|Wi-Fi / HTTP| H[Ubidots Cloud]
    H --> I[Web Dashboard]
    G --> J[SMS Location Response]
```

## Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main microcontroller and Wi-Fi connectivity |
| MAX30102 | Finger detection using IR readings |
| MPU6050 | Acceleration and motion sensing |
| LM35 | Temperature measurement |
| MQ135 | Gas sensing |
| NEO-6M GPS | GPS location acquisition |
| SIM800L | GSM communication and SMS |
| Custom PCB | Hardware integration |

## Pin Connections

| Module | Interface | ESP32 Pin |
|---|---|---|
| MAX30102 | I²C SDA | GPIO 21 |
| MAX30102 | I²C SCL | GPIO 22 |
| MPU6050 | I²C SDA | GPIO 21 |
| MPU6050 | I²C SCL | GPIO 22 |
| LM35 | Analog Output | GPIO 34 |
| MQ135 | Analog Output | GPIO 35 |
| NEO-6M | UART2 RX | GPIO 16 |
| NEO-6M | UART2 TX | GPIO 17 |
| SIM800L | UART1 RX | GPIO 26 |
| SIM800L | UART1 TX | GPIO 27 |

## Communication Protocols

- **I²C:** Communication with MAX30102 and MPU6050.
- **UART:** Serial communication with NEO-6M GPS and SIM800L GSM modules.
- **Wi-Fi:** Wireless connectivity through ESP32.
- **HTTP:** Sending sensor data to the Ubidots cloud platform.
- **GSM/SMS:** Receiving location requests and sending status information.

## Working Principle

1. The ESP32 initializes the connected sensors and communication modules.
2. Temperature is measured using LM35, while the MQ135 provides a raw gas sensor reading.
3. The MPU6050 provides acceleration data, which is used to calculate acceleration magnitude and detect changes in motion.
4. The NEO-6M GPS module provides latitude and longitude when a valid GPS fix is available.
5. The MAX30102 IR reading is used for finger detection. BPM and SpO₂ values in the current firmware are simulated placeholders.
6. Sensor information is transmitted to Ubidots through Wi-Fi using HTTP at approximately 10-second intervals.
7. When an SMS containing the `LOC` command is received, the ESP32 temporarily switches off Wi-Fi and sends an SMS containing available GPS and sensor information.
8. After the SMS operation, Wi-Fi is re-enabled and normal cloud communication resumes.

## Implemented Features

- ESP32-based sensor interfacing and data acquisition.
- Temperature measurement using LM35.
- Raw gas sensor data acquisition using MQ135.
- Motion monitoring using MPU6050.
- Acceleration magnitude calculation in m/s².
- GPS location acquisition using NEO-6M.
- Cloud data transmission using HTTP and Ubidots.
- SMS-based location request using SIM800L.
- Web-based monitoring dashboard.
- Custom PCB design and manufacturing files.

## Project Screenshots

### Hardware Prototype

<p align="center">
  <img src="images/prototype.jpg" alt="Hardware Prototype" width="450">
</p>

### Custom PCB Design

<p align="center">
  <img src="images/pcb_render.jpg" alt="PCB 3D Render" width="400">
</p>

<p align="center">
  <img src="images/pcb_layout.jpg" alt="PCB Layout" width="400">
</p>

### IoT Cloud Dashboard

<p align="center">
  <img src="images/ubidots_dashboard.png" alt="Ubidots Dashboard" width="550">
</p>

### Web Monitoring Dashboard

<p align="center">
  <img src="images/web_dashboard.png" alt="Web Dashboard" width="550">
</p>

### SMS Location Response

<p align="center">
  <img src="images/sms_reply.png" alt="SMS Reply" width="250">
</p>

## Software and Technologies

- Embedded C/C++
- ESP32
- Arduino IDE
- UART and I²C
- Wi-Fi and HTTP
- GSM and GPS
- Ubidots IoT Platform
- HTML, CSS and JavaScript
- PCB Design and Gerber Files

## Repository Structure

```text
Live-Soldier-Health-Monitoring-System/
│
├── firmware/
│   └── soldier_health_monitor/
│       └── soldier_health_monitor.ino
│
├── hardware/
│   └── gerbers/
│       └── PCB manufacturing files
│
├── images/
│   ├── prototype.jpg
│   ├── pcb_render.jpg
│   ├── pcb_layout.jpg
│   ├── ubidots_dashboard.png
│   ├── web_dashboard.png
│   └── sms_reply.png
│
├── index.html
├── style.css
├── app.js
└── README.md
```

## Setup and Execution

1. Install Arduino IDE and configure the ESP32 board package.
2. Install the required libraries:
   - TinyGPSPlus
   - MPU6050 library providing `MPU6050.h`
   - SparkFun MAX3010x library
3. Create a local `secrets.h` file inside `firmware/soldier_health_monitor/` containing your Wi-Fi credentials, Ubidots token and configured phone number.
4. Open `soldier_health_monitor.ino` in Arduino IDE.
5. Configure the hardware connections according to the pin table.
6. Upload the firmware to the ESP32.
7. Open Serial Monitor at 115200 baud to observe sensor readings and system status.
8. Configure the Ubidots device and dashboard to view the incoming data.

**Important:** Do not upload your actual `secrets.h` file or credentials to GitHub.

## Current Limitations

- BPM and SpO₂ values are simulated placeholders and are not actual physiological measurements.
- MAX30102 is currently used for IR-based finger detection.
- MQ135 readings are raw ADC values and are not calibrated to gas concentration in ppm.
- The dashboard uses live device data for one unit; other units display simulated demonstration data.
- A dedicated fall-detection algorithm has not been implemented.
- Automatic emergency SMS alerts are not implemented.
- GPS availability and accuracy depend on satellite reception conditions.

## Future Improvements

- Implement actual heart-rate and SpO₂ measurement processing.
- Develop a dedicated fall-detection algorithm using MPU6050 data.
- Calibrate the MQ135 sensor for meaningful gas concentration measurements.
- Implement automatic emergency notifications.
- Improve GPS reliability and overall power management.

---

**Project Type:** Embedded Systems and IoT

**Academic Project:** Final Year B.E. Electronics and Telecommunication Engineering

**Team Size:** 3 Members
