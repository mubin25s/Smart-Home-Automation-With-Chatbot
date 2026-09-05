#ifndef AI_HOME_MCP_TOOLS_H
#define AI_HOME_MCP_TOOLS_H

class DualLampController;
class UartBridge;

// Registers project MCP tools on the Xiaozhi McpServer singleton.
// Call once from the board constructor / InitializeTools().
void RegisterSmartHomeMcpTools(DualLampController* lamps, UartBridge* uart);

#endif  // AI_HOME_MCP_TOOLS_H
