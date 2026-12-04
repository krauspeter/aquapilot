# Verdrahtung – Phase 1 (Breadboard)

Pins: [`firmware/include/pins.h`](../firmware/include/pins.h). **Änderungen immer an beiden Stellen.** Nur Kleinspannung (5 V), nie 230 V am Aufbau.

## Pinbelegung

| Pin | Funktion | Richtung | Phase |
| --- | --- | --- | --- |
| A0–A3 | Feuchtesensor Zone 1–4 (AOUT) | analog ein | 1a (A0), 2 |
| D4–D7 | MOSFET-Gate Pumpe Zone 1–4, HIGH = an | aus | 1a (D4), 2 |
| D2 | `rail_armed`: Pumpenschiene nach dem Not-Aus | ein (Spannungsteiler) | 1a |
| D3 | `rail_live`: Pumpenschiene nach Schwimmer (+ Leck-Relais) | ein (Spannungsteiler) | 1a |
| D8 | Lecksensor-Modul DO, HIGH = nass | ein | 1c |
| D9 | Taster gegen GND, interner Pull-up | ein | 1c |
| Qwiic (Wire1) | VL53L0X (Füllstand), SHT31 | I²C, 3,3 V | 1c |

## Pumpenschiene

```mermaid
flowchart LR
  NT[Netzteil 5 V / 3 A] --> F[Sicherung 2 A]
  F --> NA[Not-Aus<br/>Öffner, rastend]
  NA -- rail_armed --> SW[Schwimmerschalter<br/>geschlossen = Wasser da]
  SW --> LR[Leck-Relais NC<br/>ab 1c]
  LR -- rail_live --> P1[Pumpe 1 +]
  P1 --> M1[MOSFET Drain]
  M1 --> GND[GND]
  D[1N5819 Freilauf<br/>über der Pumpe] -.- P1
  NT --> UNO[Uno R4: 5 V über VIN/USB-C]
```

- **Not-Aus, Schwimmer und Leck-Relais liegen in Reihe** in der Plusleitung der Pumpen. Sie schalten unabhängig von der Software ab (N-04, N-09).
- **Strom prüfen:** Viele Schwimmerschalter vertragen nur 0,5 A. Der Anlaufstrom der Pumpe kann höher sein. Reicht es nicht, schaltet der Schwimmer die Spule eines Relais, und das Relais schaltet die Schiene (Abgleich mit `/hardware`).
- **MOSFET Low-Side:** Logic-Level (z. B. AO3400- oder IRLZ44N-Modul), Gate über 220 Ω an D4, 100 kΩ Gate→GND, damit die Pumpe ohne Firmware aus bleibt.
- **Freilaufdiode** 1N5819 antiparallel zur Pumpe, Kathode an +. Elko 470 µF an der Schiene nahe den Pumpen.
- **GND gemeinsam:** Netzteil, MOSFET und Uno teilen sich GND.

## Abgriff der Schiene (D2, D3)

Jeder Abgriff geht über einen Spannungsteiler an den Pin: **2,2 kΩ in Reihe, 22 kΩ nach GND** (≈ 4,5 V bei 5 V Schiene). Der Pull-down sorgt für LOW, wenn die Schiene offen ist. In Phase 5 (12 V) wird der Teiler neu berechnet.

| `rail_armed` | `rail_live` | Bedeutung |
| --- | --- | --- |
| LOW | LOW | Not-Aus gedrückt |
| HIGH | LOW | Tank leer (oder ab 1c: Leck-Relais offen) |
| HIGH | HIGH | Pumpen haben Strom |
| LOW | HIGH | Verdrahtungsfehler |

## Feuchtesensor

Kapazitiver Sensor v2.0: VCC 3,3 V oder 5 V (im Aufbau festlegen und **danach kalibrieren**), GND, AOUT an A0. Kabel ≤ 1,5 m, abgeschirmt oder verdrillt. Nur bis zur Markierung in die Erde.

## Aufbau

- Elektronik **oberhalb** von Tank und Töpfen, Kabel mit Tropfschleife von unten einführen.
- Breadboard in Phase 1a abgedeckt und außer Reichweite von Kindern (N-12).
- Fotos des Aufbaus nach `hardware/fotos/`, Datum im Dateinamen.
