# AquaPilot – Lastenheft

Stand: 04.12.2026 · Status: **Entwurf v0.1**, abgeleitet aus dem [Fragenkatalog](../anforderungen/fragenkatalog.md). Wird im Design-Review (Gate G0.5) eingefroren.

Die Use Cases dazu stehen in [`docs/anforderungen/use-cases.md`](../anforderungen/use-cases.md). Die Nummer in Klammern verweist auf die Frage im Fragenkatalog.

**Priorität:** **M** = Muss (ohne das ist die Phase nicht fertig) · **S** = Soll (geplant, darf verschoben werden) · **K** = Kann (Idee, nur wenn Zeit bleibt)

**Phasen** (festgelegt am 04.12.2026): **1a** Regelkreis · **1b** Heimserver-Anbindung · **1c** Ausbau und 14-Tage-Test · **2** mehrere Zonen · **3** Auswertung · **4** Platine und Gehäuse · **5** Outdoor

## 1 · Ziel und Rahmen

AquaPilot hält Zimmerpflanzen **zwei Wochen ohne Eingriff** zuverlässig feucht und entlastet im Alltag (A1, A6). Es ist ein **nachbaubares Portfolio-Projekt** und **kein Produkt** (A7, A8). Bedient wird es nur von Peter (A3).

**Oberster Grundsatz (A2):** *Nie überschwemmen geht vor gießen.* Im Zweifel gießt das Gerät nicht und meldet sich. Ein Überlauf im Test stoppt den Betrieb, bis das Sicherheitskonzept überarbeitet ist (J100).

**Rahmen:**

- 3–4 h/Woche, Ziel Indoor-MVP stabil bis Frühling 2027 (A9, A10)
- Budget Phase 1 ca. 150 €, Gesamtprojekt ca. 500 € ohne Drucker, Kauf bei Händlern in Deutschland (J94, J95)
- Noch kein 3D-Drucker vorhanden, Kauf des Bambu Lab X2D AMS Combo am 06.12.2026 entschieden. Bis zur Lieferung Druckdienst ([Kaufberatung](../hardware/3d-drucker-kaufberatung.md))

**Systemgrenze:**

```mermaid
flowchart LR
  subgraph AquaPilot["AquaPilot (dieses Repo)"]
    G[Gerät: Uno R4 WiFi<br/>Regelung + Safety]
    HW[Sensoren, Pumpen,<br/>Tank, Gehäuse]
    PK[HA-Paket:<br/>Automationen, Dashboard]
  end
  subgraph Heimserver["Repo heimserver (extern)"]
    M[(Mosquitto)]
    HA[Home Assistant]
  end
  P((Peter)) -- Handy/Browser, VPN --> HA
  P -- Taster, Not-Aus, Tank füllen --> G
  G <-- MQTT --> M <--> HA
  PK -.-> HA
  HW --- G
```

## 2 · Abgrenzung: was AquaPilot ausdrücklich nicht ist

- **Kein Anschluss an die Wasserleitung in Innenräumen** (J96). Indoor nur aus einem Tank. Draußen ist die Leitung erlaubt, mit eigenem Sicherheitskonzept (N-62).
- **Kein Mehrbenutzer- oder Cloud-Dienst**, keine App im App Store, keine Fremdnutzer (J96).
- **Keine 230-V-Verbraucher am Gerät** wie Pflanzenlampen oder Heizungen (J96). Falls nötig, über eine fertige smarte Steckdose in Home Assistant.
- **Kein zertifiziertes Produkt**, keine CE (A8).
- **Kein Winterbetrieb draußen** und kein Frostschutz (J92).
- **Mosquitto und Home Assistant gehören nicht zu diesem Repo**, sondern zum Repo `heimserver` (H73). AquaPilot liefert nur sein HA-Paket.
- **Kein Ersatz für Hydrokultur/Seramis/Lechuza-Systeme.** Ausgelegt ist es für Blumenerde in Töpfen mit Abzugsloch und Untersetzer (B14, B15).

