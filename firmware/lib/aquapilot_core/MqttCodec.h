#pragma once
// MQTT-Vertrag v1 (docs/schnittstellen.md): Topics, JSON-Nachrichten und Home-Assistant-Discovery.
// Reine Funktionen ohne Netzwerk, nativ getestet. Zonen sind in allen Nachrichten 1-basiert.

#include <cstddef>
#include <cstdint>

#include "Irrigation.h"
#include "Settings.h"

namespace aquapilot::mqtt {

// aquapilot/v1/<deviceId>/<suffix>
size_t topic(char* out, size_t len, const char* deviceId, const char* suffix);

constexpr const char* kState = "state";        // Telemetrie, retained
constexpr const char* kStatus = "status";      // online/offline, retained, LWT
constexpr const char* kConfig = "config";      // gültige Einstellungen, retained
constexpr const char* kConfigSet = "config/set";
constexpr const char* kCmd = "cmd";
constexpr const char* kEvent = "event";

struct DeviceInfo {
  const char* deviceId;
  const char* version;
  const char* gitRev;
  int32_t rssi = 0;
  uint32_t uptimeS = 0;
  bool timeValid = false;
};

size_t encodeState(const Irrigation& irr, const DeviceInfo& info, uint32_t now, char* out,
                   size_t len);
size_t encodeConfig(const DeviceSettings& s, uint8_t zoneCount, char* out, size_t len);
size_t encodeEvent(const Event& e, char* out, size_t len);

// Teil-Update, z. B. {"zone":1,"threshold":40} oder {"quiet_start":21}.
// Unbekannte Felder werden ignoriert. Das Ergebnis wird mit settings::sanitize begrenzt.
// false bei ungültigem JSON, ungültiger Zone oder wenn kein Feld passte.
bool decodeConfig(const char* json, size_t len, uint8_t zoneCount, DeviceSettings& inout);

enum class CommandType : uint8_t { None, Water, Flush, Stop, AckLeak };

struct Command {
  CommandType type = CommandType::None;
  uint8_t zone = 0;  // 0-basiert nach dem Dekodieren
  uint16_t ml = 0;   // 0 = Portion aus den Einstellungen
};

// {"action":"water","zone":1,"ml":50} · {"action":"flush","zone":1} · {"action":"stop"} ·
// {"action":"ack_leak"}
bool decodeCommand(const char* json, size_t len, uint8_t zoneCount, Command& out);

// Home-Assistant-Discovery: Anzahl der Entitäten und eine Entität pro Index.
uint8_t discoveryCount(uint8_t zoneCount);
bool encodeDiscovery(uint8_t index, const DeviceInfo& info, uint8_t zoneCount, char* topicOut,
                     size_t topicLen, char* payloadOut, size_t payloadLen);

}  // namespace aquapilot::mqtt
