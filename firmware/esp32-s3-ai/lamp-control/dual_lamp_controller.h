#ifndef AI_HOME_DUAL_LAMP_CONTROLLER_H
#define AI_HOME_DUAL_LAMP_CONTROLLER_H

#include "driver/gpio.h"
#include "esp_log.h"

/*
 * Two household lamps on active-low relay modules, driven from the ESP32-S3.
 * MCP registration lives in 04-mcp-tools so this class stays GPIO-only.
 */

class DualLampController {
public:
    DualLampController(gpio_num_t lamp1, gpio_num_t lamp2, bool active_low)
        : lamp1_(lamp1), lamp2_(lamp2), active_low_(active_low) {
        ConfigurePin(lamp1_);
        ConfigurePin(lamp2_);
        SetLamp(1, false);
        SetLamp(2, false);
    }

    bool SetLamp(int index, bool on) {
        gpio_num_t pin = PinFor(index);
        if (pin == GPIO_NUM_NC) {
            return false;
        }
        bool* state = (index == 1) ? &lamp1_on_ : &lamp2_on_;
        *state = on;
        int level = active_low_ ? (on ? 0 : 1) : (on ? 1 : 0);
        gpio_set_level(pin, level);
        ESP_LOGI("Lamps", "Lamp %d %s", index, on ? "ON" : "OFF");
        return true;
    }

    bool GetLamp(int index) const {
        if (index == 1) {
            return lamp1_on_;
        }
        if (index == 2) {
            return lamp2_on_;
        }
        return false;
    }

private:
    static void ConfigurePin(gpio_num_t pin) {
        gpio_config_t config = {};
        config.pin_bit_mask = (1ULL << pin);
        config.mode = GPIO_MODE_OUTPUT;
        config.pull_up_en = GPIO_PULLUP_DISABLE;
        config.pull_down_en = GPIO_PULLDOWN_DISABLE;
        config.intr_type = GPIO_INTR_DISABLE;
        ESP_ERROR_CHECK(gpio_config(&config));
    }

    gpio_num_t PinFor(int index) const {
        if (index == 1) {
            return lamp1_;
        }
        if (index == 2) {
            return lamp2_;
        }
        return GPIO_NUM_NC;
    }

    gpio_num_t lamp1_;
    gpio_num_t lamp2_;
    bool active_low_;
    bool lamp1_on_ = false;
    bool lamp2_on_ = false;
};

#endif  // AI_HOME_DUAL_LAMP_CONTROLLER_H
