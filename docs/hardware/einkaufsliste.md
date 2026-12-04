# Einkaufsliste

Stand: 04.12.2026. Budget Phase 1 ca. 150 €, Kauf bei Händlern in Deutschland. Preise sind grobe Richtwerte. Was schon da ist, gleicht `/hardware` per Foto ab; Ergebnis in [bestand.md](bestand.md).

## Phase 1a – Regelkreis (1 Zone)

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| 1 | Arduino Uno R4 WiFi | 1 | Original (ABX00087) | 25 |
| 2 | Kapazitiver Bodenfeuchtesensor v2.0 | 3 | einer Reserve, einer zum Vergleichen; auf Spannungsregler-IC und 1-MΩ-Widerstand achten | 8 |
| 3 | 5-V-Tauchpumpe (bürstenlos, Förderhöhe ≥ 1 m) | 1 | Anlaufstrom notieren | 8 |
| 4 | Silikonschlauch Ø innen passend zur Pumpe, 2 m | 1 | lebensmittelecht, lichtdicht | 6 |
| 5 | Logic-Level-MOSFET-Modul (AO3400 oder IRLZ44N) | 2 | Low-Side | 5 |
| 6 | Schottky-Diode 1N5819 | 5 | Freilauf | 2 |
| 7 | Schwimmerschalter, Öffner bei leerem Tank | 1 | **Schaltstrom ≥ Anlaufstrom der Pumpe**, sonst Relais (#8) | 5 |
| 8 | Relaismodul 5 V, 1 Kanal | 2 | Reserve für Schwimmer; ab 1c Leck-Relais | 5 |
| 9 | Not-Aus-Schalter, rastend, Öffner, Kleinspannung | 1 | Montage außer Kinderreichweite | 8 |
| 10 | Steckernetzteil 5 V / 3 A, DC-Buchse, Sicherung 2 A mit Halter | 1 | N-45 | 12 |
| 11 | Elko 470 µF/16 V, Widerstände 220 Ω, 2,2 kΩ, 22 kΩ, 100 kΩ | Sortiment | Spannungsteiler, Gate | 5 |
| 12 | Tank 5–10 l, lichtdicht, verschraubbarer Deckel | 1 | N-11, N-30 | 10 |
| 13 | Rückschlagventil oder T-Stück zur Belüftung | 1 | gegen Siphon | 3 |
| 14 | Siebschutz für den Pumpeneinlass | 1 | N-31 | 2 |
| 15 | Auffangschale unter Gerät und Tank | 1 | | 5 |
| 16 | Breadboard, Jumper, Wago 221 | Satz | | 10 |

## Phase 1c – Ausbau

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| 20 | ToF-Sensor VL53L0X (oder VL53L1X), Qwiic | 1 | Füllstand von oben, F-21 | 8 |
| 21 | Lecksensor-Modul (Wasserstand, digitaler Ausgang) | 2 | unter Tank und Topf, F-23 | 4 |
| 22 | SHT31-Modul, Qwiic | 1 | F-24 | 10 |
| 23 | Taster, robust, mit Kappe | 1 | F-31 | 3 |
| 24 | JST-XH-Stecker-Set mit Crimpzange | 1 | N-41 | 30 |
| 25 | Gewindeeinsätze M3 + Schrauben | Satz | Gehäuse | 8 |
| 26 | Druck Einbaurahmen und Gehäuse (Druckdienst) | 1 | PETG | 30 |

## Werkzeug

Multimeter, Messschieber (gleich, für die Konstruktion), Lötstation, Abisolierzange, Schrumpfschlauch. Drucker später, siehe [Kaufberatung](3d-drucker-kaufberatung.md).

## Phase 2+

Weitere Sensoren und Pumpen für Zone 2–4, Durchflusssensor (YF-S401 o. ä.), BH1750 (Licht), Lochrasterplatine.
