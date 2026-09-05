# 🤖 AI-Powered Smart Home & Garden Automation Robot

<p align="center">
  A voice-controlled smart home and garden automation system built on an <b>ESP32-S3 + ESP8266 two-tier architecture</b>, powered by the open-source <b>Xiaozhi ESP32</b> AI voice assistant and the <b>Model Context Protocol (MCP)</b>.
</p>

<p align="center">
  <a href="README.md">English</a> ·
  <a href="docs/README_zh.md">中文</a> ·
  <a href="docs/README_ja.md">日本語</a>
</p>

---

## 📸 Project Image

<p align="center">
  <img src="images/hardware-prototype.png" alt="AI Powered Smart Home and Garden Automation Robot - hardware prototype" width="750">
</p>

<p align="center"><i>Working prototype: laser-cut smart-home enclosure, breadboard sensor circuit, ESP32-S3 and ESP8266 boards, relay modules, LCD, OLED, and irrigation tubing.</i></p>


## 💡 Concept

This project combines **Artificial Intelligence, Robotics, IoT, Voice Recognition, Environmental Monitoring, Home Automation, and Smart Irrigation** into a single practical platform.

The system is split into two cooperating layers:

- **ESP32-S3 (AI Layer)** — wake-word detection, speech recognition, cloud LLM reasoning, MCP tool calling, OLED status display, and voice-controlled lamps/pump.
- **ESP8266 ESP-12E (Automation Layer)** — independent local controller for temperature, humidity, flame detection, gas detection, soil moisture, irrigation, exhaust fan, buzzer alarms, and LCD display.

The two boards talk to each other over **UART**. The core design principle is:

> **Cloud AI for intelligent interaction + Local automation for reliability and safety.**

Because the ESP8266 runs independently, flame detection, gas detection, irrigation, and alarm functions keep working even if Wi‑Fi or the AI service goes down.

```text
                         ┌─────────────────────────────┐
                         │            USER             │
                         │        Voice Command        │
                         └──────────────┬──────────────┘
                                        │
                                        ▼
                         ┌─────────────────────────────┐
                         │          ESP32-S3           │
                         │                             │
                         │  Wake Word Detection        │
                         │  INMP441 Microphone         │
                         │  Xiaozhi AI + Cloud LLM     │
                         │  MCP Tool Calling           │
                         │  MAX98357A Audio Output     │
                         │  SSD1306 OLED Display       │
                         │  Lamp Control               │
                         └──────────────┬──────────────┘
                                        │
                                   UART TX / RX
                                        │
                                        ▼
                         ┌─────────────────────────────┐
                         │      ESP8266 (ESP-12E)      │
                         │                             │
                         │  DHT11 (Temp / Humidity)    │
                         │  Flame Sensor               │
                         │  MQ2 Gas Sensor             │
                         │  Soil Moisture Sensor       │
                         │  16x2 I2C LCD               │
                         │  Water Pump Relay           │
                         │  Exhaust Fan Relay          │
                         │  Active Buzzer              │
                         └─────────────────────────────┘
```

---

## 📖 Short Description

Users can control the system with natural voice commands, for example:

```text
Turn on lamp 1
Turn off lamp 1
Turn on lamp 2
Turn off lamp 2
Water the plant
Stop the water pump
What is the temperature?
What is the humidity?
What is the soil moisture?
```

The ESP32-S3 captures speech through an INMP441 microphone, sends it through the Xiaozhi AI pipeline (wake word → ASR → cloud LLM → MCP tool call), and executes the resulting action. Meanwhile the ESP8266 continuously runs its own local sensing-and-safety loop, independent of the cloud connection.

---

## 📁 Repository layout

```text
.
├── README.md                          project overview (this file)
├── LICENSE
├── AGENTS.md                          Xiaozhi / ESP-IDF contributor notes
├── CMakeLists.txt                     ESP-IDF project entry (must stay at root)
├── sdkconfig*                         ESP-IDF board defaults (must stay at root)
├── docs/                              extra language READMEs
├── images/                            prototype photos and diagrams
└── firmware/
    ├── esp32-s3-ai/                   Xiaozhi + MCP AI-layer setup codes
    └── esp8266-sensor-hub/            Arduino sensor / safety / irrigation sketch
```

