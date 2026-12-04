# Software (Entwurf)

Umgesetzt in Phase 0: [architektur.md](../architektur.md) · MQTT: [schnittstellen.md](../schnittstellen.md) · Sicherheit: [sicherheit.md](../sicherheit.md).

## Konfigurationsmodell

| Ebene | Wo | Änderbar über |
| --- | --- | --- |
| Harte Grenzen | `SafetyLimits.h` | nur Code + Test + FMEA |
| Board-Konstanten (Pins, Intervalle, Geräte-ID) | `include/pins.h`, `include/config.h` | Code |
| Zone (Schwellwert, Hysterese, Portion, Einsickerzeit, Budget, Automatik, Notbetrieb) | EEPROM | HA, Serial |
| Gerät (Gießsperre) | EEPROM | HA, Serial |
| Kalibrierung, Förderrate | EEPROM | nur Serial am Gerät |
| Pflanzenprofil (Phase 2) | YAML im Repo → HA | PR |

## Noch umzusetzen

| Phase | Funktion | Ort |
| --- | --- | --- |
| 1c | Taster mit Mindest-Drückzeit (1–3 s Portion, > 3 s Spülen) | `ButtonGesture` im Core + Test |
| 1c | Leck-Eingang aktivieren (D8) | `main.cpp` |
| 1c | ToF-Füllstand, Reichweite | Core: Umrechnung + Test, Adapter VL53L0X |
| 1c | SHT31, LED-Matrix-Status | Adapter |
| 1c | Notbetrieb nach Zeitplan (opt-in) | `Irrigation` + Test |
| 2 | 4 Zonen, Durchfluss, Urlaubsmodus | Core |

## Update-Weg

- Bis Phase 3 per USB (`pio run -t upload`), Firmware als `firmware.bin`/`.hex` am GitHub-Release.
- Version und Git-Stand stehen im Boot-Log und in `state.fw`.
- EEPROM-Format ist versioniert. Ein neues Format bekommt eine neue Versionsnummer und eine Migration oder sichere Standardwerte.
- OTA: Recherche in Phase 0.5 (F-45), Entscheidung in Phase 4.
