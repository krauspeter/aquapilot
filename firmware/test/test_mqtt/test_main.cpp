// MQTT-Vertrag v1 und Home-Assistant-Discovery (docs/schnittstellen.md)
#include <ArduinoJson.h>
#include <MqttCodec.h>
#include <unity.h>

#include <cstring>
#include <set>
#include <string>

#include "../fakes.h"

using namespace aquapilot;
using namespace fakes;

void setUp() {}
void tearDown() {}

static mqtt::DeviceInfo info() {
  mqtt::DeviceInfo i;
  i.deviceId = "ap1";
  i.version = "0.1.0";
  i.gitRev = "abc1234";
  i.rssi = -61;
  i.uptimeS = 42;
  i.timeValid = true;
  return i;
}

void test_topic() {
  char buf[64];
  TEST_ASSERT_TRUE(mqtt::topic(buf, sizeof buf, "ap1", mqtt::kConfigSet) > 0);
  TEST_ASSERT_EQUAL_STRING("aquapilot/v1/ap1/config/set", buf);
  char tiny[8];
  TEST_ASSERT_EQUAL(0, mqtt::topic(tiny, sizeof tiny, "ap1", mqtt::kState));
}

void test_state_contains_zones_and_flags() {
  Rig r(2);
  r.sensor[1].raw = kDry15;
  r.begin();
  char buf[1024];
  TEST_ASSERT_TRUE(mqtt::encodeState(r.irr, info(), r.now, buf, sizeof buf) > 0);
  JsonDocument doc;
  TEST_ASSERT_TRUE(deserializeJson(doc, buf) == DeserializationError::Ok);
  TEST_ASSERT_EQUAL_STRING("0.1.0+abc1234", doc["fw"]);
  TEST_ASSERT_TRUE(doc["boot_lock"].as<bool>());
  TEST_ASSERT_FALSE(doc["tank_empty"].as<bool>());
  TEST_ASSERT_EQUAL(0, doc["pump"].as<int>());
  TEST_ASSERT_EQUAL(2, doc["zones"].size());
  TEST_ASSERT_EQUAL(15, doc["zones"][1]["pct"].as<int>());
  TEST_ASSERT_EQUAL_STRING("idle", doc["zones"][0]["state"]);
}

void test_state_fails_cleanly_when_buffer_too_small() {
  Rig r;
  r.begin();
  char buf[16];
  TEST_ASSERT_EQUAL(0, mqtt::encodeState(r.irr, info(), r.now, buf, sizeof buf));
}

void test_config_partial_update_and_clamping() {
  DeviceSettings s;
  const char* json = "{\"zone\":1,\"threshold\":40,\"portion_ml\":9999}";
  TEST_ASSERT_TRUE(mqtt::decodeConfig(json, strlen(json), 1, s));
  TEST_ASSERT_EQUAL_UINT8(40, s.zones[0].thresholdPct);
  TEST_ASSERT_EQUAL_UINT16(s.zones[0].dailyBudgetMl, s.zones[0].portionMl);  // begrenzt
  const char* quiet = "{\"quiet_start\":21}";
  TEST_ASSERT_TRUE(mqtt::decodeConfig(quiet, strlen(quiet), 1, s));
  TEST_ASSERT_EQUAL_UINT8(21, s.quietStartHour);
  const char* off = "{\"zone\":1,\"auto\":false}";
  TEST_ASSERT_TRUE(mqtt::decodeConfig(off, strlen(off), 1, s));
  TEST_ASSERT_FALSE(s.zones[0].autoEnabled);
}

void test_config_rejects_invalid() {
  DeviceSettings s;
  const char* badZone = "{\"zone\":3,\"threshold\":40}";
  TEST_ASSERT_FALSE(mqtt::decodeConfig(badZone, strlen(badZone), 1, s));
  const char* noZone = "{\"threshold\":40}";
  TEST_ASSERT_FALSE(mqtt::decodeConfig(noZone, strlen(noZone), 1, s));
  const char* garbage = "not json";
  TEST_ASSERT_FALSE(mqtt::decodeConfig(garbage, strlen(garbage), 1, s));
  // Kalibrierung ist über MQTT nicht änderbar
  const char* cal = "{\"zone\":1,\"raw_dry\":900}";
  TEST_ASSERT_FALSE(mqtt::decodeConfig(cal, strlen(cal), 1, s));
  TEST_ASSERT_EQUAL_UINT16(520, s.zones[0].rawDry);
}

void test_config_roundtrip_through_encode() {
  DeviceSettings s;
  s.zones[0].flowCentiMlPerS = 1850;
  char buf[512];
  TEST_ASSERT_TRUE(mqtt::encodeConfig(s, 1, buf, sizeof buf) > 0);
  JsonDocument doc;
  deserializeJson(doc, buf);
  TEST_ASSERT_EQUAL(35, doc["zones"][0]["threshold"].as<int>());
  TEST_ASSERT_FLOAT_WITHIN(0.001, 18.5, doc["zones"][0]["flow_ml_s"].as<float>());
  TEST_ASSERT_TRUE(doc["zones"][0]["auto"].as<bool>());
}