---
## Core Structure 

<p align="center">
  <img src="images/core-structure.png" alt="AI Powered Smart Home and Garden Automation Robot - core structure" width="750">
</p>

---

## ⚙️ Main Features

### 🧠 AI Voice Assistant
- Natural-language voice control
- Wake-word activation
- Voice input via INMP441 microphone
- Cloud-based speech recognition
- LLM-based reasoning and intent understanding
- Text-to-speech spoken responses
- Built on the open-source **Xiaozhi ESP32** framework
- **Model Context Protocol (MCP)** tool calling
- Voice-controlled lamps and water pump
- Voice-based sensor-status queries

### 💡 Smart Home Automation
- Two relay-controlled lamps
- Voice ON/OFF control (`Turn on lamp 1`, `Turn off lamp 2`, etc.)
- Spoken confirmation after each command

### 🌱 Smart Garden Automation
- Continuous soil-moisture monitoring
- Automatic pump activation when soil is dry
- Manual voice-controlled irrigation (`Water the plant`, `Stop the water pump`)

```text
Soil Moisture Sensor
        │
        ▼
   Is Soil Dry?
     /       \
   YES        NO
    │          │
    ▼          ▼
 Pump ON    Pump OFF
```

### 🔥 Safety Automation (runs fully offline)
- Flame detection → buzzer alarm
- Combustible/smoke gas detection (MQ2) → buzzer + exhaust fan
- Runs independently of Wi-Fi, cloud AI, and the ESP32-S3

```text
Flame Detected ──► Buzzer ON

Gas Above Threshold ──┬──► Buzzer ON
                       └──► Exhaust Fan ON
```

### 🌡️ Environmental Monitoring
| Sensor | Function |
|---|---|
| DHT11 | Temperature & humidity |
| Flame Sensor | Flame detection |
| MQ2 Gas Sensor | Combustible/smoke gas detection |
| Soil Moisture Sensor | Soil moisture detection |

### 🖥️ Dual Display System
- **SSD1306 OLED** (ESP32-S3): assistant status, connection state, notifications
- **16x2 I2C LCD** (ESP8266): temperature, humidity, soil moisture, sensor/automation status

---

## 🔩 Hardware Components

| Component | Function |
|---|---|
| ESP32-S3 Development Board | Main controller running the Xiaozhi AI voice assistant firmware (ESP-IDF) |
| ESP8266 (ESP-12E) | Independent sensor and automation controller |
| INMP441 I2S Microphone | Captures voice input for wake-word detection and speech recognition |
| MAX98357A I2S Amplifier + Speaker | Converts the assistant's digital speech response into audible sound |
| SSD1306 0.96" OLED Display | Shows assistant status, notifications, and connection state |
| 2-Channel Relay Module (active-low) | Switches two household lamps on/off via voice command |
| DHT11 Sensor | Measures ambient temperature and humidity |
| Flame Sensor Module | Detects the presence of open flame for fire safety response |
| MQ2 Gas Sensor | Detects combustible/smoke gases for safety response |
| Soil Moisture Sensor | Measures soil moisture for automated irrigation |
| Relay Module (active-low) — Pump | Drives the water pump for plant irrigation |
| Relay Module (active-low) — Fan | Drives an exhaust fan when gas is detected |
| Active Buzzer | Local audible alarm for flame/gas detection |
| 16x2 I2C LCD Display | Displays live sensor readings on the ESP8266 side |
| Li-ion Battery Pack + Buck Converter | Portable power supply regulated to the voltage required by both boards |

---

## 🔗 Communication Between Controllers

The ESP32-S3 and ESP8266 communicate over a hardware **UART** connection using a lightweight text protocol.

**ESP8266 → ESP32-S3** (periodic sensor status):
```text
temperature,humidity,flame,soil,pump,gas
```

**ESP32-S3 → ESP8266** (commands):
```text
PUMP_ON
PUMP_OFF
```

---

## 🧠 AI Architecture (Xiaozhi + MCP)

```text
User Voice
    ↓
Wake Word Detection
    ↓
INMP441 Microphone
    ↓
Audio Capture
    ↓
Cloud Speech Recognition
    ↓
LLM Processing
    ↓
MCP Tool Selection
    ↓
Device Control (ESP32-S3 GPIO / UART to ESP8266)
    ↓
Text-to-Speech Response
```

