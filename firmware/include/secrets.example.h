#pragma once
// Vorlage für die Zugangsdaten. Kopieren nach include/secrets.h (steht in .gitignore) und
// dort die echten Werte eintragen. secrets.h nie committen.
//
//   PC, im Ordner firmware/:  cp include/secrets.example.h include/secrets.h

#define WIFI_SSID "mein-wlan"
#define WIFI_PASS "geheim"

// Mosquitto auf dem Heimserver (Repo heimserver)
// MQTT_HOST: am besten die feste IP des Heimservers (Hostnamen löst nicht jeder Router auf).
// MQTT_USER muss zum Benutzer in heimserver/infra/mosquitto/acl passen: ap1.
#define MQTT_HOST "heimserver"
#define MQTT_PORT 1883
#define MQTT_USER "ap1"
#define MQTT_PASS "geheim"
