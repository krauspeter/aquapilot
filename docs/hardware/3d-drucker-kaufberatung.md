# Kaufberatung 3D-Drucker (Phase 0)

Stand: 06.12.2026 · Status: **entschieden: Bambu Lab X2D AMS Combo. Kauf steht an, Checkliste in Abschnitt 7.**

Peter hat noch keinen 3D-Drucker und kauft einen für das Projekt (Fragenkatalog I85). Ursprünglich war das Budget ein eigener Posten neben Phase 1 mit einem Zielrahmen von ca. 300–600 € (J94). Am 06.12.2026 kam dazu, dass der Drucker **auch für Projekte am Haus** genutzt wird (Abschnitt 1b). Damit liegt der Rahmen bewusst höher. Preise sind Listen- bzw. Aktionspreise vom November/Dezember 2026. **Vor dem Kauf beim Händler prüfen.**

## 1 · Was AquaPilot vom Drucker braucht

| Bedarf | Phase | Material | Folge für den Drucker |
| --- | --- | --- | --- |
| Tropfer/Ring, Schlauchclips, Sensorhalter (AP-M-001 ff.) | 1 | **PETG** (dauerhaft nass) | Pflicht. PETG druckt jeder aktuelle Drucker. |
| Vorzeigbares Gehäuse indoor (I87) | 1 | PETG oder PLA | Saubere Oberfläche und Maßhaltigkeit, Bauraum ca. 200 mm reicht. |
| Tankdeckel mit Halter für ToF-Sensor | 1 | PETG | Bauraum ≥ 200 mm (5–10-l-Tank) |
| Kleinteile für draußen (Halter, Clips) | 5 | **ASA** (UV-fest) | **Gehäuse nötig.** Kleine Teile gehen ohne Kammerheizung. Das Outdoor-Gehäuse selbst wird gekauft (J97). |
| Dichtungen, Kabeltüllen | 4–5 | TPU | Direktextruder (haben alle Kandidaten) |
| Mehrfarbig | – | – | Für AquaPilot nicht nötig. Beschriftungen gehen auch mit Farbwechsel per Pause. |

**Für AquaPilot allein** reicht ein **geschlossener** Drucker für PETG, der gelegentlich kleine ASA-Teile kann (damals: P2S).

## 1b · Weitere Projekte am Haus (Abfrage vom 06.12.2026)

Der Drucker ist auch für Projekte am Haus gedacht. Eine Abfrage mit 30 Fragen zu Anwendungsfällen ergab:

| Bereich | Beispiele | Material | Braucht |
| --- | --- | --- | --- |
| Draußen, ungeschützt, soll **viele Jahre** halten | Wetterstation mit Strahlungsschutz, Füllstand Regentonne, Briefkastensensor, Kamera-/Sensorhalter, Hausnummer | ASA, teils mit TPU-Dichtung | beheizte Kammer, zwei Düsen |
| Hitze | Gehäuse für Grillthermometer, Halter am Grill, Handyhalter im Auto (70–80 °C) | ASA | beheizte Kammer |
| Feuchte Räume | Sensorgehäuse in Keller und Bad | PETG + TPU-Dichtung | zwei Düsen |
| Smart Home innen | Sensorgehäuse, Bedienpanels, Technikschrank, bewegte Mechanik (Zahnräder, Antriebe) | PLA, PETG | beide Drucker |
| Haushalt, Werkstatt, Heimkino | Ersatzteile, Sortiersysteme, Wandhalter, Bohrlehren, Absaugadapter, Kabelkanäle, Figuren | PLA, PETG | beide Drucker |

Weitere Rahmenbedingungen: Teile bis Schuhkartongröße (passt in 256 mm), Mehrfarbdruck „nett“, Drucker steht im **Wohnraum/Büro**, Nutzung **5+ Jahre**, es soll „einfach laufen“. **Eine fehlende Funktion würde mehr ärgern als eine ungenutzte.**

## 2 · Kandidaten

