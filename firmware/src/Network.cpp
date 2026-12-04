#include "Network.h"

#include <ArduinoMqttClient.h>
#include <MqttCodec.h>
#include <WDT.h>
#include <WiFiS3.h>

#include "config.h"
#include "secrets.h"

namespace aquapilot {

namespace {

WiFiClient wifiClient;
MqttClient mqttClient(wifiClient);
Network::MessageHandler messageHandler = nullptr;
char topicPrefix[48];

void onMqttMessage(int size) {
  static char payload[512];
  const String topic = mqttClient.messageTopic();
  size_t n = 0;
  while (mqttClient.available() && n < sizeof payload - 1) {
    payload[n++] = static_cast<char>(mqttClient.read());
  }
  while (mqttClient.available()) mqttClient.read();  // zu lange Nachricht: Rest verwerfen
  payload[n] = '\0';
  if (size >= static_cast<int>(sizeof payload) || messageHandler == nullptr) return;
  const size_t prefixLen = strlen(topicPrefix);
  if (strncmp(topic.c_str(), topicPrefix, prefixLen) != 0) return;
  messageHandler(topic.c_str() + prefixLen, payload, n);
}

}  // namespace

void Network::begin(const char* deviceId, MessageHandler handler) {
  deviceId_ = deviceId;
  messageHandler = handler;
  snprintf(topicPrefix, sizeof topicPrefix, "aquapilot/v1/%s/", deviceId);
  WiFi.setTimeout(config::kWifiConnectTimeoutMs);
  mqttClient.setId(deviceId);
  mqttClient.setUsernamePassword(MQTT_USER, MQTT_PASS);
  mqttClient.setKeepAliveInterval(30 * 1000L);
  mqttClient.setTxPayloadSize(1100);  // Discovery-Nachrichten sind bis ca. 1 KB groß
  mqttClient.onMessage(onMqttMessage);
}

void Network::connectWifi() {
  WDT.refresh();
  Serial.print(F("[net] WLAN verbinden ... "));
  const int status = WiFi.begin(WIFI_SSID, WIFI_PASS);
  WDT.refresh();
  Serial.println(status == WL_CONNECTED ? F("ok") : F("fehlgeschlagen"));
}

void Network::connectMqtt() {
  char statusTopic[64];
  mqtt::topic(statusTopic, sizeof statusTopic, deviceId_, mqtt::kStatus);
  mqttClient.beginWill(statusTopic, true, 1);
  mqttClient.print("offline");
  mqttClient.endWill();
  WDT.refresh();
  Serial.print(F("[net] MQTT verbinden ... "));
  if (!mqttClient.connect(MQTT_HOST, MQTT_PORT)) {
    WDT.refresh();
    Serial.print(F("fehlgeschlagen, Code "));
    Serial.println(mqttClient.connectError());
    return;
  }
  WDT.refresh();
  Serial.println(F("ok"));
  publish(mqtt::kStatus, "online", true);
  char t[64];
  mqtt::topic(t, sizeof t, deviceId_, mqtt::kConfigSet);
  mqttClient.subscribe(t, 1);
  mqtt::topic(t, sizeof t, deviceId_, mqtt::kCmd);
  mqttClient.subscribe(t, 1);
  justConnected_ = true;
}

void Network::syncTime(uint32_t now) {
  if (WiFi.status() != WL_CONNECTED) return;
  const bool due = utcAtSync_ == 0 ? now - lastTimeTry_ >= 10000
                                   : now - msAtSync_ >= config::kNtpRefreshMs;
  if (!due) return;
  lastTimeTry_ = now;
  const unsigned long utc = WiFi.getTime();  // 0, solange das Modul noch keine Zeit hat
  if (utc > 1700000000UL) {
    utcAtSync_ = utc;
    msAtSync_ = now;
  }
}

void Network::loop(uint32_t now, bool mayBlock) {
  if (mqttClient.connected()) {
    mqttClient.poll();
  } else if (mayBlock && (!attempted_ || now - lastAttempt_ >= config::kReconnectIntervalMs)) {
    attempted_ = true;
    lastAttempt_ = now;
    if (WiFi.status() != WL_CONNECTED) connectWifi();
    if (WiFi.status() == WL_CONNECTED) connectMqtt();
  }
  syncTime(now);
}

bool Network::connected() { return mqttClient.connected(); }

bool Network::takeJustConnected() {
  const bool j = justConnected_;
  justConnected_ = false;
  return j;
}

bool Network::publishTopic(const char* topic, const char* payload, bool retain) {
  if (!mqttClient.connected()) return false;
  if (!mqttClient.beginMessage(topic, retain, 0)) return false;
  mqttClient.print(payload);
  return mqttClient.endMessage() != 0;
}

bool Network::publish(const char* suffix, const char* payload, bool retain) {
  char t[96];
  if (mqtt::topic(t, sizeof t, deviceId_, suffix) == 0) return false;
  return publishTopic(t, payload, retain);
}

int32_t Network::rssi() { return WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0; }

}  // namespace aquapilot
