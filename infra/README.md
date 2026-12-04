# infra – Home-Assistant-Paket für AquaPilot

Mosquitto und Home Assistant laufen **nicht** aus diesem Repo, sondern aus dem eigenen Repo
`heimserver` (ADR-0004). Hier liegt nur, was AquaPilot dort braucht:

| Datei | Inhalt |
| --- | --- |
| `ha/packages/aquapilot.yaml` | Meldungen aufs Handy: Tank leer, Leck, Sensorfehler, Not-Aus, offline |
| `ha/dashboards/aquapilot.yaml` | Dashboard-Entwurf für Phase 1 (eine Zone) |

Alle Entitäten (Sensoren, Schwellwerte, „Jetzt gießen“) legt das Gerät selbst per
MQTT-Discovery an. Der Vertrag steht in [`docs/schnittstellen.md`](../docs/schnittstellen.md).

## Voraussetzungen im heimserver-Repo

- Mosquitto 2 ohne anonymen Zugang, je ein Benutzer für das Gerät (`ap1`) und für Home Assistant.
- ACL für das Gerät: lesen und schreiben auf `aquapilot/v1/ap1/#`, schreiben auf
  `homeassistant/#`. Home Assistant darf `aquapilot/#` und `homeassistant/#` lesen und schreiben.
- In Home Assistant ist die MQTT-Integration eingerichtet, Discovery-Präfix `homeassistant`.

Die Passwörter trägt Peter selbst ein: auf dem Heimserver in die Mosquitto-Passwortdatei, auf
dem PC in `firmware/include/secrets.h`. Sie gehören nie in ein Repo.

## Einbinden

1. Paketordner in der HA-Konfiguration aktivieren (einmalig, im heimserver-Repo in
   `configuration.yaml`):

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   lovelace:
     dashboards:
       aquapilot:
         mode: yaml
         title: AquaPilot
         icon: mdi:sprout
         filename: dashboards/aquapilot.yaml
   ```

2. Die beiden Dateien aus `infra/ha/` an dieselben Pfade im HA-Konfigurationsordner kopieren
   (beim heimserver-Repo über dessen Deploy, nicht von Hand auf dem Server ändern).

3. Konfiguration prüfen und Home Assistant neu starten. Auf dem **Heimserver** (per SSH,
   Ordner `~/heimserver`):

   ```bash
   docker compose exec homeassistant hass --script check_config -c /config
   ```

   ```bash
   docker compose restart homeassistant
   ```

4. In Home Assistant unter *Einstellungen → Helfer* bei „AquaPilot Meldedienst“ den Namen des
   Notify-Dienstes eintragen (ohne `notify.`, z. B. `mobile_app_peters_handy`).

## Prüfen

- Unter *Einstellungen → Geräte* erscheint „AquaPilot ap1“ mit 22 Entitäten (9 + 13 je Zone).
- Testmeldung: in *Entwicklerwerkzeuge → Aktionen* `script.aquapilot_melden` mit Titel und Text
  ausführen.
- Die Testfälle für die Abnahme stehen in [`docs/phase1/README.md`](../docs/phase1/README.md).

## Geräte-ID ändern

Die Entitäts-IDs beginnen mit der Geräte-ID (`ap1`, aus `firmware/include/config.h`). Bei einem
zweiten Gerät oder einer anderen ID müssen die Entitäts-IDs in beiden YAML-Dateien angepasst
werden.
