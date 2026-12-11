# Nebenquests: je drei Designvorschläge

Stand: 10.12.2026. Grundlage sind die Nebenquests im [Bestellplan](../hardware/bestellplan.md#nebenquests-die-ersten-projekte) und die Teile, die am 09.12.2026 bestellt wurden.

Für jede Nebenquest gibt es drei Varianten (A, B, C) und eine Empfehlung. Peter entscheidet, welche Variante gebaut wird. Die Entscheidung tragen wir hier mit Datum ein.

**Was schon da ist oder kommt:**

- **Filament:** PLA Basic (Starter Pack 4 × 1 kg, dazu Indigo und Pink), PLA Pure Milchrosa, PLA Matte Nardo-Grau, PETG Matte Weiß und Schwarz.
- **Noch nicht bestellt:** ASA und TPU.
- **Kleinteile:** Gewindeeinsätze M3 × 5,7 und 100 Magnete 6 × 2 mm. Die Magnete passen zum Gridfinity-Standard.
- **Noch nicht bestellt:** M3-Schrauben.
- **Elektronik:** 3 × XIAO ESP32-C3, SEN55 (das Kabel kommt erst nach dem 28.12.), 2 × Reed-Sensor mit Magnet, LiPo 900 mAh, SHT31 wetterfest.

Druckzeiten und Materialmengen sind grobe Schätzungen. Genaue Werte liefert erst der Slicer.

---

## NQ-0 Werkbank BROR einrichten

**Ziel:** Der Drucker steht ruhig, das Werkzeug hängt griffbereit, Filament und Ersatzteile haben feste Plätze.

### Variante A: „Erst stabil, dann ordentlich“ (nur das Nötigste)

- **Füße:** Kappen aus PETG für die vier BROR-Füße, mit einer Gewindehülse zur Höhenverstellung. Sie gleichen einen unebenen Boden aus und schützen ihn.
- **Druckerplatz:** Betonplatte 40 × 40 × 4 cm unter dem Drucker, darunter vier gedruckte Ecken als Rutschschutz.
- **SKÅDIS:** nur 5–6 Halter aus Vorlagen, für Spachtel, Seitenschneider, Messschieber, Isopropanol-Flasche und Entgrater.
- **Aufwand:** ca. 1 Abend Druck, etwa 300 g Filament.
- **Pro:** Du hast schnell einen Nutzen, druckst wenig Neues und lernst, Vorlagen zu drucken.
- **Contra:** Danach musst du nachrüsten. Ersatzteile wie Hotends und Cutter haben noch keinen Platz.

### Variante B: „Werkzeugwand“ (SKÅDIS als Mittelpunkt)

- Alles aus A.
- **Halter auf der SKÅDIS** für alles Werkzeug:
  - Hotend-Kassette für 2–3 Hotends mit Beschriftung (0,4 gehärtet, 0,2 Edelstahl).
  - Spulenhalter für eine angebrochene Spule.
  - Halter für den Messschieber in seiner Box.
  - Ablage für Druckplatten.
- **Kabelführung** an der Rückseite der BROR für Netzkabel und LAN.
- **Aufwand:** 2–3 Abende, etwa 600 g. Die Halter druckst du in PLA, nur belastete Haken in PETG.
- **Pro:** Werkzeug und Ersatzteile sind auf einen Blick sichtbar. Du kannst alles nach und nach erweitern.
- **Contra:** Die SKÅDIS-Platte (76 × 56 cm) füllt sich schnell. Schwere Teile gehören nicht daran.

### Variante C: „Station mit Unterbau“ (Lagerung integriert)

- Alles aus B.
- **Unter der Arbeitsplatte:** Auszug oder Schublade aus Drucken, die auf die BROR-Querstreben geklemmt wird. Darin kommen ein Gridfinity-Raster (verbindet sich mit NQ-1) und Ersatzteile.
- **Untere Ablage:** Führungen für die SAMLA-Boxen, damit sie nicht verrutschen. Eine Box nimmt die Filament-Aufbewahrung mit Silicagel auf.
- **Aufwand:** 4–6 Abende, etwa 1–1,5 kg, teils mit eigenem Entwurf in FreeCAD.
- **Pro:** Alles ist an einem Ort. Es ist eine gute erste eigene Konstruktion.
- **Contra:** Das meiste Material und die meiste Arbeit. Vorher musst du die BROR genau ausmessen.

**Empfehlung:** **A in Woche 1, später auf B erweitern.** So steht der Drucker sofort stabil. Die Werkzeugwand wächst dann mit dem, was du wirklich täglich benutzt. C lohnt erst, wenn NQ-1 läuft.

---

## NQ-1 Gridfinity-Sortiersystem

**Ziel:** Kleinteile (Schrauben, Einsätze, Elektronik) sind sortiert und beschriftet. Nebenbei lernst du Slicer und Mehrfarbdruck.

Gridfinity ist ein offenes Rastersystem: 42 × 42 mm pro Feld, Höhe in Schritten von 7 mm. Behälter rasten auf einer Grundplatte ein und lassen sich frei umstecken.

### Variante A: „Klassisch mit Magneten“

- **Grundplatten** mit Magnettaschen für 6 × 2 mm (deine 100 Magnete reichen für etwa 25 Felder mit 4 Magneten).
- **Behälter** in drei Größen (1 × 1, 1 × 2, 2 × 2), jeder mit Etikettenleiste. Die Schrift ist zweifarbig gedruckt: Grundkörper Nardo-Grau, Schrift Weiß.
- Platz in einer Schublade oder auf der BROR.
- **Aufwand:** Grundplatte ca. 2–3 h pro 4 × 4 Felder, Behälter 20–60 min pro Stück.
- **Pro:** Die Behälter halten fest, auch wenn man sie trägt. Es gibt viele fertige Vorlagen. Mehrfarbdruck übst du gleich mit.
- **Contra:** Magnete einkleben braucht Zeit. Die Grundplatten brauchen viel Material.

### Variante B: „Leicht und schnell“ (ohne Magnete)

- **Leichte Grundplatten** (nur ein Rahmengitter, kein voller Boden) ohne Magnete.
- **Behälter** mit dünnen Wänden und einem Fach für ein eingestecktes Papier-Etikett statt gedruckter Schrift.
- **Aufwand:** etwa halb so viel Material und Zeit wie bei A.
- **Pro:** Du kommst schnell zu einem großen Raster. Es ist gut, um die Aufteilung auszuprobieren.
- **Contra:** Die Behälter verrutschen leichter. Die Beschriftung sieht weniger sauber aus. Mehrfarbdruck übst du nicht.

### Variante C: „Passend zu den SAMLA-Boxen“ (eigenes Raster)

- **Einsätze für die SAMLA-Boxen** (22 l und 11 l), so groß wie der Boxboden. Darauf Gridfinity-Felder, damit die Behälter transportabel bleiben.
- In jede Box kommt ein Thema: „Schrauben und Einsätze“, „Elektronik“, „Druckerzubehör“. Ein Etikett mit Thema ist außen an der Box.
- **Aufwand:** Den Einsatz entwirfst du selbst (Maße der SAMLA nehmen). Dazu kommen die Behälter wie bei A oder B.
- **Pro:** Ganze Sortimente lassen sich mitnehmen. Es nutzt die SAMLA-Boxen, die du ohnehin kaufst.
- **Contra:** Die SAMLA-Boxen verjüngen sich nach unten. Darum geht viel Platz am Rand verloren.

**Empfehlung:** **A** für die Werkstatt-Schublade, mit Behältern für Gewindeeinsätze, M3-Schrauben und die AquaPilot-Elektronik. Das übt Slicer und Mehrfarbdruck. C passt später gut für die Elektronik-Kiste.

---

## NQ-2 Heimkino ordnen

**Ziel:** Kabel verschwinden, Fernbedienungen und Controller haben feste Plätze. Du lernst, Maße abzunehmen und Vorlagen anzupassen.

Annahme: Fernseher an der Wand oder auf einem Lowboard, dazu Konsole, Soundbar und 2–3 Fernbedienungen. Genaue Maße folgen beim Ausmessen.

### Variante A: „Unsichtbar“ (alles hinter und unter den Geräten)

- **Kabelkanäle** zum Kleben oder Schrauben hinter dem Lowboard und an der Rückseite des TV.
- **Klemmhalter** für Netzteile und Mehrfachsteckdose unter dem Lowboard.
- **Kabelclips** für die Wand. Kabel zum TV laufen in einem gedruckten Kanal in Wandfarbe (PLA Weiß).
- **Aufwand:** viele kleine Teile, etwa 2 Abende.
- **Pro:** Es sieht ruhig aus. Die Lösung bleibt, auch wenn neue Geräte kommen.
- **Contra:** Man sieht wenig vom Druck. Klebeband hält auf rauen Flächen schlecht, besser schrauben.

### Variante B: „Sichtbar und ordentlich“ (Halter als Design-Element)

- **Wandhalter für Fernbedienungen**, neben dem Sofa oder am Lowboard. Fächer passen genau zu jeder Fernbedienung.
- **Controller-Ständer** für 2 Konsolen-Controller, mit Kabelführung für das Ladekabel.
- **Farbe:** PLA Matte Nardo-Grau oder Indigo als Akzent.
- **Aufwand:** 2–3 Teile, je 3–6 h. Halter, die an der Wand hängen, druckst du in PETG.
- **Pro:** Großer Nutzen im Alltag. Gute Übung, Maße abzunehmen (jede Fernbedienung ist anders).
- **Contra:** Die Kabel bleiben sichtbar, außer du kombinierst mit A.

### Variante C: „Konsolenstation“ (alles an einem Gerät)

- **Vertikaler Ständer** für die Konsole mit Belüftung, an dem Controller-Halter und eine Ablage für Fernbedienungen sitzen.
- Unten im Ständer gibt es eine Kabelführung zur Steckdose.
- **Aufwand:** ein großes Teil oder drei Teile zum Verschrauben (Gewindeeinsätze üben). Etwa 400–600 g PETG.
- **Pro:** Alles ist an einem Ort und sieht aus einem Guss aus.
- **Contra:** Eine eigene Konstruktion passt nur zu dieser Konsole. Bei einem Gerätewechsel ist sie nutzlos.

**Empfehlung:** **B** als erstes, weil man den Nutzen sofort sieht und das Abnehmen von Maßen übt. Danach die Kabelkanäle aus A ergänzen. C nur, wenn die Konsole bleibt.

---

## NQ-3 Luftsensor für den Druckerraum

**Ziel:** XIAO ESP32-C3 und SEN55 messen Feinstaub, VOC, NOx, Temperatur und Feuchte und melden die Werte über ESPHome an Home Assistant. **Muss vor dem ersten ASA-Druck laufen.**

Für alle Varianten gilt:

- Der SEN55 hat einen eigenen Lüfter. Ein- und Auslass müssen frei sein und dürfen keine Luft im Kreis saugen.
- Der XIAO erwärmt sich. Er sitzt deshalb getrennt vom Sensor oder unter ihm, sonst sind Temperatur und Feuchte verfälscht.
- Material PETG, verschraubt mit Gewindeeinsätzen M3 × 5,7.

### Variante A: „Kompakte Box“ (an der Wand neben dem Drucker)

- **Ein Gehäuse** mit zwei Kammern und einer Trennwand: oben der SEN55 mit Lüftungsschlitzen vorn und hinten, unten der XIAO mit USB-C-Buchse nach unten.
- **Deckel** von vorn, 4 Schrauben in Gewindeeinsätzen.
- **Befestigung:** Halter für die SKÅDIS (passt zu NQ-0) oder 2 Schraublöcher.
- **Größe:** etwa 70 × 60 × 45 mm.
- **Pro:** Einfach zu entwerfen. Eine gute erste eigene FreeCAD-Konstruktion.
- **Contra:** Der XIAO sitzt nah am Sensor, die Temperatur liegt vermutlich 1–2 °C zu hoch. Das lässt sich in ESPHome mit einem Offset korrigieren.

### Variante B: „Turm mit Abstand“ (Sensor oben, Elektronik unten)

- **Senkrechter Turm:** unten ein Sockel mit dem XIAO, oben ein offener Kopf mit dem SEN55. Dazwischen etwa 40 mm Abstand mit Kabelkanal.
- **Lüftungsgitter** rundum am Kopf. Die Luft wird nicht vom Gehäuse umgelenkt.
- **Standfuß** oder Halter auf der BROR in Kopfhöhe des Druckers.
- **Pro:** Die Temperatur stimmt am besten, und die Luftmessung ist frei. Sieht technisch schön aus.
- **Contra:** Höher und standfester zu konstruieren. Mehr Druckzeit, etwa 4–6 h.

### Variante C: „Am Drucker“ (Messung direkt an der Abluft)

- **Flaches Gehäuse** mit Magneten (6 × 2 mm), das an der Seite des X2D hängt, nahe der Abluft.
- **Anzeige-LED** im Gehäuse, Farbe abhängig vom Feinstaubwert (per ESPHome).
- **Pro:** Zeigt direkt, was der Drucker ausstößt. Man sieht den Zustand ohne Handy.
- **Contra:** Misst die Abluft, nicht die Raumluft. Für die Frage „reicht Lüften?“ ist das zu streng. Die Wärme vom Drucker verfälscht Temperatur und Feuchte.

**Empfehlung:** **B**, weil es am zuverlässigsten misst und der eigentliche Zweck (Raumluft beim ASA-Druck) im Vordergrund steht. Wenn es schnell gehen soll: A mit Offset in ESPHome.

---

## NQ-4 Briefkastensensor

**Ziel:** Ein Reed-Sensor an der Klappe weckt den XIAO, der eine Meldung an Home Assistant schickt und dann wieder schläft. Versorgung über den LiPo 900 mAh.

Für alle Varianten gilt:

- Der ESP32-C3 kann nur über die Pins GPIO0–GPIO5 aus dem Deep Sleep geweckt werden. Der Reed-Sensor muss an einen dieser Pins.
- Ein Briefkasten aus Metall schirmt WLAN stark ab. Vor dem Bau mit dem Handy am Briefkasten den Empfang prüfen.
- Material zuerst PETG, die Dichtung später TPU.

### Variante A: „Alles im Briefkasten“

- **Ein Gehäuse** innen an der Rückwand oder unter dem Deckel: XIAO, LiPo und Reed-Sensor zusammen.
- Der Magnet sitzt in einem gedruckten Halter an der Klappe.
- **Laden:** Gehäuse abnehmen, über USB-C laden.
- **Pro:** Einfachste Montage. Keine Kabel nach außen.
- **Contra:** Funk aus dem Metallkasten heraus ist am schwächsten. Den Akku musst du zum Laden ausbauen.

### Variante B: „Sensor innen, Elektronik außen“

- **Reed und Magnet** innen an der Klappe. Ein dünnes Kabel führt durch eine vorhandene Öffnung oder einen Spalt nach außen.
- **Gehäuse für XIAO und LiPo** außen unter dem Briefkasten, mit TPU-Dichtung und Ablauf für Kondenswasser.
- **Pro:** Besserer Funk. Das Gehäuse lässt sich leichter erreichen.
- **Contra:** Das Gehäuse sitzt draußen. Ohne TPU-Dichtung (später) nur unter einem Dachvorsprung sinnvoll. Ein Kabel nach außen kann Wasser ziehen.

### Variante C: „Klappenmodul mit Ladebuchse“

- **Flaches Modul**, das direkt an der Klappe sitzt. Der Magnet hängt fest am Rahmen, das Modul bewegt sich mit der Klappe.
- **USB-C-Buchse** mit Gummikappe (TPU) nach unten. Laden ohne Ausbau.
- **Status-LED**, die beim Öffnen kurz blinkt (Test ohne Handy).
- **Pro:** Bequemstes Laden und schöner Abschluss für das Projekt.
- **Contra:** Die schwierigste Konstruktion. Das Modul bewegt sich, das Kabel zum Akku muss das aushalten.

**Empfehlung:** **A als erster Aufbau zum Testen** (Funk, Akkulaufzeit, Fehlalarme). Wenn der Funk nicht reicht, auf **B** wechseln. C lohnt sich, wenn A ein paar Wochen zuverlässig läuft.

---

## NQ-5 Wetterstation mit Strahlungsschutz

**Ziel:** Der SHT31 misst draußen Temperatur und Feuchte, ohne dass Sonne oder Regen die Werte verfälschen. Der XIAO sendet über ESPHome.

Für alle Varianten gilt:

- Material **ASA** (UV-fest). ASA erst drucken, wenn NQ-3 läuft und die Regeln für ASA im Haus stehen (Lüften, Kammer geschlossen).
- Farbe außen hell, damit wenig Sonnenwärme aufgenommen wird. Das bestellte ASA ist Schwarz. Für den Strahlungsschutz besser **ASA Weiß** nachbestellen.
- Montage mindestens etwa 1,5 m über dem Boden, nicht direkt an einer sonnigen Hauswand.

### Variante A: „Lamellenstapel“ (klassischer Strahlungsschutz)

- **6–8 gleiche Lamellen**, schräg nach außen, aufgefädelt auf 3 Gewindestangen M4 mit Abstandshülsen. Oben ein geschlossener Deckel.
- Der SHT31 hängt in der Mitte. Der XIAO sitzt in einer kleinen Box oben unter dem Deckel.
- **Pro:** Bewährtes Prinzip. Jede Lamelle ist ein kurzer Druck, Fehldrucke kosten wenig. Die Höhe lässt sich anpassen.
- **Contra:** Viele Teile und Montage. Die Gewindestangen müssen aus Edelstahl sein (sind eingeplant).

### Variante B: „Ein Stück“ (Zylinder mit Schlitzen)

- **Ein Zylinder** mit schrägen Lüftungsschlitzen rundum, als Ganzes gedruckt. Oben ein Dach mit Überstand.
- Unten ein offener Boden mit Gitter, damit Luft durchströmen kann.
- **Pro:** Keine Montage. Sieht aus einem Guss aus.
- **Contra:** Langer Druck mit Risiko: ASA neigt bei großen Teilen zu Verzug. Schlitze ohne Stützen zu drucken braucht einen gut gewählten Winkel.

### Variante C: „Getrennt mit Kabel“ (Sensor draußen, Elektronik drinnen)

- **Kleiner Lamellenschutz** nur für den SHT31, außen am Fensterrahmen oder Balkon.
- **XIAO drinnen** in einem PETG-Gehäuse, mit Netzteil statt Akku. Das Sensorkabel führt durch eine Fensterdichtung.
- **Pro:** Die Elektronik bleibt trocken, die Stromversorgung ist dauerhaft, und es braucht wenig ASA.
- **Contra:** Das Kabel durch das Fenster ist ein Kompromiss. Der Abstand zur Hauswand ist klein, die Werte sind etwas wärmer.

**Empfehlung:** **A**, weil es das zuverlässigste Prinzip ist und sich in kleinen Schritten drucken lässt. Das passt gut als erstes ASA-Projekt. Wenn die Stromversorgung draußen fehlt, die Elektronik wie bei C nach drinnen legen.

---

## Übersicht der Empfehlungen

| Nr. | Empfehlung | Material | Neue Teile nötig |
| --- | --- | --- | --- |
| NQ-0 | A, später B | PETG (Füße), PLA | – |
| NQ-1 | A | PLA, zwei Farben | – |
| NQ-2 | B, dann Kanäle aus A | PLA, PETG für Wandhalter | Dübel, Schrauben (Baumarkt) |
| NQ-3 | B (oder A mit Offset) | PETG | M3-Schrauben, SEN5x-Kabel (ab 28.12.) |
| NQ-4 | A, bei schwachem Funk B | PETG, später TPU | – |
| NQ-5 | A | ASA | **ASA Weiß** statt Schwarz, Gewindestange M4 |

## Entscheidungen

| Datum | Nebenquest | Gewählte Variante | Bemerkung |
| --- | --- | --- | --- |
| 10.12.2026 | NQ-0 Werkbank | **A ohne Betonplatte, später B** | Füße höhenverstellbar (PETG-Kappe mit Gewindehülse). Betonplatte zurückgestellt: erst die Schwingungen ohne Platte beobachten, bei Bedarf nachrüsten. SKÅDIS-Halter zuerst für Handwerkzeug (Spachtel, Seitenschneider, Entgrater, Messschieber), Hotend-Kassette (0,4 gehärtet, 0,2 Edelstahl), Flaschen und Kleber (Isopropanol 1 l, Glue Stick, Flüssigkleber) und die zweite PEI-Platte. Die Hotend-Kassette und die Plattenablage kommen damit aus B schon vor. |
| 10.12.2026 | NQ-1 Gridfinity | **A klassisch, aber in SAMLA-Boxen (Mischung mit C)** | Grundplatten mit Magneten 6 × 2 mm, Behälter mit zweifarbiger Beschriftung: Körper PLA Matte Nardo-Grau, Schrift PLA Basic Weiß. Die Grundplatte wird auf den Boden der SAMLA-Box zugeschnitten. Vorher den Boden innen ausmessen, weil die Box sich nach unten verjüngt; der Rand wird als Füllstück mitgedruckt. Zuerst einsortiert: Schrauben und Gewindeeinsätze, Druckerzubehör (Cutter, PTFE, Schmierfett), Magnete und Kleinteile. Elektronik folgt später. |
| 10.12.2026 | NQ-2 Heimkino | **B, danach Kabelkanäle aus A** | TV steht auf einem Lowboard. Feste Plätze zuerst für Fernbedienungen (Ablage mit passenden Fächern) und Controller (Ständer). Befestigung nur durch Klemmen oder Hinstellen, nicht bohren und nicht kleben. Deshalb reicht PLA, PETG ist nur für Klemmen nötig, die federn müssen. Die Kabelkanäle aus A werden später ans Lowboard geklemmt, nicht geschraubt. Dübel und Holzschrauben aus dem Baumarkt entfallen für NQ-2. Vorher messen: jede Fernbedienung (Länge × Breite × Dicke), die Controller und die Plattenstärke des Lowboards für die Klemmen. |
| 10.12.2026 | NQ-3 Luftsensor | **B Turm** | Steht auf der BROR neben dem Drucker in Kopfhöhe. SEN55 oben frei im Kopf mit Lüftungsgitter, XIAO unten im Sockel, ca. 40 mm Abstand mit Kabelkanal. Keine Anzeige am Gerät, Werte und Warnungen nur über Home Assistant. Gehäuse PETG Matte Weiß, verschraubt mit Gewindeeinsätzen M3 × 5,7. Fehlt noch: M3-Schrauben und das SEN5x-Kabel (bestellbar ab 28.12.2026). Erst konstruieren, wenn das Kabel da ist, weil Stecker und Kabellänge den Kabelkanal bestimmen. |
| 10.12.2026 | NQ-4 Briefkasten | **A zum Testen** | Briefkasten aus Metall, hängt offen draußen. Alles in einem Gehäuse im Briefkasten, das schützt die Elektronik vor Regen. **Zuerst den Funk testen:** Handy oder XIAO in den geschlossenen Briefkasten legen und WLAN-Signal prüfen. Reicht es nicht, auf B wechseln (Antenne bzw. Gehäuse außen) oder einen Repeater näher an den Briefkasten stellen. Meldungen: „Post da“ (Reed an der Einwurfklappe), „Geleert“ (zweiter Reed an der Entnahmetür, damit ist der Reserve-Reed verbaut) und „Akku schwach“. Beide Reeds an Pins, die aus dem Deep Sleep wecken (GPIO0–5). Für „Akku schwach“ braucht der XIAO einen Spannungsteiler aus 2 Widerständen (z. B. 2 × 220 kΩ) an einem ADC-Pin, weil er die Akkuspannung nicht selbst misst; die Widerstände fehlen noch. Winter: LiPo nicht unter 0 °C laden, im Winter drinnen laden. |
| 10.12.2026 | NQ-5 Wetterstation | **A Lamellenstapel** | Im Garten an einem Pfahl, ca. 1,5–2 m hoch. 6–8 Lamellen auf 3 Gewindestangen M4 (Edelstahl), XIAO in einer Box unter dem Deckel. Halter für den Pfahl mitkonstruieren (Pfahldurchmesser messen). Strom über USB (5 V): Das Netzteil bleibt im Haus oder in einer vorhandenen Außensteckdose, zur Station läuft nur ein USB- bzw. Kleinspannungskabel, für draußen geeignet und gegen Zug gesichert. Material **ASA Weiß** statt Schwarz (nachkaufen, Bambu Store). |
