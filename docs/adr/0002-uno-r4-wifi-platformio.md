# ADR-0002: Arduino Uno R4 WiFi mit PlatformIO

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Gesucht ist ein gut dokumentiertes Board mit WLAN, 5-V-Pegeln und genug Analogeingängen für bis zu vier Feuchtesensoren.

## Entscheidung

Arduino Uno R4 WiFi (Renesas RA4M1, 32 KB RAM, 256 KB Flash, ESP32-S3 als WLAN-Modul). Gebaut wird mit PlatformIO: `env:uno_r4_wifi` für das Board, `env:native` für Tests auf dem PC. Plattform und Bibliotheken sind gepinnt (`renesas-ra@1.9.0`, ArduinoJson 7.4.2, ArduinoMqttClient 0.1.8).

## Alternativen

- **ESP32 direkt:** mehr Leistung, OTA und Deep Sleep, aber 3,3-V-Pegel und schwächere ADCs. Kandidat für Outdoor (Phase 5, N-52).
- **Arduino IDE:** keine reproduzierbaren Builds, keine nativen Tests.

## Folgen

- OTA ist auf dem R4 nicht einfach. Recherche in Phase 0.5, sonst Board-ADR in Phase 4 (F-45).
- Die Kernlogik bleibt boardunabhängig (ADR-0003), damit ein Wechsel nur die Adapter betrifft.
- Unter Windows darf kein eigener Header wie ein System-Header heißen (z. B. `Limits.h` ↔ `<limits.h>`); deshalb `SafetyLimits.h`.
