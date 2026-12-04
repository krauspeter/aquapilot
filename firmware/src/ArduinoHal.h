#pragma once
// Dünne Adapter von Hal.h auf die Pins des Uno R4 WiFi. Keine Logik hier (ADR-0003).

#include <Arduino.h>
#include <Hal.h>

namespace aquapilot {

// Kapazitiver Sensor v2.0 am Analogeingang, Mittelwert aus 8 Messungen
class AnalogMoistureSensor : public IMoistureSensor {
 public:
  explicit AnalogMoistureSensor(uint8_t pin) : pin_(pin) {}
  uint16_t readRaw() override {
    uint32_t sum = 0;
    for (int i = 0; i < 8; ++i) {
      sum += analogRead(pin_);
      delayMicroseconds(250);
    }
    return static_cast<uint16_t>(sum / 8);
  }

 private:
  uint8_t pin_;
};

// Pumpe über Low-Side-MOSFET, HIGH = an
class DigitalPump : public IPump {
 public:
  explicit DigitalPump(uint8_t pin) : pin_(pin) {}
  // Sofort beim Start aufrufen, damit der Pin nie undefiniert ist (N-02)
  void begin() {
    digitalWrite(pin_, LOW);
    pinMode(pin_, OUTPUT);
    digitalWrite(pin_, LOW);
  }
  void set(bool on) override { digitalWrite(pin_, on ? HIGH : LOW); }

 private:
  uint8_t pin_;
};

// Digitaler Eingang mit Entprellung: Ein neuer Pegel gilt erst, wenn er stableMs lang anliegt.
// Gegen Wellen am Schwimmer und Störungen auf den Leitungen.
class DebouncedInput : public IBinaryInput {
 public:
  DebouncedInput(uint8_t pin, bool activeHigh, uint8_t mode, uint32_t stableMs)
      : pin_(pin), activeHigh_(activeHigh), mode_(mode), stableMs_(stableMs) {}
  void begin() {
    pinMode(pin_, mode_);
    stable_ = raw();
    candidate_ = stable_;
    since_ = millis();
  }
  bool active() override {
    const bool now = raw();
    const uint32_t t = millis();
    if (now != candidate_) {
      candidate_ = now;
      since_ = t;
    } else if (candidate_ != stable_ && t - since_ >= stableMs_) {
      stable_ = candidate_;
    }
    return stable_;
  }

 private:
  bool raw() const { return (digitalRead(pin_) == HIGH) == activeHigh_; }
  uint8_t pin_;
  bool activeHigh_;
  uint8_t mode_;
  uint32_t stableMs_;
  bool stable_ = false;
  bool candidate_ = false;
  uint32_t since_ = 0;
};

}  // namespace aquapilot
