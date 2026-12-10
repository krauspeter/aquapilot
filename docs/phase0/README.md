# Phase 0 · Setup

**Ziel:** Repo, CI, Doku und Firmware-Gerüst stehen, sodass Phase 0.5 und 1 ohne Werkzeugarbeit starten können.
**Gate G0:** CI auf `main` grün (`alles-gruen`), Teile für 1a vorhanden (Bestand abgeglichen).

## Arbeitspakete

| AP | Inhalt | Status |
| --- | --- | --- |
| AP-0 | Repo-Grundgerüst nach topstack: CLAUDE.md, CHANGELOG, Lizenzen, pre-commit, `.claude/` | erledigt |
| AP-1 | Anforderungen: Fragenkatalog (100 Fragen), Use Cases, Lastenheft | erledigt |
| AP-2 | Firmware-Gerüst: Kernlogik, Adapter, 41 native Tests, Build, `pio check` | erledigt |
| AP-3 | HA-Paket (`infra/ha/`), MQTT-Vertrag | erledigt |
| AP-4 | Doku: Roadmap, Architektur, Sicherheit, ADRs, Verdrahtung, Einkaufsliste | erledigt |
| AP-5 | GitHub-Repo öffentlich, Branch-Schutz mit `alles-gruen`, Auto-Merge | erledigt |
| AP-6 | Hardware-Abgleich per Foto (`/hardware`), Bestellung | offen |
| AP-7 | AquaPilot im bestehenden Repo `heimserver` einbinden (Mosquitto-Benutzer `ap1`, ACL, HA-Paket, Dashboard) | Repo erledigt (heimserver#5), Schritte auf dem Server offen ([Anleitung](heimserver-anleitung.md)) |

## Checkliste Gate

- [x] `pio test -e native` grün (41 Tests, lokal mit Zig als Compiler)
- [x] `pio run -e uno_r4_wifi` ohne Warnungen
- [x] `pio check` ohne Befunde hoher Schwere
- [x] Erster CI-Lauf auf `main` grün
- [ ] Bestand abgeglichen, fehlende Teile bestellt

## Entscheidungen

- 04.12.2026: Mosquitto und HA in eigenem Repo `heimserver` ([ADR-0004](../adr/0004-heimserver-eigenes-repo.md)).
- 04.12.2026: Phase 1 in 1a/1b/1c geteilt, v0.1.0 erst nach dem 14-Tage-Test.
- 04.12.2026: Grenzen 30 s, 500 ml/24 h, 10 min Pause, 30 min Anlaufsperre, Standard 50 ml / 30 min / 10 %.
- 04.12.2026: `Limits.h` → `SafetyLimits.h`, weil Windows-Builds sonst `<limits.h>` verdecken.
- 04.12.2026: Claude darf grüne PRs mergen, nur per Squash und mit Rückfrage (#7). Neue PRs bekommen gleich Auto-Merge.
- 04.12.2026: Repo öffentlich, `main` geschützt (PR + `alles-gruen`), nur Squash-Merge.
- 06.12.2026: 3D-Drucker **Bambu Lab X2D AMS Combo** wird gekauft, auch für Projekte am Haus. Budget aus J94 bewusst überschritten. ASA im Wohnraum nur mit den Regeln aus der [Kaufberatung](../hardware/3d-drucker-kaufberatung.md#4--asa-im-wohnraum).
- 10.12.2026: Versorgung mit **Steckernetzteil 12 V / 2 A**: 12 V an VIN des Uno R4 (braucht 6–24 V, 5 V an VIN reicht nicht), Step-down auf 5 V für die Pumpenschiene. Gleiche Versorgung wie später draußen (N-45 angepasst). Einkaufsliste nachgezogen: Step-down (#17), Schlauchschellen (#18), Qwiic-Kabel (#19), Druckdienst und doppelte Gewindeeinsätze entfallen.
