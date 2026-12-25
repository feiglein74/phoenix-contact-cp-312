# panel.exe – MQTT-Bedienfeld für den CP 312 ETH (Stand 25.12.2026)

Eigenes Programm (`panel.c`, MQTT-Kern in `mqtt.h`), Vollbild, 12 Tasten (4 × 3), Kopfzeile, Verbindungsanzeige,
„X" oben rechts beendet nach Rückfrage. Das Panel kennt Home Assistant nicht; Beschriftung und Zustand kommen über MQTT.

| Richtung | Thema | Inhalt |
|---|---|---|
| Panel → Broker | `cp312/status` | `online` / `offline` (gespeichert, „offline" auch bei Verbindungsabbruch) |
| Panel → Broker | `cp312/press` | Nummer der berührten Taste, `1` … `12` |
| Panel → Broker | `cp312/key` | Tastencode bei einem Tastendruck (dezimal) |
| Broker → Panel | `cp312/set/text` | Kopfzeile |
| Broker → Panel | `cp312/set/button/N/label` | Beschriftung von Taste N |
| Broker → Panel | `cp312/set/button/N/state` | `ON` oder `OFF` |

Einstellungen in `panel.ini` neben dem Programm: `broker`, `port`, `user`, `password`, `prefix`, `client`, `title`.
Das Passwort steht dort im Klartext auf der CF-Karte, und der FTP-Dienst des Geräts gibt die Datei ohne Anmeldung heraus.

Bauen: `arm-mingw32ce-gcc -O2 -Wall -static-libgcc -o panel.exe panel.c -lws2 && arm-mingw32ce-strip panel.exe`
(Umgebung siehe `../LIESMICH.md`).

## Stand 25.12.2026

- Läuft auf dem Gerät (vom Nutzer bestätigt): Anzeige, Umlaute, Touch, Anmeldung am Test-Broker, Umschalten der
  Tasten durch eine Gegenstelle, sauberes Abmelden über das „X" („offline" kommt an).
- **Autostart:** Registry `HKEY_LOCAL_MACHINE\CFLaunch`, Zeichenfolge `startpath01 = \CfDisk\cfroot\webs\panel.exe`
  (vom Hersteller vorgesehener Mechanismus, siehe `../../README.md` Abschnitt 4). Das Panel startet nach Karte und
  Netzwerk von selbst und liegt als „immer oben" über den Herstellerprogrammen.
- Die Einstellung auf dem Gerät (`panel.ini`, Vorlage `panel_test.ini`) zeigt auf den Test-Broker am Laptop
  (198.51.100.178, Port 1884, ohne Anmeldung) – für den Dauerbetrieb auf den eigenen Broker umstellen.
- Geprüft am Laptop: MQTT-Kern gegen Mosquitto (Anmelden, Abonnieren, Senden, letzter Wille). `panel.exe` braucht nur
  COREDLL und WS2; alle benötigten Funktionen stehen in den Exportlisten der Bibliotheken aus dem Flash-Abbild.
- **Nicht geprüft:** Anmeldung mit Benutzer und Passwort; Verhalten bei langem Dauerbetrieb.

## Diagnose (noch im Programm)

Zusätzlich meldet das Panel auf `cp312/debug`: `setfocus`, `killfocus`, `activate`, `deactivate`,
`keyup N`, `char N`, `syskeydown N`, `syskeyup N`, `hotkey N`, `touch ohne fokus`. Bei jeder Berührung holt es sich
die Tastatureingabe zurück. Ergebnis damit: Folientaste 2 kommt als Alt+Esc an (Tastencodes 18 und 27) und nimmt dem
Panel die Tastatureingabe, nicht die Anzeige. Die übrigen Folientasten lösen Systemfunktionen aus und kamen nicht als
Tastendruck an.

## Bekannte Lücken

Lange Beschriftungen werden abgeschnitten (kein Zeilenumbruch); nur Tasten, keine Werteanzeigen oder Seiten;
kein Abdunkeln. Eine laufende `panel.exe` lässt sich per FTP nicht überschreiben – erst über das „X" beenden.

`vorschau_gezeichnet.png` ist eine nach dem Quelltext gezeichnete Vorschau, kein Foto vom Gerät.
