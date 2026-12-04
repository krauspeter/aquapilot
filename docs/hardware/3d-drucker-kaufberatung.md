# Kaufberatung 3D-Drucker (Phase 0)

Stand: 04.12.2026 · Status: **zurückgestellt. Kauf, sobald ein Auslöser aus Abschnitt 6 eintritt.**

Peter hat noch keinen 3D-Drucker und kauft einen für das Projekt (Fragenkatalog I85). Das Budget ist ein eigener Posten neben Phase 1, Zielrahmen ca. 300–600 € (J94). Preise sind Listen- bzw. Aktionspreise vom November/Dezember 2026. **Vor dem Kauf beim Händler prüfen.**

## 1 · Was AquaPilot vom Drucker braucht

| Bedarf | Phase | Material | Folge für den Drucker |
| --- | --- | --- | --- |
| Tropfer/Ring, Schlauchclips, Sensorhalter (AP-M-001 ff.) | 1 | **PETG** (dauerhaft nass) | Pflicht. PETG druckt jeder aktuelle Drucker. |
| Vorzeigbares Gehäuse indoor (I87) | 1 | PETG oder PLA | Saubere Oberfläche und Maßhaltigkeit, Bauraum ca. 200 mm reicht. |
| Tankdeckel mit Halter für ToF-Sensor | 1 | PETG | Bauraum ≥ 200 mm (5–10-l-Tank) |
| Kleinteile für draußen (Halter, Clips) | 5 | **ASA** (UV-fest) | **Gehäuse nötig.** Kleine Teile gehen ohne Kammerheizung. Das Outdoor-Gehäuse selbst wird gekauft (J97). |
| Dichtungen, Kabeltüllen | 4–5 | TPU | Direktextruder (haben alle Kandidaten) |
| Mehrfarbig | – | – | **Nicht nötig.** Beschriftungen gehen auch mit Farbwechsel per Pause. Eine Combo mit Mehrfarbsystem kostet ca. 220–230 € extra. |

**Daraus folgt:** ein **geschlossener** Drucker für PETG, der gelegentlich kleine ASA-Teile kann. Eine aktiv beheizte Kammer ist schön, aber kein Muss. Ein Mehrfarbsystem ist nicht nötig. Offene Drucker wie die A-Serie scheiden wegen ASA aus.

## 2 · Kandidaten

| Drucker | Preis (ca.) | Gehäuse | Kammer beheizt | Bauraum | PETG | ASA | Offenheit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| **Bambu Lab P2S** | **519 €** (Combo 749 €) | ja, CoreXY | nein (passiv ~50 °C), Aktivkohlefilter | 256³ mm | sehr gut | gelegentlich, kleine Teile ok | geschlossenes Ökosystem (Bambu Studio, App). LAN-Modus ohne Cloud möglich |
| Elegoo Centauri Carbon 2 | ~439 € (Combo) | ja, Metallrahmen, Glastür | nein | 256³ mm | sehr gut (im Test gelobt) | kleine Teile, große verziehen | App/Fernzugriff nur über Cloud, LAN-only mit Abstrichen |
| Bambu Lab X2D | 629 € (Combo 849 €) | ja, zwei Düsen | **ja, bis 65 °C** | 256 × 256 × 260 mm | sehr gut | **sauber** | wie P2S |
| Prusa CORE One+ (Gen 2) | ~999 $ Bausatz / 1.299 $ montiert, EUR-Preis beim Hersteller prüfen | ja | **ja, bis 55 °C** | 250 × 220 × 270 mm | sehr gut | sehr gut | **Open Source** (Firmware, CAD), gut reparierbar, keine Abos |
| Bambu Lab A2L | 379 € | **nein** (offen) | nein | 330 × 320 × 325 mm | gut | **nein** (Bett max. 80 °C) | wie P2S |

## 3 · Empfehlung

**Bambu Lab P2S, ohne Mehrfarb-Combo (ca. 519 €).**

- Erfüllt alles aus Phase 1 (PETG, saubere Gehäuse) und die ASA-Kleinteile aus Phase 5.
- Liegt im Budget, und es bleiben ca. 80 € für Zubehör (siehe unten).
- In Tests wird er für Einsteiger empfohlen: läuft ab Werk zuverlässig, große Community, viele fertige Modelle. Das schont deine 3–4 h pro Woche für AquaPilot statt für Druckerwartung.
- Aktivkohlefilter: hilft bei ASA-Dämpfen in der Wohnung.

**Nachteile des P2S:**

- Ein geschlossenes Ökosystem passt weniger gut zu deinem Open-Source-Anspruch (J98).
- Bambu hat 2025 die Steuerung über Drittsoftware eingeschränkt. Es gibt aber einen LAN- und Entwicklermodus ohne Cloud-Konto.
- Für AquaPilot zählt das wenig, denn ins Repo kommen nur FreeCAD-Dateien und STEP/STL, nicht der Drucker.

**Alternativen je nach Priorität:**

