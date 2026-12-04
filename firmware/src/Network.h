#pragma once
// WLAN, MQTT und Uhrzeit (NTP) für den Uno R4 WiFi. Die Regelung hängt nicht davon ab (N-21):
// Ohne Verbindung läuft alles lokal weiter, Verbindungsversuche gibt es nur, wenn keine Pumpe
// läuft, weil sie einige Sekunden blockieren können.

#include <Arduino.h>

namespace aquapilot {

class Network {
 public:
  using MessageHandler = void (*)(const char* suffix, const char* payload, size_t len);

  void begin(const char* deviceId, MessageHandler handler);
  // mayBlock = false: keine Verbindungsversuche (z. B. während eine Pumpe läuft)
  void loop(uint32_t now, bool mayBlock);

  bool connected();
  // Gibt einmal true zurück, nachdem eine neue MQTT-Verbindung steht (Discovery senden)
  bool takeJustConnected();

  bool publish(const char* suffix, const char* payload, bool retain);
  bool publishTopic(const char* topic, const char* payload, bool retain);

  int32_t rssi();
  bool timeValid() const { return utcAtSync_ != 0; }
  uint32_t utcNow(uint32_t now) const { return utcAtSync_ + (now - msAtSync_) / 1000; }

 private:
  void connectWifi();
  void connectMqtt();
  void syncTime(uint32_t now);

  const char* deviceId_ = "";
  uint32_t lastAttempt_ = 0;
  bool attempted_ = false;
  bool justConnected_ = false;
  uint32_t utcAtSync_ = 0;
  uint32_t msAtSync_ = 0;
  uint32_t lastTimeTry_ = 0;
};

}  // namespace aquapilot
