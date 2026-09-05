#ifndef AI_HOME_BOARD_CONFIG_H
#define AI_HOME_BOARD_CONFIG_H

#include <driver/gpio.h>
#include <driver/uart.h>

/*
 * Pin map for the ESP32-S3 AI layer.
 * Change these values to match your wiring. Do not reuse ESP8266 GPIOs here.
 *
 * Shared ground with the ESP8266 is required for UART.
 */

#define BOARD_NAME "AI-Home-S3"

// ---------- Two lamp relays on the ESP32-S3 (active-low modules) ----------
#define LAMP1_GPIO GPIO_NUM_10
#define LAMP2_GPIO GPIO_NUM_11
#define LAMP_ACTIVE_LOW true

// ---------- UART to ESP8266 (ESP-12E TX=GPIO1, RX=GPIO3 in sensors.ino) ----------
#define HOME_UART_NUM UART_NUM_1
#define HOME_UART_TX_GPIO GPIO_NUM_17  // S3 TX  ->  ESP8266 RX (GPIO3)
#define HOME_UART_RX_GPIO GPIO_NUM_18  // S3 RX  <-  ESP8266 TX (GPIO1)
#define HOME_UART_BAUD 9600
#define HOME_UART_BUF_SIZE 1024

// ---------- SSD1306 OLED (I2C) ----------
#define DISPLAY_SDA_PIN GPIO_NUM_41
#define DISPLAY_SCL_PIN GPIO_NUM_42
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define DISPLAY_I2C_ADDR 0x3C

// ---------- INMP441 microphone (I2S input) ----------
#define AUDIO_I2S_MIC_GPIO_WS GPIO_NUM_4
#define AUDIO_I2S_MIC_GPIO_SCK GPIO_NUM_5
#define AUDIO_I2S_MIC_GPIO_DIN GPIO_NUM_6

// ---------- MAX98357A speaker (I2S output) ----------
#define AUDIO_I2S_SPK_GPIO_DOUT GPIO_NUM_7
#define AUDIO_I2S_SPK_GPIO_BCLK GPIO_NUM_15
#define AUDIO_I2S_SPK_GPIO_LRCK GPIO_NUM_16

#endif  // AI_HOME_BOARD_CONFIG_H