| Drucker | Preis (ca.) | Gehäuse | Kammer beheizt, Filter | Bauraum | PETG | ASA | Offenheit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Bambu Lab P2S | 519 € (Combo 749 €) | ja, CoreXY | nein (passiv ~50 °C), Aktivkohlefilter | 256³ mm | sehr gut | gelegentlich, kleine Teile ok | geschlossenes Ökosystem (Bambu Studio, App). LAN-Modus ohne Cloud möglich |
| Elegoo Centauri Carbon 2 | ~439 € (Combo) | ja, Metallrahmen, Glastür | nein | 256³ mm | sehr gut (im Test gelobt) | kleine Teile, große verziehen | App/Fernzugriff nur über Cloud, LAN-only mit Abstrichen |
| **Bambu Lab X2D** | **629 € (Combo 849 €, bei Händlern 870–1.000 €)** | ja, zwei unabhängige Düsen | **ja, bis 65 °C.** Dreistufiger Filter: Vorfilter G3, HEPA H12, Aktivkohle | 256 × 256 × 260 mm | sehr gut | **sauber** | wie P2S |
| Prusa CORE One+ (Gen 2) | ~999 $ Bausatz / 1.299 $ montiert, EUR-Preis beim Hersteller prüfen | ja | **ja, bis 55 °C** | 250 × 220 × 270 mm | sehr gut | sehr gut | **Open Source** (Firmware, CAD), gut reparierbar, keine Abos |
| Bambu Lab A2L | 379 € | **nein** (offen) | nein | 330 × 320 × 325 mm | gut | **nein** (Bett max. 80 °C) | wie P2S |

## 3 · Empfehlung

**Bambu Lab X2D AMS Combo (X2D + AMS 2 Pro, ca. 849–1.000 €).**

Etwa die Hälfte der geplanten Projekte (Abschnitt 1b) braucht Teile, die draußen, bei Hitze oder Feuchtigkeit viele Jahre halten. Genau dafür hat der X2D, was dem P2S fehlt:

- **Beheizte Kammer bis 65 °C.** ASA verzieht sich weniger und reißt seltener, auch bei großen, flachen Gehäusen.
- **Zwei Düsen.** Damit gehen zwei Materialien in einem Druck, ohne dass bei jedem Wechsel Material verworfen wird:
  - ASA- oder PETG-Gehäuse mit eingedruckter **TPU-Dichtung**
  - Stützmaterial, das sich sauber ablöst
  - Beschriftung in zweiter Farbe
- **Dreistufiger Filter** (HEPA und Aktivkohle). Er ist wichtig, weil der Drucker im Wohnraum steht (Abschnitt 4).
- **Combo mit AMS 2 Pro.** Bis zu 4 Spulen sind geladen, und das AMS kann Filament trocknen. Ein separater Trockner ist am Anfang nicht nötig.

**Nachteile:**

- Etwa 150 € teurer als der P2S. Bei Nutzung über 5+ Jahre ist das vertretbar.
- Mehr Technik: Zwei Düsen bedeuten mehr Kalibrierung und mehr Verschleißteile.
- Geschlossenes Ökosystem wie beim P2S. Das passt weniger zum Open-Source-Anspruch (J98), betrifft aber das Repo nicht, denn dort liegen nur FreeCAD-Dateien und STEP/STL. Bambu hat 2025 die Steuerung über Drittsoftware eingeschränkt. Es gibt einen LAN- und Entwicklermodus ohne Cloud-Konto, und den braucht auch die Integration in Home Assistant.
- Kein größerer Bauraum als beim P2S. Für die geplanten Teile reicht er aber.

**Alternativen bleiben:** P2S, falls draußen doch kaum ASA gedruckt wird. Prusa CORE One+, falls Offenheit wichtiger wird als Bedienkomfort.

## 4 · ASA im Wohnraum

**Kurz:** Gelegentlich ASA im Wohnraum oder Büro zu drucken ist mit dem X2D vertretbar, wenn die Regeln unten eingehalten werden. Für Dauerbetrieb mit ASA, oder wenn der Geruch trotzdem stört, gehört der Drucker in Keller oder Werkstatt, oder er bekommt eine Abluft nach draußen. PLA und PETG sind im Wohnraum unkritisch.

**Was beim Drucken entsteht:**

