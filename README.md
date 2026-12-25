# Phoenix Contact CP 312 ETH — repair, reverse engineering, and a second life as a Home Assistant panel

![License: CC BY-SA 4.0](https://img.shields.io/badge/license-CC%20BY--SA%204.0-lightgrey)
![Device](https://img.shields.io/badge/device-Phoenix%20Contact%20CP%20312%20ETH-005B96)
![CPU](https://img.shields.io/badge/CPU-Intel%20PXA255-555)
![OS](https://img.shields.io/badge/OS-Windows%20CE%204.2-555)

Repair and reverse-engineering notes for a **Phoenix Contact CP 312 ETH** (order no. 2730682), an industrial
touch operator panel with INTERBUS interface, built by Sütron around 2006: Intel PXA255, 64 MB RAM, 32 MB
flash, 800×600 touch display, Ethernet, CompactFlash, Windows CE 4.2. It arrived dead, was traced to a single
bad solder joint via JTAG, and now runs a self-written MQTT touch panel.

![The repaired CP 312 ETH running again: 800 × 600 touch display showing the Phoenix Contact logo background it has come up with since the first successful boot, five membrane keys and the PLC/SYS LEDs below](bilder/hero.jpg)

> Detailed documentation is in German. Manufacturer manuals, datasheets and the device firmware are
> **not** included (copyright) — see [`QUELLEN.md`](QUELLEN.md).

## Summary (English)

**Status: working again (2026-12-25), autostarting a self-written MQTT panel.**

- **The fault — found and fixed.** The unit never booted. A JTAG address-bit test showed that address line
  MA19 settled only after milliseconds; the cause was a bad joint at one resistor of a 22 Ω series
  resistor network next to the CPU. Resoldered, all address bits test clean.
- **Access found:** JTAG of the PXA255 and of the Xilinx CPLD on two unlabeled 8-pin Molex PicoBlade
  headers, and the **debug console** (38400 8N1, 3.3 V) on a 4-pin PicoBlade header. Pinouts below.
- **Bootloader monitor:** pressing a key on the debug console during boot enters a "CP3 System Monitor"
  (boot from flash or CF card, memory dump, firmware update).
- **Boot from CF card without touching the flash:** the bootloader loads `nk.bin` from the card root if it
  is a Windows CE `B000FF` package; a raw image hangs. `tools/pack_nk.py` does the packing.
- **Own software runs:** CeGCC (mingw32ce 0.59.1) builds executables for the device. `tools/panel/` is a
  13 kB MQTT client with twelve touch buttons, started through the vendor's own autostart mechanism
  (`HKLM\CFLaunch\startpathNN`).
- **Firmware dump verified:** the checksum over the OS image read via JTAG matches the value the
  bootloader prints at every boot.

<img src="bilder/hauptplatine.jpg" alt="Main board of the CP 312 ETH: Intel PXA255, Xilinx CPLD, SMSC LAN91C111, CompactFlash card, piggyback board on the right" width="640">

*The main board (Sütron 11772.020). The faulty resistor network sits right next to the PXA255.*

<img src="tools/panel/vorschau_gezeichnet.png" alt="Layout of the MQTT panel: header line, connection status, twelve buttons in a 4 × 3 grid, one of them lit" width="480">

*The panel layout at 800 × 600 — a preview drawn from the source code, not a photo of the device.*

If you have a CP 3xx panel of the same family, the connector pinouts, the bootloader monitor and the
CF-card boot most likely apply to your unit as well.

## Tools

| Path | What it is |
|---|---|
| `tools/jtag/` | OpenOCD configuration for the PXA255 and the Tcl scripts used here, including the address-bit test `abits.tcl` that found the fault |
| `tools/pack_nk.py` | wraps a raw Windows CE image into the `B000FF` package format the bootloader accepts from the CF card |
| `tools/panel/` | the MQTT panel (`panel.c`, `mqtt.h`), built with CeGCC; topics and settings in `tools/panel/LIESMICH.md` |
| `tools/hallo/`, `tools/vncview/` | a hello-world test program and a patched VNC viewer (MIT licence, untested on the device) |

The compiler itself is not included; where to get it and how to call it is in `tools/LIESMICH.md`.

---

# Deutsch

> **Unkenntlich gemacht:** Seriennummern und die letzten drei Bytes der MAC-Adresse sind in allen Texten und
> Mitschnitten durch `x` ersetzt. Die Netzwerkadressen sind nicht die echten: `192.0.2.x` steht für das Netz, in
> dem das Gerät hängt, `198.51.100.x` für das Netz des Laptops (beides Adressbereiche für Dokumentation).

Stand: 25.12.2026. Diese Datei ist die Zusammenfassung. Die vollständige Chronik mit allen Messungen,
Irrwegen und Einzelbelegen steht in `research/CHRONIK.md`; wo beide abweichen, gilt die Chronik.

Ziel des Projekts: erst verstehen, was das Gerät ist und kann; dann als Touch-Display mit Netzwerk für
Home Assistant nutzen.

## 1. Das Gerät

| | |
|---|---|
| Typ | Phoenix Contact CP 312 ETH, Bedienpanel mit INTERBUS-Anschaltung, gebaut von Sütron (Hauptplatine 11772.020) |
| Typenschild | HW/SW 00/103, 24 V DC, 0,8 A, MAC 00-A0-45-xx-xx-xx |
| Prozessor | Intel PXA255 (XScale, ARMv5TE), 256-Kugel-BGA, JTAG-IDCODE 0x69264013 |
| Arbeitsspeicher | 2 × Samsung K4S561632E SDRAM = 64 MB |
| Flash | 2 × Intel StrataFlash 28F128K3C = 32 MB |
| Logik | Xilinx XCR3128XL (CPLD) |
| Grafik | Epson S1D13806, Display 800 × 600, 16 Bit, resistiver Touch |
| Netzwerk | SMSC LAN91C111, 10/100 MBit |
| Sonstiges | Summer mit drei Tonhöhen (über `CP3Buzzer` aus `cp3api.dll`), kein Lautsprecher; Hintergrundbeleuchtung schaltbar über CPLD-Register 0x08000010, Bit 6; 4 × ZMD UL634H256SC nvSRAM, CF-Steckplatz (64-MB-Karte), USB-Host (Philips), INTERBUS-Karte mit MC68332, Batterie im Deckel, 5 Folientasten im Rahmen |
| Betriebssystem | Windows CE 4.2 („Tesipan"), Kern vom 07.11.2003, Abbild vom 27.10.2006 |
| Bootloader | „Microsoft Windows CE Ethernet Bootloader 3.3 for TESIPAN PXA255" vom 19.06.2006 |

## 2. Zustand

Das Gerät **läuft seit dem 25.12.2026 wieder vollständig**: Display, Touch, Folientasten, Netzwerk, CF-Karte.

**Der Defekt:** Kontaktfehler am rechten Widerstand des 22-Ω-Widerstandsnetzwerks „N4" (eigene Nummerierung;
Serienwiderstand der Adressleitung MA19, Bestückungsseite, oben rechts am PXA255). Dadurch stellte sich
Adressbit 19 nur im Millisekundenbereich ein, der Bootloader stürzte an jeder 1-MB-Grenze ab. Gefunden über
einen Adressbit-Test per JTAG, die Messung an SDRAM-Pin 34 und die Verfolgung zum Netzwerk; behoben durch
Nachlöten. Kontrolltest (`tools/jtag/abits.tcl`): alle Adressbits 2–24 fehlerfrei, zuletzt am 25.12.2026 wiederholt.

Die Batterie (Sony CR24xx, 3,0 V im Leerlauf) ist noch nicht angeschlossen, weil der Deckel offen ist; die Uhr
startet deshalb jedes Mal im Jahr 1999.

## 3. Zugänge

### Netzwerk
- Adresse **192.0.2.172** per DHCP (kann sich ändern), Gateway 192.0.2.1, Rechnername `CP312_000xxxxx`.
- **FTP**, anonym, ohne Passwort. Wurzel des Dienstes = `\CfDisk\cfroot` auf der Karte; höher kommt man nicht.
- **Webserver** auf Port 80, liefert Dateien aus `\CfDisk\cfroot\webs`.
- Weitere offene Ports: 135, 1962, 4777 (Zuordnung zu den Herstellerprogrammen vermutet, nicht geprüft).

### Am Gerät
- Folientaste 3 öffnet das Service-Menü; der Punkt „ipconfig" öffnet eine Eingabeaufforderung. Von dort lassen
  sich `explorer.exe`, die Systemsteuerung und `RegEdit.exe` starten.
- Folientasten (bedient von `matrixscanner.exe`): 1 Bildschirmtastatur, 2 Fensterwechsel (sendet Alt+Esc),
  3 Service-Menü, 4 Maus-Symbol (Funktion offen), 5 Helligkeit/Kontrast (bisher keine Reaktion beobachtet).

### Stecker auf der Hauptplatine (alle Molex PicoBlade, 1,25 mm)

**Erste 8-polige Leiste** (neben dem Betriebsartenschalter) – JTAG des Xilinx-CPLD, nur bei gehaltenem Reset:

| Pin | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Signal | **5 V** | TDO | TDI | Reset (Low-aktiv) | unbekannt | TMS | GND | TCK |

**Zweite 8-polige Leiste** (rechts neben dem LAN-Baustein) – JTAG des PXA255:

| Pin | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Signal | 3,3 V | TDO | TDI | **5 V** | nTRST | TMS | GND | TCK |

**4-polige Leiste** – Debug-Konsole (STUART des Prozessors), 38400 Baud 8N1, 3,3-V-Pegel.
Ruhepegel in der Zählrichtung des Nutzers: 3,3 V, GND, 3,3 V (Sendeleitung des Geräts), 0 V (Empfangsleitung).
Von welchem Ende gezählt wurde, ist nicht festgehalten.

**Außen:** X4 (Sub-D 9) = COM1 von Windows CE mit RS-232-Pegeln, 9600 8N1; PRG und REMOTE gehören zur
INTERBUS-Karte; X8 (USB) meldet sich am PC nicht an.

### JTAG mit Bus Pirate 6 und OpenOCD
Verdrahtung: zweite Leiste Pin 1 → VOUT/VREF, 2 → IO4, 3 → IO7, 5 → IO2, 6 → IO5, 7 → GND, 8 → IO6, Pin 4 offen;
erste Leiste Pin 4 → IO3 (Reset). Konfiguration `tools/jtag/pxa.cfg`, OpenOCD 0.12.0, Bus Pirate im
CMSIS-DAP-Binärmodus.

Regeln, die sich bewährt haben:
- Vor jedem Test die Pegel nur lesen; nur treiben, wenn das Gerät sichtbar läuft.
- Reset nur Low ziehen oder loslassen, nie High treiben. Die 5-V-Stifte nie an den Bus Pirate.
- Solange 3,3 V des Geräts an VOUT/VREF liegen, am Bus Pirate kein `W` schalten.
- Im CMSIS-DAP-Modus nichts ans Terminal des Bus Pirate senden; nach dem Umschalten einige Sekunden warten.
- Der Prozessor lässt sich nur mit Reset anhalten (`reset halt`). **Nach einem Start unter dem Debugger kommt
  das Netzwerk nicht hoch** – für Funktionstests von Hand aus- und einschalten.

## 4. Wie das Gerät startet

1. **Bootloader** (im Flash ab 0): initialisiert Speicher, Grafik, Netzwerk; schreibt sein Protokoll auf die
   Debug-Konsole. Bei „press any key to enter monitor program ..." führt ein Tastendruck in das Monitorprogramm.
2. Er sucht **`nk.bin` im Hauptverzeichnis der CF-Karte** (`\CfDisk\nk.bin`). Ist sie da, lädt und startet er sie.
3. Sonst lädt er das Abbild aus dem **Flash** (Container ab 0x100000, Abbild ab 0x100100, 15 MB), prüft die
   Summe und startet es.
4. **Windows CE** lädt Treiber, liest die Registry aus dem Flash, holt per DHCP eine Adresse.
5. **`cflaunch.exe`** wartet auf Karte und Netzwerk und startet dann die Programme aus
   `HKEY_LOCAL_MACHINE\CFLaunch`, Einträge `startpath00` … `startpath09`.
   - `startpath00 = \windows\AppStarter.exe` (ab Werk): richtet die Karte ein (legt u. a. `\CfDisk\cfroot` an)
     und startet `OPCRegister`, `mona` und die Visualisierung `PROVISIT` mit dem Demo-Projekt.
   - `startpath01 = \CfDisk\cfroot\webs\panel.exe` (**von uns eingetragen**, siehe Abschnitt 7).

### Monitorprogramm („CP3 System Monitor")
| Nur lesen | `a` Karteninfo, `i` Flash-Kennung, `o` Dateisystem, `r` Kartentupel, `s` Sektoren, `t` Clusterkette, `d` Speicher anzeigen, `?` Hilfe |
|---|---|
| Starten | `f` aus dem Flash, `l` von der Karte, `z` gepacktes Abbild aus dem Flash |
| **Schreiben** | `p` Firmware von der Karte, `q` Firmware übers Netz, `u` Werks-Registry, `v` Register setzen, `w` Speicher schreiben |
| Ungeprüft | `c` Konfigurationsmenü, `h` Hardwaretest |

Benutzt wurden bisher `a`, `i`, `o` und `f`. Die schreibenden Befehle nur nach bewusster Entscheidung.
**`f` ist der Rettungsweg**, wenn ein Start von der Karte hängt.

## 5. Sicherungen

- `firmware/cp312-flash.bin` – kompletter Flash, 32 MB, über JTAG gelesen. Für das Betriebssystem-Abbild
  bewiesen bitgenau: Die Summe über das Abbild ergibt 0x19B7778D, denselben Wert meldet der Bootloader bei
  jedem Start. Einzelheiten und Aufbau: `research/FLASH_ANALYSE.md`.
- `firmware/rom-entpackt/` – alle 145 Module und 130 Dateien des Abbilds, `research/rom_inhalt.txt` die Liste.
- `cf-image/cp312-original.img` – Abbild der Original-CF-Karte (vor allen Änderungen), mit Prüfsumme.
- `research/seriell/` – Mitschnitte der Konsolen, darunter die vollständigen Startprotokolle.

## 6. Start von der CF-Karte (`firmware/nk-test/`)

Ergebnis vom 25.12.2026: Der Bootloader startet ein Windows-CE-Abbild von der Karte, **ohne das Flash zu
verändern**, wenn es im Paketformat „B000FF" vorliegt.
- Rohes Abbild (`nk.bin`): wird geladen, der Kern bleibt aber stehen, weil die Abbildgröße mit 0 MB ankommt.
- Paketformat (`nk_paket.bin`, erzeugt mit `pack_nk.py`): startet vollständig.
- Zurzeit liegt die unveränderte Kopie des Originals als `\CfDisk\nk.bin` auf der Karte. Löschen oder
  Umbenennen stellt den Start aus dem Flash wieder her.

Damit lassen sich veränderte Abbilder gefahrlos ausprobieren. Ein Linux wäre grundsätzlich denkbar, bräuchte
aber einen eigenen Vorspann und eine eigene Hardwarebeschreibung; nicht begonnen.

## 7. Eigene Software (`tools/`)

- **Compiler:** CeGCC mingw32ce 0.59.1 (GCC 4.4.0) in `tools/cegcc/opt/`, dazu zwei alte 32-Bit-Bibliotheken in
  `tools/cegcc/lib32/`. Aufruf und Herkunft: `tools/LIESMICH.md`. Am System ist nichts installiert.
- **`hallo.exe`:** Testprogramm, läuft auf dem Gerät.
- **`view.exe`:** VNC-Betrachter (VNCView, MIT-Lizenz) mit drei Anpassungen; gebaut, auf dem Gerät nie getestet.
- **`panel.exe`:** eigener MQTT-Client, 12 Tasten im Vollbild. Beschreibung und Themen:
  `tools/panel/LIESMICH.md`. Läuft auf dem Gerät, startet automatisch, verbunden mit dem eigenen
  MQTT-Broker.

Programme kommen per FTP nach `/webs/` und liegen dann unter `\CfDisk\cfroot\webs\`. Eine laufende `.exe`
lässt sich nicht überschreiben; erst beenden.

## 8. Änderungen am Gerät gegenüber dem Auslieferungszustand

| Wo | Was | Rückweg |
|---|---|---|
| Hauptplatine | Widerstandsnetzwerk N4 nachgelötet | – |
| Registry (im Flash) | `HKLM\CFLaunch\startpath01 = \CfDisk\cfroot\webs\panel.exe` | Eintrag löschen und Registry sichern; oder Monitor `u` |
| CF-Karte, `\CfDisk\nk.bin` | Kopie des Original-Abbilds im Paketformat | Datei löschen |
| CF-Karte, `\CfDisk\cfroot\webs\` | `test.htm`, `hallo.exe`, `view.exe`, `panel.exe`, `panel.ini` | Dateien löschen |

Das Betriebssystem und der Bootloader im Flash sind unverändert.

## 9. Offene Punkte

- Das Panel meldet sich seit 25.12.2026 am eigenen Broker an (mit Benutzer und Passwort). Die Belegung der
  Tasten und die Automationen in Home Assistant stehen aus.
- Panel: Zeilenumbruch für lange Beschriftungen, weitere Anzeigen, Abdunkeln; Diagnosemeldungen noch enthalten.
- Batterie anschließen und prüfen, ob die Uhr hält.
- Feste Adresse im Router für das Gerät.
- Ungeklärt: Zählrichtung der 4-poligen Leiste; Pin 5 der ersten Leiste; COM2; Funktion von Folientaste 4;
  Monitorbefehle `c` und `h`; Ports 1962 und 4777; warum das Display bei den ersten Starts dunkel blieb;
  der kurze Versorgungseinbruch nach dem Löten; Dauerhaltbarkeit der Lötstelle N4.
- Nicht entschlüsselt (bewusst): `mona_user.ini`, `mona_default.ini`.

## 10. Ordner

| Ordner | Inhalt |
|---|---|
| **`research/CHRONIK.md`** | **Chronik aller Befunde und Messungen, mit Fotoverzeichnis. Hier steht alles im Einzelnen.** |
| `research/FLASH_ANALYSE.md` | Flash-Sicherung: Vorgehen, Aufbau, entpacktes Abbild, Bootloader |
| `research/BEFUND-software.md` | früher Software-Befund (CF-Karte, Handbücher), Stand 24.12.2026 |
| `research/rom_inhalt.txt` | Liste der 145 Module und 130 Dateien im Windows-CE-Abbild |
| `research/seriell/` | Mitschnitte von X4 und der Debug-Konsole, darunter vollständige Startprotokolle |
| `bilder/` | `hero.jpg` (Titelbild, verkleinert aus `13_betrieb/20261225_084745.jpg`), `hauptplatine.jpg` (verkleinert aus `01_…/20261217_222909.jpg`); eigene Fotos nach Baugruppen; `bilder/10_analyse/` markierte Bilder (Pinbelegungen, Kugeln, Widerstandsnetzwerke) |
| `tools/` | eigene Programme, JTAG-Skripte, `pack_nk.py`; Anleitung in `tools/LIESMICH.md` |
| [`QUELLEN.md`](QUELLEN.md) | benutzte Herstellerunterlagen und Werkzeuge |
| [`TODO.md`](TODO.md) | offene Punkte |
| `_config.yml`, `index.md` | Startseite für GitHub Pages (englisch) |

**Nur lokal, nicht veröffentlicht** (urheberrechtlich geschützt bzw. gerätespezifisch):

| Pfad | Inhalt |
|---|---|
| `firmware/` | Flash-Sicherung, entpacktes Abbild, Registry-Texte, `nk-test/` mit den Abbildern für den Start von der Karte |
| `cf-image/`, `cf-files/` | Abbild und Dateien der Original-CF-Karte |
| `docs/` | Handbücher und Datenblätter |
| `tools/cegcc/` | Compiler und Bibliotheken |
