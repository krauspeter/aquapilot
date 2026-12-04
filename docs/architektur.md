# Architektur

## Überblick

```mermaid
flowchart TB
  subgraph Geraet["Uno R4 WiFi (firmware/)"]
    direction TB
    MAIN[src/main.cpp<br/>Schleife, EEPROM, Serial, Taster]
    NET[src/Network<br/>WLAN, MQTT, NTP]
    HAL[src/ArduinoHal.h<br/>Sensor, Pumpe, Eingänge]
    subgraph CORE["lib/aquapilot_core (ohne Arduino)"]
      IRR[Irrigation<br/>Zustandsautomat + Safety]
      SET[Settings<br/>Grenzen, EEPROM-Format, CRC]
      MOI[Moisture<br/>Kalibrierung, Plausibilität]
      LT[LocalTime<br/>Europe/Berlin, Gießsperre]
      MC[MqttCodec<br/>JSON, Discovery]
      CLI[CommandLine]
      LIM[SafetyLimits.h]
    end
    MAIN --> IRR
    MAIN --> NET
    MAIN --> MC
    MAIN --> CLI
    HAL -. implementiert Hal.h .-> IRR
  end
  NET <-- MQTT --> MQ[(Mosquitto<br/>Repo heimserver)]
  MQ <--> HA[Home Assistant<br/>+ infra/ha]
```

## Schichten

| Schicht | Ort | Regel |
| --- | --- | --- |
| Kernlogik | `firmware/lib/aquapilot_core/` | Kein `Arduino.h`. Nur Schnittstellen aus `Hal.h`, Zeit kommt als Parameter (`now` in ms). Nativ getestet ([ADR-0003](adr/0003-kernlogik-hal-nativ-getestet.md)). |
| Adapter | `firmware/src/` | Dünn: Pins lesen und schreiben, WLAN, EEPROM. Keine Regel-Entscheidungen. |
| Konfiguration | `firmware/include/` | Pins, Intervalle, Version, Secrets (nicht im Repo) |
| Server | Repo `heimserver` + `infra/ha/` | Stellt ein und meldet, gießt nie selbst ([ADR-0005](adr/0005-geraet-regelt-server-stellt-ein.md)) |

## Zustandsautomat je Zone

```mermaid
stateDiagram-v2
  [*] --> Idle
  Idle --> Watering: Feuchte < Schwellwert und keine Sperre\noder manueller Auftrag
  Watering --> Soaking: Menge erreicht, Stop, Sperre\noder 30 s Laufzeit
  Soaking --> Idle: Einsickerzeit vorbei (mindestens 10 min)
  Idle --> SensorFault: Rohwert unplausibel
  Soaking --> SensorFault: Rohwert unplausibel
  SensorFault --> Idle: Rohwert wieder plausibel
```

- Es läuft immer **höchstens eine Pumpe**. Zonen kommen reihum dran.
- Nach dem Gießen beginnt die Zone erst wieder unter `Schwellwert`, nachdem sie über `Schwellwert + Hysterese` lag.
- Sperrgründe (`block`): `not_aus`, `tank_empty`, `leak`, `boot_lock`, `quiet_hours`, `daily_budget`, `pause`, `sensor_fault`, `auto_off`, `busy`, `invalid_zone`, `max_runtime`.
- Manuelles Gießen umgeht Gießsperre, Anlaufsperre und Automatik-aus, aber **nie** Not-Aus, Tank leer, Leck, Tagesbudget und Laufzeitgrenze.

## Ablauf der Hauptschleife

1. Watchdog füttern (5 s).
2. `irrigation.update(now, stunde)`: Eingänge lesen, Pumpe führen, alle 60 s messen, Ereignisse melden.
3. Serielle Befehle verarbeiten.
4. `network.loop(now, mayBlock)`: Verbindungsversuche nur, wenn keine Pumpe läuft, weil sie bis zu 3 s blockieren.
5. Telemetrie: `config` bei Änderung, `state` bei Änderung und alle 5 min.

## Zeit

NTP liefert UTC über das WLAN-Modul (`WiFi.getTime()`). `LocalTime` rechnet nach Europe/Berlin um, mit Sommerzeit (letzter Sonntag im März und Oktober). Ohne gültige Zeit greift die Gießsperre **nicht**, weil Vertrocknen bei unbekannter Zeit das größere Risiko wäre. Laufzeit, Pause und Budget hängen nur an `millis()`.

## Persistenz

Die Einstellungen liegen im EEPROM (Data-Flash des RA4M1): Kennung `APS1`, Formatversion 1, CRC32. Bei ungültigen Daten gelten Standardwerte. Geschrieben werden nur geänderte Bytes. Das Tagesbudget ist ein gleitendes 24-h-Fenster im RAM. Nach einem Neustart gilt die Anlaufsperre von 30 min, sodass ein Reset-Zyklus nicht zu Dauergießen führen kann.
