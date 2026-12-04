#pragma once
// Harte Sicherheitsgrenzen (Lastenheft N-01, N-02). Kein Befehl, keine Einstellung und kein
// Profil kann sie überschreiten. Änderungen nur mit Test und Eintrag in docs/sicherheit.md.

#include <cstdint>

namespace aquapilot::limits {

constexpr uint8_t kMaxZones = 4;

// N-01: Pumpenlaufzeit am Stück
constexpr uint32_t kMaxRunMs = 30UL * 1000;
// N-01: Wasser pro Zone in einem 24-h-Fenster
constexpr uint16_t kMaxDailyMl = 500;
// N-01: Mindestpause zwischen zwei automatischen Portionen einer Zone
constexpr uint32_t kMinPauseMs = 10UL * 60 * 1000;
// N-02: Anlaufsperre für automatisches Gießen nach jedem Start
constexpr uint32_t kBootLockMs = 30UL * 60 * 1000;
// Länge des Budget-Fensters
constexpr uint32_t kBudgetWindowMs = 24UL * 3600 * 1000;

// Messtakt (N-23)
constexpr uint32_t kMeasureIntervalMs = 60UL * 1000;

// Förderrate in 1/100 ml/s. Der Standard ist bewusst hoch angesetzt: Ist die echte Pumpe
// langsamer, läuft sie kürzer und gibt weniger Wasser, und das Budget wird eher zu früh als zu
// spät erreicht. Nach dem Einmessen (UC-06) gilt der gemessene Wert.
constexpr uint16_t kDefaultFlowCentiMlPerS = 4000;  // 40 ml/s
constexpr uint16_t kMinFlowCentiMlPerS = 50;        // 0,5 ml/s
constexpr uint16_t kMaxFlowCentiMlPerS = 10000;     // 100 ml/s

// Kleinste sinnvolle Portion; darunter wird nicht gepumpt
constexpr uint16_t kMinPortionMl = 5;

// Kapazitiver Sensor v2.0 an 10-bit-ADC: Werte außerhalb gelten als Kabelbruch/Kurzschluss (N-05)
constexpr uint16_t kRawPlausibleMin = 50;
constexpr uint16_t kRawPlausibleMax = 1000;
// Mindestabstand zwischen Trocken- und Nasswert einer gültigen Kalibrierung
constexpr uint16_t kMinCalibrationSpan = 50;

// Dauer des festen Laufs zum Einmessen der Förderrate (UC-06)
constexpr uint32_t kFlowCalibrationRunMs = 10UL * 1000;

}  // namespace aquapilot::limits
