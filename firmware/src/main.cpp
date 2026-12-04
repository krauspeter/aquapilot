// AquaPilot – Hauptprogramm für den Uno R4 WiFi.
// Ablauf: Pumpen sicher aus -> Einstellungen laden -> Regelung starten -> Schleife:
//   Watchdog, Regelung, serielle Befehle, WLAN/MQTT (nur wenn keine Pumpe läuft), Telemetrie.

#include <Arduino.h>
#include <CommandLine.h>
#include <EEPROM.h>
#include <Irrigation.h>
#include <LocalTime.h>
#include <MqttCodec.h>
#include <WDT.h>

#include "ArduinoHal.h"
#include "Network.h"
#include "config.h"
#include "pins.h"
#include "version.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "include/secrets.h fehlt: cp include/secrets.example.h include/secrets.h (siehe TESTEN.md)"
#endif

using namespace aquapilot;

namespace {

AnalogMoistureSensor sensor1(pins::kMoisture[0]), sensor2(pins::kMoisture[1]),
    sensor3(pins::kMoisture[2]), sensor4(pins::kMoisture[3]);
DigitalPump pump1(pins::kPump[0]), pump2(pins::kPump[1]), pump3(pins::kPump[2]),
    pump4(pins::kPump[3]);
IMoistureSensor* const sensors[] = {&sensor1, &sensor2, &sensor3, &sensor4};
IPump* const pumps[] = {&pump1, &pump2, &pump3, &pump4};
DigitalPump* const pumpPins[] = {&pump1, &pump2, &pump3, &pump4};

DebouncedInput railArmed(pins::kRailArmed, true, INPUT, 200);
DebouncedInput railLive(pins::kRailLive, true, INPUT, 500);
// Lecksensor ab Phase 1c: dann hier &leak übergeben
// DebouncedInput leak(pins::kLeak, true, INPUT, 200);

Irrigation irrigation(sensors, pumps, config::kZoneCount, railArmed, railLive, nullptr);
Network network;

bool stateDirty = true;
bool configDirty = true;
uint32_t lastTelemetry = 0;

// ---------------------------------------------------------------- Einstellungen im EEPROM

DeviceSettings loadSettings() {
  uint8_t buf[settings::kStoredSize];
  for (size_t i = 0; i < sizeof buf; ++i) buf[i] = EEPROM.read(static_cast<int>(i));
  DeviceSettings s;
  if (settings::decode(buf, sizeof buf, s)) {
    Serial.println(F("[cfg] Einstellungen geladen"));
  } else {
    Serial.println(F("[cfg] keine gültigen Einstellungen im EEPROM, Standardwerte"));
  }
  return s;
}

void saveSettings() {
  uint8_t buf[settings::kStoredSize];
  const size_t n = settings::encode(irrigation.settings(), buf, sizeof buf);
  for (size_t i = 0; i < n; ++i) {
    if (EEPROM.read(static_cast<int>(i)) != buf[i]) EEPROM.write(static_cast<int>(i), buf[i]);
  }
  configDirty = true;
}

// ---------------------------------------------------------------- Ausgabe

void printBlock(Block b) {
  Serial.print(F("-> "));
  Serial.println(b == Block::None ? "ok" : toString(b));
}

void printStatus() {
  const uint32_t now = millis();
  Serial.print(F("AquaPilot "));
  Serial.print(AQUAPILOT_VERSION "+" AQUAPILOT_GIT_REV);
  Serial.print(F(" | Not-Aus: "));
  Serial.print(irrigation.notAus() ? F("JA") : F("nein"));
  Serial.print(F(" | Tank leer: "));
  Serial.print(irrigation.tankEmpty() ? F("JA") : F("nein"));
  Serial.print(F(" | Leck: "));
  Serial.print(irrigation.leakLatched() ? F("JA") : F("nein"));
  Serial.print(F(" | Anlaufsperre: "));
  Serial.print(irrigation.bootLockActive(now) ? F("aktiv") : F("aus"));
  Serial.print(F(" | MQTT: "));
  Serial.println(network.connected() ? F("verbunden") : F("getrennt"));
  for (uint8_t z = 0; z < irrigation.zoneCount(); ++z) {
    const ZoneStatus& st = irrigation.zone(z);
    const ZoneSettings& c = irrigation.settings().zones[z];
    Serial.print(F("  Zone "));
    Serial.print(z + 1);
    Serial.print(F(": "));
    Serial.print(st.pct);
    Serial.print(F(" % (roh "));
    Serial.print(st.raw);
    Serial.print(F(") "));
    Serial.print(toString(st.state));
    Serial.print(F(", Sperre "));
    Serial.print(toString(st.lastBlock));
    Serial.print(F(", 24 h "));
    Serial.print(st.usedMl);
    Serial.print('/');
    Serial.print(c.dailyBudgetMl);
    Serial.print(F(" ml | Schwelle "));
    Serial.print(c.thresholdPct);
    Serial.print(F(" %, Portion "));
    Serial.print(c.portionMl);
    Serial.print(F(" ml, Einsickern "));
    Serial.print(c.soakMin);
    Serial.print(F(" min, Kal. "));
    Serial.print(c.rawDry);
    Serial.print('/');
    Serial.print(c.rawWet);
    Serial.print(F(", Förderrate "));
    Serial.print(c.flowCentiMlPerS / 100.0, 2);
    Serial.print(F(" ml/s, Automatik "));
    Serial.println(c.autoEnabled ? F("an") : F("aus"));
  }
}

void printHelp() {
  Serial.println(F("Befehle: help | status | water <z> [ml] | flush <z> | stop | cal <z> dry|wet |"));
  Serial.println(F("         flow <z> run | flow <z> <ml> | set <z> threshold|hysteresis|portion|"));
  Serial.println(F("         soak|budget|auto|fallback <wert> | quiet <start> <ende> | ack"));
}

// ---------------------------------------------------------------- Ereignisse

class EventSink : public IEventSink {
 public:
  void onEvent(const Event& e) override {
    char buf[192];
    if (mqtt::encodeEvent(e, buf, sizeof buf) == 0) return;
    Serial.print(F("[event] "));
    Serial.println(buf);
    network.publish(mqtt::kEvent, buf, false);
    stateDirty = true;
  }
};
EventSink eventSink;

// ---------------------------------------------------------------- Befehle

void handleSerialLine(const char* line) {
  const uint32_t now = millis();
  const cli::Parsed p = cli::parse(line, irrigation.zoneCount());
  DeviceSettings s = irrigation.settings();
  switch (p.cmd) {
    case cli::Cmd::Help:
      printHelp();
      break;
    case cli::Cmd::Status:
      printStatus();
      break;
    case cli::Cmd::Water:
      printBlock(irrigation.requestWater(p.zone, static_cast<uint16_t>(p.a), Trigger::Manual, now));
      break;
    case cli::Cmd::Flush:
      printBlock(irrigation.requestFlush(p.zone, now));
      break;
    case cli::Cmd::Stop:
      irrigation.stop(now);
      break;
    case cli::Cmd::CalDry:
    case cli::Cmd::CalWet: {
      const uint16_t raw = irrigation.readRaw(p.zone);
      const ZoneSettings& c = s.zones[p.zone];
      const bool dry = p.cmd == cli::Cmd::CalDry;
      const bool ok = irrigation.setCalibration(p.zone, dry ? raw : c.rawDry, dry ? c.rawWet : raw);
      Serial.print(F("Rohwert "));
      Serial.print(raw);
      Serial.println(ok ? F(" gespeichert") : F(" abgelehnt (unplausibel oder zu nah am anderen Wert)"));
      if (ok) saveSettings();
      break;
    }
    case cli::Cmd::FlowRun:
      Serial.println(F("Pumpe läuft 10 s – Schlauch in einen Messbecher halten, danach: flow <z> <ml>"));
      printBlock(irrigation.startFlowCalibration(p.zone, now));
      break;
    case cli::Cmd::FlowSet:
      if (irrigation.finishFlowCalibration(p.zone, static_cast<uint16_t>(p.a))) {
        Serial.print(F("Förderrate "));
        Serial.print(irrigation.settings().zones[p.zone].flowCentiMlPerS / 100.0, 2);
        Serial.println(F(" ml/s gespeichert"));
        saveSettings();
      } else {
        Serial.println(F("abgelehnt: erst 'flow <z> run', Menge plausibel?"));
      }
      break;
    case cli::Cmd::Set: {
      ZoneSettings& z = s.zones[p.zone];
      const auto v = static_cast<uint16_t>(p.a < 0 ? 0 : (p.a > 0xFFFF ? 0xFFFF : p.a));
      switch (p.key) {
        case cli::Key::Threshold: z.thresholdPct = static_cast<uint8_t>(v > 255 ? 255 : v); break;
        case cli::Key::Hysteresis: z.hysteresisPct = static_cast<uint8_t>(v > 255 ? 255 : v); break;
        case cli::Key::Portion: z.portionMl = v; break;
        case cli::Key::Soak: z.soakMin = v; break;
        case cli::Key::Budget: z.dailyBudgetMl = v; break;
        case cli::Key::Auto: z.autoEnabled = v != 0; break;
        case cli::Key::Fallback: z.fallbackEnabled = v != 0; break;
        case cli::Key::None: break;
      }
      irrigation.applySettings(s);
      saveSettings();
      printStatus();
      break;
    }
    case cli::Cmd::Quiet:
      s.quietStartHour = static_cast<uint8_t>(p.a);
      s.quietEndHour = static_cast<uint8_t>(p.b);
      irrigation.applySettings(s);
      saveSettings();
      Serial.println(F("Gießsperre gespeichert"));
      break;
    case cli::Cmd::Ack:
      irrigation.acknowledgeLeak();
      Serial.println(irrigation.leakLatched() ? F("Leck noch aktiv") : F("ok"));
      break;
    case cli::Cmd::Invalid:
      Serial.println(F("unbekannter Befehl, 'help' zeigt alle"));
      break;
  }
  stateDirty = true;
}

void pollSerial() {
  static char line[64];
  static size_t len = 0;
  while (Serial.available()) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      if (len > 0) {
        line[len] = '\0';
        handleSerialLine(line);
        len = 0;
      }
    } else if (len < sizeof line - 1) {
      line[len++] = c;
    }
  }
}

