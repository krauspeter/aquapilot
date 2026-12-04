# ADR-0007: Ein Repo für Firmware, Hardware, Mechanik und Doku

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Firmware, Verdrahtung und Konstruktion hängen eng zusammen (Pins, Steckverbinder, Gehäusemaße). Das Repo ist Portfolio und soll das ganze Gerät zeigen.

## Entscheidung

Ein öffentliches Repo `krauspeter/aquapilot` mit `firmware/`, `infra/` (HA-Paket), `hardware/`, `mechanik/`, `docs/`. Die CI filtert nach Pfaden, `alles-gruen` ist der einzige Pflicht-Check. Software unter MIT, Hardware und Mechanik unter CERN-OHL-P-2.0.

## Folgen

- Ein PR kann Firmware und Verdrahtung gemeinsam ändern.
- Binärdateien (FreeCAD, Fotos) sind in `.gitattributes` als binär markiert. Datenblätter werden nur verlinkt.