- **Am günstigsten:** Elegoo Centauri Carbon 2 (ca. 439 €). Im Test sehr gute PETG-Ergebnisse, aber kein Filter angegeben und für Fernzugriff eine Cloud nötig.
- **Bessere ASA-Teile für draußen:** Bambu Lab X2D (629 €), dank beheizter Kammer. Lohnt sich, wenn du draußen viel selbst drucken willst statt Gehäuse zu kaufen.
- **Open Source und Reparierbarkeit:** Prusa CORE One+. Fertigung in Europa, Firmware und CAD offen, beheizte Kammer. Liegt aber deutlich über dem Budget (etwa das Doppelte). Als Bausatz gibt es dazu ein Lernprojekt.

## 4 · Zubehör und Erstausstattung (ca. 80–150 €)

| Teil | Wozu | ca. € |
| --- | --- | --- |
| **Messschieber** (digital, 150 mm) | Unverzichtbar für die Konstruktion: Topf, Schlauch, Sensor messen | 15–25 |
| PETG-Filament, 1 kg, eine gedeckte Farbe | Tropfer, Halter, Gehäuse | 20–25 |
| **Filamenttrockner** (oder luftdichte Box + Trockenmittel) | PETG zieht Feuchtigkeit, nasses PETG fädelt und wird spröde | 40–60 |
| Gewindeeinsätze M3 (Sortiment) + Einpressspitze für deinen Lötkolben | Schraubbare Gehäuse (siehe Mechanik-Hinweise) | 10–15 |
| Isopropanol, Spachtel, Seitenschneider, Entgrater | Druckbett reinigen, Teile nachbearbeiten | 10–15 |
| ASA-Filament | erst ab Phase 5 kaufen | – |

## 5 · Aufstellort

- Nicht im Schlafzimmer, denn Drucke laufen Stunden und sind hörbar.
- Bei ASA/ABS den Raum lüften, auch mit Filter. PETG und PLA sind unkritisch.
- Fester, schwingungsarmer Tisch. Stromanschluss mit Steckdosenleiste mit Schalter.
- Vom WLAN aus erreichbar. LAN-Modus ohne Cloud reicht, um vom PC zu drucken.

## 6 · Entscheidung

**04.12.2026: Vorerst wird kein Drucker gekauft.** Wie oft gedruckt wird, ist noch unklar. Bis zum Kauf kommen gedruckte Teile von einem Druckdienst (z. B. JLC3DP oder ein Makerspace).

**Vorgemerkt für später:** **Bambu Lab P2S** (ca. 519 €, ohne Combo) und **Bambu Lab X2D** (ca. 629 €). Als günstigerer Einstieg bleibt der A2L (ca. 379 €) im Blick, falls ASA nicht selbst gedruckt werden muss.

### To-do: Drucker kaufen, sobald er gebraucht wird

Kaufen, wenn einer dieser Auslöser eintritt:

- [ ] Beim Ausprobieren der Tropfer und Halter (Phase 1, AP-M-001) dauert die Lieferzeit des Druckdiensts für Änderungen zu lange, z. B. mehr als zwei Bestellungen für dasselbe Teil.
- [ ] Das vorzeigbare Gehäuse (Phase 1c) wird konstruiert und braucht mehrere Probedrucke.
- [ ] Die Kosten beim Druckdienst summieren sich über ca. 150 €.
- [ ] Phase 5 (Outdoor) beginnt, und es werden ASA-Teile selbst gebraucht.

Dann so entscheiden:

- [ ] Nur PETG/PLA nötig, und gedruckt wird wenig → **A2L** (offen, günstig)
- [ ] Gehäuse oder Filter wichtig, gelegentlich kleine ASA-Teile → **P2S** (ohne Combo)
- [ ] Viele oder große ASA-Teile für draußen, oder zweifarbige Drucke und Stützmaterial → **X2D** (beheizte Kammer, zwei Düsen)
- [ ] Preise und Modelle vorher neu vergleichen, denn diese Übersicht ist vom Dezember 2026 und Nachfolgemodelle sind wahrscheinlich.
- [ ] Nach dem Kauf: Zubehör aus Abschnitt 4 auf die Einkaufsliste, erster Testdruck (Kalibrierwürfel, dann Tropfer AP-M-001 in PETG). Modell und Datum hier eintragen.

**Schon jetzt sinnvoll, auch ohne Drucker:** ein **digitaler Messschieber** (15–25 €) für die FreeCAD-Konstruktion.

## Quellen

- [Addis Techblog: 3D-Drucker kaufen 2026 – A2L, P2S, X2D und CC2 im Vergleich (25.11.2026)](https://addis-techblog.de/2026/11/3d-drucker-kaufen-2026-vergleich/)
- [BambuHub: Bambu P2S vs Prusa CORE One+ (aktualisiert 02.12.2026)](https://bambuhub.net/articles/bambu-p2s-vs-prusa-core-one)
- [3dprintgeek: Best Enclosed 3D Printers (2026)](https://3dprintgeek.com/blog/best-enclosed-3d-printers)
- [SpeakCAD: Best enclosed 3D printer in 2026, by budget](https://speakcad.com/blog/best-enclosed-3d-printer)
- [Tom's Hardware: Bambu Lab Firmware und Autorisierung (2025)](https://www.tomshardware.com/3d-printing/bambu-lab-were-not-bricking-your-x1-carbon)
- [Bambu Lab Blog: Updates and Third-Party Integration with Bambu Connect](https://blog.bambulab.com/updates-and-third-party-integration-with-bambu-connect)
