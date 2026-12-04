---
description: Eine Design-Runde (Phase 0.5 oder später) – Entwurf erstellen oder überarbeiten
argument-hint: Thema (lastenheft | systemarchitektur | elektrik | mechanik | software | dashboard)
---

Arbeite am Design-Dokument **docs/design/$ARGUMENTS.md** von AquaPilot.

1. Lies das Dokument, `docs/design/README.md` (offene Punkte, Review-Stand), das Lastenheft und die ADRs, die das Thema berühren.
2. Denke über **alle Phasen** nach (Indoor MVP → mehrere Zonen → Platine → Outdoor): Was muss heute schon so entschieden werden, dass spätere Phasen nicht blockiert sind? Was darf bewusst offen bleiben?
3. Stell Peter die offenen Fragen als kurze Multiple-Choice-Fragen mit Empfehlung.
4. Bei visuellen Themen (Dashboard, Gehäuse, Blockschaltbild) zeig 1–2 Entwürfe als Artifact zur Auswahl, bevor du das Dokument festschreibst.
5. Aktualisiere das Dokument: Diagramme als Mermaid, Anforderungen mit IDs (F-xx, N-xx), Entscheidungen mit Datum, offene Punkte als Checkliste. Architekturentscheidungen zusätzlich als ADR.
6. Hake in `docs/phase0.5/README.md` ab, was erledigt ist. Branch `docs/design-$ARGUMENTS`, PR wie üblich.
