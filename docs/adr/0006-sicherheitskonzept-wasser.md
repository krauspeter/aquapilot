# ADR-0006: Sicherheitskonzept Wasser und Pumpe

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Der schlimmste Fehler ist eine Überschwemmung in der Wohnung. Software kann versagen; Bauteile auch.

## Entscheidung

Mehrere unabhängige Ebenen (Details in [sicherheit.md](../sicherheit.md)):

1. **Hardware:** Not-Aus → Schwimmerschalter → (ab 1c Leck-Relais) → MOSFET → Pumpe in Reihe. Beide Abgriffe der Schiene werden über Spannungsteiler gelesen (`armed`, `live`), damit die Software „Not-Aus“ und „Tank leer“ unterscheiden kann.
2. **Firmware:** 30 s Laufzeit, 500 ml je Zone in 24 h, 10 min Pause, 30 min Anlaufsperre, Watchdog, Pumpe beim Start aus, eine Pumpe gleichzeitig.
3. **Aufbau:** Tank tiefer als die Töpfe, begrenztes Tankvolumen, Auffangschale.
4. **Meldung:** Push bei jedem Sperrgrund, der Eingreifen braucht.

## Folgen

- Änderungen an Grenzen brauchen Test und FMEA-Eintrag (N-10).
- Strombelastbarkeit des Schwimmers gegen den Anlaufstrom der Pumpe prüfen (Hardware-Abgleich); reicht sie nicht, schaltet der Schwimmer ein Relais.
