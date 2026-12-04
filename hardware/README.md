# hardware

| Inhalt | Ort |
| --- | --- |
| Verdrahtung Phase 1 (Breadboard) | [verdrahtung.md](verdrahtung.md) |
| Fotos vom Aufbau | `fotos/` (Dateiname `JJJJ-MM-TT_beschreibung.jpg`) |
| Schaltplan und Platine (ab Phase 4, Rev A, B, …) | `kicad/` |
| Einkaufsliste und Bestand | [docs/hardware/](../docs/hardware/einkaufsliste.md) |

**Aufbaustufen (N-40):** Breadboard (Phase 1) → Lochraster (Phase 2) → eigene Platine (Phase 4).

**Regeln:** nur Kleinspannung (5 V/12 V). Datenblätter werden verlinkt, nicht ins Repo kopiert. Eine Änderung an Pins ändert `firmware/include/pins.h` und `verdrahtung.md` im selben PR.

Lizenz: [CERN-OHL-P-2.0](LICENSE).
