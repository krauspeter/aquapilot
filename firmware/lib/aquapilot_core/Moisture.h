#pragma once
// Umrechnung Rohwert -> Prozent und Plausibilität (F-01, F-02, N-05).

#include <cstdint>

#include "SafetyLimits.h"

namespace aquapilot::moisture {

inline bool plausible(uint16_t raw) {
  return raw >= limits::kRawPlausibleMin && raw <= limits::kRawPlausibleMax;
}

// Gültig, wenn nass deutlich kleiner als trocken ist (kapazitiver Sensor).
inline bool validCalibration(uint16_t rawDry, uint16_t rawWet) {
  return plausible(rawDry) && plausible(rawWet) &&
         rawDry >= rawWet + limits::kMinCalibrationSpan;
}

// 0 % = trocken (rawDry), 100 % = nass (rawWet), begrenzt auf 0..100.
inline uint8_t toPercent(uint16_t raw, uint16_t rawDry, uint16_t rawWet) {
  if (rawDry <= rawWet) return 0;
  if (raw >= rawDry) return 0;
  if (raw <= rawWet) return 100;
  const uint32_t span = rawDry - rawWet;
  const uint32_t wetness = rawDry - raw;
  return static_cast<uint8_t>((wetness * 100 + span / 2) / span);
}

}  // namespace aquapilot::moisture