## 3 · Funktionale Anforderungen (F)

### 3.1 Regelung

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| F-01 | Das Gerät misst die Bodenfeuchte jeder Zone **alle 60 s** und rechnet sie über die Kalibrierung in **Prozent** um. | M | 1a | D33, D36 |
| F-02 | Jeder Feuchtesensor lässt sich einzeln **trocken/nass kalibrieren**. Die Werte bleiben über Neustarts erhalten. | M | 1a | D34 |
| F-03 | Liegt die Feuchte unter dem **Schwellwert**, gießt das Gerät eine **Portion**. Danach wartet es eine **Einsickerzeit**, misst erneut und wiederholt das, bis Schwellwert plus Hysterese erreicht sind oder eine Grenze aus N-01 greift. **Standardwerte ohne Profil** (04.12.2026): Portion **50 ml**, Einsickerzeit **30 min**, Hysterese **10 %-Punkte**. | M | 1a | C21, C25 |
| F-04 | Ein **Gießfenster** sperrt das automatische Gießen nachts (Standard 22–7 Uhr, einstellbar). Ist die Uhrzeit unbekannt, gilt die Sperre nicht, damit die Pflanze versorgt bleibt. | M | 1b | C23 |
| F-05 | Das automatische Gießen wird **mittags bei starker Sonne** gesperrt (Lichtsensor oder Sonnenstand). | K | 5 | C23 |
| F-06 | **Notbetrieb nach Zeitplan** bei Sensorausfall: eine kleine feste Menge pro Tag, nur wenn er je Zone aktiviert ist (**opt-in**). | S | 1c | C22, F54 |
| F-07 | **Manuelles Gießen** einer Portion per Taster, Home-Assistant-Knopf oder Serial-Befehl. Alle Grenzen aus N-01 gelten auch hier. | M | 1a (Serial), 1b (HA), 1c (Taster) | G64 |
| F-08 | Ein **Spülmodus** (Taster lang drücken) lässt die Pumpe nach dem Nachfüllen zum Entlüften laufen, höchstens so lange wie die Laufzeitgrenze. | S | 1c | E50 |
| F-09 | Ein **Urlaubsmodus** gießt sparsamer, prüft die Tankreichweite für die angegebene Dauer und meldet häufiger. | S | 2 | C30 |
| F-10 | **Einstellungen pro Zone** (Schwellwert, Hysterese, Portion, Einsickerzeit, Gießfenster, Automatik an/aus, Notbetrieb an/aus) sind in Home Assistant änderbar und werden dauerhaft gespeichert. | M | 1b | C27 |
| F-11 | Bis zu **4 Zonen** werden unabhängig geregelt, jede mit eigenem Sensor und eigener Pumpe. Pumpen laufen **nie gleichzeitig**. | M | 2 | B11, B13, E44 |
| F-12 | Jede Zone wird einer **Pflanzenart** aus der Pflanzendatenbank (YAML/JSON im Repo) zugeordnet. Das Profil belegt die Einstellungen aus F-10 vor. **Werte:** eigene, von Hand gepflegt und mit Messdaten verfeinert. Start mit den Grundprofilen „durstig/normal/sparsam“, Quelle je Eintrag dokumentiert, keine Fremddaten mit unklarer Lizenz (04.12.2026). | M | 2 | B12 |
| F-13 | Fehlt eine Art in der Datenbank, wird dafür ein **GitHub-Issue** angelegt. | K | 3 | B12 |
| F-14 | **Selbstlernende Anpassung** von Portion und Schwellwert aus dem Verlauf, nur innerhalb der Grenzen aus N-01. | K | 3+ | C28 |
| F-15 | **Düngerdosierung** über einen zweiten Tank. | K | 5+ | C29 |

