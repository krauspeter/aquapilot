# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## AquaPilot – Anleitung für Claude Code

AquaPilot ist eine automatische Pflanzenbewässerung als Embedded-Projekt: Ein Arduino Uno R4 WiFi misst die Bodenfeuchte und steuert eine Pumpe. Werte und Einstellungen laufen per MQTT über einen eigenen Stack (Mosquitto + Home Assistant) auf dem Heimserver. Zuerst für Zimmerpflanzen, später für draußen. Das Repo ist öffentlich und Teil von Peters Portfolio. Es verbindet Firmware, Elektronik, Konstruktion (FreeCAD) und Betrieb.

Stand dieser Datei: 04.12.2026. **Phase 0 (Setup) läuft.** Danach kommt Phase 0.5 (Design über alle Phasen), dann Phase 1 (MVP Indoor + Heimserver). Plan, Anforderungen und Festlegungen stehen in [`docs/roadmap.md`](docs/roadmap.md).

**Stand Setup:** Firmware-Gerüst (Kernlogik, Adapter, 41 native Tests), HA-Paket, Doku, ADRs und Phasenpläne stehen. Offen für Gate G0: GitHub-Repo anlegen (nur nach Peters Ja), erster grüner CI-Lauf, Hardware-Abgleich. Version ist `0.0.0` (noch kein Release).

## Mit wem du arbeitest