void test_commands() {
  mqtt::Command c;
  const char* water = "{\"action\":\"water\",\"zone\":1,\"ml\":80}";
  TEST_ASSERT_TRUE(mqtt::decodeCommand(water, strlen(water), 1, c));
  TEST_ASSERT_EQUAL(mqtt::CommandType::Water, c.type);
  TEST_ASSERT_EQUAL_UINT8(0, c.zone);
  TEST_ASSERT_EQUAL_UINT16(80, c.ml);
  const char* huge = "{\"action\":\"water\",\"zone\":1,\"ml\":100000}";
  TEST_ASSERT_TRUE(mqtt::decodeCommand(huge, strlen(huge), 1, c));
  TEST_ASSERT_EQUAL_UINT16(limits::kMaxDailyMl, c.ml);
  const char* ack = "{\"action\":\"ack_leak\"}";
  TEST_ASSERT_TRUE(mqtt::decodeCommand(ack, strlen(ack), 1, c));
  TEST_ASSERT_EQUAL(mqtt::CommandType::AckLeak, c.type);
  const char* bad = "{\"action\":\"water\",\"zone\":2}";
  TEST_ASSERT_FALSE(mqtt::decodeCommand(bad, strlen(bad), 1, c));
  const char* unknown = "{\"action\":\"explode\"}";
  TEST_ASSERT_FALSE(mqtt::decodeCommand(unknown, strlen(unknown), 1, c));
}

void test_event_encoding() {
  char buf[256];
  Event e{EventType::Watered, 0, Trigger::Manual, 50, Block::None};
  TEST_ASSERT_TRUE(mqtt::encodeEvent(e, buf, sizeof buf) > 0);
  JsonDocument doc;
  deserializeJson(doc, buf);
  TEST_ASSERT_EQUAL_STRING("watered", doc["event_type"]);
  TEST_ASSERT_EQUAL(1, doc["zone"].as<int>());
  TEST_ASSERT_EQUAL_STRING("manual", doc["trigger"]);
  TEST_ASSERT_EQUAL(50, doc["ml"].as<int>());
}

void test_discovery_entities_are_valid_and_unique() {
  const uint8_t zones = 2;
  const uint8_t n = mqtt::discoveryCount(zones);
  TEST_ASSERT_EQUAL_UINT8(9 + 2 * 13, n);
  std::set<std::string> ids;
  std::set<std::string> topics;
  char topicBuf[128];
  char payload[1024];
  for (uint8_t i = 0; i < n; ++i) {
    TEST_ASSERT_TRUE_MESSAGE(
        mqtt::encodeDiscovery(i, info(), zones, topicBuf, sizeof topicBuf, payload, sizeof payload),
        "Discovery-Payload passt nicht in 1024 Byte");
    JsonDocument doc;
    TEST_ASSERT_TRUE(deserializeJson(doc, payload) == DeserializationError::Ok);
    TEST_ASSERT_TRUE(strncmp(topicBuf, "homeassistant/", 14) == 0);
    TEST_ASSERT_EQUAL_STRING("aquapilot/v1/ap1/status", doc["availability_topic"]);
    TEST_ASSERT_EQUAL_STRING("ap1", doc["device"]["identifiers"][0]);
    ids.insert(doc["unique_id"].as<std::string>());
    topics.insert(topicBuf);
    TEST_ASSERT_TRUE(doc["state_topic"].is<const char*>() || doc["command_topic"].is<const char*>());
  }
  TEST_ASSERT_EQUAL(n, ids.size());
  TEST_ASSERT_EQUAL(n, topics.size());
  TEST_ASSERT_FALSE(mqtt::encodeDiscovery(n, info(), zones, topicBuf, sizeof topicBuf, payload,
                                          sizeof payload));
}

void test_discovery_number_targets_zone() {
  char topicBuf[128];
  char payload[1024];
  // Index 9 + 6 = Zone 1 Schwellwert
  TEST_ASSERT_TRUE(
      mqtt::encodeDiscovery(15, info(), 1, topicBuf, sizeof topicBuf, payload, sizeof payload));
  TEST_ASSERT_EQUAL_STRING("homeassistant/number/ap1/zone1_threshold/config", topicBuf);
  JsonDocument doc;
  deserializeJson(doc, payload);
  TEST_ASSERT_EQUAL_STRING("aquapilot/v1/ap1/config/set", doc["command_topic"]);
  TEST_ASSERT_EQUAL_STRING("{\"zone\":1,\"threshold\":{{ value | int }}}", doc["command_template"]);
  TEST_ASSERT_EQUAL_STRING("{{ value_json.zones[0].threshold }}", doc["value_template"]);
  TEST_ASSERT_EQUAL(90, doc["max"].as<int>());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_topic);
  RUN_TEST(test_state_contains_zones_and_flags);
  RUN_TEST(test_state_fails_cleanly_when_buffer_too_small);
  RUN_TEST(test_config_partial_update_and_clamping);
  RUN_TEST(test_config_rejects_invalid);
  RUN_TEST(test_config_roundtrip_through_encode);
  RUN_TEST(test_commands);
  RUN_TEST(test_event_encoding);
  RUN_TEST(test_discovery_entities_are_valid_and_unique);
  RUN_TEST(test_discovery_number_targets_zone);
  return UNITY_END();
}