void handleMqtt(const char* suffix, const char* payload, size_t len) {
  const uint32_t now = millis();
  if (strcmp(suffix, mqtt::kConfigSet) == 0) {
    DeviceSettings s = irrigation.settings();
    if (mqtt::decodeConfig(payload, len, irrigation.zoneCount(), s)) {
      irrigation.applySettings(s);
      saveSettings();
      Serial.println(F("[mqtt] Einstellungen übernommen"));
    } else {
      Serial.println(F("[mqtt] Einstellungen verworfen (ungültig)"));
    }
  } else if (strcmp(suffix, mqtt::kCmd) == 0) {
    mqtt::Command c;
    if (!mqtt::decodeCommand(payload, len, irrigation.zoneCount(), c)) {
      Serial.println(F("[mqtt] Befehl verworfen (ungültig)"));
      return;
    }
    switch (c.type) {
      case mqtt::CommandType::Water:
        printBlock(irrigation.requestWater(c.zone, c.ml, Trigger::Manual, now));
        break;
      case mqtt::CommandType::Flush:
        printBlock(irrigation.requestFlush(c.zone, now));
        break;
      case mqtt::CommandType::Stop:
        irrigation.stop(now);
        break;
      case mqtt::CommandType::AckLeak:
        irrigation.acknowledgeLeak();
        break;
      case mqtt::CommandType::None:
        break;
    }
  }
  stateDirty = true;
}

