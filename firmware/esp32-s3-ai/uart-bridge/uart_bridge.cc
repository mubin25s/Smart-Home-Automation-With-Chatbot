#include "uart_bridge.h"

#include <cstring>
#include <vector>

#include "esp_log.h"

static const char* TAG = "UartBridge";

UartBridge::UartBridge(uart_port_t uart_num, int tx_gpio, int rx_gpio, int baud, int buf_size)
    : uart_num_(uart_num),
      tx_gpio_(tx_gpio),
      rx_gpio_(rx_gpio),
      baud_(baud),
      buf_size_(buf_size) {
    mutex_ = xSemaphoreCreateMutex();
}

UartBridge::~UartBridge() {
    if (mutex_) {
        vSemaphoreDelete(mutex_);
    }
}

void UartBridge::Start() {
    uart_config_t cfg = {};
    cfg.baud_rate = baud_;
    cfg.data_bits = UART_DATA_8_BITS;
    cfg.parity = UART_PARITY_DISABLE;
    cfg.stop_bits = UART_STOP_BITS_1;
    cfg.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    cfg.source_clk = UART_SCLK_DEFAULT;

    ESP_ERROR_CHECK(uart_driver_install(uart_num_, buf_size_, 0, 0, nullptr, 0));
    ESP_ERROR_CHECK(uart_param_config(uart_num_, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(uart_num_, tx_gpio_, rx_gpio_, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    xTaskCreate(RxTaskThunk, "uart_home_rx", 4096, this, 5, nullptr);
    ESP_LOGI(TAG, "UART %d started at %d baud (TX=%d RX=%d)", uart_num_, baud_, tx_gpio_, rx_gpio_);
}

void UartBridge::RxTaskThunk(void* arg) {
    static_cast<UartBridge*>(arg)->RxTask();
}

void UartBridge::RxTask() {
    std::string line;
    std::vector<uint8_t> buf(128);

    while (true) {
        int n = uart_read_bytes(uart_num_, buf.data(), buf.size(), pdMS_TO_TICKS(100));
        for (int i = 0; i < n; ++i) {
            char c = static_cast<char>(buf[i]);
            if (c == '\r') {
                continue;
            }
            if (c == '\n') {
                SensorStatus parsed;
                if (ParseStatusLine(line, &parsed)) {
                    if (xSemaphoreTake(mutex_, portMAX_DELAY) == pdTRUE) {
                        status_ = parsed;
                        xSemaphoreGive(mutex_);
                    }
                }
                line.clear();
            } else {
                line.push_back(c);
                if (line.size() > 192) {
                    line.clear();
                }
            }
        }
    }
}

bool UartBridge::ParseStatusLine(const std::string& line, SensorStatus* out) {
    // Ignore MQ2 debug prints from sensors.ino. Only accept:
    // TEMP:23.0,HUM:55.0,FLAME:0,SOIL:400,PUMP:0,GAS:0
    if (line.rfind("TEMP:", 0) != 0) {
        return false;
    }

    SensorStatus s;
    s.valid = true;

    auto take = [&](const char* key, float* f, int* i, bool* b, bool is_float, bool is_bool) {
        auto pos = line.find(key);
        if (pos == std::string::npos) {
            s.valid = false;
            return;
        }
        pos += std::strlen(key);
        auto comma = line.find(',', pos);
        std::string token = (comma == std::string::npos) ? line.substr(pos) : line.substr(pos, comma - pos);
        if (is_float) {
            *f = std::strtof(token.c_str(), nullptr);
        } else if (is_bool) {
            *b = (std::atoi(token.c_str()) != 0);
        } else {
            *i = std::atoi(token.c_str());
        }
    };

    take("TEMP:", &s.temperature, nullptr, nullptr, true, false);
    take("HUM:", &s.humidity, nullptr, nullptr, true, false);
    take("FLAME:", nullptr, nullptr, &s.flame, false, true);
    take("SOIL:", nullptr, &s.soil, nullptr, false, false);
    take("PUMP:", nullptr, nullptr, &s.pump, false, true);
    take("GAS:", nullptr, nullptr, &s.gas, false, true);

    if (!s.valid) {
        return false;
    }
    *out = s;
    return true;
}

SensorStatus UartBridge::GetStatus() {
    SensorStatus copy;
    if (xSemaphoreTake(mutex_, portMAX_DELAY) == pdTRUE) {
        copy = status_;
        xSemaphoreGive(mutex_);
    }
    return copy;
}

bool UartBridge::SendPumpCommand(bool on) {
    const char* cmd = on ? "PUMP_ON\n" : "PUMP_OFF\n";
    int written = uart_write_bytes(uart_num_, cmd, std::strlen(cmd));
    ESP_LOGI(TAG, "Sent %s", on ? "PUMP_ON" : "PUMP_OFF");
    return written > 0;
}
