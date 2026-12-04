#pragma once
// Gerätekonfiguration, die nicht geheim ist. Grenzwerte für die Sicherheit stehen nicht hier,
// sondern fest in lib/aquapilot_core/SafetyLimits.h.

#include <cstdint>

namespace aquapilot::config {

// Geräte-ID: Teil der MQTT-Topics (aquapilot/v1/<id>/...) und der Home-Assistant-Entitäten
// (z. B. sensor.ap1_zone1_moisture). Pro Gerät eindeutig, nur a-z, 0-9 und _.
constexpr const char* kDeviceId = "ap1";

// Zonen, die an diesem Gerät angeschlossen sind (Phase 1: 1, ab Phase 2 bis 4).
constexpr uint8_t kZoneCount = 1;

// Takt
constexpr uint32_t kTelemetryIntervalMs = 300000;   // alle 5 min melden (N-23)
constexpr uint32_t kReconnectIntervalMs = 30000;    // WLAN/MQTT neu versuchen
constexpr uint32_t kNtpRefreshMs = 6UL * 3600 * 1000;
constexpr uint32_t kWatchdogMs = 5000;              // Uno R4: höchstens ca. 5,5 s
constexpr uint32_t kWifiConnectTimeoutMs = 3000;    // muss unter kWatchdogMs liegen

}  // namespace aquapilot::config
