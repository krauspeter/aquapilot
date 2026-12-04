# Systemarchitektur (Entwurf)

## Kontext

```mermaid
flowchart LR
  P((Peter)) -- Handy-App, VPN --> HA[Home Assistant]
  P -- Taster, Not-Aus, Tank füllen --> G
  subgraph Wohnung
    T[(Tank 5–10 l)] --> PU[Pumpe] --> PF[Pflanze]
    S[Feuchtesensor] --- PF
    G[AquaPilot<br/>Uno R4 WiFi] --> PU
    S --> G
    T -. Schwimmer, ToF .-> G
  end
  G <-- MQTT, WLAN --> MQ[(Mosquitto)]
  MQ <--> HA
  subgraph Heimserver["Heimserver (Repo heimserver)"]
    MQ
    HA
  end
```

## Ausbaustufen

| Phase | Gerät | Sensoren/Aktoren | Server |
| --- | --- | --- | --- |
| 1a | Uno R4, Breadboard | 1 Feuchte, 1 Pumpe, Schwimmer, Not-Aus | – (Serial) |
| 1b | + WLAN/MQTT | – | Mosquitto, HA, Paket, Push |
| 1c | + Einbaurahmen, Gehäuse | ToF, Leck + Relais, SHT31, LED-Matrix, Taster | Reichweite, Füllstand |
| 2 | Lochraster | 4 Zonen, Durchfluss, Licht | Pflanzendatenbank |
| 3 | – | – | Verlauf 1 Jahr, Trends, Backup |
| 4 | KiCad-Shield Rev A, evtl. anderes Board | – | OTA |
| 5 | IP65, 12 V | Magnetventil, Regen, Solar/Akku | Wetterdaten |

## Leitlinien für spätere Phasen

- Zonenzahl ist überall Parameter (`kZoneCount`, bis 4), Topics und Discovery skalieren mit.
- Pumpe und Ventil teilen sich die Schnittstelle `IPump`. Ein Ventil in Phase 5 ist ein weiterer Adapter.
- Spannungsteiler und Schiene sind so ausgelegt, dass 12 V nur die Widerstandswerte ändert.
- Kein Dienst im Internet; Zugriff von außen nur über VPN.
