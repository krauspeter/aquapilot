# Elektrik (Entwurf)

Detail Phase 1: [hardware/verdrahtung.md](../../hardware/verdrahtung.md).

## Spannungsebenen

| Phase | Versorgung | Ebenen |
| --- | --- | --- |
| 1–4 indoor | Steckernetzteil 5 V / 3 A (N-45) | 5 V Pumpen und Board, 3,3 V I²C (Qwiic) |
| 5 Balkon | 12-V-Netzteil an der Außensteckdose | 12 V Ventil/Pumpe, Step-down 5 V für das Board |
| 5 Garten | Solar + Akku (LiFePO4 12 V) | wie Balkon, plus Laderegler und Deep Sleep (Board-ADR) |

## Strombudget Phase 1 (Schätzung, in G0.5 messen)

| Verbraucher | Strom | Dauer | Bemerkung |
| --- | --- | --- | --- |
| Uno R4 WiFi mit WLAN | ca. 100–200 mA | dauernd | Spitzen beim Senden |
| Pumpe 5 V | ca. 150–300 mA, Anlauf höher | ≤ 30 s | nie zwei gleichzeitig |
| Sensoren, ToF, SHT31 | < 30 mA | dauernd | |
| Relais (ab 1c) | ca. 70 mA | nur im Fehlerfall angezogen? → klären | NC-Kontakt, damit Ruhe ohne Strom |

Netzteil 3 A hat damit genug Reserve. Offener Punkt: Leck-Relais so verdrahten, dass es **im Normalbetrieb stromlos** ist und bei Leck öffnet (NC-Kontakt, Spule zieht bei Leck an) oder umgekehrt fail-safe (Spule dauernd angezogen, fällt bei Strom-/Steuerausfall ab). Entscheidung im Review.

## Schnittstellen-Reserve

- Frei nach Phase 1c: D10–D13 (SPI), A4/A5 (I²C an den Headern), D0/D1 (Serial1).
- I²C über Qwiic (Wire1, 3,3 V) für ToF, SHT31, BH1750.
- Steckverbinder ab 1c JST-XH, je Zone ein 3-pol. (Sensor) und ein 2-pol. (Pumpe).
