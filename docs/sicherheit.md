# Sicherheit – FMEA-light

**Grundsatz:** Nie überschwemmen geht vor gießen. Jede Änderung an `SafetyLimits.h`, an der Sperrlogik in `Irrigation` oder an `settings::sanitize` braucht einen Test und einen Eintrag hier (N-10).

## Harte Grenzen (`firmware/lib/aquapilot_core/SafetyLimits.h`)

| Grenze | Wert | Anforderung | Test |
| --- | --- | --- | --- |
| Pumpenlaufzeit am Stück | 30 s | N-01 | `test_max_runtime_*`, `test_flush_*` |
| Wasser je Zone in 24 h (gleitend) | 500 ml | N-01 | `test_budget_cannot_exceed_hard_limit` |
| Mindestpause zwischen zwei Portionen | 10 min | N-01 | `test_auto_portion_runs_for_computed_time_then_soaks` |
| Anlaufsperre nach Neustart (Automatik) | 30 min | N-02 | `test_boot_lock_*` |
| Förderrate ohne Einmessen | 40 ml/s (höher als real → gießt eher zu wenig) | F-27 | `test_ml_ms_conversion` |
| Plausibler Rohwert Feuchtesensor | 50–1000 | N-05 | `test_plausibility`, `test_sensor_fault_blocks_auto_but_allows_manual` |
| Pumpen gleichzeitig | 1 | F-11 | `test_only_one_pump_runs_at_a_time` |

## Schutzebenen

1. **Hardware, unabhängig von der Software:** Not-Aus und Schwimmerschalter liegen in Reihe in der Pumpenversorgung (N-04). Ab 1c schaltet der Lecksensor über ein Relais zusätzlich ab (N-09). Tank steht tiefer als die Töpfe (N-08).
2. **Firmware:** harte Grenzen oben, Pumpe beim Start aus (N-02), Watchdog 5 s (N-03), Plausibilität (N-05).
3. **Server-Werte:** werden begrenzt, ungültige verworfen. Kalibrierung und Förderrate nicht über MQTT (N-06).
4. **Meldungen:** Push bei Tank leer, Leck, Sensorfehler, Not-Aus und offline.

## Fehlerarten

S = Schwere, A = Auftreten, E = Entdeckung (je 1–5, 5 = schlecht). RPZ = S × A × E.

| # | Fehler | Folge | Ursache | Maßnahme | S | A | E | RPZ |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Pumpe hängt an (Software) | Überschwemmung | Bug, Hänger | Laufzeitgrenze 30 s, Watchdog, Pin beim Start LOW, Budget | 5 | 2 | 2 | 20 |
| 2 | Pumpe hängt an (MOSFET durchlegiert) | Überschwemmung | Bauteilfehler | Schwimmer begrenzt auf Tankinhalt, Tank 5–10 l, Auffangschale, ab 1c Lecksensor mit Relais | 5 | 1 | 3 | 15 |
| 3 | Siphon nach dem Gießen | Tank läuft leer in den Topf | Tank höher als Auslass | Tank tiefer aufstellen (N-08), Belüftungsloch am Hochpunkt | 5 | 2 | 2 | 20 |
| 4 | Sensor misst dauerhaft „trocken“ | Gießt bis zum Budget | Sensor aus der Erde gezogen, Kabelbruch | Plausibilität, Budget 500 ml/24 h, Pause 10 min | 4 | 3 | 3 | 36 |
| 5 | Sensor misst dauerhaft „nass“ | Pflanze vertrocknet | Sensor im Wasserfilm, falsche Kalibrierung | Verlauf in HA, Meldung in Phase 3 (kein Gießen seit X Tagen), Notbetrieb opt-in | 3 | 2 | 3 | 18 |
| 6 | Tank leer, Pumpe läuft trocken | Pumpe defekt | Nachfüllen vergessen | Schwimmer in Reihe, Meldung „Tank leer“ | 2 | 3 | 1 | 6 |
| 7 | Server sendet unsinnige Werte | Zu viel Wasser | Fehlbedienung, kompromittiert | Begrenzung in `sanitize`, harte Grenzen nicht einstellbar, MQTT nur mit ACL | 4 | 2 | 1 | 8 |
| 8 | WLAN/Server weg | Keine Meldungen | Netzwerk | Regel läuft lokal (N-21), Push „offline“ nach 30 min | 2 | 3 | 1 | 6 |
| 9 | Neustart-Schleife | Bei jedem Start gießen | Watchdog, Brown-out | Anlaufsperre 30 min, Verbindungsaufbau nur ohne laufende Pumpe | 4 | 2 | 2 | 16 |
| 10 | EEPROM beschädigt | Falsche Werte | Stromausfall beim Schreiben | Kennung, Version, CRC32, sonst Standardwerte | 3 | 1 | 1 | 3 |
| 11 | Leck am Schlauch | Wasser auf dem Boden | Schlauch rutscht ab | Schlauchklemmen, Auffangschale, ab 1c Lecksensor + Relais, Leck bleibt bis Quittung gesperrt | 4 | 2 | 3 | 24 |
| 12 | Kind drückt Taster oder öffnet Tank | Wasser, Verschlucken | Erreichbar | Mindest-Drückzeit, Montage ≥ 1,20 m, Tank verschraubt (N-11 bis N-14) | 4 | 2 | 2 | 16 |
| 13 | Falsche Förderrate eingemessen | Zu viel Wasser je Portion | Bedienfehler | Bereich 0,5–100 ml/s, Budget in ml begrenzt trotzdem über Laufzeit | 3 | 2 | 3 | 18 |
| 14 | Step-down liefert 12 V statt 5 V | Pumpe überlastet, ≈ 11 V an D2/D3 | Trimmer verstellt, Modul defekt | Vor dem Anschluss ohne Last messen, Trimmer sichern, Sicherung 1 A im 12-V-Eingang, Spannung bei TC-003 prüfen | 3 | 2 | 2 | 12 |

Höchste RPZ: #4 (Sensor dauerhaft trocken). In Phase 2 senkt der Durchflusssensor E; in Phase 3 hilft eine Trendprüfung (Feuchte steigt nach dem Gießen nicht).

## Grenzen der Software

Software allein reicht nicht. Die Fälle #2 und #3 beherrscht nur die Hardware (Schwimmer in Reihe, Tankhöhe, Leck-Relais). Deshalb werden N-04, N-08 und N-09 am Aufbau abgenommen (TC-003, TC-004, TC-017), nicht nur im Test.

## Änderungsprotokoll

| Datum | Änderung | Test |
| --- | --- | --- |
| 04.12.2026 | Erste Fassung, Grenzen aus dem Lastenheft | 41 native Tests |
| 10.12.2026 | Versorgung 12 V mit Step-down auf 5 V, Fehlerfall #14 ergänzt; Grenzen der Software unverändert | keine Änderung an der Firmware |
