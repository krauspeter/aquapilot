---
description: Hardware-Abgleich – Fotos von Bauteilen mit Einkaufsliste und Verdrahtung vergleichen
argument-hint: (optional) Name des Bauteils
---

Peter hat Fotos von Hardware geschickt (oder schickt sie gleich). Gleiche sie mit dem Projekt ab.

1. Erkenne auf jedem Foto das Bauteil: Typ, Beschriftung, Modulname, Pins, sichtbare Bauteile wie MOSFET, Diode oder Spannungsregler. Wenn du dir nicht sicher bist, sag das und frag nach einem Foto der Rückseite oder der Beschriftung.
2. Vergleiche mit `docs/hardware/einkaufsliste.md`: passt es, ist es ein brauchbarer Ersatz, oder fehlt etwas? Achte besonders auf
   - Feuchtesensor kapazitiv (gut) oder resistiv (korrodiert, nicht empfohlen); beim kapazitiven v2.0: ist der Spannungsregler bestückt?
   - Pumpentreiber: Logic-Level-MOSFET (schaltet bei 5 V Gate sicher) oder Relais; ist eine Freilaufdiode vorhanden?
   - Netzteil: Spannung und Strom ausreichend für die Pumpe (Anlaufstrom)?
3. Trag das Ergebnis in `docs/hardware/bestand.md` ein (Tabelle: Bauteil, Foto-Datei, Status vorhanden/ersetzt/fehlt, Bemerkung). Fotos, die Peter ins Repo legen will, kommen nach `hardware/fotos/` (vorher verkleinern, max. ca. 500 KB).
4. Passen Pins oder Treiber nicht mehr, schlag Änderungen an `firmware/include/pins.h` und `hardware/verdrahtung.md` vor und erkläre die Folgen (z. B. Relais statt MOSFET: aktive Pegel, Prellen, Stromaufnahme).
5. Fasse für Peter zusammen: was fehlt noch (mit Bestellvorschlag), was ist zu beachten, nächster sinnvoller Bauschritt.
