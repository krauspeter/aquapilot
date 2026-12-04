#pragma once
// Pinbelegung Uno R4 WiFi, Phase 1 (Breadboard). Verdrahtung: hardware/verdrahtung.md.
// Änderungen hier immer zusammen mit hardware/verdrahtung.md.

#include <Arduino.h>

namespace aquapilot::pins {

// Kapazitive Feuchtesensoren v2.0 (analog, 10 bit). Zone 1..4
constexpr uint8_t kMoisture[4] = {A0, A1, A2, A3};

// Pumpen über Logic-Level-MOSFET (Low-Side), HIGH = an. Zone 1..4
constexpr uint8_t kPump[4] = {4, 5, 6, 7};

// Pumpenschiene, über Spannungsteiler eingelesen (siehe verdrahtung.md):
//   kRailArmed: nach dem Not-Aus-Schalter  -> HIGH = Not-Aus nicht gedrückt
//   kRailLive:  nach Schwimmer (+ ab 1c Leck-Relais) -> HIGH = Pumpen haben Strom
// Tank leer = armed && !live (Schwimmer offen).
constexpr uint8_t kRailArmed = 2;
constexpr uint8_t kRailLive = 3;

// Ab Phase 1c
constexpr uint8_t kLeak = 8;     // Lecksensor-Modul, digitaler Ausgang, HIGH = nass
constexpr uint8_t kButton = 9;   // Taster gegen GND, interner Pull-up

// I2C (ab Phase 1c): ToF-Füllstand und SHT31 über den Qwiic-Anschluss (Wire1).

}  // namespace aquapilot::pins
