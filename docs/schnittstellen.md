# Schnittstellen – MQTT-Vertrag v1

Umsetzung: `firmware/lib/aquapilot_core/MqttCodec.*`, Tests in `firmware/test/test_mqtt/`. **Eine Änderung am Vertrag ändert Codec, Tests und dieses Dokument gemeinsam.** Inkompatible Änderungen bekommen `v2` im Topic.

Geräte-ID `<id>`: aus `firmware/include/config.h`, Standard `ap1`. Zonen sind in JSON **ab 1** nummeriert.

## Topics

| Topic | Richtung | Retained | Inhalt |
| --- | --- | --- | --- |
| `aquapilot/v1/<id>/status` | Gerät → | ja | `online` / `offline` (Last Will) |
| `aquapilot/v1/<id>/state` | Gerät → | ja | Telemetrie, bei Änderung und alle 300 s |
| `aquapilot/v1/<id>/config` | Gerät → | ja | Aktuelle Einstellungen, nach jeder Änderung |
| `aquapilot/v1/<id>/event` | Gerät → | nein | Ereignis (sofort) |
| `aquapilot/v1/<id>/config/set` | → Gerät | **nein** | Einstellungen ändern (teilweise möglich) |
| `aquapilot/v1/<id>/cmd` | → Gerät | nein | Befehl |
| `homeassistant/<komponente>/<id>/<objekt>/config` | Gerät → | ja | Discovery |

`config/set` wird bewusst nicht retained gesendet: Sonst würde ein alter Wert nach jedem Neustart erneut angewendet. Das Gerät behält seine Werte im EEPROM.

## state

```json
{
  "fw": "0.1.0+abc1234", "uptime_s": 3600, "rssi": -61, "time_ok": true,
  "not_aus": false, "tank_empty": false, "leak": false, "boot_lock": false,
  "pump": 0,
  "zones": [
    { "raw": 416, "pct": 40, "state": "idle", "block": "none", "used_ml": 100, "last_ml": 50 }
  ]
}
```

- `pump`: laufende Zone (1–4), `0` = keine Pumpe.
- `state`: `idle`, `watering`, `soaking`, `sensor_fault`.
- `block`: letzter Sperrgrund, siehe [architektur.md](architektur.md).
- `used_ml`: Menge in den letzten 24 h (gleitend).
- `leak`: Leck erkannt und noch nicht quittiert.

## config / config/set

```json
{
  "quiet_start": 22, "quiet_end": 7,
  "zones": [
    { "threshold": 35, "hysteresis": 10, "portion_ml": 50, "soak_min": 30, "budget_ml": 300,
      "auto": true, "fallback": false, "raw_dry": 520, "raw_wet": 260, "flow_ml_s": 40.0 }
  ]
}
```

`config/set` ist **flach** und darf einzelne Felder enthalten. Zonenfelder brauchen `zone`:

```json
{ "zone": 1, "threshold": 40 }
{ "quiet_start": 21 }
{ "zone": 1, "auto": false }
```

| Feld | Bereich | Hinweis |
| --- | --- | --- |
| `threshold` | 5–90 % | |
| `hysteresis` | 1–30 % | |
| `portion_ml` | 5 ml … `budget_ml` | |
| `soak_min` | 10–1440 min | Untergrenze = Mindestpause |
| `budget_ml` | 5–500 ml | harte Grenze 500 ml/24 h |
| `auto`, `fallback` | bool | |
| `quiet_start`, `quiet_end` | 0–23 h | gleich = keine Sperre |

Werte außerhalb der Bereiche werden **begrenzt**, nicht abgelehnt. Ungültiges JSON, unbekannte Zone oder kein bekanntes Feld → Nachricht wird verworfen (Hinweis auf Serial). **Kalibrierung und Förderrate sind über MQTT nicht änderbar**, nur über Serial am Gerät.

## cmd

| Payload | Wirkung |
| --- | --- |
| `{"action":"water","zone":1}` | Eine Portion gießen |
| `{"action":"water","zone":1,"ml":80}` | Menge gießen, begrenzt auf Restbudget und 30 s |
| `{"action":"flush","zone":1}` | Spülen/Entlüften, höchstens 30 s, zählt ins Budget |
| `{"action":"stop"}` | Laufende Pumpe sofort aus |
| `{"action":"ack_leak"}` | Leck quittieren (nur wenn der Sensor trocken ist) |

## event

Feld `event_type` (von Home Assistants `event`-Entität vorgegeben):

| `event_type` | Weitere Felder |
| --- | --- |
| `watered` | `zone`, `trigger` (`auto`, `manual`, `flush`, `calibration`), `ml`, `reason` (warum beendet) |
| `blocked` | `zone`, `reason`. Nur bei Wechsel des Grunds, nicht für `pause` und `busy` |
| `sensor_fault`, `sensor_ok` | `zone` |
| `tank_empty`, `tank_ok`, `leak`, `leak_cleared`, `not_aus_on`, `not_aus_off` | – |

## Home-Assistant-Discovery

Nach jedem Verbindungsaufbau sendet das Gerät 9 Geräte-Entitäten und 13 je Zone. `object_id` und `unique_id` = `<id>_<objekt>`, dadurch sind die Entitäts-IDs stabil (z. B. `binary_sensor.ap1_tank_empty`).

| Gerät | Je Zone (`zoneN_…`) |
| --- | --- |
| `tank_empty`, `leak`, `not_aus`, `boot_lock` (binary_sensor) | `moisture`, `raw`, `used_ml`, `state`, `block`, `flow` (sensor) |
| `rssi` (sensor), `events` (event) | `sensor_fault` (binary_sensor) |
| `ack_leak` (button) | `threshold`, `portion_ml`, `soak_min`, `budget_ml` (number) |
| `quiet_start`, `quiet_end` (number) | `auto` (switch), `water` (button) |

Offener Punkt: Neuere HA-Versionen ersetzen `object_id` durch `default_entity_id`. Prüfen in Phase 1b (TC-012).

## Serial (115200 Baud)

Fallback ohne Server: `help`, `status`, `water <z> [ml]`, `flush <z>`, `stop`, `cal <z> dry|wet`, `flow <z> run`, `flow <z> <ml>`, `set <z> <feld> <wert>` (Felder: `threshold`, `hysteresis`, `portion`, `soak`, `budget`, `auto`, `fallback`), `quiet <start> <ende>`, `ack`. Zonen ab 1. Ablauf der Kalibrierung: [TESTEN.md](../TESTEN.md).
