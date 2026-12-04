#pragma once
// Vorlage für die Zugangsdaten. Kopieren nach include/secrets.h (steht in .gitignore) und
// dort die echten Werte eintragen. secrets.h nie committen.
//
//   PC, im Ordner firmware/:  cp include/secrets.example.h include/secrets.h

#define WIFI_SSID "mein-wlan"
#define WIFI_PASS "geheim"

// Mosquitto auf dem Heimserver (Repo heimserver)
#define MQTT_HOST "heimserver"
#define MQTT_PORT 1883
#define MQTT_USER "aquapilot"
#define MQTT_PASS "geheim"
