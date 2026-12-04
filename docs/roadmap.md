# Roadmap

Stand: 04.12.2026. Anforderungen: [Lastenheft](design/lastenheft.md) · Fragenkatalog: [anforderungen/fragenkatalog.md](anforderungen/fragenkatalog.md)

**Oberster Grundsatz:** Nie überschwemmen geht vor gießen. Im Zweifel gießt das Gerät nicht und meldet sich.

| Phase | Version | Inhalt | Gate |
| --- | --- | --- | --- |
| 0 · Setup | – | Repo, CI, Doku, Firmware-Gerüst mit Kernlogik und Tests, Einkaufsliste, Hardware-Abgleich per Foto | G0: CI grün auf `main`, Teile für 1a da |
| 0.5 · Design | – | Entwürfe über alle Phasen: Systemarchitektur, Elektrik, Mechanik, Software, Dashboard. OTA-Recherche | G0.5: Design-Review mit Peter, Lastenheft eingefroren |
| 1a · Regelkreis | v0.1.0-a.N | 1 Zone auf dem Breadboard: Feuchtesensor, Pumpe, Schwimmer in Reihe, Not-Aus, lokale Regel, alle harten Grenzen, Kalibrierung über Serial | G1a: eine Woche korrekt gegossen, N-01 bis N-05 am Gerät nachgewiesen |
| 1b · Heimserver | v0.1.0-b.N | MQTT → Mosquitto → Home Assistant (Repo `heimserver`), Discovery, Dashboard, Ereignisprotokoll, Push bei Tank leer und offline | G1b: Schwellwert aus HA geändert und wirksam, ohne WLAN wird weiter gegossen |
| 1c · Ausbau | **v0.1.0** | Füllstand (ToF), Lecksensor mit harter Abschaltung, SHT31, LED-Matrix, Taster, Gehäuse im Einbaurahmen | G1c: **14 Tage autonom** (N-20), vorzeigbare Doku |
| 2 · Mehr Zonen | v0.2 | 2–4 Zonen, Pflanzendatenbank, Durchflusssensor, Urlaubsmodus, Lochraster | 4 Pflanzen versorgt |
| 3 · Auswertung | v0.3 | Verlauf 1 Jahr, Trends, Reichweite, Backup (im Repo `heimserver`), Issue-Automatik | Verlauf über 30 Tage |
| 4 · Platine & Gehäuse | v1.0 | KiCad-Shield Rev A, Gehäuse aus FreeCAD, OTA oder Board-ADR | Rev A läuft 30 Tage |
| 5 · Outdoor | v2.0 | 12 V, Magnetventil, IP65, Solar/Akku je nach Ort, Wetterdaten | Eine Saison draußen ohne Schaden |

Pläne je Phase: [Phase 0](phase0/README.md) · [Phase 0.5](phase0.5/README.md) · [Phase 1](phase1/README.md)

## Grundsätze

- Das Gerät regelt, der Server stellt ein ([ADR-0005](adr/0005-geraet-regelt-server-stellt-ein.md)).
- Sicherheitsgrenzen sind Konstanten in der Firmware, nicht einstellbar ([sicherheit.md](sicherheit.md)).
- Jede Phase endet mit einem Gate. Erst danach beginnt die nächste.
- Entscheidungen stehen mit Datum im Plan der Phase, Architekturentscheidungen als ADR.
