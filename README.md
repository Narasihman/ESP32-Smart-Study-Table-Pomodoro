# *📚 ESP32 Smart Study Table – Pomodoro & Focus Assistant*
ESP32-based Smart Study Desk with Pomodoro timer, ultrasonic presence detection, capacitive touch control, OLED interface, and temperature-based hydration reminders.

# Topics 
esp32, embedded-systems, arduino-ide, pomodoro-timer, iot, hc-sr04, dht11, ssd1306-oled, smart-desk, electronics

# *Description*

An ESP32-based Smart Study Table designed to improve study productivity using the **Pomodoro Technique**. This embedded system integrates ultrasonic presence detection, capacitive touch control, temperature monitoring, an OLED display, and audio alerts to create an interactive and distraction-aware study environment.

---

## 📌 1. Project Overview

The Smart Study Table is an embedded electronics project designed to encourage focused study sessions and improve time management.

The system uses an ESP32 microcontroller to control multiple sensors and output devices. It monitors the user's presence near the study desk, manages Pomodoro study sessions, displays real-time information, and provides alerts based on environmental conditions.

The main objective is to develop a smart hardware-based study assistant without depending on a smartphone or external application.

---

## ✨ 2. Key Features

- **Pomodoro Timer:** Implements a 25-minute focused study session.
- **Ultrasonic Presence Detection:** HC-SR04 monitors whether the student is present near the desk.
- **Smart Focus Alert:** Detects consecutive absence readings and activates an audio alert.
- **Capacitive Touch Control:** TTP223 enables system activation, starting, pausing, and resuming study sessions.
- **OLED Display:** SSD1306 displays timer information, system status, and notifications.
- **Temperature Monitoring:** DHT11 monitors the surrounding temperature.
- **Hydration Reminder:** Displays a hydration reminder when the temperature exceeds 31°C.
- **Audio Feedback:** Active buzzer provides alerts and user interaction feedback.
- **Non-Blocking Execution:** Uses the `millis()` function to manage timing without unnecessarily blocking other operations.

---

## 🛠️ 3. Hardware Components

| S.No | Component | Specification | Purpose |
|---|---|---|---|
| 1 | Microcontroller | ESP32 WROOM-32 | Main processing unit |
| 2 | OLED Display | 0.96-inch SSD1306 I2C | Visual interface |
| 3 | Ultrasonic Sensor | HC-SR04 | Presence detection |
| 4 | Temperature Sensor | DHT11 | Temperature monitoring |
| 5 | Touch Sensor | TTP223 | User input |
| 6 | Buzzer | Active Buzzer | Audio alerts |
| 7 | Resistors | 1kΩ and 2kΩ | Echo voltage divider |
| 8 | Connecting Wires | Jumper Wires | Hardware interfacing |

---

## 🔌 4. Pin Connections

| Component | Module Pin | ESP32 GPIO |
|---|---|---|
| OLED Display | SDA | GPIO 21 |
| OLED Display | SCL | GPIO 22 |
| OLED Display | VCC | 3.3V |
| OLED Display | GND | GND |
| DHT11 | DATA | GPIO 4 |
| DHT11 | VCC | 3.3V |
| DHT11 | GND | GND |
| TTP223 | SIG | GPIO 15 |
| TTP223 | VCC | 3.3V |
| TTP223 | GND | GND |
| Active Buzzer | Positive | GPIO 19 |
| Active Buzzer | Negative | GND |
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 18 (Voltage Divider) |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |

**Hardware Safety Note:**

The HC-SR04 Echo pin produces a 5V signal. Since ESP32 GPIO pins are not 5V tolerant, a voltage divider using 1kΩ and 2kΩ resistors is used to reduce the voltage before connecting it to GPIO 18.

All modules share a common ground.

---

## 🔄 5. System Workflow

![ESP32 Smart Study Table Workflow](Workflow.png)

### Working Process

**Step 1 – Power ON**

The ESP32 initializes the connected sensors and OLED display.

**Step 2 – System Activation**

The OLED displays a touch prompt. The user touches the TTP223 sensor to activate the system and initiate the welcome sequence.

**Step 3 – Environmental Monitoring**

The DHT11 measures the surrounding temperature. If the temperature exceeds 31°C, a hydration reminder is displayed.

**Step 4 – Start Study Session**

A subsequent touch input starts the 25-minute Pomodoro countdown.

**Step 5 – Presence Detection**

The HC-SR04 ultrasonic sensor checks the user's presence at regular 5-second intervals.

**Step 6 – Focus Alert**

If two consecutive readings indicate that the user is outside the configured distance range, the system activates the buzzer and displays a focus warning.

**Step 7 – Pause and Resume**

The TTP223 touch sensor allows the user to pause or resume the active study session.

**Step 8 – Session Completion**

The system provides feedback when the study timer reaches completion.

---

## 📷 6. Circuit Diagram

The following circuit diagram illustrates the hardware interfacing between the ESP32 and the connected electronic components.

![ESP32 Smart Study Table Circuit Diagram](Circuit%20(3).png)

---

## 💻 7. Software Requirements

- Arduino IDE
- ESP32 Board Package
- Embedded C++ / Arduino Programming

### Required Libraries

Install these libraries through the Arduino IDE Library Manager:

1. Adafruit SSD1306
2. Adafruit GFX Library
3. DHT Sensor Library (Adafruit)
4. Adafruit Unified Sensor

---

## 📂 8. Repository Structure

```text
ESP32-Smart-Study-Table-Pomodoro/
│
├── Code/
│   └── Smart_Study_Table.ino
│
├── Common_Mistakes/
│   └── Troubleshooting Documentation
│
├── Connections/
│   └── Hardware Connection Documentation
│
├── Visuals/
│   └── Prototype Images
│
├── Circuit (3).png
├── Workflow.png
└── README.md
```

---

## 🎯 9. Project Objectives

- Develop a hardware-based Pomodoro study assistant.
- Understand ESP32 GPIO interfacing and sensor integration.
- Implement non-blocking timing using the `millis()` function.
- Integrate multiple sensors and output devices.
- Develop practical embedded C++ programming skills.
- Apply real-world electronics and embedded systems concepts.

---

## 🔮 10. Future Improvements

- Customizable Pomodoro study and break durations.
- Daily study session tracking.
- Improved environmental monitoring.
- Compact custom PCB implementation.
- Battery-powered portable operation.
- Productivity statistics and session history.

---

## 👨‍💻 11. Developer Information

**Developed by:** Narasihman K C

**Department:** Electronics and Communication Engineering

**Project Domain:** Embedded Systems | ESP32 | Arduino Programming | Hardware Integration

---

⭐ If you find this project interesting, consider giving this repository a star!

*Built as a practical embedded systems project to combine electronics, programming, and productivity-focused hardware design.*