- ASA (Acrylnitril-Styrol-Acrylat) wird bei ca. 240–260 °C gedruckt. Dabei entstehen **ultrafeine Partikel (UFP)** und **flüchtige organische Verbindungen (VOC)**, unter anderem **Styrol**. Die IARC stuft Styrol als wahrscheinlich krebserregend ein. Direkte Messungen nur für ASA gibt es kaum. ABS ist chemisch ähnlich und zeigt in Studien deutlich mehr Emissionen als PLA oder PETG.
- Die Studienlage ist uneinheitlich. Das BfR hat 50 Studien ausgewertet. Die DGUV konnte hohe Werte aus der Literatur in eigenen Messungen nicht immer bestätigen.
- Ein **geschlossenes und gefiltertes Gehäuse** senkt die Emissionen stärker als Lüften allein. Ist die Kammer nicht dicht, wirkt es aber nur begrenzt: Eine Untersuchung fand im Mittel ca. 35 % weniger Emissionen.

**Was der Filter des X2D kann:**

- Vorfilter G3, HEPA H12 gegen Partikel, Aktivkohle gegen Geruch und VOC.
- Die Aktivkohle sättigt sich mit der Zeit und muss gewechselt werden.
- Nutzer berichten, dass ASA trotzdem riecht. Der Filter senkt die Belastung, beseitigt sie aber nicht ganz.

### Regeln für ASA im Haus

- [ ] **Nie** im Schlaf- oder Kinderzimmer drucken. Tür zu während des Drucks, Kinder nicht daneben.
- [ ] **Lüften:** während des Drucks gekippt, danach 30–60 min Stoß- oder Querlüften.
- [ ] **Nach Druckende die Tür geschlossen lassen,** bis die Kammer abgekühlt ist (ca. 15–30 min), damit der Filter nachläuft. Ob der Lüfter nachläuft, in den Einstellungen des Druckers prüfen.
- [ ] **ASA-Drucke bündeln** und starten, wenn niemand im Raum ist.
- [ ] **Filter nach Herstellerangabe wechseln.** Bei viel ASA früher, Zeitpunkt in Home Assistant oder im Kalender vormerken.
- [ ] **Messen statt raten:** Ein Luftsensor für PM2.5 und VOC in Home Assistant zeigt, ob das Lüften reicht. Das ist auch ein schönes eigenes Projekt.
- [x] **Rauchmelder** im Raum des Druckers (vorhanden, 09.12.2026). Die ersten Drucke nicht unbeaufsichtigt laufen lassen, vor allem nicht über Nacht.

### Tipps für saubere ASA-Teile

- **Kammer vorheizen** (Heat Mode, bis 65 °C) und das Bambu-Profil für ASA nutzen. Tür zu, keine Zugluft.
- **Filament trocken halten.** Vor dem Druck im AMS 2 Pro nach Bambu-Vorgabe trocknen.
- **Haftung:** Druckplatte mit Isopropanol entfetten. Bei großen, flachen Teilen einen Brim (Rand) drucken.
- **Konstruktion:** Ecken verrunden, große flache Flächen vermeiden, mindestens 4 Wände für Teile draußen. ASA schrumpft etwas mehr als PETG, deshalb Passungen mit einem Probestück prüfen.
- **Farbe:** Schwarz gilt als besonders UV-stabil.
- **Nicht mit Aceton glätten.** Das erzeugt zusätzliche Dämpfe im Haus.

## 5 · Startpaket zum Kauf

Preise sind grob, Stand Dezember 2026. Filament nach Bedarf nachkaufen und nicht auf Vorrat, denn es altert durch Feuchtigkeit.

### Drucker

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| D1 | **Bambu Lab X2D AMS Combo** (X2D + AMS 2 Pro) | 1 | Ohne Filament. Händlerpreise vergleichen. | 849–1.000 |

### Verschleiß- und Ersatzteile (gleich mitbestellen)

| # | Teil | Menge | Hinweis | ca. € |
| --- | --- | --- | --- | --- |
| E1 | Hotend 0,4 mm, gehärteter Stahl (H2/P2/X2D) | 1 | Reserve, falls eine Düse verstopft | 20–40 |
| E2 | Zweite Druckplatte (PEI, texturiert) | 1 | Erst prüfen, welche Platte mitgeliefert wird | 35–50 |
| E3 | Silikonhüllen für den Heizblock, Düsenabstreifer | Satz | Pfennigartikel | 5–10 |
| E4 | Klebestift (z. B. Bambu Glue Stick) | 1 | Trennschicht für PETG, Haftung für ASA | 5 |

### Filament für den Start

