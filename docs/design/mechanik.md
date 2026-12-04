# Mechanik (Entwurf)

Teileliste und Revisionen: [mechanik/README.md](../../mechanik/README.md). Werkzeug: FreeCAD ([ADR-0008](../adr/0008-freecad-mechanik.md)).

## Hinweise zur Konstruktion

### Wasser

- **Siphon-Effekt:** Steht der Tank höher als der Auslass, läuft er nach dem Gießen leer. **Der Tank steht tiefer als die Töpfe** (N-08). Zusätzlich ein Belüftungsloch oder Rückschlagventil am höchsten Punkt des Schlauchs. Das ist die häufigste Ursache für Überschwemmungen.
- **Elektronik über Wasser:** Einbaurahmen oberhalb von Tank und Topf montieren. Kabel mit Tropfschleife von unten einführen. Wasser- und Stromführung räumlich trennen.
- **Auffangschale** unter Tank und Gerät, darin ab 1c der Lecksensor.
- **Pumpe:** nie trocken laufen lassen (Schwimmer). Siebschutz am Einlass (N-31). Pumpe am Tankboden fixieren, damit sie den Schwimmer nicht behindert.
- **Tank:** lichtdicht gegen Algen, verschraubter Deckel (Kinder, N-11), kippsicher. Deckel mit Durchführungen für Schlauch und Kabel sowie Halter für den ToF-Sensor (AP-M-020). ToF braucht freie Sicht und Mindestabstand zur Wasserfläche (Datenblatt).

### Sensor und Auslass

- Kapazitive Sensoren **nur bis zur Markierung** einstecken. Oben die Elektronik mit Schrumpfschlauch, Lack oder gedruckter Kappe (AP-M-004) schützen.
- **Immer gleiche Tiefe und gleicher Abstand zum Auslass**, sonst stimmt die Kalibrierung nicht. Sensorhalter mit Tiefenanschlag (AP-M-001).
- Auslass als **Tropfring** um den Stamm (AP-M-003), nicht direkt auf den Sensor gießen. Schlauch am Topfrand mit Clip (AP-M-002) fixieren.
- Tropfer und Ringe abnehmbar und reinigbar (Kalk, N-32).

### Kinder (N-11 bis N-14)

- Gerät, Taster und Not-Aus ab ca. 1,20 m Höhe.
- Keine abziehbaren Kleinteile, Stecker verriegelt (JST-XH) oder im Rahmen verdeckt.
- Kabel und Schläuche fixiert, keine Schlaufen in Kinderhöhe.

### 3D-Druck

- **PETG** innen (feuchtefest), **ASA** außen (UV-fest), **PLA** nicht dauerhaft nass.
- Schrauben mit **Gewindeeinsätzen M3**, nicht direkt in Kunststoff.
- Toleranzen für Steckpassungen 0,2–0,3 mm, am Druckdienst einmal mit einem Testteil prüfen.

## Einbaurahmen-Prinzip (N-42)

Die Elektronik sitzt auf einem gedruckten **Einbaurahmen** (AP-M-010) mit festem Lochbild für Uno R4, MOSFET-/Relaismodule und Klemmen. Der Rahmen passt in zwei Hüllen:

| Hülle | Phase | Ausführung |
| --- | --- | --- |
| Gehäuse indoor (AP-M-011) | 1c | gedruckt, PETG, Wandmontage |
| Kaufgehäuse IP65 | 5 | Abzweigdose mit Kabelverschraubungen und Druckausgleichselement |

Maße der Module mit dem Messschieber an den echten Teilen nehmen (G0.5).

## Outdoor früh mitdenken

Kabelverschraubungen statt offener Durchführungen, Druckausgleichselement, UV-feste Schläuche, Anlage frostfrei entleerbar, Tank bzw. Ventil verschließbar.

## Parametrik in FreeCAD

Je Teil ein Spreadsheet `Masse` mit Topf-Ø, Schlauch-Ø, Sensorbreite, Wandstärke. Teile referenzieren nur das Spreadsheet. Export STEP und STL je freigegebener Revision.
