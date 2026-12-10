# Anleitung: AquaPilot auf dem Heimserver einrichten (AP-7)

Stand: 07.12.2026. Gehört zu [Phase 0, AP-7](README.md). Grundlage ist das Repo `heimserver` mit PR #5, also Mosquitto, Home Assistant und das AquaPilot-Paket. Die englische Kurzfassung steht dort in `infra/README.md`. Diese Anleitung geht Schritt für Schritt und erklärt, was passiert.

**Am Ende laufen auf dem Heimserver:**

- **Mosquitto** (MQTT-Broker): ohne anonymen Zugang, mit den Benutzern `homeassistant` und `ap1`
- **Home Assistant**: MQTT-Integration, AquaPilot-Paket (Meldungen aufs Handy) und Dashboard
- **Push aufs Handy** über die Home-Assistant-App, mit einer Testmeldung geprüft

Das Gerät selbst (Arduino) kommt erst in Phase 1b dazu. Bis dahin bleibt das Dashboard leer, das ist richtig so.

**Zeitbedarf:** ca. 1–1,5 h.

**Wo läuft was:** Jeder Befehl ist markiert:

- **[Heimserver]**: per SSH als `peter@heimserver`, im Ordner `~/heimserver`
- **[PC]**: Windows, PowerShell oder Git Bash
- **[Browser]** und **[Handy]**

Befehle einzeln ausführen und die Ausgabe ansehen, bevor der nächste kommt.

**Secrets:** Passwörter nie in eine Datei im Repo, nie in den Chat und nie als Klartext auf die Kommandozeile. Lege sie vorher im Passwortmanager an:

| Eintrag | Wofür |
| --- | --- |
| MQTT `homeassistant` | Home Assistant meldet sich am Broker an |
| MQTT `ap1` | Das Gerät meldet sich am Broker an (später in `secrets.h`) |
| Home Assistant Besitzer-Konto | Anmeldung im Browser und in der App |

## Schritt 1 · Voraussetzungen prüfen

Wenn ein Punkt schon erledigt ist, weiter zum nächsten.

**[PC]** Anmelden:

```powershell
ssh peter@heimserver
```

**[Heimserver]** Docker und das Compose-Plugin vorhanden?

```bash
docker --version
```

```bash
docker compose version
```

