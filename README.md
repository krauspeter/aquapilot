# AquaPilot 🌱💧

Automatische Pflanzenbewässerung mit einem **Arduino Uno R4 WiFi**: Das Gerät misst die Bodenfeuchte, gießt nach einstellbaren Regeln und meldet sich per **MQTT** bei **Home Assistant** auf dem Heimserver. Zuerst für Zimmerpflanzen, später für draußen (Solar, IP65, Ventile).

Ein Portfolio-Projekt über den ganzen Weg eines Geräts: Firmware, Elektronik, Konstruktion und Betrieb.

> **Status:** Phase 0 · Setup: Firmware-Gerüst mit 41 Tests, Doku und Design-Entwürfe stehen. Nächste Schritte: Design über alle Phasen (Phase 0.5), danach MVP Indoor mit Heimserver-Anbindung (Phase 1, v0.1). → [Roadmap](docs/roadmap.md)

## So funktioniert es

```mermaid
flowchart LR
  S[Feuchtesensor] --> A[Uno R4 WiFi<br/>Regel + Safety]
  L[Schwimmerschalter<br/>Tank] --> A
  A --> P[Pumpe 5 V<br/>über MOSFET]
  A <-- MQTT --> M[(Mosquitto)]
  M <--> H[Home Assistant<br/>Dashboard + Regeln]
```

- **Das Gerät regelt selbst:** Unter dem Schwellwert gießt es eine Portion (in ml) und lässt das Wasser einsickern. Dann misst es erneut.
- **Home Assistant stellt ein:** Schwellwert, Portion, Tagesbudget, Gießsperre, Automatik an/aus und ein Knopf „Jetzt gießen“.
- **Sicherheit bleibt auf dem Gerät:** maximale Laufzeit, Mindestpause, Tagesbudget, Trockenlaufschutz, Watchdog. Fällt das WLAN aus, läuft alles weiter.

## Repo

| Ordner | Inhalt |
| --- | --- |
| [`firmware/`](firmware/) | PlatformIO-Projekt, Kernlogik nativ getestet |
| [`infra/`](infra/) | Home-Assistant-Paket (Meldungen, Dashboard); Mosquitto und HA laufen aus dem Repo `heimserver` |
| [`hardware/`](hardware/) | Verdrahtung, Schaltplan (KiCad, ab Phase 4) |
| [`mechanik/`](mechanik/) | FreeCAD-Konstruktion, STEP/STL |
| [`docs/`](docs/) | Roadmap, Architektur, MQTT-Vertrag, Sicherheit, Design, ADRs |

## Loslegen

- Bauteile: [Einkaufsliste](docs/hardware/einkaufsliste.md) · Verdrahtung: [hardware/verdrahtung.md](hardware/verdrahtung.md)
- Firmware bauen, testen, flashen: [TESTEN.md](TESTEN.md)
- Home Assistant anbinden: [infra/README.md](infra/README.md) · MQTT-Vertrag: [docs/schnittstellen.md](docs/schnittstellen.md)

## Lizenz

Software unter [MIT](LICENSE). Hardware (`hardware/`) und Konstruktion (`mechanik/`) unter [CERN-OHL-P-2.0](hardware/LICENSE).
