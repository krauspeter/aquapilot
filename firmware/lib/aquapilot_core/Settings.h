#pragma once
// Einstellungen (F-10) mit Validierung (N-06) und Speicherformat für das EEPROM (N-22).

#include <cstddef>
#include <cstdint>

#include "SafetyLimits.h"

namespace aquapilot {

struct ZoneSettings {
  uint8_t thresholdPct = 35;    // unter diesem Wert gießen
  uint8_t hysteresisPct = 10;   // gießen, bis threshold + hysteresis erreicht ist
  uint16_t portionMl = 50;      // Standard ohne Profil (Lastenheft F-03)
  uint16_t soakMin = 30;        // Einsickerzeit nach jeder Portion
  uint16_t dailyBudgetMl = 300; // <= limits::kMaxDailyMl
  bool autoEnabled = true;
  bool fallbackEnabled = false; // Notbetrieb bei Sensorfehler (F-06, opt-in, ab Phase 1c)
  uint16_t rawDry = 520;        // Kalibrierung (UC-05)
  uint16_t rawWet = 260;
  uint16_t flowCentiMlPerS = limits::kDefaultFlowCentiMlPerS;  // Förderrate (UC-06)
};

struct DeviceSettings {
  uint8_t quietStartHour = 22;  // Gießsperre nachts (F-04)
  uint8_t quietEndHour = 7;
  ZoneSettings zones[limits::kMaxZones];
};

namespace settings {

template <typename T>
constexpr T clamp(T v, T lo, T hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

// Begrenzt jeden Wert auf den erlaubten Bereich. Ungültige Kalibrierung -> Standardwerte.
ZoneSettings sanitize(const ZoneSettings& in);
DeviceSettings sanitize(const DeviceSettings& in);

// Speicherformat: Magic, Version, Daten, CRC32. Ungültig -> false (Aufrufer nutzt Standardwerte).
constexpr uint32_t kMagic = 0x41505331;  // "APS1"
constexpr uint16_t kFormatVersion = 1;
constexpr size_t kStoredSize = 8 + 2 + limits::kMaxZones * 16 + 4;

size_t encode(const DeviceSettings& s, uint8_t* out, size_t len);
bool decode(const uint8_t* in, size_t len, DeviceSettings& out);

uint32_t crc32(const uint8_t* data, size_t len);

}  // namespace settings
}  // namespace aquapilot
