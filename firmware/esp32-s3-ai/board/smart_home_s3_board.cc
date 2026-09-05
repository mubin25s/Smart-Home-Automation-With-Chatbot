#include "config.h"
#include "dual_lamp_controller.h"
#include "mcp_tools.h"
#include "uart_bridge.h"
#include "wifi_board.h"

#include <esp_log.h>

#define TAG "SmartHomeS3Board"

/*
 * Drop-in Xiaozhi board sketch for this project.
 *
 * When you are ready to build:
 *   1. Copy this folder set into main/boards/<board-name>/
 *   2. Point Kconfig + CMake at that board (do not reuse another board's pins)
 *   3. Keep exactly one DECLARE_BOARD(...)
 *
 * Display and codec construction below follows the usual Xiaozhi WifiBoard
 * pattern. Adjust class names if your ESP-IDF / Xiaozhi version differs.
 */

class SmartHomeS3Board : public WifiBoard {
private:
    DualLampController lamps_{LAMP1_GPIO, LAMP2_GPIO, LAMP_ACTIVE_LOW};
    UartBridge uart_{HOME_UART_NUM, HOME_UART_TX_GPIO, HOME_UART_RX_GPIO, HOME_UART_BAUD, HOME_UART_BUF_SIZE};

    void InitializeHomeHardware() {
        uart_.Start();
        RegisterSmartHomeMcpTools(&lamps_, &uart_);
        ESP_LOGI(TAG, "Smart-home lamps + UART MCP tools registered");
    }

public:
    SmartHomeS3Board() {
        InitializeHomeHardware();
    }
};

DECLARE_BOARD(SmartHomeS3Board);