| # | Material | Menge | Wofür | ca. € |
| --- | --- | --- | --- | --- |
| F1 | **PLA** (Bambu PLA Basic), z. B. schwarz und grau | 2 × 1 kg | Lernen, Kalibrierung, Prototypen, Halter innen | 40–50 |
| F2 | **PETG** (Bambu PETG HF), schwarz | 1 kg | AquaPilot Phase 1: Tropfer, Halter, Gehäuse (AP-M-001 ff.) | 20–25 |
| F3 | **ASA**, schwarz | 1 kg | Erst nach den ersten Wochen mit PLA/PETG: Teile für draußen, Grill, Auto | 25–30 |
| F4 | **TPU** 95A | 0,5–1 kg | Später: Dichtungen, Kabeltüllen. Laut Bambu-Wiki prüfen, ob TPU über das AMS oder eine externe Spule zugeführt wird. | 25–35 |
| F5 | Stützmaterial „Support for PLA/PETG“ | 0,5 kg | Optional, wenn Stützen schlecht abgehen | 25–35 |

### Werkzeug und Zubehör

| # | Teil | Wozu | ca. € |
| --- | --- | --- | --- |
| W1 | **Digitaler Messschieber** (150 mm) | Konstruktion in FreeCAD: Topf, Schlauch, Sensor messen. Schon vor dem Drucker sinnvoll. | 15–25 |
| W2 | Gewindeeinsätze M3 (Sortiment) + Einpressspitze für den Lötkolben | Schraubbare Gehäuse | 10–15 |
| W3 | Isopropanol, Spachtel, Seitenschneider, Entgrater | Druckbett reinigen, Teile nachbearbeiten | 10–15 |
| W4 | Luftdichte Box + Trockenmittel + Hygrometer | Spulen lagern, die nicht im AMS stecken | 20–30 |
| W5 | Rauchmelder (entfällt, im Zimmer vorhanden) | Raum des Druckers (Abschnitt 4) | 0 |
| W6 | Luftsensor PM2.5/VOC für Home Assistant (z. B. fertiges Modul oder ESP32 + Sensor) | Abschnitt 4: Kontrolle beim ASA-Druck | 25–60 |

**Summe Startpaket:** ca. 1.150–1.500 € mit Drucker, ca. 300–500 € ohne. F3–F5, W5 und W6 können auch später kommen.

**Nicht nötig am Anfang:** separater Filamenttrockner (das AMS 2 Pro trocknet), AMS HT (nur für Materialien, die höher getrocknet werden müssen), High-Flow-Düse aus Hartmetall (nur für viel CF-Filament).

## 6 · Aufstellort

