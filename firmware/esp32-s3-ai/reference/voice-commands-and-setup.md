# AI layer setup notes

Existing firmware files in the repo root were left unchanged. This is the intended Xiaozhi / MCP setup for the ESP32-S3 side.

## Voice commands mapped to MCP tools

| User says | MCP tool | Hardware action |
|---|---|---|
| Turn on lamp 1 | `self.lamp1.turn_on` | ESP32-S3 GPIO relay 1 ON |
| Turn off lamp 1 | `self.lamp1.turn_off` | ESP32-S3 GPIO relay 1 OFF |
| Turn on lamp 2 | `self.lamp2.turn_on` | ESP32-S3 GPIO relay 2 ON |
| Turn off lamp 2 | `self.lamp2.turn_off` | ESP32-S3 GPIO relay 2 OFF |
| Water the plant | `self.pump.turn_on` | UART `PUMP_ON` → ESP8266 |
| Stop the water pump | `self.pump.turn_off` | UART `PUMP_OFF` → ESP8266 |
| What is the temperature / humidity / soil moisture? | `self.sensors.get_status` | Parse latest UART status line |

## UART contract (must match `firmware/esp8266-sensor-hub/sensors.ino`)

ESP8266 → ESP32-S3, once per second:

```text
TEMP:23.50,HUM:61.00,FLAME:0,SOIL:420,PUMP:1,GAS:0
```

ESP32-S3 → ESP8266:

```text
PUMP_ON
PUMP_OFF
```

Lines that start with `[DEBUG]` are ignored by the S3 parser.

Wiring:

```text
ESP32-S3 TX  -->  ESP8266 RX (GPIO3)
ESP32-S3 RX  <--  ESP8266 TX (GPIO1)
GND          ---  GND
9600 8N1
```

## Xiaozhi build (ESP32-S3)

These codes assume a Xiaozhi tree with `main/`. This repo currently has sdkconfig defaults but not the Xiaozhi `main/` sources. Typical flow after you place a custom board:

```bash
idf.py --version
idf.py menuconfig
idf.py build
idf.py -p COMx flash monitor
```

In menuconfig, select the custom board, Wi-Fi, wake word, and audio codec pins that match `01-pins-and-config/config.h`.

Default cloud endpoint is Xiaozhi (`xiaozhi.me`) unless you point the firmware at your own server.

## Relays

Project relays are **active-low**. `DualLampController` already inverts the GPIO so `SetLamp(n, true)` means the lamp is on.

## What still needs hardware

Flashing, wake-word, OLED, microphone, speaker, and lamp/pump GPIO must be verified on the real boards. These files are a code snapshot only.
