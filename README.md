# Live Soldier Health Monitoring System

ESP32-based wearable prototype that reads temperature, gas level, motion and GPS location,
sends the data to the Ubidots cloud over Wi-Fi, and replies with a status SMS on request.
B.E. (E&TC) final-year project by a team of three, P.E.S. Modern College of Engineering, Pune (2025-26).

![Prototype](images/prototype.jpg)

## Features
- Sensor data posted to Ubidots over HTTP about every 10 seconds
- SMS command: send `LOC` to the device and it replies with location (Google Maps link) and sensor values
- Motion detection from changes in MPU6050 acceleration
- Web dashboard (`index.html`, `app.js`, `style.css`)
- Custom PCB

## Screenshots
**Web dashboard.** Unit 01 is linked to the device (shown with no finger on the sensor). The other units are simulated demo data.

<img src="images/web_dashboard.png" alt="Web dashboard" width="600">

**Ubidots cloud dashboard.** Data received from the device. BPM and SpO2 are simulated values, and gas is the raw ADC reading.

<img src="images/ubidots_dashboard.png" alt="Ubidots dashboard" width="600">

**SMS reply** to the `LOC` command.

<img src="images/sms_reply.png" alt="SMS reply" width="300">


## Hardware
| Module | Purpose | ESP32 pins |
|---|---|---|
| ESP32 | Main controller, Wi-Fi | - |
| MAX30102 | Finger detection (I2C) | SDA 21, SCL 22 |
| MPU6050 | Acceleration (I2C) | SDA 21, SCL 22 |
| LM35 | Temperature | GPIO 34 |
| MQ135 | Gas level (raw ADC value) | GPIO 35 |
| NEO-6M | GPS (UART2) | RX 16, TX 17 |
| SIM800L | SMS (UART1) | RX 26, TX 27 |

![PCB render](images/pcb_render.jpg)

PCB manufacturing files are in `hardware/gerbers/`.

## Setup
1. In Arduino IDE, install the ESP32 board package and the libraries: TinyGPSPlus, an MPU6050 library providing `MPU6050.h`, and SparkFun MAX3010x.
2. In `firmware/soldier_health_monitor/`, copy `secrets.example.h` to `secrets.h` and fill in your values.
3. Upload `soldier_health_monitor.ino` and open the Serial Monitor at 115200 baud.

## Limitations
- **Heart rate and SpO2 values are simulated placeholders**, not measurements.
- The dashboard takes one unit's data from Ubidots; the other units are simulated for demonstration.
- Gas readings are uncalibrated (not ppm).
- There is no dedicated fall-detection algorithm or automatic SMS alert.

## Future work
Real heart rate and SpO2 processing, fall detection with automatic alerts, gas sensor calibration.
