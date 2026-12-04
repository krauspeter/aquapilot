#pragma once
// Regelung aller Zonen mit Sicherheitsgrenzen (Lastenheft F-01..F-08, F-20, F-26, F-27, N-01..N-05).
//
// Pro Zone ein Zustandsautomat:
//   Idle --(zu trocken, nichts gesperrt)--> Watering --(Portion fertig)--> Soaking
//   Soaking --(Einsickerzeit vorbei)--> Idle,   jeder Zustand --(Sensor unplausibel)--> SensorFault
// Es läuft immer höchstens eine Pumpe. Alle Zeiten in ms seit Start (millis()), Überlauf-sicher.

#include <cstdint>

#include "Hal.h"
#include "SafetyLimits.h"
#include "Settings.h"

namespace aquapilot {

enum class ZoneState : uint8_t { Idle, Watering, Soaking, SensorFault };

// Warum nicht (oder nicht mehr) gegossen wird
enum class Block : uint8_t {
  None,
  NotArmed,     // Not-Aus gedrückt
  TankEmpty,    // Schwimmer offen
  Leak,         // Leck erkannt, bis zur Quittierung
  BootLock,     // Anlaufsperre nach dem Start (N-02)
  QuietHours,   // Gießfenster geschlossen (F-04)
  DailyBudget,  // Tagesbudget erschöpft (N-01)
  Pause,        // Einsickerzeit/Mindestpause läuft
  SensorFault,  // Sensor unplausibel (N-05)
  AutoOff,      // Automatik in den Einstellungen aus
  Busy,         // andere Pumpe läuft
  InvalidZone,
  MaxRuntime,   // Laufzeitgrenze erreicht (nur als Stoppgrund)
};

enum class Trigger : uint8_t { Auto, Manual, Flush, Calibration };

enum class EventType : uint8_t {
  Watered,       // Pumpe gestoppt: zone, trigger, ml, reason (None = planmäßig)
  Blocked,       // automatisches Gießen gesperrt: zone, reason (nur bei Änderung)
  SensorFault,
  SensorOk,
  TankEmpty,
  TankOk,
  LeakDetected,
  LeakCleared,   // quittiert
  NotAusOn,
  NotAusOff,
};

struct Event {
  EventType type;
  uint8_t zone = 0;
  Trigger trigger = Trigger::Auto;
  uint16_t ml = 0;
  Block reason = Block::None;
};

class IEventSink {
 public:
  virtual ~IEventSink() = default;
  virtual void onEvent(const Event& e) = 0;
};

struct ZoneStatus {
  ZoneState state = ZoneState::Idle;
  bool measured = false;
  uint16_t raw = 0;
  uint8_t pct = 0;
  bool needsWater = false;
  uint16_t usedMl = 0;        // im aktuellen 24-h-Fenster
  uint16_t lastMl = 0;        // letzte Portion
  Block lastBlock = Block::None;
};

const char* toString(Block b);
const char* toString(ZoneState s);
const char* toString(Trigger t);
const char* toString(EventType t);

class Irrigation {
 public:
  // railArmed: Spannung nach dem Not-Aus, railLive: nach Schwimmer/Leck-Relais (siehe pins.h).
  // leak darf nullptr sein (vor Phase 1c).
  Irrigation(IMoistureSensor* const* sensors, IPump* const* pumps, uint8_t zoneCount,
             IBinaryInput& railArmed, IBinaryInput& railLive, IBinaryInput* leak);

  void setEventSink(IEventSink* sink) { sink_ = sink; }

  // Pumpen aus, Anlaufsperre starten, Einstellungen übernehmen.
  void begin(uint32_t now, const DeviceSettings& s);
  void applySettings(const DeviceSettings& s);
  const DeviceSettings& settings() const { return settings_; }

  // Zyklisch aufrufen (z. B. alle 100 ms). hour = Ortszeit 0..23, -1 = unbekannt.
  void update(uint32_t now, int8_t hour);

  // Manuell gießen (F-07). ml = 0 -> Portion aus den Einstellungen.
  // Gießfenster, Anlaufsperre und Automatik gelten nicht, alle übrigen Grenzen schon.
  Block requestWater(uint8_t zone, uint16_t ml, Trigger trigger, uint32_t now);
  // Spülen (F-08): läuft bis zur Laufzeitgrenze, zum Tagesbudget oder bis stop().
  Block requestFlush(uint8_t zone, uint32_t now) { return requestWater(zone, 0xFFFF, Trigger::Flush, now); }
  void stop(uint32_t now);

  // Förderrate einmessen (UC-06): fester Lauf in einen Messbecher, zählt nicht zum Budget.
  Block startFlowCalibration(uint8_t zone, uint32_t now);
  bool finishFlowCalibration(uint8_t zone, uint16_t measuredMl);

  // Kalibrierung Feuchtesensor (UC-05)
  uint16_t readRaw(uint8_t zone);
  bool setCalibration(uint8_t zone, uint16_t rawDry, uint16_t rawWet);

  void acknowledgeLeak();

  uint8_t zoneCount() const { return zoneCount_; }
  const ZoneStatus& zone(uint8_t z) const { return zones_[z < zoneCount_ ? z : 0]; }
  int8_t activeZone() const { return active_; }
  Trigger activeTrigger() const { return activeTrigger_; }
  bool notAus() const { return notAus_; }
  bool tankEmpty() const { return tankEmpty_; }
  bool leakLatched() const { return leakLatched_; }
  bool bootLockActive(uint32_t now) const { return now - bootAt_ < limits::kBootLockMs; }
  Block globalBlock() const;

  static uint32_t mlToMs(uint16_t ml, uint16_t flowCentiMlPerS);
  static uint16_t msToMl(uint32_t ms, uint16_t flowCentiMlPerS);

 private:
  void readInputs();
  void measure(uint8_t z);
  void startPump(uint8_t z, uint32_t runMs, Trigger trigger, uint32_t now);
  void stopPump(uint32_t now, Block reason);
  Block autoBlock(uint8_t z, uint32_t now, int8_t hour) const;
  uint16_t remainingBudget(uint8_t z) const;
  void emit(const Event& e);

  IMoistureSensor* const* sensors_;
  IPump* const* pumps_;
  uint8_t zoneCount_;
  IBinaryInput& railArmed_;
  IBinaryInput& railLive_;
  IBinaryInput* leak_;
  IEventSink* sink_ = nullptr;

  DeviceSettings settings_;
  ZoneStatus zones_[limits::kMaxZones];
  uint32_t lastMeasureAt_[limits::kMaxZones] = {};
  uint32_t lastStopAt_[limits::kMaxZones] = {};
  bool everWatered_[limits::kMaxZones] = {};

  uint32_t bootAt_ = 0;
  uint32_t windowStart_ = 0;
  int8_t active_ = -1;
  Trigger activeTrigger_ = Trigger::Auto;
  uint32_t pumpStartAt_ = 0;
  uint32_t pumpRunMs_ = 0;
  uint32_t lastCalibrationRunMs_[limits::kMaxZones] = {};
  uint8_t nextZone_ = 0;

  bool notAus_ = false;
  bool tankEmpty_ = false;
  bool leakLatched_ = false;
  bool leakActive_ = false;
};

}  // namespace aquapilot