Peter ist Product Owner, Entwickler und Betreiber in einer Person, mit Hintergrund in Maschinenbau und Embedded-Software (Automotive). Die Konventionen kommen aus seinem Projekt [topstack](https://github.com/krauspeter/topstack).

- **Sprache:** Mit Peter Deutsch. Code-Kommentare, Doku und PR-Beschreibungen auf Deutsch. **Commit-Nachrichten auf Englisch**, immer mit Beschreibung (Betreffzeile plus Absatz, was und warum).
- **Wo läuft ein Befehl?** Bei jedem Befehl dazusagen, ob er auf dem **PC** (Repo unter `C:\dev\aquapilot`, PowerShell oder Git Bash) oder auf dem **Heimserver** (per SSH, `peter@heimserver`, Ordner `~/aquapilot`) läuft.
- **Befehle einzeln** geben, nie mehrere interaktive Befehle in einem Block.
- **Anforderungen vor dem Bauen klären**, gern als kurze Multiple-Choice-Fragen. Peter entscheidet, du schlägst vor.
- **Entscheidungen festhalten:** mit Datum im Plan der Phase (`docs/phase<N>/README.md`), Architekturentscheidungen als ADR in `docs/adr/` (nächste Nummer: 0009).
- **Hardware per Foto:** Schickt Peter Fotos von Bauteilen, gleich sie mit `/hardware` gegen die Einkaufsliste ab.

## Was nie passieren darf

- **Keine Secrets** in Repo, Commits, Issues, PRs oder im Chat: WLAN-Passwort, MQTT-Passwörter, Home-Assistant-Token. Sie stehen nur in `firmware/include/secrets.h` (in `.gitignore`) und im Repo `heimserver` auf dem Heimserver. Peter trägt sie selbst ein.
- **Nicht direkt auf `main` pushen.** Immer Branch → Pull Request → grüne CI (`alles-gruen`) → Merge. `main` ist geschützt. Neue PRs bekommen gleich beim Anlegen Auto-Merge (Squash). Nur wenn das nicht mehr geht (CI schon fertig) und Peter es möchte, merged Claude selbst: nur bei grünem `alles-gruen`, nur per Squash, jeder `gh pr merge` mit Rückfrage (seit 04.12.2026 in `.claude/settings.json` unter `ask`).
- **Sicherheitsgrenzen nie aufweichen, ohne mit Peter zu sprechen:** `SafetyLimits.h`, die Sperrlogik in `Irrigation` und `settings::sanitize` schützen vor Überschwemmung und Trockenlauf. Eine Änderung daran braucht einen Test und einen Eintrag in [`docs/sicherheit.md`](docs/sicherheit.md).
- **Die Pumpe ist beim Start immer aus.** Kein Code-Pfad darf sie vor `Irrigation::begin()` (und `DigitalPump::begin()` setzt den Pin zuerst auf LOW) einschalten.
- **Nur Kleinspannung (5 V/12 V).** Keine Anleitungen mit 230 V am Gerät.
- **Datenblätter und fremde Bilder nur verlinken, nicht ins Repo kopieren** (öffentliches Repo).

## Aufbau des Repos

| Ordner | Inhalt |
| --- | --- |
| `firmware/` | PlatformIO. Kernlogik ohne Arduino in `lib/aquapilot_core/` (Zustandsautomat, Safety, Kalibrierung, Settings, MQTT-Codec), Adapter fürs Board in `src/`, Pins und Grenzwerte in `include/`, Unity-Tests in `test/` (laufen nativ auf dem PC) |
| `infra/` | Nur das Home-Assistant-Paket (`ha/packages/`, `ha/dashboards/`). Mosquitto und HA selbst laufen aus dem Repo `heimserver` (ADR-0004) |
| `hardware/` | Verdrahtung, später der KiCad-Schaltplan (Rev A, B, …), Fotos vom Aufbau |
| `mechanik/` | FreeCAD-Quelldateien und STEP/STL-Exporte, Teilenummern `AP-M-xxx` |
| `docs/` | `roadmap.md`, `architektur.md`, `schnittstellen.md` (MQTT-Vertrag), `sicherheit.md` (FMEA), `design/` (Phase 0.5), `hardware/` (Einkaufsliste, Bestand), Pläne je Phase, ADRs |
| `scripts/` | `check-version.sh`, `release.sh` |

Grundsätze (Details in den ADRs):

- **Gerät regelt, Server stellt ein** (ADR-0005): Der Arduino entscheidet über das Gießen und hält alle Sicherheitsgrenzen. Home Assistant liefert nur Einstellungen und den Auftrag „Jetzt gießen“. Ohne WLAN läuft die Regel mit den Werten aus dem EEPROM weiter.
- **Kernlogik ohne Hardware** (ADR-0003): Alles in `lib/aquapilot_core/` kennt nur die Schnittstellen aus `Hal.h` und ist nativ getestet. In `src/` stehen nur dünne Adapter.
- **MQTT-Vertrag ist versioniert** (`aquapilot/v1/…`, [`docs/schnittstellen.md`](docs/schnittstellen.md)). Home Assistant findet das Gerät per Discovery. Eine Änderung am Vertrag ändert Codec, Tests und Doku gemeinsam.

## Lokal prüfen (PC)

In `firmware/`:

```bash
pio test -e native          # Unity-Tests der Kernlogik
pio test -e native -f test_irrigation   # nur eine Suite: test_irrigation, test_basics, test_mqtt (Ordner unter test/)
pio run -e uno_r4_wifi      # Firmware bauen
pio check -e uno_r4_wifi    # statische Analyse (cppcheck)
pio run -e uno_r4_wifi -t upload   # flashen (nur nach Rückfrage)
pio device monitor          # serieller Monitor, 115200 Baud
```

`pio test -e native` braucht einen C++-Compiler auf dem PC (unter Windows z. B. MSYS2/MinGW). Ohne feste Installation geht PlatformIO als `uvx --from platformio pio …`; als Compiler reicht Zig (`pip install ziglang` in einem venv, dazu `g++.cmd`/`gcc.cmd`/`ar.cmd` als Wrapper auf `python -m ziglang c++|cc|ar` vorne im PATH). Fehlt beides, laufen die Tests in der CI. Für `pio run -e uno_r4_wifi` muss `include/secrets.h` existieren; die CI kopiert dafür `secrets.example.h`. Erst wenn die CI grün ist, ist ein PR fertig.

CI (`.github/workflows/ci.yml`): Der Job `changes` filtert nach Pfaden und prüft immer `scripts/check-version.sh`. Danach laufen `firmware` (native Tests, Build, `pio check --fail-on-defect=high`), `infra` (shellcheck für `scripts/`, YAML in `infra/ha/`) und `docs` (markdownlint mit `.markdownlint.yaml`, lychee offline für interne Links). **`alles-gruen` ist der einzige Pflicht-Check.** Neue Jobs gehören in dessen `needs`.

## Arbeitsablauf für eine Änderung

1. Branch von aktuellem `main`: `feat/…`, `fix/…`, `docs/…`, `hw/…` (Hardware/Mechanik), `chore/…`.
2. Ändern, Tests schreiben, lokal prüfen. Neue Logik gehört in `lib/aquapilot_core/` und bekommt einen Unity-Test.
3. **CHANGELOG.md:** Eintrag unter `## [Unreleased]` (Added, Changed, Fixed, Known limitations), auf Englisch, mit `(#N)`.
4. Commit auf Englisch mit Beschreibung.
5. PR mit deutscher Beschreibung nach der Vorlage, inklusive „Hardware getestet?“.
6. Auto-Merge einschalten (Squash), solange die CI noch läuft. Ist die CI rot, Fehler beheben.

## Release

`bash scripts/release.sh X.Y.Z` setzt die Version in `firmware/include/version.h`, macht aus „Unreleased“ den Abschnitt der Version und legt `release/vX.Y.Z` an. Nach dem Merge setzt `.github/workflows/release.yml` das Tag und hängt die Firmware (`firmware.bin`, `firmware.hex`) an den GitHub-Release. Versionen: Phase 1 = v0.1, Phase 2 = v0.2, …, Platine = v1.0, Outdoor = v2.0.

## Eine neue Phase beginnen

Kurzbefehle: `/phase <Nummer>`, `/design <Thema>`, `/hardware`. Ablauf wie bei topstack: Roadmap lesen → Fragen klären → Plan `docs/phase<N>/README.md` (Ziel und Gate, Arbeitspakete AP-0…, Checklisten, Testfälle TC-xxx fortlaufend, nächste freie Nummer: TC-021) → umsetzen → Gate abnehmen.
