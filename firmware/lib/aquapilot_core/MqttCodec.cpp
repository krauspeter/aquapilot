#include "MqttCodec.h"

#include <ArduinoJson.h>

#include <cstdio>
#include <cstring>
#include <initializer_list>

namespace aquapilot::mqtt {

size_t topic(char* out, size_t len, const char* deviceId, const char* suffix) {
  const int n = snprintf(out, len, "aquapilot/v1/%s/%s", deviceId, suffix);
  return n < 0 || static_cast<size_t>(n) >= len ? 0 : static_cast<size_t>(n);
}

static size_t finish(const JsonDocument& doc, char* out, size_t len) {
  const size_t needed = measureJson(doc);
  if (needed >= len) return 0;
  return serializeJson(doc, out, len);
}

size_t encodeState(const Irrigation& irr, const DeviceInfo& info, uint32_t now, char* out,
                   size_t len) {
  JsonDocument doc;
  char fw[48];
  snprintf(fw, sizeof fw, "%s+%s", info.version, info.gitRev);
  doc["fw"] = fw;
  doc["uptime_s"] = info.uptimeS;
  doc["rssi"] = info.rssi;
  doc["time_ok"] = info.timeValid;
  doc["not_aus"] = irr.notAus();
  doc["tank_empty"] = irr.tankEmpty();
  doc["leak"] = irr.leakLatched();
  doc["boot_lock"] = irr.bootLockActive(now);
  doc["pump"] = irr.activeZone() + 1;  // 0 = keine Pumpe läuft
  JsonArray zones = doc["zones"].to<JsonArray>();
  for (uint8_t z = 0; z < irr.zoneCount(); ++z) {
    const ZoneStatus& st = irr.zone(z);
    JsonObject o = zones.add<JsonObject>();
    o["raw"] = st.raw;
    o["pct"] = st.pct;
    o["state"] = toString(st.state);
    o["block"] = toString(st.lastBlock);
    o["used_ml"] = st.usedMl;
    o["last_ml"] = st.lastMl;
  }
  return finish(doc, out, len);
}

size_t encodeConfig(const DeviceSettings& s, uint8_t zoneCount, char* out, size_t len) {
  JsonDocument doc;
  doc["quiet_start"] = s.quietStartHour;
  doc["quiet_end"] = s.quietEndHour;
  JsonArray zones = doc["zones"].to<JsonArray>();
  for (uint8_t z = 0; z < zoneCount && z < limits::kMaxZones; ++z) {
    const ZoneSettings& c = s.zones[z];
    JsonObject o = zones.add<JsonObject>();
    o["threshold"] = c.thresholdPct;
    o["hysteresis"] = c.hysteresisPct;
    o["portion_ml"] = c.portionMl;
    o["soak_min"] = c.soakMin;
    o["budget_ml"] = c.dailyBudgetMl;
    o["auto"] = c.autoEnabled;
    o["fallback"] = c.fallbackEnabled;
    o["raw_dry"] = c.rawDry;
    o["raw_wet"] = c.rawWet;
    o["flow_ml_s"] = c.flowCentiMlPerS / 100.0;
  }
  return finish(doc, out, len);
}

size_t encodeEvent(const Event& e, char* out, size_t len) {
  JsonDocument doc;
  doc["event_type"] = toString(e.type);  // Feldname von Home Assistant (MQTT event) vorgegeben
  switch (e.type) {
    case EventType::Watered:
      doc["zone"] = e.zone + 1;
      doc["trigger"] = toString(e.trigger);
      doc["ml"] = e.ml;
      doc["reason"] = toString(e.reason);
      break;
    case EventType::Blocked:
      doc["zone"] = e.zone + 1;
      doc["reason"] = toString(e.reason);
      break;
    case EventType::SensorFault:
    case EventType::SensorOk:
      doc["zone"] = e.zone + 1;
      break;
    default:
      break;
  }
  return finish(doc, out, len);
}

namespace {

template <typename T>
bool readInt(JsonVariantConst v, T& out) {
  if (!v.is<long>()) return false;
  const long x = v.as<long>();
  if (x < 0) {
    out = 0;
  } else if (x > 0xFFFF) {
    out = static_cast<T>(sizeof(T) == 1 ? 0xFF : 0xFFFF);
  } else if (sizeof(T) == 1 && x > 0xFF) {
    out = 0xFF;
  } else {
    out = static_cast<T>(x);
  }
  return true;
}

}  // namespace

bool decodeConfig(const char* json, size_t len, uint8_t zoneCount, DeviceSettings& inout) {
  JsonDocument doc;
  if (deserializeJson(doc, json, len) != DeserializationError::Ok) return false;
  if (!doc.is<JsonObject>()) return false;
  DeviceSettings s = inout;
  bool any = false;
  any |= readInt(doc["quiet_start"], s.quietStartHour);
  any |= readInt(doc["quiet_end"], s.quietEndHour);

  const bool hasZoneField = doc["threshold"].is<long>() || doc["hysteresis"].is<long>() ||
                            doc["portion_ml"].is<long>() || doc["soak_min"].is<long>() ||
                            doc["budget_ml"].is<long>() || doc["auto"].is<bool>() ||
                            doc["fallback"].is<bool>();
  if (hasZoneField) {
    long zone = doc["zone"] | 0L;
    if (zone < 1 || zone > zoneCount) return false;
    ZoneSettings& z = s.zones[zone - 1];
    any |= readInt(doc["threshold"], z.thresholdPct);
    any |= readInt(doc["hysteresis"], z.hysteresisPct);
    any |= readInt(doc["portion_ml"], z.portionMl);
    any |= readInt(doc["soak_min"], z.soakMin);
    any |= readInt(doc["budget_ml"], z.dailyBudgetMl);
    if (doc["auto"].is<bool>()) {
      z.autoEnabled = doc["auto"].as<bool>();
      any = true;
    }
    if (doc["fallback"].is<bool>()) {
      z.fallbackEnabled = doc["fallback"].as<bool>();
      any = true;
    }
  }
  // Kalibrierung und Förderrate absichtlich nicht über MQTT (nur Serial, UC-05/UC-06)
  if (!any) return false;
  inout = settings::sanitize(s);
  return true;
}

bool decodeCommand(const char* json, size_t len, uint8_t zoneCount, Command& out) {
  JsonDocument doc;
  if (deserializeJson(doc, json, len) != DeserializationError::Ok) return false;
  const char* action = doc["action"] | "";
  Command c;
  if (strcmp(action, "water") == 0) {
    c.type = CommandType::Water;
  } else if (strcmp(action, "flush") == 0) {
    c.type = CommandType::Flush;
  } else if (strcmp(action, "stop") == 0) {
    c.type = CommandType::Stop;
  } else if (strcmp(action, "ack_leak") == 0) {
    c.type = CommandType::AckLeak;
  } else {
    return false;
  }
  if (c.type == CommandType::Water || c.type == CommandType::Flush) {
    const long zone = doc["zone"] | 0L;
    if (zone < 1 || zone > zoneCount) return false;
    c.zone = static_cast<uint8_t>(zone - 1);
    const long ml = doc["ml"] | 0L;
    c.ml = ml < 0 ? 0 : (ml > limits::kMaxDailyMl ? limits::kMaxDailyMl : static_cast<uint16_t>(ml));
  }
  out = c;
  return true;
}

// ---------------------------------------------------------------- Discovery

namespace {

constexpr uint8_t kDeviceEntities = 9;
constexpr uint8_t kZoneEntities = 13;

struct Ctx {
  const DeviceInfo& info;
  JsonDocument& doc;
  char* topicOut;
  size_t topicLen;
};

void common(Ctx& c, const char* component, const char* object, const char* name) {
  char buf[96];
  snprintf(c.topicOut, c.topicLen, "homeassistant/%s/%s/%s/config", component, c.info.deviceId,
           object);
  snprintf(buf, sizeof buf, "%s_%s", c.info.deviceId, object);
  c.doc["unique_id"] = buf;
  c.doc["object_id"] = buf;
  c.doc["name"] = name;
  c.doc["has_entity_name"] = true;
  topic(buf, sizeof buf, c.info.deviceId, kStatus);
  c.doc["availability_topic"] = buf;
  JsonObject dev = c.doc["device"].to<JsonObject>();
  dev["identifiers"].to<JsonArray>().add(c.info.deviceId);
  snprintf(buf, sizeof buf, "AquaPilot %s", c.info.deviceId);
  dev["name"] = buf;
  dev["manufacturer"] = "AquaPilot (DIY)";
  dev["model"] = "Uno R4 WiFi";
  snprintf(buf, sizeof buf, "%s+%s", c.info.version, c.info.gitRev);
  dev["sw_version"] = buf;
}

void stateTopic(Ctx& c, const char* suffix, const char* tpl) {
  char buf[96];
  topic(buf, sizeof buf, c.info.deviceId, suffix);
  c.doc["state_topic"] = buf;
  if (tpl != nullptr) c.doc["value_template"] = tpl;
}

void commandTopic(Ctx& c, const char* suffix) {
  char buf[96];
  topic(buf, sizeof buf, c.info.deviceId, suffix);
  c.doc["command_topic"] = buf;
}

void number(Ctx& c, const char* object, const char* name, const char* key, int zone, int min,
            int max, int step, const char* unit) {
  common(c, "number", object, name);
  char tpl[96];
  if (zone > 0) {
    snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].%s }}", zone - 1, key);
  } else {
    snprintf(tpl, sizeof tpl, "{{ value_json.%s }}", key);
  }
  stateTopic(c, kConfig, tpl);
  commandTopic(c, kConfigSet);
  if (zone > 0) {
    snprintf(tpl, sizeof tpl, "{\"zone\":%d,\"%s\":{{ value | int }}}", zone, key);
  } else {
    snprintf(tpl, sizeof tpl, "{\"%s\":{{ value | int }}}", key);
  }
  c.doc["command_template"] = tpl;
  c.doc["min"] = min;
  c.doc["max"] = max;
  c.doc["step"] = step;
  c.doc["mode"] = "box";
  if (unit != nullptr) c.doc["unit_of_measurement"] = unit;
  c.doc["entity_category"] = "config";
}

