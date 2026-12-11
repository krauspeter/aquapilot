# Einkaufsliste

Stand: 10.12.2026. Budget Phase 1 ca. 150 €, Kauf bei Händlern in Deutschland. Preise sind grobe Richtwerte. Was schon da ist, gleicht `/hardware` per Foto ab; Ergebnis in [bestand.md](bestand.md). Welcher Shop was liefert, steht im [Bestellplan](bestellplan.md).

## Phase 1a – Regelkreis (1 Zone)

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| 1 | Arduino Uno R4 WiFi | 1 | Original (ABX00087) | 25 |
| 2 | Kapazitiver Bodenfeuchtesensor v2.0 | 3 | einer Reserve, einer zum Vergleichen; auf Spannungsregler-IC und 1-MΩ-Widerstand achten | 8 |
| 3 | 5-V-Tauchpumpe (bürstenlos, Förderhöhe ≥ 1 m) | 1 | Anlaufstrom notieren | 8 |
| 4 | Silikonschlauch Ø innen passend zur Pumpe, 2 m | 1 | lebensmittelecht, lichtdicht; erst kaufen, wenn der Auslass der Pumpe gemessen ist | 6 |
| 5 | Logic-Level-MOSFET-Modul (AO3400 oder IRLZ44N) | 2 | Low-Side | 5 |
| 6 | Schottky-Diode 1N5819 | 5 | Freilauf; Ersatz vorhanden, siehe [Bestand](bestand.md) | 2 |
| 7 | Schwimmerschalter, Öffner bei leerem Tank | 1 | **Schaltstrom ≥ Anlaufstrom der Pumpe**, sonst Relais (#8) | 5 |
| 8 | Relaismodul 5 V, 1 Kanal | 2 | Reserve für Schwimmer; ab 1c Leck-Relais | 5 |
| 9 | Not-Aus-Schalter, rastend, Öffner, Kleinspannung | 1 | Montage außer Kinderreichweite | 8 |
| 10 | Steckernetzteil 12 V / 2 A, DC-Buchse 5,5 × 2,1 mm, Sicherung 1 A träge mit Halter | 1 | N-45; 12 V an VIN des Uno (braucht 6–24 V) | 12 |
| 11 | Elko 470 µF/16 V, Widerstände 220 Ω, 2,2 kΩ, 22 kΩ, 100 kΩ | Sortiment | Spannungsteiler, Gate; Widerstände als Ersatz vorhanden, siehe [Bestand](bestand.md) | 5 |
| 12 | Tank 5–10 l, lichtdicht, verschraubbarer Deckel | 1 | N-11, N-30 | 10 |
| 13 | Rückschlagventil oder T-Stück zur Belüftung | 1 | gegen Siphon | 3 |
| 14 | Siebschutz für den Pumpeneinlass | 1 | N-31 | 2 |
| 15 | Auffangschale unter Gerät und Tank | 1 | | 5 |
| 16 | Breadboard, Jumper, Wago 221 | Satz | | 10 |
| 17 | Step-down-Modul 12 V → 5 V, ≥ 3 A, einstellbar (z. B. LM2596 oder XL4015) | 2 | Pumpenschiene 5 V; einer Reserve. Vor dem Anschluss auf 5,0 V einstellen | 6 |
| 18 | Schlauchschellen oder Kabelbinder für Silikonschlauch | Satz | gegen abrutschende Schläuche (FMEA) | 3 |

## Phase 1c – Ausbau

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| 19 | Qwiic-Kabel (JST-SH 4-pol.), 100–200 mm | 2 | falls den Sensoren keines beiliegt | 3 |
| 20 | ToF-Sensor VL53L0X (oder VL53L1X), Qwiic | 1 | Füllstand von oben, F-21 | 8 |
| 21 | Lecksensor-Modul (Wasserstand, digitaler Ausgang) | 2 | unter Tank und Topf, F-23 | 4 |
| 22 | SHT31-Modul, Qwiic | 1 | F-24 | 10 |
| 23 | Taster, robust, mit Kappe | 1 | F-31 | 3 |
| 24 | JST-XH-Stecker-Set mit Crimpzange | 1 | N-41 | 30 |
| 25 | ~~Gewindeeinsätze M3 + Schrauben~~ | – | entfällt, kommt mit #36 | – |
| 26 | Druck Einbaurahmen und Gehäuse | 1 | auf dem eigenen X2D, PETG aus #35 | – |

## Werkzeug

Multimeter, Messschieber (gleich, für die Konstruktion), Lötstation, Abisolierzange, Schrumpfschlauch.

## 3D-Drucker und Startpaket

Entschieden am 06.12.2026: **Bambu Lab X2D AMS Combo**. Eigener Posten neben dem Budget von Phase 1, denn der Drucker ist auch für Projekte am Haus. Details, Begründung und Regeln für ASA im Wohnraum stehen in der [Kaufberatung](3d-drucker-kaufberatung.md) (Abschnitte 4 und 5).

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| 30 | Bambu Lab X2D AMS Combo (X2D + AMS 2 Pro) | 1 | Händlerpreise vergleichen, ohne Filament | 849–1.000 |
| 31 | Hotend 0,4 mm, gehärteter Stahl (H2/P2/X2D) | 1 | Reserve | 20–40 |
| 32 | Zweite Druckplatte PEI, texturiert | 1 | Lieferumfang prüfen | 35–50 |
| 33 | Silikonhüllen, Düsenabstreifer, Klebestift | Satz | | 10–15 |
| 34 | PLA (Bambu PLA Basic) | 2 × 1 kg | Lernen, Prototypen | 40–50 |
| 35 | PETG (Bambu PETG HF), schwarz | 1 kg | AquaPilot Phase 1 | 20–25 |
| 36 | Gewindeeinsätze M3 + Einpressspitze | Satz | ersetzt #25 | 10–15 |
| 37 | Isopropanol, Spachtel, Seitenschneider, Entgrater | Satz | | 10–15 |
| 38 | Luftdichte Box, Trockenmittel, Hygrometer | 1 | Spulen außerhalb des AMS | 20–30 |
| 39 | ASA, schwarz | 1 kg | später, Teile für draußen | 25–30 |
| 40 | TPU 95A | 0,5–1 kg | später, Dichtungen | 25–35 |
| 41 | Rauchmelder, Luftsensor PM2.5/VOC | je 1 | später, Raum des Druckers | 40–85 |

## Phase 2+

Weitere Sensoren und Pumpen für Zone 2–4, Durchflusssensor (YF-S401 o. ä.), BH1750 (Licht), Lochrasterplatine.
