#pragma once
// Schnittstellen zur Hardware (ADR-0003). Die Kernlogik kennt nur diese Klassen; die Adapter fürs
// Board stehen in src/ArduinoHal.h, die Fakes für die Tests in test/fakes/.

#include <cstdint>

namespace aquapilot {

class IMoistureSensor {
 public:
  virtual ~IMoistureSensor() = default;
  // Rohwert des ADC (10 bit), bei kapazitiven Sensoren: trocken = hoch, nass = niedrig
  virtual uint16_t readRaw() = 0;
};

class IPump {
 public:
  virtual ~IPump() = default;
  virtual void set(bool on) = 0;
};

class IBinaryInput {
 public:
  virtual ~IBinaryInput() = default;
  virtual bool active() = 0;
};

}  // namespace aquapilot
