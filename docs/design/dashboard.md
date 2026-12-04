# Dashboard (Entwurf)

Umsetzung Phase 1: [infra/ha/dashboards/aquapilot.yaml](../../infra/ha/dashboards/aquapilot.yaml).

## Ansicht „Übersicht“ (Handy zuerst)

1. **Statuszeile:** Tank leer, Leck, Not-Aus, Anlaufsperre. Im Normalfall alles grün, ein Problem rot oben.
2. **Je Zone eine Karte:** Feuchte als Tacho (rot < 25 %, gelb < 40 %), Zustand, Sperrgrund, Wasser 24 h, Automatik-Schalter, Knopf „Jetzt gießen“.
3. **Verlauf 48 h:** Feuchte aller Zonen.
4. **Ereignisse 72 h:** Logbuch aus `event.ap1_events`.

## Ansicht „Einstellungen“

Schwellwert, Portion, Einsickerzeit, Tagesbudget je Zone; Gießsperre; Diagnose (Rohwert, Förderrate, WLAN-Signal).

## Ab 1c

Tankfüllstand in % und Reichweite in Tagen als große Zahl oben, Temperatur und Luftfeuchte.

## Offene Punkte für das Review

- Tacho oder einfache Zahl mit Farbe?
- „Jetzt gießen“ mit Bestätigungsdialog (Kinder am Handy)?
- Eigene Ansicht für Tablet an der Wand?