void deviceEntity(Ctx& c, uint8_t i) {
  switch (i) {
    case 0:
      common(c, "binary_sensor", "tank_empty", "Tank leer");
      stateTopic(c, kState, "{{ 'ON' if value_json.tank_empty else 'OFF' }}");
      c.doc["device_class"] = "problem";
      break;
    case 1:
      common(c, "binary_sensor", "leak", "Leck");
      stateTopic(c, kState, "{{ 'ON' if value_json.leak else 'OFF' }}");
      c.doc["device_class"] = "moisture";
      break;
    case 2:
      common(c, "binary_sensor", "not_aus", "Not-Aus");
      stateTopic(c, kState, "{{ 'ON' if value_json.not_aus else 'OFF' }}");
      c.doc["device_class"] = "problem";
      break;
    case 3:
      common(c, "binary_sensor", "boot_lock", "Anlaufsperre");
      stateTopic(c, kState, "{{ 'ON' if value_json.boot_lock else 'OFF' }}");
      c.doc["entity_category"] = "diagnostic";
      break;
    case 4:
      common(c, "sensor", "rssi", "WLAN-Signal");
      stateTopic(c, kState, "{{ value_json.rssi }}");
      c.doc["device_class"] = "signal_strength";
      c.doc["unit_of_measurement"] = "dBm";
      c.doc["state_class"] = "measurement";
      c.doc["entity_category"] = "diagnostic";
      break;
    case 5: {
      common(c, "event", "events", "Ereignisse");
      stateTopic(c, kEvent, nullptr);
      JsonArray types = c.doc["event_types"].to<JsonArray>();
      for (EventType t : {EventType::Watered, EventType::Blocked, EventType::SensorFault,
                          EventType::SensorOk, EventType::TankEmpty, EventType::TankOk,
                          EventType::LeakDetected, EventType::LeakCleared, EventType::NotAusOn,
                          EventType::NotAusOff}) {
        types.add(toString(t));
      }
      break;
    }
    case 6:
      common(c, "button", "ack_leak", "Leck quittieren");
      commandTopic(c, kCmd);
      c.doc["payload_press"] = "{\"action\":\"ack_leak\"}";
      break;
    case 7:
      number(c, "quiet_start", "Gießsperre ab", "quiet_start", 0, 0, 23, 1, "h");
      break;
    case 8:
      number(c, "quiet_end", "Gießsperre bis", "quiet_end", 0, 0, 23, 1, "h");
      break;
    default:
      break;
  }
}