### 3.2 Sensorik und Wasserhaushalt

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| F-20 | Ein **Schwimmerschalter** erkennt „Tank leer“ und sperrt alle Pumpen. | M | 1a | D31, F55 |
| F-21 | Ein **ToF/Ultraschall-Sensor** von oben misst den **Tankfüllstand stufenlos** (Liter bzw. %). | M | 1c | D35 |
| F-22 | Aus Füllstand und Verbrauch wird die **Reichweite** („reicht noch X Tage“) berechnet. | S | 1c | G67 |
| F-23 | Ein **Lecksensor** unter Gerät und Topf erkennt Wasser, sperrt alle Pumpen per Software und meldet. | M | 1c | D38 |
| F-24 | **Temperatur und Luftfeuchte** werden gemessen (z. B. SHT31). | S | 1c | D31 |
| F-25 | Ein **Durchflusssensor** prüft, ob beim Pumpen wirklich Wasser fließt. Erkennt Verstopfung und Trockenlauf. | S | 2 | D37 |
| F-26 | Der **Wasserverbrauch** jeder Zone wird erfasst (Pumpenlaufzeit × Förderrate, ab Phase 2 per Durchfluss). | M | 1a | C26 |
| F-27 | Die **Förderrate** jeder Pumpe (ml/s) wird bei der Inbetriebnahme eingemessen und gespeichert. Bis dahin gilt ein vorsichtiger Standardwert. | M | 1a | F52 |
| F-28 | Weitere Sensoren (Kamera, pH, EC, Regen) sind möglich. | K | 3+ | D39 |

### 3.3 Bedienung, Anzeige und Meldungen

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| F-30 | **Serielle Befehle** am PC als Fallback ohne Home Assistant: Status, Kalibrieren, Förderrate einmessen, Gießen, Einstellungen lesen und setzen. | M | 1a | G68 |
| F-31 | **Ein Taster** am Gerät mit **Mindest-Drückzeit** gegen versehentliches Auslösen (Kinder, N-13): **1–3 s** = eine Portion gießen, **> 3 s** = Spülmodus. Kürzeres Drücken wird ignoriert. | M | 1c | G64, B20 |
| F-32 | Die **LED-Matrix** des Uno R4 zeigt den Status: ok, gießt gerade, Tank leer, Leck, Fehler, offline. | S | 1c | G61, G63 |
| F-33 | Ein **Not-Aus-Schalter** trennt die Pumpenversorgung unabhängig von der Software. | M | 1a | F58 |
| F-34 | Ein **Dashboard in Home Assistant** (Handy-App und Browser) zeigt je Zone Feuchte, letzte Bewässerung, Wassermenge heute, Fehler und Verlauf, dazu Tankfüllstand und Reichweite. | M | 1b | G61, G62 |
| F-35 | Ein **Ereignisprotokoll** hält jede Bewässerung (Zone, Menge, Auslöser) und jeden Fehler bzw. jede Sperre mit Grund fest. | M | 1b | F60 |
| F-36 | **Push-Meldungen** über die HA-Companion-App bei: Tank fast leer (Reichweite < 2 Tage), Tank leer, Leck, Sensorfehler, Gerät > 30 min offline. Keine Meldung bei normalen Bewässerungen. | M | 1b (Tank leer, Fehler, offline), 1c (Reichweite, Leck) | G65–G67, F57 |

