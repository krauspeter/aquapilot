---
description: Eine neue Phase planen (z. B. /phase 1) – Roadmap lesen, Fragen klären, Plan anlegen
argument-hint: Nummer der Phase (z. B. 0.5 oder 1)
---

Plane **Phase $ARGUMENTS** von AquaPilot nach dem Ablauf in CLAUDE.md („Eine neue Phase beginnen“).

1. Lies in `docs/roadmap.md` den Abschnitt zu Phase $ARGUMENTS (Inhalt, Gate) und die passenden Anforderungen in `docs/design/lastenheft.md`. Lies die ADRs, die das Thema berühren, und `docs/sicherheit.md`.
2. Schau dir den betroffenen Stand an: `firmware/lib/aquapilot_core/`, `docs/schnittstellen.md`, `infra/`, `hardware/verdrahtung.md`, `docs/hardware/bestand.md`.
3. Sammle offene Fragen und stell sie Peter als kurze Multiple-Choice-Fragen (höchstens 10, jeweils mit Empfehlung). Erst danach weiter.
4. Leg `docs/phase$ARGUMENTS/README.md` an oder ergänze ihn: Ziel und Gate, Entscheidungen mit Datum, Arbeitspakete AP-0, AP-1, … mit Schätzung in Stunden und Abhängigkeiten (Mermaid), Aufgaben als Checklisten, Testfälle fortlaufend ab der nächsten freien TC-Nummer (siehe CLAUDE.md), Risiken. Hardware-Arbeitspakete bekommen eine Einkaufs- und eine Sicherheitsprüfung.
5. Aktualisiere `docs/roadmap.md` (Status der Phase).
6. Branch `docs/phase$ARGUMENTS-plan`, Commit auf Englisch mit Beschreibung, PR mit deutscher Beschreibung, CI abwarten.