Fehlt eins davon: Docker nach der offiziellen Anleitung für Debian installieren ([docs.docker.com/engine/install/debian](https://docs.docker.com/engine/install/debian/)). Danach den Benutzer in die Gruppe `docker` aufnehmen, dann ab- und wieder anmelden:

```bash
sudo usermod -aG docker peter
```

**[Heimserver]** Startet Docker beim Booten? Erwartet wird `enabled`.

```bash
systemctl is-enabled docker
```

**[Browser, Router]** Der Heimserver braucht eine **feste IP-Adresse**. Dazu im Router eine DHCP-Reservierung einrichten, bei der FRITZ!Box unter *Heimnetz → Netzwerk → Gerät bearbeiten → „Immer die gleiche IPv4-Adresse zuweisen“*. Die IP notieren, sie wird in Schritt 10 gebraucht.

**[Browser, Router]** Prüfen, dass **keine Portfreigabe** für 1883 oder 8123 ins Internet besteht. Zugriff von unterwegs läuft später nur über VPN (siehe Hinweise am Ende).

## Schritt 2 · Repo auf den Server holen

**[Heimserver]** Ist das Repo schon da?

```bash
ls ~/heimserver
```

Falls nicht, klonen:

```bash
git clone https://github.com/krauspeter/heimserver.git ~/heimserver
```

Falls ja, aktualisieren:

```bash
cd ~/heimserver && git pull
```

**[Heimserver]** Prüfen, ob PR #5 enthalten ist. In der Liste sollte „Merge pull request #5“ stehen.

```bash
git log --oneline -5
```

```bash
ls infra/homeassistant/packages infra/homeassistant/dashboards
```

Erwartet wird in beiden Ordnern `aquapilot.yaml`.

**Was hier liegt:** `infra/docker-compose.yml` beschreibt die beiden Dienste. Konfigurationsdateien kommen schreibgeschützt aus dem Repo. Was die Dienste zur Laufzeit schreiben, landet in `~/heimserver/data/`: die Passwortdatei, gespeicherte Nachrichten und die HA-Datenbank. `data/` steht in `.gitignore` und kommt nie ins Repo.

## Schritt 3 · Images laden

**[Heimserver]**, im Ordner `~/heimserver`:

```bash
docker compose -f infra/docker-compose.yml pull
```

Das lädt `eclipse-mosquitto:2` und `home-assistant:stable`. Home Assistant ist ca. 1–2 GB groß, das dauert etwas.

## Schritt 4 · MQTT-Benutzer anlegen

Mosquitto lässt nur Benutzer aus der Passwortdatei herein. Was jeder Benutzer darf, steht in `infra/mosquitto/acl`:

| Benutzer | Darf |
| --- | --- |
| `homeassistant` | `aquapilot/#` und `homeassistant/#` lesen und schreiben |
| `ap1` | `aquapilot/v1/ap1/#` lesen und schreiben, `homeassistant/#` nur schreiben (Discovery) |

**[Heimserver]** Gibt es die Passwortdatei schon?

```bash
ls -l data/mosquitto/passwd
```

- **„No such file or directory“:** Ersten Benutzer **mit** `-c` anlegen, das erzeugt die Datei. Das Passwort wird zweimal abgefragt, die Eingabe ist unsichtbar.

  ```bash
  docker compose -f infra/docker-compose.yml run --rm mosquitto mosquitto_passwd -c /mosquitto/data/passwd homeassistant
  ```

- **Datei existiert schon:** Niemals `-c` verwenden, das würde sie überschreiben. Dann diesen Befehl nehmen:

  ```bash
  docker compose -f infra/docker-compose.yml run --rm mosquitto mosquitto_passwd /mosquitto/data/passwd homeassistant
  ```

**[Heimserver]** Gerätebenutzer `ap1` anlegen, immer **ohne** `-c`:

```bash
docker compose -f infra/docker-compose.yml run --rm mosquitto mosquitto_passwd /mosquitto/data/passwd ap1
```

**[Heimserver]** Prüfen: In der Datei stehen zwei Zeilen `homeassistant:$7$…` und `ap1:$7$…`. Das sind nur Hashes, keine Klartext-Passwörter.

```bash
sudo cat data/mosquitto/passwd
```

## Schritt 5 · Stack starten

**[Heimserver]**

```bash
docker compose -f infra/docker-compose.yml up -d
```

```bash
docker compose -f infra/docker-compose.yml ps
```

Beide Dienste sollten `running` bzw. `Up` zeigen.

**[Heimserver]** Mosquitto-Log ansehen. Erwartet wird `mosquitto version 2.x.x running`, ohne `Error`.

```bash
docker compose -f infra/docker-compose.yml logs mosquitto
```

Eine Warnung zu Besitzer oder Rechten der Passwortdatei verschwindet meist nach einem Neustart, weil der Container beim Start die Rechte in `/mosquitto` selbst setzt:

```bash
docker compose -f infra/docker-compose.yml restart mosquitto
```

## Schritt 6 · Broker und ACL testen

Dafür werden **zwei SSH-Fenster** gebraucht, beide im Ordner `~/heimserver`. Das Passwort wird zuerst unsichtbar in eine Variable gelesen. So landet es nicht in der Shell-History.

**[Heimserver, Fenster 1]** Als `homeassistant` mithören:

```bash
read -rs MQTT_PW
```

Passwort von `homeassistant` eingeben und Enter drücken. Dann:

```bash
docker compose -f infra/docker-compose.yml exec mosquitto mosquitto_sub -u homeassistant -P "$MQTT_PW" -t 'aquapilot/#' -v
```

Das Fenster wartet jetzt auf Nachrichten.

**[Heimserver, Fenster 2]** Als `ap1` senden:

```bash
read -rs MQTT_PW
```

Passwort von `ap1` eingeben und Enter drücken.

```bash
docker compose -f infra/docker-compose.yml exec mosquitto mosquitto_pub -u ap1 -P "$MQTT_PW" -t 'aquapilot/v1/ap1/test' -m 'hallo'
```

→ In Fenster 1 erscheint `aquapilot/v1/ap1/test hallo`. **Anmeldung und Schreibrecht funktionieren.**

**[Heimserver, Fenster 2]** ACL-Test: `ap1` darf nicht in die Topics eines anderen Geräts schreiben.

```bash
docker compose -f infra/docker-compose.yml exec mosquitto mosquitto_pub -u ap1 -P "$MQTT_PW" -t 'aquapilot/v1/ap2/test' -m 'darf nicht'
```

→ In Fenster 1 erscheint **nichts**. Mosquitto verwirft die Nachricht ohne Fehlermeldung. **Die ACL greift.**

**[Heimserver, Fenster 2]** Test mit falschem Passwort:

```bash
docker compose -f infra/docker-compose.yml exec mosquitto mosquitto_pub -u ap1 -P falsch -t 'aquapilot/v1/ap1/test' -m 'x'
```

→ Erwartet wird `Connection error: Connection Refused: not authorised.`

**Aufräumen:** In Fenster 1 mit Strg+C beenden. In beiden Fenstern die Variable löschen:

```bash
unset MQTT_PW
```

## Schritt 7 · Home Assistant einrichten

**[Browser]** `http://<IP-des-Heimservers>:8123` öffnen. Der erste Start kann 1–2 Minuten dauern.

1. **Besitzer-Konto anlegen:** Name, Benutzername, Passwort aus dem Passwortmanager.
2. **Standort:** Zuhause. Zeitzone `Europe/Berlin`, metrische Einheiten, Währung EUR.
3. **Analyse/Datenfreigabe:** alles aus lassen.
4. Gefundene Geräte (z. B. Router, Drucker) vorerst überspringen. Sie lassen sich später einzeln hinzufügen.

**Hintergrund:** `configuration.yaml`, `packages/` und `dashboards/` kommen schreibgeschützt aus dem Repo. Alles, was du in der Oberfläche einrichtest (Benutzer, Integrationen, Verlauf), speichert HA in `~/heimserver/data/homeassistant`. Automationen, die in der Oberfläche angelegt werden, sind noch nicht freigeschaltet (heimserver ADR-0002). Die AquaPilot-Automationen kommen aus dem Paket und funktionieren.

## Schritt 8 · MQTT-Integration einrichten

**[Browser]** In Home Assistant:

1. *Einstellungen → Geräte & Dienste → Integration hinzufügen → MQTT*
2. **Broker** `127.0.0.1`, **Port** `1883`, **Benutzer** `homeassistant`, Passwort aus dem Passwortmanager. HA läuft im Host-Netzwerk und erreicht den Broker deshalb über localhost.
3. Danach *MQTT → Konfigurieren → MQTT neu konfigurieren → Weiter*: **Discovery aktivieren** ist eingeschaltet, **Discovery-Präfix** ist `homeassistant`. Beides ist voreingestellt, nur kontrollieren.

**Test [Browser + Heimserver]:**

1. In *MQTT → Konfigurieren → Auf ein Topic hören* das Topic `aquapilot/#` eintragen und *Hören starten*.
2. Den Sende-Befehl aus Schritt 6 (als `ap1`) noch einmal ausführen.
3. Die Nachricht `hallo` erscheint in HA.

## Schritt 9 · AquaPilot-Paket und Dashboard prüfen

**[Heimserver]** Konfiguration prüfen. Erwartet wird keine Ausgabe mit `Invalid config`.

```bash
docker compose -f infra/docker-compose.yml exec homeassistant hass --script check_config -c /config
```

**[Heimserver]** Home Assistant neu starten, damit das Paket sicher geladen ist:

```bash
docker compose -f infra/docker-compose.yml restart homeassistant
```

**[Browser]** In Home Assistant kontrollieren:

| Wo | Erwartet |
| --- | --- |
| *Einstellungen → Geräte & Dienste → Helfer* | „AquaPilot Meldedienst“ (Text, Wert `notify`) |
| *Einstellungen → Automationen & Szenen → Skripte* | „AquaPilot – Meldung senden“ |
| *Einstellungen → Automationen & Szenen → Automationen* | 5 Automationen „AquaPilot – …“ (Tank leer, Leck, Sensorfehler, Not-Aus, offline) |
| Seitenleiste | Dashboard „AquaPilot“ mit Spross-Symbol. Die Karten zeigen „Entität nicht verfügbar“, bis das Gerät läuft. **Das ist richtig so.** |

## Schritt 10 · Push aufs Handy

**[Handy]**

1. App **Home Assistant** (Companion App) aus dem App Store bzw. Play Store installieren.
2. Im **WLAN zu Hause** öffnen und als Server `http://<IP-des-Heimservers>:8123` eintragen. Mit dem Besitzer-Konto anmelden.
3. Mitteilungen erlauben. Standort darf die App für AquaPilot nicht nutzen, die Berechtigung kann aus bleiben.

**[Browser]** Den Namen des Notify-Dienstes herausfinden:

1. *Entwicklerwerkzeuge → Aktionen*, im Suchfeld `notify.mobile_app` eingeben.
2. Der Dienst heißt z. B. `notify.mobile_app_pixel_8`. Notiere den Teil **nach** `notify.`.
3. *Einstellungen → Geräte & Dienste → Helfer → AquaPilot Meldedienst* öffnen und diesen Namen als Wert eintragen, z. B. `mobile_app_pixel_8`.

**Testmeldung [Browser]:** *Entwicklerwerkzeuge → Aktionen*, Aktion `script.aquapilot_melden`, in den YAML-Modus wechseln und eintragen:

```yaml
action: script.aquapilot_melden
data:
  titel: "AquaPilot Test"
  text: "Push vom Heimserver funktioniert."
```

*Aktion ausführen* → Die Meldung erscheint auf dem Handy.

Weitere Familienmitglieder bekommen eigene Konten in Home Assistant. Ein zweiter Empfänger braucht später eine Erweiterung im Paket, denn das Paket kennt im Moment nur einen Dienst.

## Schritt 11 · Erreichbarkeit aus dem LAN

Das Gerät verbindet sich später über das WLAN mit dem Broker. Deshalb vom PC aus prüfen, ob Port 1883 im LAN erreichbar ist.

**[Heimserver]** Ist eine Firewall aktiv?

```bash
sudo ufw status
```

- **`inactive` oder Befehl nicht gefunden:** Nichts zu tun.
- **`active`:** MQTT und HA nur aus dem Heimnetz freigeben. Das Netz `192.168.178.0/24` ist das übliche FRITZ!Box-Netz, an dein Netz anpassen.

  ```bash
  sudo ufw allow from 192.168.178.0/24 to any port 1883 proto tcp
  ```

  ```bash
  sudo ufw allow from 192.168.178.0/24 to any port 8123 proto tcp
  ```

**[PC, PowerShell]** Erwartet wird `TcpTestSucceeded : True`:

```powershell
Test-NetConnection <IP-des-Heimservers> -Port 1883
```

## Schritt 12 · Zugangsdaten für das Gerät vorbereiten (PC)

Das ist erst in Phase 1b nötig, kann aber jetzt schon vorbereitet werden.

**[PC, Git Bash]** Im Ordner `C:\dev\aquapilot\firmware`:

```bash
cp include/secrets.example.h include/secrets.h
```

In `include/secrets.h` selbst eintragen. Die Datei steht in `.gitignore` und darf nie committet werden:

| Eintrag | Wert |
| --- | --- |
| `WIFI_SSID`, `WIFI_PASS` | WLAN im **2,4-GHz-Band**. Der Uno R4 WiFi kann kein 5 GHz. |
| `MQTT_HOST` | **Feste IP** des Heimservers aus Schritt 1. Ein Hostname funktioniert nur, wenn der Router ihn auflöst. |
| `MQTT_PORT` | `1883` |
| `MQTT_USER` | **`ap1`**. Die ACL kennt nur diesen Namen. |
| `MQTT_PASS` | Passwort von `ap1` aus dem Passwortmanager |

## Schritt 13 · Abnahme

**Jetzt prüfbar, ohne Gerät:**

- [ ] Beide Container laufen und starten nach einem Neustart des Servers von selbst. Zum Testen einmal `sudo reboot` auf dem Heimserver, danach `docker compose -f infra/docker-compose.yml ps`.
- [ ] Anmeldung am Broker als `homeassistant` und `ap1` geht, ein falsches Passwort wird abgelehnt (Schritt 6).
- [ ] Die ACL verhindert Schreiben auf fremde Topics (Schritt 6).
- [ ] Die MQTT-Integration in HA empfängt `aquapilot/#` (Schritt 8).
- [ ] Paket und Dashboard sind geladen (Schritt 9).
- [ ] Die Testmeldung kommt auf dem Handy an (Schritt 10).
- [ ] Port 1883 ist vom PC aus erreichbar (Schritt 11).
- [ ] Im Router ist keine Portfreigabe für 1883 oder 8123 eingerichtet.

Danach in [README.md](README.md) bei AP-7 „Schritte auf dem Server offen“ durch „erledigt“ ersetzen, mit Datum.

**Später mit dem Gerät (Phase 1b):** Testfälle TC-011 bis TC-016 aus [Phase 1](../phase1/README.md). Das Gerät „AquaPilot ap1“ erscheint mit 22 Entitäten, ein Schwellwert aus HA wirkt, ohne WLAN wird weiter gegossen, Push bei Tank leer und offline.

## Betrieb

| Aufgabe | Befehle [Heimserver], im Ordner `~/heimserver` |
| --- | --- |
| Änderung aus dem Repo übernehmen | `git pull`, dann `check_config` (Schritt 9), dann `docker compose -f infra/docker-compose.yml restart homeassistant`. Nach Änderungen an `infra/mosquitto/` stattdessen `restart mosquitto`. |
| Images aktualisieren | `docker compose -f infra/docker-compose.yml pull`, dann `docker compose -f infra/docker-compose.yml up -d`. Danach im HA-Log nach Fehlern schauen. Die Tags `:2` und `:stable` sind nicht festgenagelt, deshalb Updates bewusst machen und nicht automatisch. |
| Logs ansehen | `docker compose -f infra/docker-compose.yml logs --tail 100 homeassistant` (oder `mosquitto`) |
| Neuen MQTT-Benutzer anlegen | Block in `infra/mosquitto/acl` per PR, dann `git pull`, `mosquitto_passwd` ohne `-c` (Schritt 4), `restart mosquitto` |
| Paket von AquaPilot aktualisieren | Im Repo `heimserver` am PC die zwei Dateien aus `aquapilot/infra/ha/` kopieren (Befehl in heimserver `infra/README.md`), Commit-Hash dort aktualisieren, PR, dann Deploy wie oben |

**Datensicherung:** Alles Wichtige liegt in `~/heimserver/data/`: die Passwortdatei und die komplette HA-Laufzeit, also Konten, Integrationen und Verlauf. Ein nächtliches Backup ist für Phase 3 geplant (F-49). Bis dahin vor größeren Updates von Hand sichern:

```bash
sudo tar czf ~/heimserver-data-$(date +%F).tar.gz -C ~/heimserver data
```

## Fehlersuche

| Problem | Ursache und Lösung |
| --- | --- |
| `permission denied … docker.sock` | Benutzer nicht in der Gruppe `docker`, oder nach `usermod` nicht neu angemeldet (Schritt 1) |
| Mosquitto startet nicht, Log: `Unable to open pwfile` | Passwortdatei fehlt. Schritt 4 nachholen, dann `restart mosquitto`. |
| `Connection Refused: not authorised` mit richtigem Passwort | Benutzer fehlt in `passwd` oder Tippfehler im Benutzernamen. Mit `mosquitto_passwd` (ohne `-c`) neu setzen, dann `restart mosquitto`. |
| Nachricht kommt nicht an, kein Fehler | ACL verbietet das Topic. `infra/mosquitto/acl` mit dem Topic vergleichen. Das Gerät heißt `ap1`, nicht `aquapilot`. |
| HA erreicht den Broker nicht | In der Integration muss `127.0.0.1` stehen. Läuft der Mosquitto-Container? |
| HA zeigt das Dashboard nicht | `check_config` ausführen, Meldungen lesen. Läuft HA? `ps` prüfen. |
| Testmeldung kommt nicht an | Helfer-Wert ohne `notify.`? App im selben Konto angemeldet? Mitteilungen in der App erlaubt? Fehler unter *Einstellungen → System → Protokolle*. |
| Gerät verbindet sich später nicht | 2,4-GHz-WLAN? `MQTT_HOST` als IP? Port 1883 vom PC erreichbar (Schritt 11)? `MQTT_USER` ist `ap1`? Im Mosquitto-Log nach `ap1` suchen. |
| `docker compose` meldet unbekannte Option | Altes `docker-compose` (v1) statt Plugin. Docker nach Schritt 1 neu installieren. |

## Hinweise

- **Zugriff von unterwegs:** Das Repo `heimserver` plant **Tailscale**, das AquaPilot-Lastenheft nennt **WireGuard** (F-48). Tailscale baut auf WireGuard auf. Beides erfüllt die Anforderung „nur über VPN, keine offenen Ports“. Das ist nicht Teil von AP-7. Bei der Umsetzung das Lastenheft angleichen.
- **Geräte-ID:** Alle Entitäts-IDs beginnen mit `ap1` (aus `firmware/include/config.h`). Ein zweites Gerät braucht einen eigenen MQTT-Benutzer, einen eigenen ACL-Block und angepasste Entitäts-IDs im Paket.