### 3.4 Vernetzung und Daten

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| F-40 | Das Gerät spricht **MQTT** mit versioniertem Topic `aquapilot/v1/<geräte-id>/…` (Vertrag in `docs/schnittstellen.md`). | M | 1b | ADR-0005 |
| F-41 | Home Assistant findet das Gerät per **MQTT-Discovery**, ohne Handkonfiguration. | M | 1b | – |
| F-42 | **Online/offline** wird über Last Will gemeldet. | M | 1b | F57 |
| F-43 | Die Uhrzeit kommt per **NTP**. Ohne gültige Zeit greifen zeitabhängige Funktionen nicht (siehe F-04). | M | 1b | C23 |
| F-44 | **Mehrere Geräte** sind möglich, die Geräte-ID ist eindeutig, z. B. aus der MAC-Adresse. | S | 1b (vorbereitet), 2+ | H78 |
| F-45 | **Firmware-Update über WLAN (OTA).** Bis Phase 3 per USB, Entscheidung per Board-ADR. | S | 4 | H77 |
| F-46 | **Wetterdaten** (Regenvorhersage) fließen in die Regel ein. | K | 5 | H76 |
| F-47 | **KI-Empfehlungen** aus dem Verlauf, z. B. „Zone 2 braucht mehr Wasser“. | K | 3+ | H80 |
| F-48 | **Zugriff von unterwegs** nur über VPN (WireGuard), umgesetzt im Repo `heimserver`. | S | 1b | G70, H74 |
| F-49 | **Verlauf 1 Jahr** und **nächtliches Backup**, umgesetzt im Repo `heimserver`. | S | 3 | G69, H75 |

## 4 · Nicht funktionale Anforderungen (N)

### 4.1 Sicherheit (vor allem Wasser und Strom)

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-01 | **Harte Grenzen in der Firmware**, die kein Befehl, keine Einstellung und kein Profil überschreiten kann: Pumpenlaufzeit **≤ 30 s am Stück**, **≤ 500 ml pro Zone und Tag**, Mindestpause zwischen zwei Portionen. | M | 1a | F52, F53 |
| N-02 | Die **Pumpe ist beim Einschalten aus**. Nach jedem Neustart gilt eine **Anlaufsperre von 30 min** für automatisches Gießen. | M | 1a | F56 |
| N-03 | Ein **Watchdog** setzt das Gerät bei einem Hänger zurück. Dabei geht die Pumpe sicher aus, siehe N-02. | M | 1a | – |
| N-04 | Der **Schwimmerschalter liegt in Reihe zur Pumpenversorgung** und schaltet die Pumpe auch bei einem Softwarefehler hart ab. | M | 1a | F59 |
| N-05 | **Unplausible Sensorwerte** wie Kabelbruch oder Kurzschluss sperren die Zone und lösen eine Meldung aus. Ohne Opt-in wird nicht gegossen (F-06). | M | 1a | F54 |
| N-06 | **Werte vom Server werden geprüft:** Jeder Wert aus MQTT wird auf erlaubte Bereiche begrenzt, ungültige Nachrichten werden verworfen und protokolliert. | M | 1b | ADR-0005 |
| N-07 | **Nur Kleinspannung** (5 V indoor, 12 V für Ventile und Outdoor). Die Elektronik sitzt oberhalb von Tank und Töpfen, die Kabel führen mit Tropfschleife von unten hinein. | M | alle | I82, F51 |
| N-08 | **Der Tank steht tiefer als die Töpfe.** Es gibt keinen Siphon-Effekt. | M | 1a | E43 |
| N-09 | Der **Lecksensor schaltet die Pumpenversorgung zusätzlich hart ab** (Relais/MOSFET, unabhängig von der Software, wie der Schwimmer), festgelegt am 04.12.2026. | M | 1c | F59 |
| N-10 | Jede Änderung an N-01 bis N-06, N-09 und N-11 bis N-14 braucht einen Test und einen Eintrag in `docs/sicherheit.md` (FMEA). | M | alle | – |

