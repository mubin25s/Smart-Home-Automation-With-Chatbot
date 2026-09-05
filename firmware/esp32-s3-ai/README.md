# ESP32-S3 AI Setup Codes (Xiaozhi + MCP)

Xiaozhi + MCP setup for the ESP32-S3 AI layer. These snippets are meant to be copied into a Xiaozhi custom board later. They are **not** hooked into the root `CMakeLists.txt` yet.

```text
firmware/esp32-s3-ai/
├── README.md                 this index
├── pins-and-config/          GPIO / UART / I2C / I2S pin map
├── uart-bridge/              ESP32-S3 ↔ ESP8266 UART protocol
├── lamp-control/             two active-low lamp relays
├── mcp-tools/                voice tools (lamps, pump, sensors)
├── board/                    board factory that wires it together
└── reference/                voice commands, menuconfig, flash notes
```

ESP8266 local automation lives in `firmware/esp8266-sensor-hub/sensors.ino`.

## What the AI layer does

```text
Voice → wake word → INMP441 → Xiaozhi cloud ASR/LLM
     → MCP tool on ESP32-S3
          ├─ lamps  → GPIO relays on the S3
          └─ pump / sensor queries → UART → ESP8266 sketch
     → MAX98357A TTS reply + SSD1306 status
```

## Pairing with the ESP8266 sketch

The UART parser matches `firmware/esp8266-sensor-hub/sensors.ino`:

- ESP8266 → S3 status: `TEMP:..,HUM:..,FLAME:..,SOIL:..,PUMP:..,GAS:..`
- S3 → ESP8266 commands: `PUMP_ON` / `PUMP_OFF`

Edit GPIO numbers in `pins-and-config/config.h` so they match your breadboard, then copy these folders into a Xiaozhi `main/boards/<your-board>/` tree when you are ready to build.
