# AquaPilot – Use Cases

Stand: 04.12.2026 · Status: **Entwurf v0.1**, abgeleitet aus dem [Fragenkatalog](fragenkatalog.md). Die Anforderungen dazu stehen im [Lastenheft](../design/lastenheft.md).

**Akteure:**

- **Peter**: einziger Nutzer (A3)
- **Gerät**: Uno R4 WiFi mit Regelung und Safety
- **Home Assistant (HA)**: Dashboard, Einstellungen, Push, im Repo `heimserver`
- **Zeit**: Messtakt, Gießfenster
- **Umwelt**: Pflanze, Tank, Strom, WLAN

```mermaid
flowchart LR
  Peter((Peter))
  Zeit((Zeit))
  Umwelt((Umwelt:<br/>Strom, WLAN, Wasser))
  subgraph System[AquaPilot]
    UC01([UC-01 Automatisch gießen])
    UC02([UC-02 Manuell gießen])
    UC03([UC-03 Tank nachfüllen])
    UC04([UC-04 Tank fast leer/leer])
    UC05([UC-05 Sensor kalibrieren])
    UC06([UC-06 Pumpe einmessen])
    UC07([UC-07 Einstellungen ändern])
    UC08([UC-08 Zustand prüfen])
    UC09([UC-09 Sensorfehler])
    UC10([UC-10 Leck])
    UC11([UC-11 Neustart/Stromausfall])
    UC12([UC-12 WLAN/Server weg])
    UC13([UC-13 Urlaubsmodus])
    UC14([UC-14 Spülen])
    UC15([UC-15 Pflanze zuordnen])
    UC16([UC-16 Firmware aktualisieren])
    UC17([UC-17 Not-Aus/Wartung])
  end
  Zeit --> UC01
  Peter --> UC02 & UC03 & UC05 & UC06 & UC07 & UC08 & UC13 & UC14 & UC15 & UC16 & UC17
  Umwelt --> UC04 & UC09 & UC10 & UC11 & UC12
```

## Übersicht

| UC | Name | Phase | Wichtigste Anforderungen |
| --- | --- | --- | --- |
| UC-01 | Pflanze automatisch gießen | 1a | F-01, F-03, F-04, N-01 |
| UC-02 | Manuell gießen | 1a/1b/1c | F-07, N-01 |
| UC-03 | Tank nachfüllen | 1a | F-20, F-21, F-08 |
| UC-04 | Tank wird knapp oder leer | 1a/1c | F-20, F-22, F-36, N-04 |
| UC-05 | Feuchtesensor kalibrieren | 1a | F-02, F-30 |
| UC-06 | Förderrate einer Pumpe einmessen | 1a | F-26, F-27 |
| UC-07 | Einstellungen ändern | 1b | F-10, N-06, N-22 |
| UC-08 | Zustand prüfen | 1b/1c | F-32, F-34, F-35, F-48 |
| UC-09 | Sensorfehler behandeln | 1a | N-05, F-06, F-36 |
| UC-10 | Leck erkannt | 1c | F-23, F-36, N-09 |
| UC-11 | Neustart nach Stromausfall oder Watchdog | 1a | N-02, N-03, N-22 |
| UC-12 | Betrieb ohne WLAN oder Server | 1b | N-21, F-42, F-36 |
| UC-13 | Urlaubsmodus | 2 | F-09, F-22 |
| UC-14 | Spülen/Entlüften | 1c | F-08, F-31 |
| UC-15 | Pflanze einer Zone zuordnen | 2 | F-11, F-12, F-13 |
| UC-16 | Firmware aktualisieren | 1a (USB), 4 (OTA) | F-45, N-02 |
| UC-17 | Not-Aus und Wartung | 1a | F-33, N-04 |

---

## UC-01 · Pflanze automatisch gießen

- **Akteur:** Zeit (Messtakt) · **Phase:** 1a (ohne Gießfenster), ab 1b mit Gießfenster
- **Vorbedingung:** Zone ist kalibriert (UC-05), Automatik an, Tank nicht leer, keine Sperre aktiv.
- **Ablauf:**
  1. Das Gerät misst die Feuchte (alle 60 s).
  2. Die Feuchte liegt unter dem Schwellwert, und das Gießfenster ist offen (oder die Uhrzeit ist unbekannt).
  3. Das Gerät prüft die Grenzen: Tagesbudget, Mindestpause, Anlaufsperre.
  4. Die Pumpe läuft eine Portion lang (höchstens 30 s).
  5. Danach wartet das Gerät die Einsickerzeit ab, misst erneut und wiederholt Schritt 2–5, bis Schwellwert plus Hysterese erreicht sind.
  6. Jede Portion wird mit Menge und Auslöser „automatisch“ protokolliert.
- **Ausnahmen:**
  - Tagesbudget erreicht → nicht gießen, Ereignis „Budget erschöpft“. Wiederholt sich das an mehreren Tagen, gibt es einen Hinweis in HA.
  - Gießfenster zu → warten, bis es öffnet.
  - Tank leer, Leck oder Sensorfehler → UC-04, UC-10 bzw. UC-09.