### 4.1a Kindersicherheit (kleine Kinder im Haushalt, festgelegt am 04.12.2026)

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-11 | Der **Tank ist kindersicher verschlossen** (Deckel verschraubt oder verriegelt) und **kippsicher** aufgestellt. Es gibt kein frei zugängliches Wasser. | M | 1a | B20 |
| N-12 | **Gerät, Taster und Not-Aus sind außer Reichweite** montiert (ab ca. 1,20 m Höhe). | M | 1a (Breadboard geschützt), 1c (Gehäuse) | B20 |
| N-13 | **Kein versehentliches Auslösen:** Der Taster braucht eine Mindest-Drückzeit (siehe F-31). | M | 1c | B20 |
| N-14 | **Kabel und Schläuche sind fixiert**, ohne Schlaufen und Zugkabel in Kinderhöhe. Es gibt **keine abziehbaren Kleinteile** (Verschluckgefahr), Steckverbinder sitzen im Gehäuse. | M | 1a | B20 |
| N-15 | Kommt eine Düngerdosierung (F-15), steht der Düngertank **abschließbar** und es werden nur ungiftige Dünger mit Warnhinweis verwendet. | M | 5+ | B20 |

### 4.2 Zuverlässigkeit

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-20 | **14 Tage autonomer Betrieb** ohne Eingriff, ohne Überlauf und ohne vertrocknete Pflanze (Gate Phase 1). | M | 1c | A5, A6 |
| N-21 | Bei **Ausfall von WLAN oder Server** regelt das Gerät mit den gespeicherten Einstellungen weiter. | M | 1b | F57 |
| N-22 | **Einstellungen und Kalibrierung** überdauern Stromausfälle (EEPROM, versioniert, mit Prüfsumme). Bei ungültigen Daten gelten sichere Standardwerte. | M | 1b | F56 |
| N-23 | **Messen alle 60 s, melden alle 300 s**, Ereignisse (Pumpe, Fehler, Sperren) sofort. | M | 1b | D36 |

### 4.3 Wasserversorgung und Wartung

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-30 | **Tank 5–10 l**, lichtdicht, mit Deckel. Nachfüllen höchstens alle 2 Wochen. | M | 1a | E42, E48, E49 |
| N-31 | **Siebschutz** am Pumpeneinlass. | M | 1a | E49 |
| N-32 | **Tropfer und Ringe sind reinigbar** (kalkhaltiges Leitungswasser). | S | 1a | E47 |
| N-33 | **5-V-Tauchpumpe je Zone**, Förderhöhe ca. 1–2 m. | M | 1a | E44, E46 |

### 4.4 Aufbau, Gestaltung und Nachbaubarkeit

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-40 | **Aufbaustufen:** Breadboard (Phase 1) → Lochraster (Phase 2) → eigene Platine (Phase 4). | S | 1–4 | I84 |
| N-41 | Sensoren und Pumpen sind **steckbar (JST-XH)**, Kabel ≤ 1,5 m. | S | 1c | I89, I90 |
| N-42 | **Vorzeigbares Gehäuse** indoor ab Phase 1, gedruckt in PETG über einen Druckdienst. **Einbaurahmen-Prinzip** (04.12.2026): Die Elektronik sitzt auf einer gedruckten Montageplatte, die ins Indoor-Gehäuse und in eine gekaufte IP65-Dose für draußen passt. Das Design zeigt sich indoor in der Frontblende. | S | 1c | I87, J97 |
| N-43 | **Nur gut verfügbare Bauteile mit Datenblatt.** Teile werden gekauft (Pumpen, Sensoren, Tank), gedruckt werden nur Halter, Tropfer und Gehäuse. | M | alle | J97, J98 |
| N-44 | **Nachbaubar:** Bauanleitung, Verdrahtung, Schaltplan, Teileliste, FreeCAD-Dateien mit STEP/STL und ein Bauprotokoll mit Fotos liegen im Repo. | M | alle | A7, J99 |
| N-45 | **Stromversorgung indoor** über ein Steckernetzteil 12 V/2 A: 12 V an VIN des Uno R4 (zulässig 6–24 V), Step-down auf 5 V für die Pumpen. Geändert am 10.12.2026, vorher 5 V/3 A (5 V an VIN reicht nicht). | M | 1a | I81 |

