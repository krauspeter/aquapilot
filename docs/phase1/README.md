# Phase 1 · MVP Indoor + Heimserver (v0.1)

Geteilt in **1a Regelkreis**, **1b Heimserver**, **1c Ausbau**. Vorabversionen `0.1.0-a.N`/`-b.N`, **v0.1.0** erst nach G1c.

| Teil | Gate |
| --- | --- |
| 1a | Eine Woche auf dem Breadboard korrekt nach Feuchte gegossen. TC-001 bis TC-010 bestanden. |
| 1b | Werte und Ereignisse in HA, Schwellwert aus HA wirksam, ohne WLAN weiter gegossen, Push bei Tank leer und offline. TC-011 bis TC-016 bestanden. |
| 1c | **14 Tage autonom** (N-20) mit Füllstand, Leck, SHT31, LED-Matrix, Taster, Gehäuse. TC-017 bis TC-020 bestanden. |

## Arbeitspakete

| AP | Teil | Inhalt | Status |
| --- | --- | --- | --- |
| AP-0 | 1a | Aufbau Breadboard nach [Verdrahtung](../../hardware/verdrahtung.md), Fotos | offen |
| AP-1 | 1a | Inbetriebnahme: Kalibrierung, Förderrate ([TESTEN.md](../../TESTEN.md)) | offen |
| AP-2 | 1a | Halter, Clip, Tropfring drucken lassen (AP-M-001 bis 004) | offen |
| AP-3 | 1a | Safety-Tests am Gerät (TC-001 bis TC-010) | offen |
| AP-4 | 1b | Repo `heimserver` mit Mosquitto und HA, Paket einbinden ([infra/README.md](../../infra/README.md)) | offen |
| AP-5 | 1b | Tests mit HA (TC-011 bis TC-016) | offen |
| AP-6 | 1c | ToF-Füllstand, Reichweite, Lecksensor + Relais, SHT31, LED-Matrix, Taster mit Mindest-Drückzeit | offen |
| AP-7 | 1c | Einbaurahmen und Gehäuse (AP-M-010, 011, 020) | offen |
| AP-8 | 1c | 14-Tage-Test, Bauprotokoll, Release v0.1.0 | offen |

## Testfälle

| TC | Teil | Prüfung | Erwartung | Anf. |
| --- | --- | --- | --- | --- |
| TC-001 | 1a | Gerät mit eingesteckter Pumpe neu starten, Pin D4 messen | Pumpe läuft zu keinem Zeitpunkt an | N-02 |
| TC-002 | 1a | Not-Aus drücken während `water 1` | Pumpe sofort aus (hart), `status` zeigt Not-Aus, nicht Tank leer | F-33, N-04 |
| TC-003 | 1a | Schwimmer anheben/absenken während die Pumpe läuft | Pumpe stoppt hart, Ereignis `tank_empty`, danach keine Pumpe bis zum Nachfüllen | F-20, N-04 |
| TC-004 | 1a | Tank voll auf Tischhöhe neben dem Topf, nach dem Gießen 1 h beobachten | Kein Nachlaufen (Siphon) | N-08 |
| TC-005 | 1a | `water 1 500` mit eingemessener Förderrate | Pumpe läuft höchstens 30 s | N-01 |
| TC-006 | 1a | Mehrfach `water 1` bis zum Budget | Nach 500 ml in 24 h Sperre `daily_budget` | N-01 |
| TC-007 | 1a | Sensor aus der Erde ziehen (trocken) und abwarten | Höchstens eine Portion je 10 min + Einsickerzeit, maximal Budget | N-01, FMEA #4 |
| TC-008 | 1a | Sensorkabel abziehen | Zustand `sensor_fault`, kein automatisches Gießen | N-05 |
| TC-009 | 1a | Reset drücken, Sensor trocken | 30 min kein automatisches Gießen, danach normal | N-02 |
| TC-010 | 1a | Stromausfall (Netzteil ziehen) und wieder an | Einstellungen und Kalibrierung erhalten | N-22 |
| TC-011 | 1b | Gerät erscheint in HA | 22 Entitäten, Werte plausibel, `online` | F-41 |
| TC-012 | 1b | Entitäts-IDs prüfen (`object_id` vs. `default_entity_id` in der HA-Version) | IDs wie `binary_sensor.ap1_tank_empty` | F-41 |
| TC-013 | 1b | Schwellwert in HA ändern | `config` zeigt neuen Wert, Regel nutzt ihn, bleibt nach Neustart | F-10, N-22 |
| TC-014 | 1b | `config/set` mit `{"zone":1,"budget_ml":5000}` senden | Wert auf 500 begrenzt | N-06 |
| TC-015 | 1b | WLAN-Router aus, Sensor trocken | Gerät gießt lokal weiter, nach 30 min Push „offline“ | N-21, F-36 |
| TC-016 | 1b | Tank leer laufen lassen | Push „Tank leer“ auf dem Handy, Ereignis im Logbuch | F-35, F-36 |
| TC-017 | 1c | Lecksensor nass machen während die Pumpe läuft | Pumpe hart aus (Relais), Sperre bis Quittung bei trockenem Sensor, Push | F-23, N-09 |
| TC-018 | 1c | Taster < 1 s, 1–3 s, > 3 s drücken | nichts / eine Portion / Spülen | F-31, N-13 |
| TC-019 | 1c | Füllstand bei 100 %, 50 %, 10 % | Anzeige ± 10 %, Reichweite plausibel | F-21, F-22 |
| TC-020 | 1c | 14 Tage ohne Eingriff | Kein Überlauf, Pflanze feucht, keine unerklärten Sperren | N-20 |

Nächste freie Nummer: **TC-021**.

## Entscheidungen

- 04.12.2026: Leck-Relais erst ab 1c, bis dahin Auffangschale.
