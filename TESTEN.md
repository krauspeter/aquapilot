# Testen, bauen, flashen

Alle Befehle laufen auf dem **PC** im Ordner `C:\dev\aquapilot\firmware` (PowerShell oder Git Bash).

## Einmalig einrichten

PlatformIO ohne feste Installation über [uv](https://docs.astral.sh/uv/):

```powershell
uvx --from platformio pio --version
```

Oder fest installieren: `pip install platformio` bzw. VS Code mit der PlatformIO-Erweiterung. Für die nativen Tests braucht es einen C++-Compiler (MSYS2/MinGW). Ohne Compiler laufen sie in der CI.

`include/secrets.h` anlegen und WLAN- und MQTT-Daten **selbst** eintragen (die Datei ist in `.gitignore`):

```powershell
Copy-Item include\secrets.example.h include\secrets.h
```

## Prüfen

```powershell
pio test -e native
```

```powershell
pio run -e uno_r4_wifi
```

```powershell
pio check -e uno_r4_wifi --fail-on-defect=high
```

Mit uv jeweils `uvx --from platformio` davor setzen.

## Flashen und Monitor

Board per USB-C anschließen. **Pumpe beim ersten Flashen abklemmen oder Not-Aus drücken.**

```powershell
pio run -e uno_r4_wifi -t upload
```

```powershell
pio device monitor
```

Beim Start erscheinen Version und Git-Stand. `help` zeigt alle Befehle.

## Inbetriebnahme einer Zone (Serial)

1. **Feuchtesensor trocken:** Sensor an der Luft, `cal 1 dry`.
2. **Feuchtesensor nass:** Sensor bis zur Markierung in ein Glas Wasser, `cal 1 wet`. Spanne muss ≥ 50 sein, sonst wird abgelehnt.
3. **Förderrate:** Auslass in einen Messbecher, `flow 1 run` (Pumpe läuft 10 s), Menge ablesen, `flow 1 <ml>` eingeben.
4. `status` prüfen: Feuchte in %, Förderrate, Sperrgrund.
5. Einstellungen bei Bedarf: `set 1 threshold 35`, `set 1 portion 50`, `quiet 22 7`.

Nach einem Neustart gilt 30 min Anlaufsperre für automatisches Gießen. `water 1` geht sofort.

## Hardware-Testfälle

Die Testfälle für die Abnahme (TC-xxx) stehen im Plan der Phase: [docs/phase1/README.md](docs/phase1/README.md).
