# ADR-0005: Das Gerät regelt, der Server stellt ein

- **Status:** angenommen
- **Datum:** 04.12.2026

## Kontext

Pflanzen dürfen weder ertrinken noch vertrocknen, wenn WLAN, Broker oder Home Assistant ausfallen.

## Entscheidung

Der Arduino entscheidet über jedes Gießen und hält alle Sicherheitsgrenzen. Home Assistant liefert nur Einstellungen (`config/set`) und Aufträge (`cmd`), die das Gerät prüft und begrenzt. Ohne Verbindung läuft die Regel mit den Werten aus dem EEPROM weiter. Home Assistant gießt nie selbst nach Zeitplan.

## Folgen

- Harte Grenzen sind Konstanten in der Firmware, nicht einstellbar.
- Kalibrierung und Förderrate nur über Serial am Gerät.
- Automationen in HA beschränken sich auf Meldungen und Komfort.
