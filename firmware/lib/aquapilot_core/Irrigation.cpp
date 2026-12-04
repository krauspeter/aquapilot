#include "Irrigation.h"

#include "LocalTime.h"
#include "Moisture.h"

namespace aquapilot {

const char* toString(Block b) {
  switch (b) {
    case Block::None: return "none";
    case Block::NotArmed: return "not_aus";
    case Block::TankEmpty: return "tank_empty";
    case Block::Leak: return "leak";
    case Block::BootLock: return "boot_lock";
    case Block::QuietHours: return "quiet_hours";
    case Block::DailyBudget: return "daily_budget";
    case Block::Pause: return "pause";
    case Block::SensorFault: return "sensor_fault";
    case Block::AutoOff: return "auto_off";
    case Block::Busy: return "busy";
    case Block::InvalidZone: return "invalid_zone";
    case Block::MaxRuntime: return "max_runtime";
  }
  return "unknown";
}

const char* toString(ZoneState s) {
  switch (s) {
    case ZoneState::Idle: return "idle";
    case ZoneState::Watering: return "watering";
    case ZoneState::Soaking: return "soaking";
    case ZoneState::SensorFault: return "sensor_fault";
  }
  return "unknown";
}

const char* toString(Trigger t) {
  switch (t) {
    case Trigger::Auto: return "auto";
    case Trigger::Manual: return "manual";
    case Trigger::Flush: return "flush";
    case Trigger::Calibration: return "calibration";
  }
  return "unknown";
}

const char* toString(EventType t) {
  switch (t) {
    case EventType::Watered: return "watered";
    case EventType::Blocked: return "blocked";
    case EventType::SensorFault: return "sensor_fault";
    case EventType::SensorOk: return "sensor_ok";
    case EventType::TankEmpty: return "tank_empty";
    case EventType::TankOk: return "tank_ok";
    case EventType::LeakDetected: return "leak";
    case EventType::LeakCleared: return "leak_cleared";
    case EventType::NotAusOn: return "not_aus_on";
    case EventType::NotAusOff: return "not_aus_off";
  }
  return "unknown";
}

Irrigation::Irrigation(IMoistureSensor* const* sensors, IPump* const* pumps, uint8_t zoneCount,
                       IBinaryInput& railArmed, IBinaryInput& railLive, IBinaryInput* leak)
    : sensors_(sensors),
      pumps_(pumps),
      zoneCount_(zoneCount > limits::kMaxZones ? limits::kMaxZones : zoneCount),
      railArmed_(railArmed),
      railLive_(railLive),
      leak_(leak) {}

uint32_t Irrigation::mlToMs(uint16_t ml, uint16_t flowCentiMlPerS) {
  if (flowCentiMlPerS == 0) return 0;
  return static_cast<uint32_t>(ml) * 100000UL / flowCentiMlPerS;
}

uint16_t Irrigation::msToMl(uint32_t ms, uint16_t flowCentiMlPerS) {
  const uint64_t ml = (static_cast<uint64_t>(ms) * flowCentiMlPerS + 50000) / 100000;
  return ml > 0xFFFF ? 0xFFFF : static_cast<uint16_t>(ml);
}

void Irrigation::begin(uint32_t now, const DeviceSettings& s) {
  // N-02: Pumpen sicher aus, bevor irgendetwas anderes passiert
  for (uint8_t z = 0; z < zoneCount_; ++z) pumps_[z]->set(false);
  active_ = -1;
  bootAt_ = now;
  windowStart_ = now;
  applySettings(s);
  for (uint8_t z = 0; z < zoneCount_; ++z) {
    zones_[z] = ZoneStatus{};
    everWatered_[z] = false;
  }
  readInputs();
  for (uint8_t z = 0; z < zoneCount_; ++z) measure(z);
  for (uint8_t z = 0; z < zoneCount_; ++z) lastMeasureAt_[z] = now;
}

void Irrigation::applySettings(const DeviceSettings& s) { settings_ = settings::sanitize(s); }

void Irrigation::emit(const Event& e) {
  if (sink_ != nullptr) sink_->onEvent(e);
}

void Irrigation::readInputs() {
  const bool armed = railArmed_.active();
  const bool live = railLive_.active();
  const bool leak = leak_ != nullptr && leak_->active();

  const bool notAusNow = !armed;
  if (notAusNow != notAus_) {
    notAus_ = notAusNow;
    emit(Event{notAusNow ? EventType::NotAusOn : EventType::NotAusOff});
  }
  // Tank leer = Not-Aus frei, aber Pumpenschiene tot. Bei Leck schaltet ab 1c auch das Relais
  // die Schiene ab; dann ist das Leck die Ursache, nicht der Tank.
  const bool tankEmptyNow = armed && !live && !leak && !leakLatched_;
  if (tankEmptyNow != tankEmpty_) {
    tankEmpty_ = tankEmptyNow;
    emit(Event{tankEmptyNow ? EventType::TankEmpty : EventType::TankOk});
  }
  if (leak && !leakLatched_) {
    leakLatched_ = true;
    emit(Event{EventType::LeakDetected});
  }
  leakActive_ = leak;
}

void Irrigation::acknowledgeLeak() {
  // Quittieren geht erst, wenn der Sensor wieder trocken ist (UC-10)
  if (leakLatched_ && !leakActive_) {
    leakLatched_ = false;
    emit(Event{EventType::LeakCleared});
  }
}

Block Irrigation::globalBlock() const {
  if (notAus_) return Block::NotArmed;
  if (leakLatched_) return Block::Leak;
  if (tankEmpty_) return Block::TankEmpty;
  return Block::None;
}

void Irrigation::measure(uint8_t z) {
  ZoneStatus& st = zones_[z];
  const ZoneSettings& cfg = settings_.zones[z];
  st.raw = sensors_[z]->readRaw();
  st.measured = true;
  if (!moisture::plausible(st.raw)) {
    st.needsWater = false;
    if (st.state != ZoneState::SensorFault) {
      if (st.state == ZoneState::Watering && activeTrigger_ == Trigger::Auto) {
        // automatische Portion sofort beenden, wenn der Sensor wegbricht
        stopPump(lastMeasureAt_[z], Block::SensorFault);
      }
      if (st.state != ZoneState::Watering) st.state = ZoneState::SensorFault;
      emit(Event{EventType::SensorFault, z});
    }
    return;
  }
  st.pct = moisture::toPercent(st.raw, cfg.rawDry, cfg.rawWet);
  if (st.state == ZoneState::SensorFault) {
    st.state = ZoneState::Idle;
    emit(Event{EventType::SensorOk, z});
  }
  if (st.pct < cfg.thresholdPct) {
    st.needsWater = true;
  } else if (st.pct >= cfg.thresholdPct + cfg.hysteresisPct) {
    st.needsWater = false;
  }
}

uint16_t Irrigation::remainingBudget(uint8_t z) const {
  const uint16_t budget = settings_.zones[z].dailyBudgetMl;
  const uint16_t used = zones_[z].usedMl;
  return used >= budget ? 0 : static_cast<uint16_t>(budget - used);
}

Block Irrigation::autoBlock(uint8_t z, uint32_t now, int8_t hour) const {
  const ZoneStatus& st = zones_[z];
  const ZoneSettings& cfg = settings_.zones[z];
  if (!cfg.autoEnabled) return Block::AutoOff;
  if (st.state == ZoneState::SensorFault) return Block::SensorFault;
  const Block g = globalBlock();
  if (g != Block::None) return g;
  if (st.state == ZoneState::Soaking || st.state == ZoneState::Watering) return Block::Pause;
  if (everWatered_[z] && now - lastStopAt_[z] < limits::kMinPauseMs) return Block::Pause;
  if (bootLockActive(now)) return Block::BootLock;
  if (localtime::inQuietHours(hour, settings_.quietStartHour, settings_.quietEndHour)) {
    return Block::QuietHours;
  }
  if (remainingBudget(z) < limits::kMinPortionMl) return Block::DailyBudget;
  if (active_ >= 0) return Block::Busy;
  return Block::None;
}

void Irrigation::startPump(uint8_t z, uint32_t runMs, Trigger trigger, uint32_t now) {
  if (runMs > limits::kMaxRunMs) runMs = limits::kMaxRunMs;
  active_ = static_cast<int8_t>(z);
  activeTrigger_ = trigger;
  pumpStartAt_ = now;
  pumpRunMs_ = runMs;
  zones_[z].state = ZoneState::Watering;
  pumps_[z]->set(true);
}

void Irrigation::stopPump(uint32_t now, Block reason) {
  if (active_ < 0) return;
  const uint8_t z = static_cast<uint8_t>(active_);
  pumps_[z]->set(false);
  uint32_t ran = now - pumpStartAt_;
  if (ran > limits::kMaxRunMs) ran = limits::kMaxRunMs;
  const ZoneSettings& cfg = settings_.zones[z];
  const uint16_t ml = msToMl(ran, cfg.flowCentiMlPerS);
  ZoneStatus& st = zones_[z];
  if (activeTrigger_ == Trigger::Calibration) {
    lastCalibrationRunMs_[z] = ran;
    st.state = ZoneState::Idle;
  } else {
    const uint32_t used = static_cast<uint32_t>(st.usedMl) + ml;
    st.usedMl = used > 0xFFFF ? 0xFFFF : static_cast<uint16_t>(used);
    st.lastMl = ml;
    st.state = ZoneState::Soaking;
    lastStopAt_[z] = now;
    everWatered_[z] = true;
  }
  if (!moisture::plausible(st.raw) && st.measured) st.state = ZoneState::SensorFault;
  Event e{EventType::Watered, z, activeTrigger_, ml, reason};
  active_ = -1;
  emit(e);
}

void Irrigation::stop(uint32_t now) { stopPump(now, Block::None); }

void Irrigation::update(uint32_t now, int8_t hour) {
  readInputs();

  // 24-h-Fenster für das Tagesbudget
  if (now - windowStart_ >= limits::kBudgetWindowMs) {
    windowStart_ = now;
    for (uint8_t z = 0; z < zoneCount_; ++z) zones_[z].usedMl = 0;
  }

  // Laufende Pumpe überwachen
  if (active_ >= 0) {
    const Block g = globalBlock();
    const uint32_t ran = now - pumpStartAt_;
    if (g != Block::None) {
      stopPump(now, g);
    } else if (ran >= limits::kMaxRunMs) {
      stopPump(now, Block::MaxRuntime);
    } else if (ran >= pumpRunMs_) {
      stopPump(now, Block::None);
    }
  }

  // Messen
  for (uint8_t z = 0; z < zoneCount_; ++z) {
    if (now - lastMeasureAt_[z] >= limits::kMeasureIntervalMs) {
      lastMeasureAt_[z] = now;
      measure(z);
    }
  }

  // Einsickerzeit
  for (uint8_t z = 0; z < zoneCount_; ++z) {
    ZoneStatus& st = zones_[z];
    if (st.state == ZoneState::Soaking &&
        now - lastStopAt_[z] >= static_cast<uint32_t>(settings_.zones[z].soakMin) * 60000UL) {
      st.state = ZoneState::Idle;
      // nach dem Einsickern sofort neu messen
      lastMeasureAt_[z] = now;
      measure(z);
    }
  }

  // Automatik: Zonen reihum, immer nur eine Pumpe
  for (uint8_t i = 0; i < zoneCount_; ++i) {
    const uint8_t z = static_cast<uint8_t>((nextZone_ + i) % zoneCount_);
    ZoneStatus& st = zones_[z];
    if (!st.needsWater) {
      st.lastBlock = Block::None;
      continue;
    }
    const Block b = autoBlock(z, now, hour);
    if (b != st.lastBlock && b != Block::None && b != Block::Pause && b != Block::Busy) {
      emit(Event{EventType::Blocked, z, Trigger::Auto, 0, b});
    }
    st.lastBlock = b;
    if (b == Block::None) {
      const ZoneSettings& cfg = settings_.zones[z];
      uint16_t ml = cfg.portionMl;
      const uint16_t rest = remainingBudget(z);
      if (ml > rest) ml = rest;
      startPump(z, mlToMs(ml, cfg.flowCentiMlPerS), Trigger::Auto, now);
      nextZone_ = static_cast<uint8_t>((z + 1) % zoneCount_);
      break;
    }
  }
}

Block Irrigation::requestWater(uint8_t zone, uint16_t ml, Trigger trigger, uint32_t now) {
  if (zone >= zoneCount_) return Block::InvalidZone;
  readInputs();
  const Block g = globalBlock();
  if (g != Block::None) return g;
  if (active_ >= 0) return Block::Busy;
  const ZoneSettings& cfg = settings_.zones[zone];
  if (ml == 0) ml = cfg.portionMl;
  const uint16_t rest = remainingBudget(zone);
  if (rest < limits::kMinPortionMl) return Block::DailyBudget;
  if (ml > rest) ml = rest;
  if (ml < limits::kMinPortionMl) ml = limits::kMinPortionMl;
  startPump(zone, mlToMs(ml, cfg.flowCentiMlPerS), trigger == Trigger::Auto ? Trigger::Manual : trigger,
            now);
  return Block::None;
}

Block Irrigation::startFlowCalibration(uint8_t zone, uint32_t now) {
  if (zone >= zoneCount_) return Block::InvalidZone;
  readInputs();
  const Block g = globalBlock();
  if (g != Block::None) return g;
  if (active_ >= 0) return Block::Busy;
  lastCalibrationRunMs_[zone] = 0;
  startPump(zone, limits::kFlowCalibrationRunMs, Trigger::Calibration, now);
  return Block::None;
}

bool Irrigation::finishFlowCalibration(uint8_t zone, uint16_t measuredMl) {
  if (zone >= zoneCount_ || lastCalibrationRunMs_[zone] == 0 || measuredMl == 0) return false;
  const uint64_t flow =
      static_cast<uint64_t>(measuredMl) * 100000ULL / lastCalibrationRunMs_[zone];
  if (flow < limits::kMinFlowCentiMlPerS || flow > limits::kMaxFlowCentiMlPerS) return false;
  settings_.zones[zone].flowCentiMlPerS = static_cast<uint16_t>(flow);
  lastCalibrationRunMs_[zone] = 0;
  return true;
}

uint16_t Irrigation::readRaw(uint8_t zone) {
  return zone < zoneCount_ ? sensors_[zone]->readRaw() : 0;
}

bool Irrigation::setCalibration(uint8_t zone, uint16_t rawDry, uint16_t rawWet) {
  if (zone >= zoneCount_ || !moisture::validCalibration(rawDry, rawWet)) return false;
  settings_.zones[zone].rawDry = rawDry;
  settings_.zones[zone].rawWet = rawWet;
  return true;
}

}  // namespace aquapilot