Custom MCP tools added for this project:
- Second lamp control
- Sensor-status retrieval
- Remote water-pump control

Example flow — *"Turn on lamp 1"*:
```text
User Voice → AI understands command → MCP Lamp Tool → ESP32-S3 GPIO → Relay ON → Lamp ON
```

---

## 🛠️ Installation & Setup

### Requirements
**Hardware:** ESP32-S3, ESP8266 (ESP-12E), INMP441, MAX98357A + speaker, SSD1306 OLED, DHT11, MQ2, flame sensor, soil moisture sensor, relay modules, water pump, exhaust fan, active buzzer, 16x2 I2C LCD, Li-ion battery, buck converter.

**Software:** Git, Visual Studio Code, ESP-IDF, ESP-IDF VS Code extension, Arduino IDE, ESP8266 board package.

### 🤖 AI Installation (ESP32-S3 / Xiaozhi ESP32)

**1. Install Git**
```bash
git --version
```

**2. Clone Xiaozhi ESP32**
```bash
git clone https://github.com/78/xiaozhi-esp32.git
cd xiaozhi-esp32
```

**3. Install ESP-IDF**

The current Xiaozhi ESP32 mainline targets **ESP-IDF v6.0 or later**, with **v6.0.2 as the preferred stable SDK**. (ESP-IDF v5.5.2 is retained only for legacy board compatibility.)

Follow the official Espressif installation instructions, then verify:
```bash
idf.py --version
```

**4. Open the project in VS Code**
Install the ESP-IDF extension and open the `xiaozhi-esp32` folder.

**5. Configure the ESP32-S3**
```bash
idf.py menuconfig
```
Configure board selection, Wi-Fi, audio, microphone, speaker, OLED, and application settings.

**6. Build the firmware**
```bash
idf.py build
```

**7. Flash the ESP32-S3**
```bash
# Windows
idf.py -p COM3 flash

# Linux
idf.py -p /dev/ttyUSB0 flash
```

**8. Monitor serial output**
```bash
idf.py -p COM3 monitor
```

### 🔧 ESP8266 Installation (Arduino)

1. Install Arduino IDE
2. Install ESP8266 board support (Boards Manager)
3. Select the ESP8266 (ESP-12E) board
4. Install required sensor/LCD libraries (DHT, MQ2, LiquidCrystal_I2C, etc.)
5. Connect the ESP8266 and select the correct COM port
6. Open `firmware/esp8266-sensor-hub/sensors.ino`
7. Compile the firmware
8. Upload the firmware
9. Open Serial Monitor and verify sensor readings and UART communication

### 🔌 Final Hardware Setup
Connect the ESP32-S3 and ESP8266 UART lines and ensure **both boards share a common ground**.

---

## 🧪 Testing & Results

| Test | Result |
|---|---|
| Voice lamp control | ✅ Passed |
| Flame sensor trigger | ✅ Passed |
| MQ2 gas detection | ✅ Passed |
| Automatic irrigation | ✅ Passed |
| Voice pump command | ✅ Passed |
| UART communication | ✅ Passed |
| Wi-Fi disconnection | ✅ Passed |
| Sensor voice query | ✅ Passed |

**Recorded results:**
- Offline safety triggers (flame/gas) responded correctly in 100% of tested cases.
- Short single-intent voice commands achieved over 90% recognition accuracy under normal household background noise.
- Lamp activation occurred within approximately 1.5 seconds after the end of speech.
- Sensor voice queries occasionally experienced a 1–2 second cloud round-trip delay.

---

## 🐛 Development Challenges

- **OLED initialization** — initially failed due to an incorrect I2C pin assumption; resolved after checking the board's actual pin configuration.
- **Watchdog crash** — occurred when Wi-Fi disconnection coincided with an OLED update; traced to CPU contention between the wake-word engine and display task, mitigated by increasing the network-event task stack size.
- **Active-low relays** — relay modules were active-low, so firmware logic was inverted to switch them correctly.
- **ESP8266 GPIO planning** — GPIO0/GPIO2 reserved for the MQ2 sensor and fan relay; flash-connected GPIO9/GPIO10 avoided for the LCD.

