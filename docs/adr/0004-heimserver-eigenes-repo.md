# ADR-0004: Mosquitto und Home Assistant im eigenen Repo `heimserver`

- **Status:** angenommen
- **Datum:** 04.12.2026 (ersetzt den ersten Plan, den Stack hier unter `infra/` zu betreiben)

## Kontext

AquaPilot braucht einen MQTT-Broker und Home Assistant. Beide werden aber auch für andere Geräte, VPN und Backup gebraucht und haben einen eigenen Lebenszyklus. topstack läuft getrennt davon weiter.

## Entscheidung

Mosquitto, Home Assistant, WireGuard und Backup leben im eigenen Repo `heimserver` auf dem Heimserver. AquaPilot liefert nur ein **HA-Paket** (`infra/ha/`: Automationen, Dashboard) und den MQTT-Vertrag. Die Entitäten legt das Gerät per Discovery an.

## Alternativen

- Stack in `aquapilot/infra/`: einfacher Start, aber ein zweites HA für jedes weitere Projekt.
- Gemeinsamer Stack mit topstack: vermischt zwei unabhängige Systeme.

## Folgen

- Die CI hier prüft nur die YAML-Dateien des Pakets.
- Das Repo `heimserver` ist ein eigenes Vorhaben mit eigener Roadmap (Phase 1b braucht es).
