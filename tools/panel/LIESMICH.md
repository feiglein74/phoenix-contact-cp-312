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
| Broker → Panel | `cp312/set/beep` | Summer: `Ton` oder `Ton Dauer_ms`, auch mehrere Paare, z. B. `3 150 0 100 3 150` |
| Broker → Panel | `cp312/set/brightness` | Helligkeit im Betrieb, `0` … `32` |
| Broker → Panel | `cp312/set/display` | `ON` = hell, `DIM` = gedimmt, `OFF` = Beleuchtung aus |
| Broker → Panel | `cp312/set/dimmode` | was nach `dimafter` geschieht: `OFF` (Voreinstellung) oder `DIM` |
| Broker → Panel | `cp312/set/dimlevel` | Helligkeit im abgedunkelten Zustand, `0` … `32` |
| Broker → Panel | `cp312/set/dimafter` | Sekunden ohne Berührung bis zum Abdunkeln, `0` = nie |
| Panel → Broker | `cp312/display` | `on` / `dim` / `off` (gespeichert) |
| Panel → Broker | `cp312/brightness` | Helligkeitswert, den das Panel beim Start vorgefunden hat |

Summer: Ton 0 = Pause, 1 = tief, 2 = mittel, 3 = hoch (mehr kann die Herstellerfunktion `CP3Buzzer` nicht). Ohne
Dauer 200 ms, höchstens 5000 ms je Schritt und 16 Schritte. Eine neue Nachricht bricht die laufende Folge ab; `0`
schaltet den Summer aus. Gespeicherte Nachrichten (retain) werden nicht gespielt, damit das Panel nicht bei jeder
Anmeldung piept. Berührungen geben bewusst keinen Ton.

Anzeige abschalten: Die Hintergrundbeleuchtung hängt an Bit 6 des CPLD-Registers bei 0x08000010 (0 = an, 1 = aus;
gefunden über den Bootloader und am Gerät ausprobiert, siehe `../../research/CHRONIK.md`). Im Zustand `off` setzt das
Panel dieses Bit, beim Aufwecken löscht es es wieder. Nach `dimafter` Sekunden ohne Berührung geht das Panel in den
Zustand aus `dimmode` (`OFF` oder `DIM`); ohne `dimafter` bleibt es immer hell. Gedimmt oder aus weckt die erste
Berührung (oder ein Tastendruck) nur auf und löst **keine** Taste aus. `dimafter`, `dimlevel` und `dimmode` lassen
sich auch in `panel.ini` setzen. Beim Beenden schaltet das Panel die Beleuchtung wieder ein.

Dimmen (`DIM`) läuft über `CP3SetBrightness` aus `cp3api.dll` (Wert 0 … 32, PWM1 des Prozessors). Am Gerät wird das
Display von 32 nach 0 nur in Nuancen dunkler und nie ganz aus – zum Stromsparen taugt nur `OFF`.

**Am Gerät geprüft (25.12.2026, 20:22 bis 20:25):** Abschalten und Einschalten per MQTT; Abschalten nach Zeit
(`dimafter = 10`: `cp312/display = off` um 20:24:37); Aufwecken durch Berührung bei ausgeschalteter Beleuchtung
(`on` um 20:24:39, **ohne** `cp312/press`); danach lösen Tasten wieder normal aus (`press = 7`, `6`). Vom Nutzer
bestätigt: „geht an beim Tippen, Taste löst nicht aus". Nicht geprüft: Aufwecken über die Folientasten, Zustand `DIM`
nach Zeit, Stromaufnahme mit und ohne Beleuchtung.

Diagnose-Topics (nur zum Untersuchen, sollen wieder raus): `cp312/set/video`, `cp312/set/s1d`, `cp312/set/gpio`,
`cp312/set/mem` – Letzteres liest und schreibt beliebige Hardware-Register. Antworten auf `cp312/debug`.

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
- Die Einstellung auf dem Gerät (`panel.ini`) zeigt seit 25.12.2026 abends auf den eigenen Broker; davor auf den
  Test-Broker am Laptop (198.51.100.178, Port 1884, ohne Anmeldung, Vorlage `panel_test.ini`).
- Geprüft am Laptop: MQTT-Kern gegen Mosquitto (Anmelden, Abonnieren, Senden, letzter Wille). `panel.exe` braucht nur
  COREDLL und WS2; alle benötigten Funktionen stehen in den Exportlisten der Bibliotheken aus dem Flash-Abbild.
- **Anmeldung mit Benutzer und Passwort geprüft (25.12.2026, 19:26):** Nach Umstellung der `panel.ini` auf den
  eigenen Broker (192.0.2.171, Port 1883, mit Benutzer und Passwort) meldet das Panel dort `cp312/status = online`.
  Der Broker lehnt Verbindungen ohne Anmeldung ab (vom Laptop geprüft: Antwortcode 5).
  Tastendrücke kommen dort an (19:28: `cp312/press` = 6, 7, 8).
  Beschriftung setzen geht ebenfalls: `cp312/set/button/1/label = Test` erschien auf Taste 1 (vom Nutzer bestätigt).
- **Nicht geprüft:** Verhalten bei langem Dauerbetrieb; Zustände (`…/state`) und Kopfzeile über den eigenen Broker.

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