### 4.5 Software-Qualität und Sicherheit im Netz

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-50 | Die **Kernlogik** (Regelung, Safety, Kalibrierung, Settings, MQTT-Codec) ist **ohne Hardware testbar** und läuft in der CI. | M | 0 | ADR-0003 |
| N-51 | **Keine offenen Ports ins Internet.** MQTT nur mit Benutzer und ACL. Keine Secrets im Repo. | M | 1b | G70 |
| N-52 | **Boardwechsel** (z. B. ESP32 für OTA und Deep Sleep) ist möglich, ohne die Kernlogik zu ändern. | S | 4–5 | J93 |

### 4.6 Outdoor (Phase 5)

| ID | Anforderung | Prio | Phase | Quelle |
| --- | --- | --- | --- | --- |
| N-60 | **Einsatzorte:** Balkon/Terrasse und Garten/Hochbeet, Saison **April–Oktober**. | M | 5 | J91, J92 |
| N-61 | **Kaufgehäuse IP65**, UV-feste Schläuche, **fertiges Tropfsystem** für Flächen. | M | 5 | J97 |
| N-62 | **Wasserleitung draußen erlaubt**, mit eigenem Sicherheitskonzept: Magnetventil stromlos geschlossen, Durchflussüberwachung, Mengenbegrenzung pro Tag. | M | 5 | J91a |
| N-63 | **Stromversorgung draußen je nach Ort** (04.12.2026): Balkon/Terrasse über ein 12-V-Netzteil an der Außensteckdose, Garten ohne Strom über Solar und Akku. Das ist ein Argument für einen Boardwechsel mit Deep Sleep (N-52). | S | 5 | I82 |

## 5 · Abnahmekriterien je Phase (Vorschlag für die Gates)

| Phase | Gate |
| --- | --- |
| 1a | Pflanze wird über eine Woche auf dem Breadboard korrekt nach Feuchte gegossen. Alle Tests aus N-01 bis N-05 sind auf dem Gerät nachgewiesen (Not-Aus, Schwimmer, Laufzeit, Tagesbudget, Anlaufsperre). |
| 1b | Werte und Ereignisprotokoll in HA, Schwellwert aus HA geändert und wirksam. Bei getrenntem WLAN wird lokal weiter gegossen. Push bei „Tank leer“ und „offline“. |
| 1c | **14 Tage autonom** (N-20) mit Füllstand, Leck, Temperatur/Luftfeuchte, LED-Matrix, Taster und Gehäuse. Vorzeigbare Doku. |
| 2 | 4 Zonen mit Profil aus der Pflanzendatenbank, Durchfluss, Urlaubsmodus. |
| 5 | Eine Saison draußen ohne Schaden. |

## 6 · Entscheidungen und offene Punkte

**Entschieden am 04.12.2026:**

- [x] Kinder: **kleine Kinder im Haushalt** → Kindersicherheit N-11 bis N-15, Taster mit Mindest-Drückzeit (F-31).
- [x] Phase 1 wird in **1a Regelkreis, 1b Heimserver und 1c Ausbau** geteilt. Version 0.1.0 kommt erst nach 1c (14-Tage-Test), davor gibt es Vorabversionen.
- [x] Standard-Gießwerte ohne Profil: **50 ml, 30 min, 10 %** (F-03).
- [x] Lecksensor schaltet **zusätzlich hart ab, ab 1c** (N-09).
- [x] Pflanzendatenbank: **eigene Werte und Messdaten**, Grundprofile als Start (F-12).
- [x] Gehäuse: **Einbaurahmen** für indoor (gedruckt) und outdoor (IP65-Dose) (N-42).
- [x] Strom draußen: **je nach Ort**, Netzteil am Balkon, Solar im Garten (N-63).

**Noch offen:**

- [ ] OTA auf dem Uno R4 technisch prüfen (Bibliothek, Speicher, Rückfallweg), sonst Board-ADR (F-45). Das ist eine Rechercheaufgabe für Phase 0.5, keine Entscheidung.
- [ ] Issue-Automatik für unbekannte Pflanzenarten: wer legt das Issue an und mit welchem Token (F-13, Phase 3).
