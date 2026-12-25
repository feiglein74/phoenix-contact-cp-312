# Software-Befund – Phoenix Contact CP 312 ETH (2730682)

Stand 24.12.2026. Quellen: CF-Image, serielle Mitschnitte, Handbücher im Ordner `docs/handbuecher/`.
Hardware- und JTAG-Befunde stehen in `research/CHRONIK.md`.

## CF-Karte (`cf-image/`)

- `cp312-original.img`: 64 MB, eine FAT16-Partition (61 MB, ab Sektor 32), SHA-256 stimmt mit `cp312-original.sha256` überein.
- `cp312-work.img` und `cp312-nachher-2237.img` sind bitgleich mit dem Original.
- Inhalt (identisch mit `cf-files/`), **kein Betriebssystem, nur Projektdaten**:

| Datei | Größe | Datum | Inhalt |
|---|---|---|---|
| `cflaunch.tst` | 0 | 2003-08-27 | leer; Zweck unbekannt |
| `cfroot/webs/` | – | 2003-08-27 | leerer Ordner (Name deutet auf Webserver-Wurzel) |
| `KW_ProVisIt/VisIt.ini` | 445 | 2006-10-27 | Konfiguration der Visualisierung, Pfade `\CfDisk\KW_PROVISIT` |
| `KW_ProVisIt/demo.vwt` | 166 kB | 2005-07-14 | Visualisierungsprojekt (Demo), enthält ein Bild |
| `KW_OPC20/OpcProject/CP3xx.opc` | 248 | 2005-07-20 | OPC-Konfiguration: „KW-Software Adaptation for ProConOS“, `socomm.dll -ip127.0.0.1` |
| `diag.rem` | 152 | 2003-08-27 | binär |
| `ea.log` | 131 kB | 2013-08-08 | eine einzige Zeile, verschleiert/verschlüsselt |
| `mona_user.ini` | 89 | 2013-08-09 | verschleiert; gelöschte Vorgänger `mona_user_new.ini`, `mona_user_old.ini` |

Folgerung: Windows CE, Bootloader und die Laufzeiten (ProConOS-Soft-SPS, ProVisIt) liegen im internen Flash (2× 28F128K3C). Die CF-Karte heißt im Gerät `\CfDisk`. Letzte Schreibzugriffe August 2013.

## Serielle Mitschnitte (`research/seriell/`)

17 Dateien (9600–115200 Baud, teils mit getauschten Leitungen), 11 davon leer, der Rest 1–8 Byte (`FF…`, `00`, `03`, `00 00 FC 00 00`). **Keine lesbare Boot-Ausgabe** an der geprüften Schnittstelle bei diesen Baudraten.

## Aus den Handbüchern

Die Sütron-Handbücher beschreiben die TesiP@n-Gerätefamilie (Schwestergeräte). Ob jede Angabe für das CP 312 gilt, ist **am Gerät noch nicht geprüft**.

- Start: Bootloader aus dem internen Flash, danach Windows-CE-Desktop mit Explorer, „IE for CE“ und Pocket Internet Explorer (Sütron 80860554).
- Servicetool: Gerätekonfiguration (Netzwerk u. a.). **Standardmodus**: nur Visualisierung, keine Taskleiste, Servicetool mit Passwort (Auslieferung: `x`). **Entwicklungsmodus**: Zugriff auf Windows Explorer und erweitertes Servicetool (Sütron 80860668).
- Autostart-Optionen im Servicetool der Web-Panel-Variante: **Internet Explorer for CE** (Vollbild, feste URL) und **Microsoft Terminal Client** (RDP) (Sütron 80860554).
- **FTP-Server** auf dem Gerät, zeigt die CF-Karte (Sütron 80860668).
- **Betriebssystem-Update ohne JTAG**: Programm „Update OS“ lädt `NK.NB0` von der CF-Karte in den internen Flash (Sütron 80860554).
- Beispiel-IP im Phoenix-Schnelleinstieg: 192.168.110.100 (als Beispiel genannt, nicht als Werkseinstellung bestätigt).

## Offen

- Was zeigt das Gerät nach dem Einschalten (Desktop, Visualisierung, Fehlermeldung)?
- IP-Adresse des Geräts; welche Dienste antworten (FTP, Web, RDP-Client vorhanden?).
- Ist der Entwicklungsmodus erreichbar, läuft ein eigenes Programm von `\CfDisk`?