- **Ergebnis:** Die Pflanze ist im Zielbereich, ohne dass eine Grenze überschritten wurde.

## UC-02 · Manuell gießen

- **Akteur:** Peter · **Phase:** Serial-Befehl in 1a, HA-Knopf in 1b, Taster 1–3 s in 1c (kürzeres Drücken wird ignoriert, Kindersicherheit)
- **Ablauf:**
  1. Peter löst eine Portion für eine Zone aus.
  2. Das Gerät prüft Tank, Leck, Tagesbudget und Laufzeitgrenze. Das Gießfenster und die Anlaufsperre gelten hier nicht, weil Peter bewusst handelt.
  3. Die Pumpe läuft, das Ereignis wird mit Auslöser „manuell“ protokolliert.
- **Ausnahmen:** Eine Grenze greift → keine oder eine gekürzte Portion, mit Rückmeldung des Grunds (Serial, HA-Ereignis, LED).

## UC-03 · Tank nachfüllen

- **Akteur:** Peter · **Phase:** 1a (Schwimmer), 1c (Füllstand)
- **Ablauf:**
  1. Peter füllt den Tank auf, in der Regel alle 2 Wochen.
  2. Der Schwimmerschalter gibt die Pumpen frei, der Füllstand steigt (ab 1c).
  3. Die Sperre „Tank leer“ wird automatisch aufgehoben, HA zeigt die neue Reichweite.
  4. Optional: Spülen/Entlüften (UC-14).
- **Ausnahme:** Läuft beim Nachfüllen Wasser daneben, schlägt der Lecksensor an (UC-10). Peter quittiert, nachdem er trockengewischt hat.

## UC-04 · Tank wird knapp oder leer

- **Akteur:** Umwelt · **Phase:** 1a (leer), 1c (Reichweite)
- **Ablauf:**
  1. Ab 1c: Die Reichweite fällt unter 2 Tage → Push „Tank fast leer, reicht noch ca. X Tage“.
  2. Der Schwimmer meldet „leer“ → alle Pumpen sind per Software gesperrt und hart getrennt (N-04).
  3. Die LED-Matrix zeigt „Tank leer“, dazu kommt ein Push.
- **Ergebnis:** Die Pumpe läuft nie trocken. Peter füllt nach (UC-03).

## UC-05 · Feuchtesensor kalibrieren

- **Akteur:** Peter · **Phase:** 1a (Serial), später auch über HA
- **Ablauf:**
  1. Peter hält den Sensor an der Luft (trocken) → Befehl `calibrate <zone> dry`.
  2. Peter steckt den Sensor bis zur Markierung in nasse Erde oder ein Wasserglas → `calibrate <zone> wet`.
  3. Das Gerät prüft die Werte (Abstand groß genug, nass < trocken) und speichert sie dauerhaft.
  4. Der Sensor wird bis zur Markierung an der festen Position im Topf gesteckt.
- **Ausnahme:** Unplausible Werte → abgelehnt mit Hinweis, die alten Werte bleiben gültig.

## UC-06 · Förderrate einer Pumpe einmessen

- **Akteur:** Peter · **Phase:** 1a (Inbetriebnahme, nach Pumpentausch)
- **Ablauf:**
  1. Peter hält den Schlauch in einen Messbecher → Befehl `pump <zone> measure` (Pumpe läuft fest 10 s).
  2. Peter gibt die gemessene Menge in ml ein. Das Gerät speichert die Förderrate in ml/s.
- **Ergebnis:** Tagesbudget, Portion und Verbrauch werden in ml gerechnet. Bis dahin gilt ein vorsichtiger Standardwert.

## UC-07 · Einstellungen ändern

- **Akteur:** Peter über HA · **Phase:** 1b
- **Ablauf:**
  1. Peter ändert in HA z. B. den Schwellwert von Zone 1.
  2. HA schickt den Wert per MQTT, das Gerät prüft und begrenzt ihn (N-06).
  3. Das Gerät speichert ihn, bestätigt den übernommenen Wert, und HA zeigt ihn an.
- **Ausnahme:** Wert außerhalb des erlaubten Bereichs → das Gerät übernimmt den begrenzten Wert und meldet ihn zurück. HA zeigt dann den tatsächlich gültigen Wert.

## UC-08 · Zustand prüfen

- **Akteur:** Peter · **Phase:** 1b (HA), 1c (LED-Matrix)
- **Ablauf:** Peter öffnet die HA-App zu Hause oder unterwegs per VPN. Er sieht je Zone Feuchte, letzte Bewässerung und Wassermenge heute, dazu Tank und Reichweite, Temperatur und Luftfeuchte, Fehler und das Ereignisprotokoll. Am Gerät zeigt die LED-Matrix den Gesamtstatus.