void zoneEntity(Ctx& c, uint8_t i, int zone) {
  char object[32];
  char name[48];
  char tpl[128];
  const int idx = zone - 1;
  auto obj = [&](const char* key) { snprintf(object, sizeof object, "zone%d_%s", zone, key); };
  auto nm = [&](const char* label) { snprintf(name, sizeof name, "Zone %d %s", zone, label); };
  switch (i) {
    case 0:
      obj("moisture");
      nm("Feuchte");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].pct }}", idx);
      stateTopic(c, kState, tpl);
      c.doc["device_class"] = "moisture";
      c.doc["unit_of_measurement"] = "%";
      c.doc["state_class"] = "measurement";
      break;
    case 1:
      obj("raw");
      nm("Rohwert");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].raw }}", idx);
      stateTopic(c, kState, tpl);
      c.doc["state_class"] = "measurement";
      c.doc["entity_category"] = "diagnostic";
      break;
    case 2:
      obj("used_ml");
      nm("Wasser 24 h");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].used_ml }}", idx);
      stateTopic(c, kState, tpl);
      c.doc["unit_of_measurement"] = "mL";
      c.doc["state_class"] = "measurement";
      break;
    case 3:
      obj("state");
      nm("Zustand");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].state }}", idx);
      stateTopic(c, kState, tpl);
      break;
    case 4:
      obj("block");
      nm("Sperrgrund");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].block }}", idx);
      stateTopic(c, kState, tpl);
      c.doc["entity_category"] = "diagnostic";
      break;
    case 5:
      obj("sensor_fault");
      nm("Sensorfehler");
      common(c, "binary_sensor", object, name);
      snprintf(tpl, sizeof tpl,
               "{{ 'ON' if value_json.zones[%d].state == 'sensor_fault' else 'OFF' }}", idx);
      stateTopic(c, kState, tpl);
      c.doc["device_class"] = "problem";
      break;
    case 6:
      obj("threshold");
      nm("Schwellwert");
      number(c, object, name, "threshold", zone, 5, 90, 1, "%");
      break;
    case 7:
      obj("portion_ml");
      nm("Portion");
      number(c, object, name, "portion_ml", zone, limits::kMinPortionMl, limits::kMaxDailyMl, 5,
             "mL");
      break;
    case 8:
      obj("soak_min");
      nm("Einsickerzeit");
      number(c, object, name, "soak_min", zone, limits::kMinPauseMs / 60000, 1440, 5, "min");
      break;
    case 9:
      obj("budget_ml");
      nm("Tagesbudget");
      number(c, object, name, "budget_ml", zone, limits::kMinPortionMl, limits::kMaxDailyMl, 5,
             "mL");
      break;
    case 10:
      obj("auto");
      nm("Automatik");
      common(c, "switch", object, name);
      snprintf(tpl, sizeof tpl, "{{ 'ON' if value_json.zones[%d].auto else 'OFF' }}", idx);
      stateTopic(c, kConfig, tpl);
      commandTopic(c, kConfigSet);
      snprintf(tpl, sizeof tpl, "{\"zone\":%d,\"auto\":true}", zone);
      c.doc["payload_on"] = tpl;
      snprintf(tpl, sizeof tpl, "{\"zone\":%d,\"auto\":false}", zone);
      c.doc["payload_off"] = tpl;
      c.doc["state_on"] = "ON";
      c.doc["state_off"] = "OFF";
      break;
    case 11:
      obj("water");
      nm("Jetzt gießen");
      common(c, "button", object, name);
      commandTopic(c, kCmd);
      snprintf(tpl, sizeof tpl, "{\"action\":\"water\",\"zone\":%d}", zone);
      c.doc["payload_press"] = tpl;
      break;
    case 12:
      obj("flow");
      nm("Förderrate");
      common(c, "sensor", object, name);
      snprintf(tpl, sizeof tpl, "{{ value_json.zones[%d].flow_ml_s }}", idx);
      stateTopic(c, kConfig, tpl);
      c.doc["unit_of_measurement"] = "mL/s";
      c.doc["entity_category"] = "diagnostic";
      break;
    default:
      break;
  }
}

}  // namespace

uint8_t discoveryCount(uint8_t zoneCount) {
  if (zoneCount > limits::kMaxZones) zoneCount = limits::kMaxZones;
  return static_cast<uint8_t>(kDeviceEntities + zoneCount * kZoneEntities);
}

bool encodeDiscovery(uint8_t index, const DeviceInfo& info, uint8_t zoneCount, char* topicOut,
                     size_t topicLen, char* payloadOut, size_t payloadLen) {
  if (index >= discoveryCount(zoneCount)) return false;
  JsonDocument doc;
  Ctx c{info, doc, topicOut, topicLen};
  if (index < kDeviceEntities) {
    deviceEntity(c, index);
  } else {
    const uint8_t i = static_cast<uint8_t>(index - kDeviceEntities);
    zoneEntity(c, static_cast<uint8_t>(i % kZoneEntities), i / kZoneEntities + 1);
  }
  return finish(doc, payloadOut, payloadLen) > 0;
}

}  // namespace aquapilot::mqtt
