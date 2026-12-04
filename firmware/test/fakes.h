#pragma once
// Test-Doubles für die Hardware-Schnittstellen aus Hal.h und ein Prüfstand für Irrigation.

#include <Irrigation.h>

#include <vector>

namespace fakes {

using namespace aquapilot;

struct FakeSensor : IMoistureSensor {
  uint16_t raw = 300;  // nass
  uint16_t readRaw() override { return raw; }
};

struct FakePump : IPump {
  bool on = false;
  int starts = 0;
  void set(bool v) override {
    if (v && !on) ++starts;
    on = v;
  }
};

struct FakeInput : IBinaryInput {
  explicit FakeInput(bool v) : value(v) {}
  bool value;
  bool active() override { return value; }
};

struct Recorder : IEventSink {
  std::vector<Event> events;
  void onEvent(const Event& e) override { events.push_back(e); }
  int count(EventType t) const {
    int n = 0;
    for (const auto& e : events) n += e.type == t ? 1 : 0;
    return n;
  }
  const Event* last(EventType t) const {
    for (auto it = events.rbegin(); it != events.rend(); ++it)
      if (it->type == t) return &*it;
    return nullptr;
  }
};

// Rohwerte bei Standard-Kalibrierung (trocken 520, nass 260)
constexpr uint16_t kDry15 = 480;   // 15 %
constexpr uint16_t kMid40 = 416;   // 40 %
constexpr uint16_t kWet85 = 300;   // 85 %

struct Rig {
  FakeSensor sensor[4];
  FakePump pump[4];
  IMoistureSensor* sensors[4];
  IPump* pumps[4];
  FakeInput armed{true};
  FakeInput live{true};
  FakeInput leak{false};
  Recorder rec;
  Irrigation irr;
  DeviceSettings cfg;
  uint32_t now = 0;
  int8_t hour = -1;

  explicit Rig(uint8_t zones = 1)
      : sensors{&sensor[0], &sensor[1], &sensor[2], &sensor[3]},
        pumps{&pump[0], &pump[1], &pump[2], &pump[3]},
        irr(sensors, pumps, zones, armed, live, &leak) {
    for (auto& z : cfg.zones) z.flowCentiMlPerS = 1000;  // 10 ml/s -> 50 ml = 5 s
    irr.setEventSink(&rec);
  }

  void begin() { irr.begin(now, cfg); }

  // Zeit in Schritten von 250 ms vorlaufen lassen
  void advance(uint32_t ms) {
    const uint32_t end = now + ms;
    while (now < end) {
      now += 250;
      irr.update(now, hour);
    }
  }

  void skipBootLock() { advance(limits::kBootLockMs + 1000); }
};

constexpr uint32_t kMin = 60UL * 1000;

}  // namespace fakes