---

## ⚠️ Limitations

- Wake-word is currently limited to a single built-in phrase.
- Conversational/sensor voice queries require cloud connectivity.
- Voice interaction is unavailable when the internet is down (local safety and irrigation continue to work).
- Soil moisture and gas detection use fixed thresholds.
- Compound or ambiguous voice commands may occasionally be misinterpreted.
- Continuous ESP32-S3 audio + Wi-Fi operation consumes significant power.

---

## 🚀 Future Improvements

- Custom wake words and offline command fallback
- Adaptive soil-moisture and gas-sensor calibration
- Lower-power ESP32-S3 listening mode and improved battery management
- Custom PCB and improved enclosure
- Mobile app / web dashboard for remote monitoring
- More MCP tools and additional smart-home appliances
- Intelligent irrigation scheduling and advanced sensor analytics
- Improved cloud/offline failover

---

## 👥 Contributors

| Contributor | GitHub |
|---|---|
| K. M. Fathum Mubin Sachcha | [@mubin25s](https://github.com/mubin25s) |
| Zannatul Farzana Maria | [@maRia-1506A](https://github.com/maRia-1506A) |
| Tasnim Binta Monir | [@ahona25](https://github.com/ahona25) |
| Shah MD. Saifullah Ibnul Tanvir | [@tanvirbhai-Pro](https://github.com/tanvirbhai-Pro) |
| MD. Al-Amin | [@Alamin4321ak](https://github.com/Alamin4321ak) |

---

## 🎓 Course Information

| Field | Details |
|---|---|
| Course | Introduction to Robotics |
| Course Code | SE 532 |
| Semester | Summer 2026 |
| Section | 42 |
| Group | 03 |
| Course Teacher | Suprove Chandra Sarkar (Lecturer) |
| Submission Date | 09 August 2026 |

---

## 💻 Technology Stack

**AI & Embedded:** ESP32-S3 · ESP8266 (ESP-12E) · Xiaozhi ESP32 · ESP-IDF · Arduino Framework · Model Context Protocol · Cloud LLM

**Communication:** Wi-Fi · UART · I2S · I2C

**Sensors:** DHT11 · MQ2 · Flame Sensor · Soil Moisture Sensor

**Actuators:** Relay Modules · Water Pump · Exhaust Fan · Active Buzzer · Speaker

**Displays:** SSD1306 OLED · 16x2 I2C LCD

---

## 📚 References

- Xiaozhi ESP32 — https://github.com/78/xiaozhi-esp32
- Xiaozhi MCP Protocol Documentation — https://github.com/78/xiaozhi-esp32/blob/main/docs/mcp-protocol.md
- Espressif ESP-IDF — https://github.com/espressif/esp-idf
- ESP-IDF Documentation — https://docs.espressif.com/projects/esp-idf/
- ESP32-S3 Documentation — https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/
- ESP8266 Documentation — https://docs.espressif.com/projects/esp8266/
- Arduino — https://www.arduino.cc/
- DHT11 Temperature & Humidity Sensor Documentation
- MQ2 Gas Sensor Documentation
- Flame Sensor Module Documentation
- Soil Moisture Sensor Documentation
- Arduino Core for ESP8266 Documentation

---

## 📝 Conclusion

The **AI-Powered Smart Home & Garden Automation Robot** demonstrates a practical integration of Artificial Intelligence, Robotics, IoT, embedded systems, voice recognition, environmental monitoring, home automation, and smart irrigation into one working platform.

The ESP32-S3 provides intelligent, natural-language interaction through Xiaozhi AI and MCP, while the ESP8266 independently manages environmental sensing, irrigation, and safety-critical responses. The key architectural strength is the separation between cloud-based intelligence and local automation — the system can lose internet connectivity and continue detecting flame and gas hazards, running the buzzer and exhaust fan, and managing irrigation locally.

Overall, the project shows how low-cost microcontrollers can be combined with modern AI technologies to build a practical, extensible smart-home and garden automation system.

---

<p align="center"><b>Built with AI • Robotics • IoT • Embedded Systems • Automation</b></p>

## 📜 License

The underlying Xiaozhi ESP32 project is released under the MIT License. Please check the upstream license and any license included in this repository before redistributing modified firmware or project components.