- **Wohnraum/Büro** (Entscheidung 06.12.2026), **nicht** Schlaf- oder Kinderzimmer. Drucke laufen Stunden und sind hörbar.
- Bei ASA die Regeln aus Abschnitt 4. PETG und PLA sind unkritisch.
- Fester, schwingungsarmer Tisch, ca. 50 × 50 cm plus Platz für das AMS. Stromanschluss über eine Steckdosenleiste mit Schalter. Entscheidung 07.12.2026: IKEA BROR 110 × 55 cm, an der Wand verschraubt, Drucker auf Betonplatte ([Bestellplan](bestellplan.md#trägt-die-bror-den-drucker)).
- Fenster in der Nähe zum Lüften.
- Vom WLAN aus erreichbar. LAN-Modus ohne Cloud reicht, um vom PC zu drucken. Home Assistant per Integration im LAN-Modus.

## 7 · Entscheidung

- **04.12.2026:** Vorerst kein Kauf. Bis dahin liefert ein Druckdienst (z. B. JLC3DP oder ein Makerspace). Vorgemerkt waren P2S und X2D.
- **06.12.2026: Kauf des Bambu Lab X2D AMS Combo entschieden.** Grund: Der Drucker wird auch für Projekte am Haus genutzt (Abschnitt 1b). Viele davon brauchen ASA für draußen und Hitze sowie Dichtungen aus TPU. Das Budget aus J94 (300–600 €) wird dafür bewusst überschritten. Der Drucker steht im Wohnraum/Büro, deshalb gelten die Regeln aus Abschnitt 4.

### To-do: Kauf

- [ ] Preise für den X2D AMS Combo bei mehreren Händlern vergleichen (Bambu-Store EU und Händler in Deutschland). Lieferumfang prüfen: AMS 2 Pro, welche Druckplatte, welche Hotends.
- [ ] Prüfen, ob gerade ein Nachfolgemodell angekündigt ist.
- [ ] Bestellen: D1, E1–E4, F1–F2, W1–W4. Shops und Aufteilung im [Bestellplan](bestellplan.md).
- [ ] Später nach Bedarf: F3 (ASA), F4 (TPU), F5, W5, W6.

### To-do: Nach der Lieferung

- [ ] Aufstellen, Kalibrierung laut Assistent im Drucker, LAN-Modus einrichten.
- [ ] Erster Testdruck: Kalibrierwürfel in PLA, dann Tropfer AP-M-001 in PETG.
- [ ] Drucker in Home Assistant einbinden (Repo `heimserver`).
- [ ] Modell, Kaufdatum und Seriennummer in [bestand.md](bestand.md) eintragen (keine Zugangsdaten).
- [ ] Wechsel der Filter und Wartung nach Herstellerangabe vormerken.
- [ ] [mechanik/README.md](../../mechanik/README.md) ändern: Druck nicht mehr über Druckdienst.

## Quellen

- [Addis Techblog: 3D-Drucker kaufen 2026 – A2L, P2S, X2D und CC2 im Vergleich (25.11.2026)](https://addis-techblog.de/2026/11/3d-drucker-kaufen-2026-vergleich/)
- [BambuHub: Bambu P2S vs Prusa CORE One+ (aktualisiert 02.12.2026)](https://bambuhub.net/articles/bambu-p2s-vs-prusa-core-one)
- [3dprintgeek: Best Enclosed 3D Printers (2026)](https://3dprintgeek.com/blog/best-enclosed-3d-printers)
- [SpeakCAD: Best enclosed 3D printer in 2026, by budget](https://speakcad.com/blog/best-enclosed-3d-printer)
- [Tom's Hardware: Bambu Lab Firmware und Autorisierung (2025)](https://www.tomshardware.com/3d-printing/bambu-lab-were-not-bricking-your-x1-carbon)
- [Bambu Lab Blog: Updates and Third-Party Integration with Bambu Connect](https://blog.bambulab.com/updates-and-third-party-integration-with-bambu-connect)
- [Bambu Lab Blog: Bambu Lab presents the X2D](https://blog.bambulab.com/xcellence-made-simple-bambu-lab-presents-the-x2d/)
- [Notebookcheck: X2D mit zwei Düsen und mehrstufiger Filterung](https://www.notebookcheck.net/Bambu-Lab-s-new-3D-printer-brings-dual-nozzles-and-multistage-filtration.1275497.0.html)
- [VoxelMatters: X2D mit beheizter Kammer](https://www.voxelmatters.com/bambu-lab-launches-x2d-with-mechanical-dual-extrusion-and-active-chamber-heating/)
- [Tom's Hardware: Bambu Lab X2D review](https://www.tomshardware.com/3d-printing/bambu-lab-x2d-review)
- [Planet 3DP: P2S vs X2D](https://planet3dp.com/bambu-lab-p2s-vs-x2d/)
- [Bambu Lab Store EU: AMS 2 Pro](https://eu.store.bambulab.com/en-ee/collections/all-ams/products/ams-2-pro)
- [3DJake: Hotend H2/P2/X2D 0,4 mm Hardened Steel](https://www.3djake.com/bambu-lab/hotend-h2-p2-x2d?sai=48223)
- [BfR: Zusammenfassung und Risikobewertung von Studien zu Emissionen beim 3D-Druck](https://bfr.bund.de/en/summary_and_derived_risk_assessment_of_3d_printing_emission_studies-310211.html)
- [DGUV/IFA: Emissionen aus 3D-Druckern (2020)](https://www.sifa.dguv.de/medien/ifa/de/pub/grl/pdf/grl_2020_002.pdf)
- [All3DP: Studie zu Dämpfen von 3D-Druckern im Klassenzimmer](https://all3dp.com/de/4/neue-studie-zu-daempfen-von-3d-druckern-im-klassenzimmer-verdeutlicht-die-wichtigkeit-eines-entscheidenden-sicherheitsmerkmals-das-gehaeuse/)