## UC-09 · Sensorfehler behandeln

- **Akteur:** Umwelt · **Phase:** 1a
- **Ablauf:**
  1. Der Messwert ist unplausibel, z. B. Kabel ab, Kurzschluss oder Sensor aus der Erde gezogen.
  2. Das Gerät sperrt die automatische Bewässerung der Zone und meldet den Fehler (Push, LED, Protokoll).
  3. Ist der Notbetrieb für diese Zone aktiviert (opt-in, F-06), gießt das Gerät eine kleine feste Menge pro Tag.
  4. Ist der Wert wieder plausibel, wird die Sperre automatisch aufgehoben und das protokolliert.

## UC-10 · Leck erkannt

- **Akteur:** Umwelt · **Phase:** 1c
- **Ablauf:**
  1. Der Lecksensor meldet Wasser.
  2. Die Hardware trennt die Pumpenversorgung sofort (N-09). Zusätzlich sperrt die Firmware alle Pumpen und sendet einen Push mit hoher Priorität. Die LED-Matrix zeigt „Leck“.
  3. Die Sperre bleibt, bis Peter sie quittiert (HA oder Taster), auch wenn der Sensor schon wieder trocken ist.

## UC-11 · Neustart nach Stromausfall oder Watchdog

- **Akteur:** Umwelt · **Phase:** 1a
- **Ablauf:**
  1. Das Gerät startet, die Pumpe ist aus.
  2. Einstellungen und Kalibrierung werden aus dem EEPROM geladen. Ist die Prüfsumme falsch, gelten sichere Standardwerte, und es gibt eine Meldung.
  3. 30 min Anlaufsperre für automatisches Gießen. Messen und Melden laufen sofort.
  4. Danach geht es im Normalbetrieb weiter (UC-01).
- **Ziel:** Ständige Neustarts führen nie zu einer Gießschleife.

## UC-12 · Betrieb ohne WLAN oder Server

- **Akteur:** Umwelt · **Phase:** 1b
- **Ablauf:**
  1. Die Verbindung fällt weg. Das Gerät regelt mit den gespeicherten Einstellungen weiter (UC-01) und versucht regelmäßig, sich neu zu verbinden, ohne die Regelung zu blockieren.
  2. HA erkennt nach Ablauf des Last Will „offline“. Nach 30 min kommt ein Push (sofern der Server läuft).
  3. Nach dem Wiederverbinden sendet das Gerät den aktuellen Zustand. Das Gießfenster gilt ohne gültige Uhrzeit nicht (F-04).

## UC-13 · Urlaubsmodus

- **Akteur:** Peter · **Phase:** 2
- **Ablauf:**
  1. Peter aktiviert den Urlaubsmodus mit Rückkehrdatum.
  2. Das System prüft, ob der Tank laut Reichweite bis dahin reicht. Wenn nicht, schlägt es vor, nachzufüllen oder sparsamer zu gießen.
  3. Während des Urlaubs gießt es sparsamer (Profil) und schickt einen täglichen Statusbericht.

## UC-14 · Spülen/Entlüften

- **Akteur:** Peter · **Phase:** 1c
- **Ablauf:** Peter drückt den Taster länger als 3 s und wählt die Zone. Die Pumpe läuft bis zur Laufzeitgrenze oder bis er loslässt. Die Menge zählt zum Tagesbudget, wird aber als „Spülen“ protokolliert.
- **Ausnahme:** Tank leer oder Leck → kein Spülen.

## UC-15 · Pflanze einer Zone zuordnen

- **Akteur:** Peter · **Phase:** 2
- **Ablauf:**
  1. Peter wählt für eine Zone die Pflanzenart aus der Datenbank.
  2. Das Profil belegt Schwellwert, Portion, Einsickerzeit und Tagesbudget vor, immer innerhalb von N-01. Peter kann die Werte anpassen.
- **Ausnahme:** Die Art ist nicht in der Datenbank → Peter nutzt ein allgemeines Profil („durstig/normal/sparsam“). Ab Phase 3 wird automatisch ein GitHub-Issue „Pflanzenart X ergänzen“ angelegt (F-13).

## UC-16 · Firmware aktualisieren

- **Akteur:** Peter · **Phase:** 1a (USB), 4 (OTA nach ADR)
- **Ablauf:** Peter flasht die neue Firmware über USB (`pio run -t upload`) oder lädt einen Release herunter. Nach dem Neustart gilt UC-11. Einstellungen und Kalibrierung bleiben erhalten. Bei einem neuen Datenformat werden sie migriert oder auf Standardwerte gesetzt, mit Meldung.

## UC-17 · Not-Aus und Wartung

- **Akteur:** Peter · **Phase:** 1a
- **Ablauf:** Peter schaltet vor Umtopfen, Schlauchwechsel oder Reinigung den Not-Aus-Schalter. Die Pumpen sind hart stromlos, das Gerät misst und meldet weiter. Optional pausiert er die Automatik in HA.
