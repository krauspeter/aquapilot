# AquaPilot – Fragenkatalog zur Anforderungserhebung (Phase 0)

Stand: 04.12.2026 · Status: **beantwortet** (Multiple-Choice-Befragung am 04.12.2026)

Diese 100 Fragen stecken die Grenzen des Projekts ab: was AquaPilot können muss, was es bewusst nicht kann und wo die Grenzen für Wasser, Strom, Geld und Zeit liegen. Aus den Antworten entstehen das Lastenheft (`docs/design/lastenheft.md`, Anforderungen F-xx/N-xx), die Use Cases (UC-xx) und die Gates der Roadmap.

Legende: ⭐ = prägt die Architektur · *(abgeleitet)* = nicht direkt gefragt, sondern aus anderen Antworten gefolgert, bitte prüfen · **offen** = Punkt für Phase 0.5

Ganz unten stehen die [Zusammenfassung](#zusammenfassung-und-folgen), die neuen Anforderungen und die Folgen für den Plan.

**Abgeleitet (04.12.2026):** [Lastenheft](../design/lastenheft.md) (F-xx, N-xx) · [Use Cases](use-cases.md) (UC-01 bis UC-17)

---

## A · Ziel, Nutzer und Erfolg

1. ⭐ Welches Problem soll AquaPilot lösen? → **Urlaub überbrücken, täglichen Aufwand sparen, Lern- und Portfolio-Projekt.** (Nicht gewählt: Pflanzen gesünder halten durch Auswertung.)
2. Was hat Vorrang bei Zielkonflikten? → **Nie überschwemmen geht vor gießen.** Im Zweifel nicht gießen und melden.
3. Wer bedient das System? → **Nur Peter.**
4. Braucht jemand eine einfachere Bedienung? → *(abgeleitet)* Nein. Das Home-Assistant-Dashboard reicht.
5. Woran wird der Erfolg von Phase 1 gemessen? → **14 Tage ohne Eingriff, Verlauf in HA, Regel per HA geändert und wirksam, vorzeigbare Doku.**
6. Wie lange soll das System autonom laufen? → **2 Wochen.**
7. Soll es für andere nachbaubar sein? → **Ja, nachbaubar mit offener Doku und Bauanleitung.**
8. Ist ein Produkt denkbar? → **Nein.** Keine CE, kein Support.
9. Wie viel Zeit pro Woche? → **3–4 h/Woche** neben topstack.
10. Gibt es eine Deadline? → **Keine feste. Ziel: Indoor-MVP stabil bis Frühling 2027 (März/April).**

## B · Pflanzen und Standorte

11. ⭐ Wie viele Pflanzen? → **Phase 1: 1 Pflanze. Indoor maximal 4 Zonen.**
12. Welche Arten? → **Grünpflanzen, Kräuter/Gemüse, Sukkulenten/Kakteen, Blühpflanzen/Orchideen**, also alle. **Neue Anforderung:** Jede Pflanze wird vorher einer Art aus einer Pflanzendatenbank zugeordnet. Fehlt die Art in der Datenbank, wird dafür ein GitHub-Issue angelegt (spätere Phase).
    - 12a Form der Datenbank → **eigene Liste (YAML/JSON) im Repo**, versioniert, offline nutzbar
    - 12b Ab wann? → **Phase 2**, zusammen mit den Zonen. In Phase 1 werden die Werte von Hand eingestellt.
13. Getrennte Regelung bei unterschiedlichem Bedarf? → **Ja, eigene Zone pro Pflanze** (eigener Sensor und eigene Pumpe).
14. Töpfe? → **Topf mit Abzugsloch und Untersetzer.**
15. Substrat? → **Normale Blumenerde.**
16. Anordnung? → **Eine Gruppe, alles im Umkreis von < 2 m.**
17. Abstand zu Steckdose und Tank? → *(abgeleitet)* < 2 m, eine Steckdose in der Nähe.
18. Standortwechsel über das Jahr? → **Nein, der Standort bleibt das ganze Jahr gleich.** Outdoor wird ein eigenes Gerät.
19. Anzuchtschalen/Hochbeete? → **Später.**
20. Haustiere/Kinder? → **Kleine Kinder im Haushalt** (geklärt am 04.12.2026): Tank kindersicher verschlossen und kippsicher, Gerät und Taster außer Reichweite, Taster mit Mindest-Drückzeit, Kabel und Schläuche fixiert, später ein abschließbarer Düngertank.

## C · Bewässerung und Regelverhalten

21. ⭐ Wonach wird gegossen? → **Nach Bodenfeuchte.**
22. Zeitplan ohne Sensor? → **Nur als Notbetrieb bei Sensorausfall, und nur wenn er aktiviert ist (opt-in).**
23. Sperrzeiten? → **Nachts (z. B. 22–7 Uhr) und mittags bei Sonne.**
24. Lautstärke der Pumpe? → *(abgeleitet)* Durch die Nachtsperre abgedeckt.
25. Gießstrategie? → **Pflanzenabhängig per Profil.** In Phase 1, bevor es Profile gibt, mit **kleinen Portionen und Einsickerpause** (Annahme).
26. Wasserbedarf pro Woche? → **Unbekannt. Wird in Phase 1 gemessen** (Pumpenlaufzeit × gemessene Förderrate).
27. Einstellungen pro Zone? → **Ja**, ab Phase 2 aus dem Profil vorbelegt.
28. Selbstlernend? → **Ja, später** (frühestens Phase 3, innerhalb fester Grenzen).
29. Dünger? → **Ja, später** (zweiter Tank und Pumpe).
30. Urlaubsmodus? → **Ja.**

## D · Sensorik und Messung

31. ⭐ Was wird in Phase 1 gemessen? → **Bodenfeuchte, Tank leer (Schwimmer), Tankfüllstand stufenlos, Temperatur/Luftfeuchte.**
32. Sensoren pro Zone? → **1 Sensor pro Zone.**
33. Genauigkeit? → **Prozent nach Kalibrierung.**
34. Kalibrieren von Hand ok? → **Ja** (trocken/nass, einmal pro Sensor).
35. Tankfüllstand? → **Stufenlos, mit Ultraschall/ToF von oben (Phase 1).** Der Schwimmerschalter bleibt als harter Schutz.
36. Messintervall? → **Jede Minute messen, alle 5 min melden.** Ereignisse wie Pumpe an/aus und Fehler werden sofort gemeldet.
37. Durchflusssensor? → **Ja, in Phase 2.**
38. Lecksensor? → **Ja, in Phase 1.**
39. Weitere Sensoren? → **Kamera/pH/EC später** (frühestens Phase 3).
40. Vorhandene Hardware? → **Folgt per Foto** (`/hardware`).

## E · Wasserversorgung und Hydraulik

41. ⭐ Wasserquelle? → **Tank** (indoor ohne Anschluss an die Wasserleitung).
42. Tankgröße? → **5–10 l.**
43. Tankposition? → **Tiefer als die Töpfe.** Kein Siphon-Effekt.
44. Pumpen bei mehreren Zonen? → **Eine 5-V-Pumpe pro Zone.**
45. Verteilung im Topf? → **Gedruckter Tropfer/Ring** (erstes FreeCAD-Teil).
46. Förderhöhe? → *(abgeleitet)* ca. 1–2 m. Das reicht für 5-V-Tauchpumpen.
47. Wasserhärte? → **Kalkhaltiges Leitungswasser.** Tropfer müssen reinigbar sein; Regen- oder gefiltertes Wasser ist eine Option.
48. Nachfüllrhythmus? → **Alle 2 Wochen.**
49. Tank? → **Lichtdicht, mit Deckel. Siebschutz an der Pumpe.**
50. Reinigung/Entlüften? → **Spülmodus** (Taste lang drücken, mit Zeitbegrenzung).

## F · Sicherheit und Fehlerfälle

51. ⭐ Was darf nie passieren? → **Wasserschaden, Strom-/Brandunfall, vertrocknete Pflanze, Trockenlauf der Pumpe.** Reihenfolge nach Frage 2: Wasserschaden und Strom zuerst.
52. Tagesbudget? → **Wert aus dem Profil, harte Obergrenze in der Firmware: 500 ml pro Zone und Tag.**
53. Maximale Pumpenlaufzeit? → **30 s am Stück.**
54. Sensorfehler? → **Zone sperren und melden.** Notbetrieb nur, wenn er aktiviert ist.
55. Tank leer? → **Pumpe sperren, Anzeige auf der LED-Matrix, Push.**
56. Nach Stromausfall? → **30 min Anlaufsperre, danach normal.** Das verhindert Gießschleifen bei ständigen Neustarts.
57. WLAN/Server weg? → **Lokal weiterregeln. Home Assistant meldet, wenn das Gerät länger als 30 min offline ist.**
58. Not-Aus? → **Ja, Not-Aus-Schalter am Gerät** in der Pumpenversorgung.
59. Unabhängiger Hardware-Schutz? → **Der Schwimmerschalter liegt in Reihe zur Pumpenversorgung und schaltet hart ab.** Der Lecksensor meldet nur und sperrt per Software (keine harte Abschaltung gewählt).
60. Fehler nachvollziehen? → **Ereignisprotokoll in HA** (jede Bewässerung und jeder Fehler mit Grund).

## G · Bedienung, Dashboard und Benachrichtigung

61. ⭐ Wo wird der Zustand angezeigt? → **HA-App am Handy, Browser am PC, LED-Matrix am Gerät.**
62. Was muss auf einen Blick sichtbar sein? → *(abgeleitet)* Feuchte je Zone, Tankfüllstand und Reichweite, letzte Bewässerung, Fehler, Verlauf.
63. Anzeige am Gerät? → **LED-Matrix des Uno R4** (Status). Kein Display.
64. Taster? → **1 Taster: kurz = jetzt gießen, lang = spülen.** Alle Sicherheitsgrenzen gelten auch hier.
65. Push-Ereignisse? → **„Tank fast leer“, Fehler, Leck, offline.** Keine Meldung bei jeder Bewässerung.
66. Kanal? → *(abgeleitet)* **HA-Companion-App** (ntfy nicht gewählt).
67. Vorwarnung? → **„Reicht noch 2 Tage“** aus Füllstand und Verbrauch.
68. Einstellungen ohne HA? → **Serielle Befehle am PC als Fallback.** Keine Webseite auf dem Gerät.
69. Verlauf? → **1 Jahr.**
70. Zugriff von unterwegs? → **Über VPN (WireGuard).** Kein offener Port.

## H · Vernetzung, Heimserver und Daten

71. ⭐ Heimserver? → **Läuft 24/7.**
72. WLAN am Standort? → **2,4 GHz, gut.**
73. HA auch fürs Haus? → **Ja, später.** Deshalb kommen **Mosquitto und Home Assistant in ein eigenes Repo „heimserver“**. AquaPilot liefert nur sein HA-Paket (Automationen, Dashboard).
74. Zugriff von außen? → **VPN/WireGuard.**
75. Backup? → **Nächtlich**, nach dem Vorbild von topstack.
76. Wetterdaten? → **Später** (für draußen).
77. OTA-Updates? → **Gewünscht. USB bis Phase 3, OTA per Board-ADR** (Prüfung in Phase 0.5).
78. Mehrere Geräte? → **Ja, Geräte-ID im MQTT-Topic von Anfang an.**
79. Verbindung zu topstack? → *(abgeleitet)* Die Projekte bleiben getrennt. Ein gemeinsamer Broker im Repo „heimserver“ ist später möglich.
80. KI-Empfehlungen? → **Später** (frühestens Phase 3).

## I · Elektrik, Energie und Mechanik

81. ⭐ Stromversorgung indoor? → **Steckernetzteil 5 V/3 A.** Geändert am 10.12.2026: 12 V/2 A mit Step-down, siehe N-45.
82. Spannungen? → **Nur Kleinspannung:** 5 V indoor, 12 V für Ventile und Outdoor.
83. Stromverbrauch? → **Indoor egal.**
84. Aufbau? → **Phase 1 Breadboard, Phase 2 Lochraster, Phase 4 eigene Platine.**
85. 3D-Drucker? → **Noch keiner, wird für das Projekt gekauft. Am Anfang ist eine Kaufberatung nötig** (neues Arbeitspaket in Phase 0).
86. Montage? → *(abgeleitet)* Gehäuse oberhalb von Tank und Töpfen, Kabel nach unten. Die genaue Form klärt Phase 0.5.
87. Optik? → **Vorzeigbar ab Phase 1.**
88. Werkzeug? → **Lötkolben und Multimeter vorhanden.** Fehlendes (Lötzubehör, Crimpzange, eventuell Labornetzteil) wird nachgekauft, das Budget ist eingeplant.
89. Steckverbinder? → **Steckbar mit JST-XH.**
90. Kabellängen? → **≤ 1,5 m.**

## J · Outdoor, Erweiterung, Budget und Projektrahmen

91. ⭐ Was heißt „draußen“? → **Balkon/Terrasse (Saison April–Oktober) sowie Garten/Hochbeet.**
    - 91a Wasser im Garten → **Anschluss an die Wasserleitung ist draußen erlaubt** (Magnetventil am Hahn). Indoor bleibt er ausgeschlossen.
92. Bedingungen? → **Saisonbetrieb April–Oktober, kein Winterbetrieb und kein Frostschutz.** *(abgeleitet)*
93. Boardwechsel für Outdoor? → **Erlaubt**, Entscheidung per ADR.
94. Budget? → **Phase 1 ca. 150 €, 3D-Drucker separat (ca. 300–600 €), Gesamtprojekt ca. 500 € ohne Drucker.**
95. Bezugsquelle? → **Händler in Deutschland** (schnell, verlässliche Datenblätter).
96. Ausdrücklich nicht im Projekt? → **Anschluss an die Wasserleitung in Innenräumen, Fremdnutzer und Cloud-Service, 230-V-Verbraucher am Gerät.** (Rasen, Hydroponik und Aquarium wurden nicht ausgeschlossen.)
97. Kaufen statt bauen? → **Pumpen, Sensoren, Tank; draußen ein fertiges Tropfsystem und ein Kaufgehäuse (IP65).**
98. Offene Bauteile? → **Ja, nur gut verfügbare Bauteile mit Datenblatt.**
99. Dokumentation? → **Bauprotokoll mit Fotos im Repo und Blog-/LinkedIn-Beiträge.**
100. Abbruchgrund? → **Überlauf oder Wasserschaden im Test.** Dann ruht der Betrieb, bis das Sicherheitskonzept überarbeitet ist.

---

## Zusammenfassung und Folgen

### Leitplanken (Grenzen des Projekts)

- **Zweck:** Urlaub (2 Wochen) überbrücken und Alltag entlasten, als nachbaubares Portfolio-Projekt, nur für Peter, kein Produkt.
- **Sicherheit vor Funktion:** Nie überschwemmen. Ein Überlauf im Test stoppt das Projekt, bis das Sicherheitskonzept überarbeitet ist.
- **Indoor:** 1 → 4 Zonen in einer Gruppe, Tank 5–10 l tiefer als die Töpfe, Blumenerde, kein Anschluss an die Wasserleitung, nur 5 V.
- **Outdoor:** Balkon und Garten, Saison April–Oktober. Wasserleitung erlaubt, Boardwechsel erlaubt, Kaufgehäuse IP65, fertiges Tropfsystem.
- **Nicht im Projekt:** Wasserleitung in Innenräumen, Fremdnutzer/Cloud, 230-V-Verbraucher.

### Feste Werte für die Firmware (`Limits`)

| Grenze | Wert | Quelle |
| --- | --- | --- |
| Max. Pumpenlaufzeit am Stück | 30 s | F53 |
| Max. Wasser pro Zone und Tag | 500 ml (Profilwert darunter) | F52 |
| Anlaufsperre nach Neustart | 30 min | F56 |
| Messen / Melden | 60 s / 300 s, Ereignisse sofort | D36 |
| Gießsperre | nachts (Standard 22–7 Uhr), mittags bei Sonne (ab Lichtsensor) | C23 |
| Offline-Alarm | > 30 min (in HA) | F57 |

Ein Tagesbudget in ml braucht die **Förderrate jeder Pumpe in ml/s**. Sie wird bei der Inbetriebnahme gemessen und mit den Settings gespeichert. Bis dahin gilt ein vorsichtiger Standardwert.

### Neue Anforderungen aus der Befragung

1. **Pflanzendatenbank** (Phase 2): Art → Gießprofil als YAML/JSON im Repo, Zuordnung pro Zone. Unbekannte Art → GitHub-Issue (spätere Phase; **offen:** wer legt das Issue an, und mit welchem Token?).
2. **Kaufberatung 3D-Drucker:** erledigt in [`docs/hardware/3d-drucker-kaufberatung.md`](../hardware/3d-drucker-kaufberatung.md). Am 04.12.2026 zurückgestellt: Bis zum Kauf liefert ein Druckdienst die Teile. Vorgemerkt sind P2S und X2D, gekauft wird erst bei einem der dort genannten Auslöser. **Am 06.12.2026 entschieden:** Kauf des Bambu Lab X2D AMS Combo, auch für Projekte am Haus.
3. **Werkzeugliste** (Phase 0): Ergänzung zu Lötkolben und Multimeter.
4. **Vorzeigbares Gehäuse schon in Phase 1** (gedruckt, indoor).
5. **Phase 1 wird größer:** zusätzlich ToF-Füllstand, Lecksensor, SHT31, LED-Matrix, Taster, Not-Aus, Gehäuse.

### Änderungen am genehmigten Setup-Plan

- **Mosquitto und Home Assistant ziehen in ein eigenes Repo `heimserver`** (H73). In `aquapilot/infra/` bleibt nur das HA-Paket (Automationen, Dashboard, Discovery-Erwartungen). ADR-0004 wird entsprechend formuliert.
- **Phase 1 wird aufgeteilt**, damit das Ziel Frühling 2027 mit 3–4 h/Woche realistisch bleibt (Vorschlag, in Phase 0.5 entscheiden):
  - **1a Regelkreis:** Feuchte, Pumpe, Schwimmer, Not-Aus, Safety, Serial
  - **1b Heimserver:** MQTT, HA-Paket, Push, Ereignisprotokoll
  - **1c Ausbau:** ToF-Füllstand, Leck, SHT31, LED-Matrix, Taster, gedrucktes Gehäuse, 14-Tage-Test
- **Phase 0** bekommt die Arbeitspakete „3D-Drucker-Kaufberatung“ und „Werkzeug- und Einkaufsliste“.

### Offene Punkte

Am 04.12.2026 geklärt und im [Lastenheft, Abschnitt 6](../design/lastenheft.md#6--entscheidungen-und-offene-punkte) festgehalten: Kinder, Aufteilung von Phase 1, Standard-Gießwerte, harte Leck-Abschaltung, Quelle der Pflanzendatenbank, Einbaurahmen für das Gehäuse, Strom draußen. Das Sicherheitskonzept für die Wasserleitung draußen steht als N-62 im Lastenheft.

Noch offen: technische Prüfung von OTA auf dem Uno R4 und die Issue-Automatik für unbekannte Pflanzenarten.
