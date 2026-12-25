# Lizenz

## Eigene Inhalte

Die Analysen, Messprotokolle, Fotos und Werkzeuge in diesem Repository stehen
unter **Creative Commons Namensnennung – Weitergabe unter gleichen Bedingungen
4.0 International (CC BY-SA 4.0)**.

<https://creativecommons.org/licenses/by-sa/4.0/deed.de>

Das betrifft insbesondere:

- `README.md`, `index.md`, `TODO.md`, `QUELLEN.md`, `research/BEFUND-software.md`, `research/CHRONIK.md` und die `LIESMICH.md`-Dateien
- die selbst aufgenommenen Fotos und die markierten Bilder unter `bilder/`
- die Skripte unter `tools/jtag/`, `tools/pack_nk.py` und die Mitschnitte unter `research/seriell/`
- `tools/panel/` (eigener MQTT-Client) und `tools/hallo/hallo.c`

## Fremde Inhalte im Repository

- `tools/vncview/` und das daraus gebaute `tools/ergebnis/view.exe`: VNCView von Wolfgang Beer,
  **MIT-Lizenz** (`tools/vncview/LICENSE`), mit den in `tools/vncview_ce42.patch`
  festgehaltenen Anpassungen.

## Nicht enthaltene Inhalte

Bewusst **nicht** Teil dieses Repositories:

- **Die ausgelesene Firmware** des Geräts (Flash-Abbild, entpackte Module, Registry-Texte) und die daraus
  erzeugten `nk.bin`-Dateien. Aufbau, Prüfsummen und Auswertung stehen in `research/FLASH_ANALYSE.md`.
- **Abbild und Dateien der CF-Karte**
- **Herstellerunterlagen** von Phoenix Contact, Sütron, Intel und Samsung – urheberrechtlich geschützt.
  Bezeichnungen in `QUELLEN.md`.
- **Der Compiler** (CeGCC) und die dafür geladenen Bibliotheken – Bezugsquellen in `tools/LIESMICH.md`.
- **Fotos aus der Verkaufsanzeige**

## Gewährleistung

Keine. Das Gerät wird mit 24 V DC versorgt; auf der Platine liegen 5 V und 3,3 V nebeneinander an denselben
Steckern, und der Wechselrichter der Hintergrundbeleuchtung erzeugt Hochspannung. Wer nach diesen
Beschreibungen misst, lötet oder Befehle an den Bootloader sendet, tut das in eigener Verantwortung.
