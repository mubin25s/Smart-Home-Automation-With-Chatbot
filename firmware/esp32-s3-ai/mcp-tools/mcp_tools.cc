#include "mcp_tools.h"

#include <cstdio>
#include <string>

#include "dual_lamp_controller.h"
#include "mcp_server.h"
#include "uart_bridge.h"

static std::string JsonBool(bool v) {
    return v ? "true" : "false";
}

void RegisterSmartHomeMcpTools(DualLampController* lamps, UartBridge* uart) {
    auto& mcp = McpServer::GetInstance();

    mcp.AddTool("self.lamp1.turn_on",
        "Turn on lamp 1. Use when the user says turn on lamp 1 or light 1.",
        PropertyList(),
        [lamps](const PropertyList&) -> ReturnValue {
            lamps->SetLamp(1, true);
            return true;
        });

    mcp.AddTool("self.lamp1.turn_off",
        "Turn off lamp 1. Use when the user says turn off lamp 1 or light 1.",
        PropertyList(),
        [lamps](const PropertyList&) -> ReturnValue {
            lamps->SetLamp(1, false);
            return true;
        });

    mcp.AddTool("self.lamp2.turn_on",
        "Turn on lamp 2. Use when the user says turn on lamp 2 or light 2.",
        PropertyList(),
        [lamps](const PropertyList&) -> ReturnValue {
            lamps->SetLamp(2, true);
            return true;
        });

    mcp.AddTool("self.lamp2.turn_off",
        "Turn off lamp 2. Use when the user says turn off lamp 2 or light 2.",
        PropertyList(),
        [lamps](const PropertyList&) -> ReturnValue {
            lamps->SetLamp(2, false);
            return true;
        });

    mcp.AddTool("self.lamp.get_state",
        "Get whether lamp 1 and lamp 2 are currently on.",
        PropertyList(),
        [lamps](const PropertyList&) -> ReturnValue {
            char buf[96];
            std::snprintf(buf, sizeof(buf),
                          "{\"lamp1\": %s, \"lamp2\": %s}",
                          JsonBool(lamps->GetLamp(1)).c_str(),
                          JsonBool(lamps->GetLamp(2)).c_str());
            return std::string(buf);
        });

    mcp.AddTool("self.pump.turn_on",
        "Start the water pump / water the plant. Sends PUMP_ON to the ESP8266 over UART.",
        PropertyList(),
        [uart](const PropertyList&) -> ReturnValue {
            return uart->SendPumpCommand(true);
        });

    mcp.AddTool("self.pump.turn_off",
        "Stop the water pump. Sends PUMP_OFF to the ESP8266 over UART.",
        PropertyList(),
        [uart](const PropertyList&) -> ReturnValue {
            return uart->SendPumpCommand(false);
        });

    mcp.AddTool("self.sensors.get_status",
        "Read temperature, humidity, flame, soil moisture, pump state, and gas from the ESP8266. "
        "Use for questions like what is the temperature, humidity, or soil moisture.",
        PropertyList(),
        [uart](const PropertyList&) -> ReturnValue {
            SensorStatus s = uart->GetStatus();
            if (!s.valid) {
                return std::string("{\"error\":\"no sensor data yet from ESP8266\"}");
            }
            char buf[256];
            std::snprintf(buf, sizeof(buf),
                          "{\"temperature\": %.1f, \"humidity\": %.1f, \"flame\": %s, "
                          "\"soil\": %d, \"pump\": %s, \"gas\": %s}",
                          s.temperature, s.humidity, JsonBool(s.flame).c_str(), s.soil,
                          JsonBool(s.pump).c_str(), JsonBool(s.gas).c_str());
            return std::string(buf);
        });
}
