# An MCP-based Chatbot

（[中文](README_zh.md) | English | [日本語](README_ja.md)）
# MCP-Based Chatbot

（[日本語](README_ja.md) | [中文](README_zh.md) | English）

## Introduction

👉 [Human: Putting a Camera on AI vs. AI: Spotting on the Spot That Its Owner Hasn't Washed Their Hair in 3 Days【bilibili】](https://www.bilibili.com/video/BV1bpjgzKEhd/)

👉 [DIY AI Girlfriend: Beginner Tutorial【bilibili】](https://www.bilibili.com/video/BV1XnmFYLEJN/)

Xiaozhi AI Chatbot serves as a voice interaction entry point that leverages large models such as Qwen and DeepSeek, enabling multi-endpoint control via the MCP protocol.

<img src="docs/mcp-based-graph.jpg" alt="Control Anything with MCP" width="320">

## Recent Updates

- The project mainline has now migrated to ESP-IDF v6.0 or above, with v6.0.2 as the preferred stable release; the previous 157 release variants were build-verified on ESP-IDF v6.0.1. The current matrix contains 171 variants, of which 170 support IDF 6.0.x, while the ESP32-S31 variant requires IDF 6.1 or above.
- MQTT and BluFi encryption have been migrated to PSA Crypto, along with IDF 6 component splits and third-party dependency compatibility handling.
- Hardened audio pipeline concurrency, MQTT/UDP packet validation, and release matrix selection logic.
- ESP-IDF v5.5 is retained only for legacy boards explicitly noted in the documentation; with ESP-SR 2.4.7, both ESP32-P4 Rev1 and Rev3 support IDF 6. See the [ESP-IDF 6.0 Migration Guide](docs/esp-idf-6-migration.md) for full compatibility and board verification status.

### Features

- Supports Wi-Fi, wired Ethernet, USB RNDIS, and ML307 / EC801E or NT26 Cat.1 4G networks; selected hardware supports switching between Wi-Fi and 4G
- Offline voice wakeup powered by [ESP-SR](https://github.com/espressif/esp-sr), with support for custom wake words
- Supports two communication transports: [WebSocket](docs/websocket.md) and [MQTT + UDP](docs/mqtt-udp.md)
- Uses Opus audio streaming, supporting both traditional streaming ASR + LLM + TTS pipelines and Realtime end-to-end speech models; AEC-capable hardware enables real-time full-duplex interaction
- Speaker recognition to identify who is currently speaking via [3D Speaker](https://github.com/modelscope/3D-Speaker)
- OLED / LCD display with support for emojis and rich emotional expressions; selected hardware supports camera visual input
- Battery level display and power management
- Provides 38 UI display languages; voice prompts prioritize localized resources and automatically fall back to English when missing
- Supports ESP32, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-S3, and ESP32-P4 chip platforms
- Supports both hotspot and BluFi Wi-Fi provisioning methods
- Device-side MCP for device control (volume, lights, motors, GPIO, and more)
- Cloud-side MCP to extend large model capabilities (smart home control, PC desktop operation, knowledge search, sending/receiving email, and more)
- Customizable wake words, fonts, emojis, and chat backgrounds, with online web editing support ([Custom Assets Generator](https://github.com/78/xiaozhi-assets-generator))
- The mainline has moved to ESP-IDF v6.0 and above, with v6.0.2 as the recommended stable release. The previous 157 release variants were build-verified on ESP-IDF v6.0.1. The current matrix covers 171 variants, of which 170 support IDF 6.0.x, while the ESP32-S31 variant requires IDF 6.1 or later.
- Migrated MQTT and BluFi cryptographic operations to PSA Crypto, and added support for IDF 6 component splits and third-party dependencies.
- Improved audio pipeline concurrency, MQTT/UDP packet validation, and release matrix selection logic.
- ESP-IDF v5.5 is retained only for legacy boards explicitly noted in the documentation. With ESP-SR 2.4.7, both ESP32-P4 Rev1 and Rev3 support IDF 6. See the [ESP-IDF 6.0 Migration Guide](docs/esp-idf-6-migration.md) for detailed compatibility and board verification status.

### Features

- Supports Wi-Fi, wired Ethernet, USB RNDIS, and ML307 / EC801E or NT26 Cat.1 4G, with Wi-Fi and 4G switching on supported boards
- Offline voice wakeup and custom wake words powered by [ESP-SR](https://github.com/espressif/esp-sr)
- Two communication transports: [WebSocket](docs/websocket.md) and [MQTT + UDP](docs/mqtt-udp.md)
- Opus audio streaming supporting both traditional streaming ASR + LLM + TTS pipelines and Realtime end-to-end speech models, with real-time full-duplex conversation on AEC-capable hardware
- Speaker recognition to identify who is currently speaking via [3D Speaker](https://github.com/modelscope/3D-Speaker)
- OLED / LCD display support for emojis and rich emotional expressions, plus camera visual input on supported boards
- Battery status display and power management
- UI display support across 38 languages, with voice prompts prioritizing localized resources and falling back to English when unavailable
- Supports ESP32, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-S3, and ESP32-P4 chip platforms
- Wi-Fi provisioning via hotspot or BluFi
- Device-side MCP for local device control (volume and brightness adjustment, action control, and more)
- Cloud-side MCP to extend large model capabilities (smart home control, PC desktop operation, knowledge search, sending/receiving email, and more)
- Customizable wake words, fonts, emojis, chat backgrounds, and online web editing ([Custom Assets Generator](https://github.com/78/xiaozhi-assets-generator))

## Hardware

### Breadboard DIY Guide

See the Feishu documentation tutorial:

👉 [Xiaozhi AI Chatbot Encyclopedia](https://ccnphfhqs21z.feishu.cn/wiki/F5krwD16viZoF0kKkvDcrZNYnhb?from=from_copylink)

Breadboard layout example:

![Breadboard Layout](docs/v1/wiring2.jpg)

### Supports 138 Board Directories and 171 Firmware Release Variants (Partial List)
Check out the Feishu documentation tutorial:

👉 [Xiaozhi AI Chatbot Encyclopedia](https://ccnphfhqs21z.feishu.cn/wiki/F5krwD16viZoF0kKkvDcrZNYnhb?from=from_copylink)

Breadboard demo:

![Breadboard Demo](docs/v1/wiring2.jpg)

### 138 Board Directories and 171 Release Variants Supported (Partial List)

- <a href="https://oshwhub.com/li-chuang-kai-fa-ban/li-chuang-shi-zhan-pai-esp32-s3-kai-fa-ban" target="_blank" title="Lichuang Practical ESP32-S3 Dev Board">Lichuang Practical ESP32-S3 Dev Board</a>
- <a href="https://github.com/espressif/esp-box" target="_blank" title="Espressif ESP32-S3-BOX-3">Espressif ESP32-S3-BOX-3</a>
- <a href="https://docs.m5stack.com/zh_CN/core/CoreS3" target="_blank" title="M5Stack CoreS3">M5Stack CoreS3</a>
- <a href="https://docs.m5stack.com/en/atom/Atomic%20Echo%20Base" target="_blank" title="AtomS3R + Echo Base">M5Stack AtomS3R + Echo Base</a>
- <a href="https://docs.m5stack.com/en/atom/Atomic%20Echo%20Base" target="_blank" title="M5Stack AtomS3R + Echo Base">M5Stack AtomS3R + Echo Base</a>
- <a href="https://gf.bilibili.com/item/detail/1108782064" target="_blank" title="Magiclick 2.4">Magiclick 2.4</a>
- <a href="https://www.waveshare.net/shop/ESP32-S3-Touch-AMOLED-1.8.htm" target="_blank" title="Waveshare ESP32-S3-Touch-AMOLED-1.8">Waveshare ESP32-S3-Touch-AMOLED-1.8</a>
- <a href="https://github.com/Xinyuan-LilyGO/T-Circle-S3" target="_blank" title="LILYGO T-Circle-S3">LILYGO T-Circle-S3</a>
- <a href="https://oshwhub.com/tenclass01/xmini_c3" target="_blank" title="XiaGe Mini C3">XiaGe Mini C3</a>
- <a href="https://oshwhub.com/movecall/cuican-ai-pendant-lights-up-y" target="_blank" title="Movecall CuiCan ESP32S3">CuiCan AI Pendant</a>
- <a href="https://github.com/WMnologo/xingzhi-ai" target="_blank" title="Nologo Xingzhi 1.54">Nologo Xingzhi 1.54 TFT</a>
- <a href="https://www.seeedstudio.com/SenseCAP-Watcher-W1-A-p-5979.html" target="_blank" title="SenseCAP Watcher">SenseCAP Watcher</a>
- <a href="https://www.bilibili.com/video/BV1BHJtz6E2S/" target="_blank" title="ESP-HI Ultra-Low-Cost Robot Dog">ESP-HI Ultra-Low-Cost Robot Dog</a>

<div style="display: flex; justify-content: space-between;">
  <a href="docs/v1/lichuang-s3.jpg" target="_blank" title="Lichuang Practical ESP32-S3 Dev Board">
    <img src="docs/v1/lichuang-s3.jpg" width="240" />
  </a>
  <a href="docs/v1/espbox3.jpg" target="_blank" title="Espressif ESP32-S3-BOX3">
    <img src="docs/v1/espbox3.jpg" width="240" />
  </a>
  <a href="docs/v1/m5cores3.jpg" target="_blank" title="M5Stack CoreS3">
    <img src="docs/v1/m5cores3.jpg" width="240" />
  </a>
  <a href="docs/v1/atoms3r.jpg" target="_blank" title="AtomS3R + Echo Base">
    <img src="docs/v1/atoms3r.jpg" width="240" />
  </a>
  <a href="docs/v1/magiclick.jpg" target="_blank" title="Magiclick 2.4">
    <img src="docs/v1/magiclick.jpg" width="240" />
  </a>
  <a href="docs/v1/waveshare.jpg" target="_blank" title="Waveshare ESP32-S3-Touch-AMOLED-1.8">
    <img src="docs/v1/waveshare.jpg" width="240" />
  </a>
  <a href="docs/v1/lilygo-t-circle-s3.jpg" target="_blank" title="LILYGO T-Circle-S3">
    <img src="docs/v1/lilygo-t-circle-s3.jpg" width="240" />
  </a>
  <a href="docs/v1/xmini-c3.jpg" target="_blank" title="XiaGe Mini C3">
    <img src="docs/v1/xmini-c3.jpg" width="240" />
  </a>
  <a href="docs/v1/movecall-cuican-esp32s3.jpg" target="_blank" title="CuiCan">
    <img src="docs/v1/movecall-cuican-esp32s3.jpg" width="240" />
  </a>
  <a href="docs/v1/wmnologo_xingzhi_1.54.jpg" target="_blank" title="Nologo Xingzhi 1.54">
    <img src="docs/v1/wmnologo_xingzhi_1.54.jpg" width="240" />
  </a>
  <a href="docs/v1/sensecap_watcher.jpg" target="_blank" title="SenseCAP Watcher">
    <img src="docs/v1/sensecap_watcher.jpg" width="240" />
  </a>
  <a href="docs/v1/esp-hi.jpg" target="_blank" title="ESP-HI Ultra-Low-Cost Robot Dog">
    <img src="docs/v1/esp-hi.jpg" width="240" />
  </a>
</div>

## Software

### Flashing Firmware

For beginners, it is recommended to start with pre-built flashable firmware without setting up a development environment.

The firmware connects to the official [xiaozhi.me](https://xiaozhi.me) server by default. Individual users can register an account to use the Qwen realtime model for free.

👉 [Beginner Firmware Flashing Guide](https://ccnphfhqs21z.feishu.cn/wiki/Zpz4wXBtdimBrLk25WdcXzxcnNS)

### Development Environment

- Cursor or VSCode
- Install the ESP-IDF plugin and prioritize [ESP-IDF v6.0.2](https://github.com/espressif/esp-idf/releases/tag/v6.0.2). Stable releases of v6.0 and above are recommended; ESP-IDF v5.5.2 is used only for legacy hardware compatibility
- Linux is preferred over Windows for faster compilation and fewer driver issues
- This project follows the Google C++ Style Guide—please ensure compliance before submitting code

### Developer Documentation

- [ESP-IDF 6.0 Migration Guide](docs/esp-idf-6-migration.md) - SDK compatibility, component changes, legacy hardware support, and board verification status
- [Custom Development Board Guide](docs/custom-board.md) - Learn how to create a custom development board for Xiaozhi AI
- [MCP Protocol IoT Control Usage](docs/mcp-usage.md) - Learn how to control IoT devices via the MCP protocol
- [MCP Protocol Interaction Flow](docs/mcp-protocol.md) - How the device-side MCP protocol is implemented
- [MQTT + UDP Hybrid Communication Protocol Documentation](docs/mqtt-udp.md)
- [Detailed WebSocket Communication Protocol Documentation](docs/websocket.md)

## Large Model Configuration

If you already have a Xiaozhi AI chatbot device connected to the official server, you can log in to the [xiaozhi.me](https://xiaozhi.me) console to configure it.

👉 [Backend Operation Video Tutorial (Legacy Interface)](https://www.bilibili.com/video/BV1jUCUY2EKM/)

## Related Open-Source Projects

To deploy a server on a personal PC, refer to the following third-party open-source projects:

- [xinnan-tech/xiaozhi-esp32-server](https://github.com/xinnan-tech/xiaozhi-esp32-server) Python server
- [joey-zhou/xiaozhi-esp32-server-java](https://github.com/joey-zhou/xiaozhi-esp32-server-java) Java server
- [AnimeAIChat/xiaozhi-server-go](https://github.com/AnimeAIChat/xiaozhi-server-go) Golang server
- [hackers365/xiaozhi-esp32-server-golang](https://github.com/hackers365/xiaozhi-esp32-server-golang) Golang server

Third-party client projects using the Xiaozhi communication protocol:

- [huangjunsen0406/py-xiaozhi](https://github.com/huangjunsen0406/py-xiaozhi) Python client
- [TOM88812/xiaozhi-android-client](https://github.com/TOM88812/xiaozhi-android-client) Android client
- [100askTeam/xiaozhi-linux](http://github.com/100askTeam/xiaozhi-linux) Linux client provided by 100ask
- [78/xiaozhi-sf32](https://github.com/78/xiaozhi-sf32) Bluetooth chip firmware by SiFli
- [QuecPython/solution-xiaozhiAI](https://github.com/QuecPython/solution-xiaozhiAI) QuecPython firmware provided by Quectel

## About the Project

This is an open-source ESP32 project by XiaGe (虾哥), released under the MIT License, allowing anyone to use, modify, or use it for commercial purposes for free.

Through this project, we hope to help everyone learn AI hardware development and apply rapidly evolving large language models to real physical hardware devices.

If you have any ideas or suggestions, feel free to open an Issue or join our [Discord](https://discord.gg/C759fGMBcZ) or QQ Group: 1011329060

## Star History

<a href="https://star-history.com/#78/xiaozhi-esp32&Date">
 <picture>
   <source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/svg?repos=78/xiaozhi-esp32&type=Date&theme=dark" />
   <source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/svg?repos=78/xiaozhi-esp32&type=Date" />
   <img alt="Star History Chart" src="https://api.star-history.com/svg?repos=78/xiaozhi-esp32&type=Date" />
 </picture>
</a>