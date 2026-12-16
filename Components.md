## 🔧 Hardware Components

| Component | Function |
| :--- | :--- |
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