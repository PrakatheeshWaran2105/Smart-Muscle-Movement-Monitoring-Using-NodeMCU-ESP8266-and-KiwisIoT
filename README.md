# Smart Muscle Movement Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Project Overview

Smart Muscle Movement Monitoring is an IoT-based project that detects physical movement using an MPU6050 accelerometer and gyroscope sensor with a NodeMCU ESP8266.

The system calculates approximate movement intensity and classifies it into four levels: NORMAL, LOW, MODERATE, and HIGH.

A green LED indicates normal movement, while a red LED and buzzer provide an alert when high movement intensity is detected. The sensor readings and movement status are also transmitted to the KiwisIoT cloud platform through Wi-Fi.

**Note:** This project monitors physical movement. It does not measure electrical muscle activity (EMG), muscle strength, or provide medical diagnosis.

## Features

- Real-time movement detection using MPU6050.
- Three-axis acceleration monitoring.
- Approximate movement intensity calculation.
- Four-level movement classification.
- Green and red LED indicators.
- Buzzer alert for high movement intensity.
- Wireless data transmission using ESP8266.
- Remote monitoring through the KiwisIoT dashboard.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| MPU6050 Accelerometer and Gyroscope | 1 |
| Active Buzzer | 1 |
| Red LED | 1 |
| Green LED | 1 |
| 220Ω Resistors | 2 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- ESP8266WiFi Library
- Wire Library
- KiwisIoT Library
- KiwisIoT Account

## Circuit Connections

### MPU6050 to NodeMCU ESP8266

| MPU6050 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

### Active Buzzer to NodeMCU ESP8266

| Buzzer Pin | NodeMCU Pin |
|---|---|
| Positive (+) | D7 |
| Negative (-) | GND |

Use a suitable transistor driver if the buzzer current exceeds the safe GPIO output rating.

### Red LED to NodeMCU ESP8266

| LED Pin | NodeMCU Pin |
|---|---|
| Anode (+) | D5 through 220Ω resistor |
| Cathode (-) | GND |

### Green LED to NodeMCU ESP8266

| LED Pin | NodeMCU Pin |
|---|---|
| Anode (+) | D6 through 220Ω resistor |
| Cathode (-) | GND |

## Working Principle

1. The MPU6050 measures acceleration along the X, Y, and Z axes.
2. The NodeMCU ESP8266 reads the sensor data using I2C communication.
3. The program calculates the acceleration magnitude.
4. Movement intensity is estimated by comparing the acceleration magnitude with the stationary gravity value.
5. The system classifies the movement into NORMAL, LOW, MODERATE, or HIGH.
6. The green LED indicates normal or lower movement levels.
7. The red LED and buzzer activate when high movement intensity is detected.
8. The NodeMCU sends the sensor readings and movement status to KiwisIoT.

## Movement Classification

| Movement Level | Description |
|---|---|
| NORMAL | Very low movement |
| LOW | Slight movement |
| MODERATE | Medium movement |
| HIGH | High movement intensity |

The classification thresholds are experimental and should be calibrated according to the sensor's mounting position and application.

## KiwisIoT Dashboard Configuration

Create a dashboard in the KiwisIoT platform and configure the following channels.

| Channel | Parameter | Description |
|---|---|---|
| 0 | Movement Intensity | Approximate movement intensity |
| 1 | Movement Level | 0 = NORMAL, 1 = LOW, 2 = MODERATE, 3 = HIGH |
| 2 | Movement Status | 0 = No Movement, 1 = Movement |
| 3 | Alert Status | 0 = Normal, 1 = Alert |

These channel numbers must match the values configured in the Arduino code.

## Arduino Code Setup

1. Install the Arduino IDE.
2. Install the ESP8266 board package.
3. Install the required libraries.
4. Open the Arduino source code.
5. Enter your Wi-Fi network name and password.
6. Configure the KiwisIoT device or dashboard details required by your installed library.
7. Select the NodeMCU ESP8266 board.
8. Select the correct COM port.
9. Upload the code.

Open the Serial Monitor at **115200 baud** to view movement readings and system status.

## Output

The system provides three types of output:

- **Serial Monitor:** Displays movement intensity and movement classification.
- **LED Indicators:** Shows normal and high movement conditions.
- **Buzzer:** Provides an alert during high movement intensity.
- **KiwisIoT Dashboard:** Displays remotely transmitted movement information.

## Applications

- Physical movement monitoring prototypes
- Basic activity observation
- Wearable movement-monitoring demonstrations
- Educational IoT projects
- Accelerometer-based movement detection
- Remote sensor monitoring

## Limitations and Safety

- The MPU6050 detects physical movement, not electrical muscle signals.
- The project is not a medical monitoring or diagnostic device.
- Movement readings depend on sensor placement and calibration.
- The movement thresholds may need adjustment during testing.
- Use a suitable driver for a buzzer that exceeds the GPIO current rating.

## Conclusion

Smart Muscle Movement Monitoring demonstrates how NodeMCU ESP8266, MPU6050, and KiwisIoT can be integrated to build an IoT-based movement detection system.

The project combines sensor monitoring, movement classification, LED indicators, buzzer alerts, and cloud-based visualization in a simple prototype.

## Project Links:https://www.hackster.io/prakatheesh2105/smart-muscle-movement-monitoring-using-esp8266-and-kiwisiot-c39408

- **KiwisIoT Platform:** https://kiwisiot.in/
- **GitHub – KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects
