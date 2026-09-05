#ifndef AI_HOME_UART_BRIDGE_H
#define AI_HOME_UART_BRIDGE_H

#include <string>

#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

struct SensorStatus {
    float temperature = -1;
    float humidity = -1;
    bool flame = false;
    int soil = 0;
    bool pump = false;
    bool gas = false;
    bool valid = false;
};

class UartBridge {
public:
    UartBridge(uart_port_t uart_num, int tx_gpio, int rx_gpio, int baud, int buf_size);
    ~UartBridge();

    UartBridge(const UartBridge&) = delete;
    UartBridge& operator=(const UartBridge&) = delete;

    void Start();
    SensorStatus GetStatus();
    bool SendPumpCommand(bool on);

private:
    static void RxTaskThunk(void* arg);
    void RxTask();
    bool ParseStatusLine(const std::string& line, SensorStatus* out);

    uart_port_t uart_num_;
    int tx_gpio_;
    int rx_gpio_;
    int baud_;
    int buf_size_;
    SemaphoreHandle_t mutex_ = nullptr;
    SensorStatus status_;
};

#endif  // AI_HOME_UART_BRIDGE_H