// ---------------------------------------------------------------- Telemetrie

mqtt::DeviceInfo deviceInfo() {
  mqtt::DeviceInfo i;
  i.deviceId = config::kDeviceId;
  i.version = AQUAPILOT_VERSION;
  i.gitRev = AQUAPILOT_GIT_REV;
  i.rssi = network.rssi();
  i.uptimeS = millis() / 1000;
  i.timeValid = network.timeValid();
  return i;
}

void publishDiscovery() {
  static char topic[128];
  static char payload[1100];
  const mqtt::DeviceInfo info = deviceInfo();
  for (uint8_t i = 0; i < mqtt::discoveryCount(config::kZoneCount); ++i) {
    WDT.refresh();
    if (mqtt::encodeDiscovery(i, info, config::kZoneCount, topic, sizeof topic, payload,
                              sizeof payload)) {
      network.publishTopic(topic, payload, true);
    }
  }
}

void publishTelemetry(uint32_t now) {
  if (!network.connected()) return;
  static char buf[1024];
  if (configDirty && mqtt::encodeConfig(irrigation.settings(), config::kZoneCount, buf, sizeof buf)) {
    if (network.publish(mqtt::kConfig, buf, true)) configDirty = false;
  }
  if (stateDirty || now - lastTelemetry >= config::kTelemetryIntervalMs) {
    if (mqtt::encodeState(irrigation, deviceInfo(), now, buf, sizeof buf) &&
        network.publish(mqtt::kState, buf, true)) {
      stateDirty = false;
      lastTelemetry = now;
    }
  }
}

}  // namespace

void setup() {
  // N-02: Pumpen-Pins als Allererstes auf LOW
  for (DigitalPump* p : pumpPins) p->begin();

  Serial.begin(115200);
  const uint32_t waitStart = millis();
  while (!Serial && millis() - waitStart < 2000) {
  }
  Serial.println();
  Serial.println(F("AquaPilot " AQUAPILOT_VERSION "+" AQUAPILOT_GIT_REV " startet"));

  WDT.begin(config::kWatchdogMs);
  railArmed.begin();
  railLive.begin();

  irrigation.setEventSink(&eventSink);
  irrigation.begin(millis(), loadSettings());
  network.begin(config::kDeviceId, handleMqtt);
  printHelp();
  printStatus();
}

void loop() {
  WDT.refresh();
  const uint32_t now = millis();
  const int8_t hour =
      network.timeValid() ? localtime::hourBerlin(network.utcNow(now)) : static_cast<int8_t>(-1);

  irrigation.update(now, hour);
  pollSerial();

  // Verbindungsaufbau kann blockieren: nur, wenn gerade keine Pumpe läuft
  network.loop(now, irrigation.activeZone() < 0);
  if (network.takeJustConnected()) {
    publishDiscovery();
    configDirty = true;
    stateDirty = true;
  }
  publishTelemetry(now);

  delay(50);
}
