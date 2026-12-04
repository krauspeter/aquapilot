# ADR-0003: Kernlogik ohne Hardware, nativ getestet

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Sicherheitslogik (Laufzeit, Budget, Sperren) muss sich prüfen lassen, ohne dass dabei Wasser fließt. Tests auf dem Board sind langsam und nicht in der CI möglich.

## Entscheidung

Alle Regel-, Sicherheits-, Settings- und MQTT-Logik liegt in `firmware/lib/aquapilot_core/` ohne `Arduino.h`. Hardware kommt über die Schnittstellen in `Hal.h` (`IMoistureSensor`, `IPump`, `IBinaryInput`), die Zeit als Parameter. Unity-Tests mit Fakes laufen in `env:native` lokal und in der CI. `src/` enthält nur dünne Adapter.

## Folgen

- Jede neue Logik bekommt einen Test. Sicherheitsrelevante Tests sind in `docs/sicherheit.md` verknüpft.
- Native Tests brauchen einen C++-Compiler auf dem PC (MinGW, Zig oder CI).
- Ein Boardwechsel (N-52) ändert nur `src/` und `include/pins.h`.
