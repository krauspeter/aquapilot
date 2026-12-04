# ADR-0008: FreeCAD für die Mechanik

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Halter, Tropfringe, Einbaurahmen und Gehäuse werden konstruiert und gedruckt. Die Dateien sollen offen und nachbaubar sein.

## Entscheidung

FreeCAD (frei, parametrisch). Maße stehen in einem Spreadsheet je Teil, damit Topf- oder Schlauchdurchmesser einfach anpassbar sind. Zu jeder freigegebenen Revision werden STEP und STL nach `mechanik/export/` exportiert. Teilenummern `AP-M-xxx Rev X`.

## Alternativen

Fusion 360 (proprietär, Lizenzbindung), OpenSCAD (gut für einfache Teile, schwach bei Baugruppen).

## Folgen

`.FCStd` ist binär und nicht diffbar; Änderungen stehen deshalb im Revisionsverlauf in `mechanik/README.md`.
