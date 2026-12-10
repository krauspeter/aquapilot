# Bestand

Abgleich der vorhandenen Teile mit der [Einkaufsliste](einkaufsliste.md). Wird per `/hardware` anhand von Fotos gepflegt.

**Erster Abgleich: 06.12.2026.** Die Fotos sind nicht im Repo, nur im Chat. Abgeglichen wurden vier Fotos:

- Arduino Starter Kit R4 (K000007_R4): Verpackung von außen
- Arduino Sensor Kit Base (Seeed Grove)
- Arduino Uno R3
- Inhaltsliste des Funduino-Sets „MEGA 8“

Den Inhalt der Arduino-Kits nennt das Datenblatt des Herstellers. Was dort nicht eindeutig ist, ist mit **prüfen** markiert.

## Phase 1a – Regelkreis

| # Einkaufsliste | Teil (wie vorhanden) | Menge | Passt? | Bemerkung | Foto |
| --- | --- | --- | --- | --- | --- |
| 1 | Arduino Uno R4 WiFi (ABX00087) aus dem Starter Kit R4, mit USB-C-Kabel | 1 | **vorhanden** | Von Peter am 06.12.2026 bestätigt: Es ist der Uno R4 WiFi. | Starter Kit R4 |
| 2 | Feuchtesensor aus dem Funduino-Set | 1 | **nicht geeignet** | **Resistiver** Sensor (zwei Leiterbahnen). Er korrodiert im Dauerbetrieb, deshalb nicht verwenden. Kapazitiver v2.0 fehlt. | Funduino-Liste |
| 3 | – | – | **fehlt** | Pumpe | – |
| 4 | – | – | **fehlt** | Silikonschlauch | – |
| 5 | MOSFET aus dem Starter Kit R4 | 1 | **nur Notlösung** | Typ laut Datenblatt nicht genannt, im klassischen Starter Kit ist es ein IRF520. Der ist **kein Logic-Level-Typ**: Bei 5 V am Gate schaltet er nicht voll durch, wird warm, und an der Pumpe fehlt Spannung. **Prüfen:** Aufdruck fotografieren. AO3400- oder IRLZ44N-Modul kaufen. | Starter Kit R4 |
| 5 | Transistor TO-220 aus dem Funduino-Set | 1 | **prüfen** | Typ unbekannt. Aufdruck fotografieren. Ein Bipolartransistor oder Darlington passt nicht zur Verdrahtung (Gate-Widerstände). | Funduino-Liste |
| 6 | Diode 1N4001 (Funduino) und 3 Dioden aus dem Starter Kit (vermutlich 1N4007) | 1 + 3 | **ersetzt** | Taugen als Freilaufdiode für eine kleine 5-V-Pumpe. Die 1N5819 ist schneller und hat weniger Spannungsabfall, ist für 1a aber nicht nötig. Kathode (Ring) an +. | beide |
| 7 | – | – | **fehlt** | Schwimmerschalter, Öffner bei leerem Tank | – |
| 8 | Relaismodul 1 Kanal (Funduino „Relaiskarte“) | 1 | **vorhanden**, 1 von 2 | Reicht für 1a, falls der Schwimmer den Anlaufstrom nicht verträgt. Das zweite kommt ab 1c (Leck-Relais). **Prüfen:** Spule 5 V, Schaltleistung ≥ 2 A. | Funduino-Liste |
| 9 | – | – | **fehlt** | Not-Aus-Schalter, rastend, Öffner | – |
| 10 | – | – | **fehlt** | Netzteil 12 V / 2 A, DC-Buchse, Sicherung 1 A träge mit Halter, Step-down 12 V → 5 V (#17, Entscheidung 10.12.2026). Die 9-V-Batterieclips sind dafür nicht geeignet. | – |
| 11 | Widerstände 100, 200, 330 Ω, 1 kΩ, 10 kΩ, je 20 (Funduino), dazu das Sortiment im Starter Kit | Satz | **teilweise** | Ersatz siehe unten: 200 Ω statt 220 Ω, Teiler 1 kΩ/10 kΩ statt 2,2 kΩ/22 kΩ, 10 kΩ statt 100 kΩ am Gate. **Elko 470 µF/16 V fehlt.** | Funduino-Liste |
| 12–15 | – | – | **fehlt** | Tank, Rückschlagventil, Siebschutz, Auffangschale | – |
| 16 | Breadboard und Kabel (Funduino: 65 Stecker-Stecker, 10 weitere; Starter Kit: Breadboard mit Kabeln) | 2 Sätze | **vorhanden** | **Wago 221 fehlen** (für Netzteil und Pumpenschiene, nicht übers Breadboard führen) | beide |

## Phase 1c – Ausbau

| # Einkaufsliste | Teil (wie vorhanden) | Menge | Passt? | Bemerkung | Foto |
| --- | --- | --- | --- | --- | --- |
| 20 | Ultraschallsensor HC-SR04 (Funduino) | 1 | **nur zum Testen** | Breiter Schallkegel, im schmalen Tank Echos von den Wänden, Feuchte setzt sich auf den Wandlern ab. ToF-Sensor bleibt auf der Liste. | Funduino-Liste |
| 21 | Tropfensensor (Funduino, Regensensor-Platine) | 1 | **teilweise** | Liefert ein **analoges** Signal ohne Digitalausgang. Für D8 („HIGH = nass“) fehlt der Vergleicher. Er korrodiert unter Dauerstrom. Zum Testen okay, für 1c zwei Module mit Digitalausgang kaufen. | Funduino-Liste |
| 22 | Temperatur- und Feuchtesensor aus dem Sensor Kit (Grove) | 1 | **nicht eingeplant** | Je nach Version ein DHT11 (ungenau) oder ein DHT20. Entscheidung 06.12.2026: Der SHT31 wird wie geplant gekauft, passt direkt an Qwiic, und die Firmware bleibt beim SHT31. Den Sensor aus dem Kit nicht weiter prüfen. | Sensor Kit |
| 23 | Taster (Funduino 4 groß + 4 klein, Starter Kit 6, Grove-Taster) | viele | **nur zum Testen** | Gut fürs Breadboard. Für den Taster am Gerät (Mindest-Drückzeit, außer Reichweite von Kindern) bleibt der robuste Taster mit Kappe auf der Liste. | alle |
| 24 | – | – | **fehlt** | JST-XH-Set mit Crimpzange | – |
| 25 | – | – | **fehlt** | Gewindeeinsätze M3, steht auch im Startpaket Drucker (#36) | – |
| 26 | – | – | **entfällt** | Druck künftig auf dem eigenen X2D ([Kaufberatung](3d-drucker-kaufberatung.md)) | – |

## Vorhanden, aber für AquaPilot nicht eingeplant

| Teil | Woher | Mögliche Verwendung |
| --- | --- | --- |
| Arduino Uno R3 | eigene Packung | Zweites Board für Experimente, kein WLAN. Die Firmware zielt auf den R4 WiFi. |
| Arduino Mega 2560 R3 | Funduino | wie oben |
| OLED 0,96", Buzzer, Licht-, Schall-, Luftdruck- und Beschleunigungssensor, Poti, LED | Sensor Kit | OLED und Buzzer wären eine Anzeige bzw. ein Alarm direkt am Gerät. Nicht im Lastenheft, als Idee für später. |
| L293D H-Brücke, Optokoppler, Servo, LCD 1602, Piezo, Fototransistoren, TMP36 | Starter Kit | Die H-Brücke ist für die Pumpe ungeeignet: Bei 5 V gehen ca. 1,5–2 V an ihr verloren. |
| Schrittmotor mit Treiber, Servo, RFID, IR-Fernbedienung, PIR, LCD 1602, LEDs, RGB-LED, Fotowiderstand, Poti, Piezo | Funduino | Eigene Projekte am Haus |

## Ersatz bei den Widerständen

| Stelle | Geplant | Mit Vorhandenem | Folge |
| --- | --- | --- | --- |
| Gate-Vorwiderstand D4 | 220 Ω | 200 Ω oder 330 Ω | keine |
| Teiler Schiene (D2, D3) | 2,2 kΩ in Reihe, 22 kΩ nach GND | **1 kΩ in Reihe, 10 kΩ nach GND** | Gleiches Teilerverhältnis (≈ 4,5 V bei 5 V), Querstrom 0,45 mA statt 0,2 mA. Unkritisch. |
| Gate-Pull-down | 100 kΩ | 10 kΩ | Pumpe bleibt ohne Firmware sicher aus, ca. 0,5 mA mehr Last am Pin. Unkritisch. |

## Fehlt noch

**Phase 1a (Bestellvorschlag, ca. 90–100 €):**

| # | Teil | Menge | ca. € |
| --- | --- | --- | --- |
| 2 | Kapazitiver Feuchtesensor v2.0 (Spannungsregler-IC und 1-MΩ-Widerstand bestückt) | 3 | 8 |
| 3 | 5-V-Tauchpumpe, bürstenlos | 1 | 8 |
| 4 | Silikonschlauch, 2 m | 1 | 6 |
| 5 | Logic-Level-MOSFET-Modul (AO3400 oder IRLZ44N) | 2 | 5 |
| 7 | Schwimmerschalter, Öffner bei leerem Tank | 1 | 5 |
| 9 | Not-Aus-Schalter, rastend, Öffner | 1 | 8 |
| 10 | Netzteil 12 V / 2 A, DC-Buchse, Sicherung 1 A träge mit Halter | 1 | 12 |
| 11 | Elko 470 µF/16 V | 2 | 2 |
| 12–15 | Tank, Rückschlagventil, Siebschutz, Auffangschale | je 1 | 20 |
| 16 | Wago 221 (Sortiment) | 1 | 6 |
| 17 | Step-down-Modul 12 V → 5 V, ≥ 3 A, einstellbar | 2 | 6 |
| 18 | Schlauchschellen | Satz | 3 |

**Sensoren für Phase 1c, gleich mitbestellen (Entscheidung 06.12.2026, ca. 25 €):** Die Sensoren aus den Kits werden nicht weiter geprüft. Gekauft wird, was im Lastenheft steht.

| # | Teil | Menge | ca. € |
| --- | --- | --- | --- |
| 20 | ToF-Sensor VL53L0X (oder VL53L1X), Qwiic | 1 | 8 |
| 21 | Lecksensor-Modul mit Digitalausgang | 2 | 4 |
| 22 | SHT31-Modul, Qwiic | 1 | 10 |
| 19 | Qwiic-Kabel, falls keines beiliegt | 2 | 3 |

Für die Qwiic-Sensoren ein **Qwiic-Kabel** mitbestellen, falls keines beiliegt. Der Uno R4 WiFi hat eine Qwiic-Buchse (3,3 V).

**Später in Phase 1c:** robuster Taster (#23), JST-XH-Set (#24), Gewindeeinsätze (#25, auch im Startpaket Drucker), zweites Relais (#8).

**Noch zu prüfen, nicht dringend:**

- Relaiskarte aus dem Funduino-Set: Spulenspannung und Schaltleistung, aber nur, falls sie für den Schwimmer gebraucht wird.
- MOSFET aus dem Starter Kit und Transistor aus dem Funduino-Set: entfallen, weil die Logic-Level-Module (#5) gekauft werden.
