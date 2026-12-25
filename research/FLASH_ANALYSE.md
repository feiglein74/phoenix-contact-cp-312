# Interner Flash des CP 312 ETH – Auslesung 24.12.2026

> Dateinamen ohne Ordner (`cp312-flash.bin`, `rom-entpackt/`, `teile/` …) liegen im Ordner `firmware/`, der
> **nicht veröffentlicht** wird (Firmware des Herstellers). Die Skripte liegen in `tools/jtag/`.

- `cp312-flash.bin` – 32 MB (0x00000000–0x01FFFFFF), **gültiges Abbild**. SHA-256 in `cp312-flash.sha256`.
- `cp312-flash-pass1.bin`, `cp312-flash-pass2.bin` – die beiden Rohdurchgänge, **an den 512-kB-Grenzen fehlerhaft**, nur zur Nachvollziehbarkeit.
- `teile/` – 1-MB-Teilstücke der Rohdurchgänge. `grenzen/` – Nachlesungen (3×) der ersten 4 kB nach jeder 512-kB-Grenze.
- `openocd_dump.log` – Protokoll der Rohdurchgänge.

## Wie gelesen
OpenOCD 0.12.0 über Bus Pirate 6 (CMSIS-DAP-Modus), JTAG an der zweiten weißen Leiste, `reset halt`, `dump_image`, 1000 kHz, nur lesend. Der Flash (2× Intel 28F128K3C) liegt ab 0x00000000 und spiegelt sich ab 0x02000000.

## Lesefehler an den 512-kB-Grenzen
Bei fortlaufendem Lesen sind die ersten bis zu 0x110 Byte nach jedem Vielfachen von 0x80000 falsch (Daten von einer Nachbaradresse oder Nullen); beide Rohdurchgänge wichen dort voneinander ab (987 Byte), außerhalb dieser Fenster waren sie identisch. Ursache nicht geklärt (Vermutung: obere Adressleitungen ab Bit 19 stellen sich langsam ein).
Abhilfe: vor dem Lesen eines Fensters ein Wort an der Zieladresse lesen und 300 ms warten. So gelesen waren alle 64 Fenster in 3 von 3 Lesungen identisch. `cp312-flash.bin` = Durchgang 1, in dem die ersten 4 kB nach jeder Grenze durch diese Nachlesung ersetzt sind (4033 Byte korrigiert).

## Erster Überblick (nicht weiter analysiert)
- 0x00000000: Sprung nach 0x1000, Signatur „ECEC“ bei 0x40, Bootloader für CP3xx (Texte: BOOTP/DHCP, Auto Boot, Bootloader-Update).
- 0x00100000: Kopf „CP 312 ETH Firmware Container“; darin Windows CE 4.2, Plattform „Tesipan_MonA“.
- Belegt bis etwa 0x01680000, danach bis zum Ende 0xFF (leer).

## Analyse des Abbilds (24.12.2026)

### Aufbau
| Adresse | Inhalt |
|---|---|
| 0x00000000 | Bootloader „Microsoft Windows CE Ethernet Bootloader … for TESIPAN PXA255“, Baudatum 19.06.2006 |
| 0x00080000 | Datenbereich mit UTF-16-Einträgen (u. a. „VisItWce.RuntimeSync“), vermutlich gespeicherte Registry |
| 0x00100000 | Kopf „CP 312 ETH Firmware Container“, Version „1.41“, Datum „27.10.06“, Kennung „CP312“ |
| 0x00100100 | Windows-CE-Abbild (ROM-Signatur „ECEC“ bei +0x40) |
| um 0x01100000 | zweite Kopie des Bootloaders im Container |

### Windows-CE-Abbild
- ROMHDR in der Datei bei 0x1048C6C: physfirst 0x80000000, physlast 0x80F4AC18 (≈ 15,3 MB), 145 Module, 130 Dateien, RAM 0x8C120000–0x8CE00000. Module datiert 27.10.2006.
- Vollständige Liste: `rom_inhalt.txt` (erzeugt mit eigenem Skript aus ROMHDR/TOC). Dass Kopf und alle 275 Einträge sauber lesbar sind, spricht für ein fehlerfreies Abbild; die Container-Prüfsumme ist noch nicht nachgerechnet.
- Vorhanden: Explorer-Oberfläche (`explorer.exe`, Systemsteuerung), `cmd.exe`, `RegEdit.exe`, FTP-Server (`ftpd.dll` über `services.exe`), ActiveSync-Teile (`repllog.exe`, `rapisrv.exe`, `udp2tcp.exe`), CAB-Installer (`wceload.exe`), Pocket Word, MFC/ATL-Laufzeit (`mfcce400.dll`, `atlce400.dll`), DCOM, USB-Tastatur/-Maus und USB-Massenspeicher, Netzwerk-Werkzeuge (`ping`, `ipconfig`, `net`).
- Anwendungen des Herstellers: `ProVisIt.exe` (Visualisierung), `PcosOpc.exe` (OPC-Server), `ext_proc_1/2/4.exe`, `mona.exe`, `servicetool.exe`, `cflaunch.exe`, `AppStarter.exe`, `selectddi.exe`, `flashman.exe`, `EthEeprom.exe`, Startbild `PxC_800x600.bmp`.
- Treiber: `sed1386.dll` und `sa2video.dll` (Grafik), `touch.dll`, `lan91c111.dll`, `xsc1bd_serial.dll`, `ibsdrv.dll` (INTERBUS), `pcmcia.dll`, `atadisk.dll`.
- **Nicht vorhanden:** RDP-Client (kein `cetsc.exe`/`mstscax.dll`), Browser-Programm (IE-Bibliotheken `shdocvw`, `wininet`, `urlmon`, `msxml3`, `vbscript` sind da, aber kein `iexplore.exe`/`iesample.exe` und kein `jscript.dll`), Webserver, Telnet-Server.
- 104 der 130 Dateien sind komprimiert abgelegt (Windows-CE-ROM-Kompression) und noch nicht entpackt, darunter `initdb.ini`, `default.fdf` (Registry) und `mona_default.ini`.

### Bootloader (aus den Meldungstexten)
Textausgabe beim Start (Initialisierung, RAM-Test, „press any key to enter monitor program“), Normal-/Diagnosemodus über „Keycode“, Start von internem Flash oder CF (`nk.bin`), Update über Container-Datei (`.ctn`) von Karte oder Ethernet mit Prüfung von Hardware-Kennung und CRC, Grafik abhängig von „DisplID“ (SED1386 oder PXA-intern). Serielle Schnittstelle und Baudrate noch nicht aus dem Code bestimmt.

### Bereich 0x00080000 = gespeicherte Registry (unkomprimiert lesbar)
262 kB belegt. Alle lesbaren Texte in Reihenfolge: `bereich_0x80000_texte.txt` (5484 Einträge; Schlüssel und Werte stehen nacheinander, die Zuordnung Schlüssel↔Wert ist daraus nur nach Lage abgelesen, nicht aus der Binärstruktur dekodiert).
- Startreihenfolge (`init`): Launch25 `selectddi.exe`, Launch40 `matrixscanner.exe`, Launch50 `explorer.exe`, Launch60 `services.exe`, Launch90 `cflaunch.exe`. Unter „CFLaunch“ steht als Startpfad `\windows\AppStarter.exe`.
- Grafik: `System\GDI\Drivers` → `sed1386.dll`; Profile `Drivers\Display\SED1386_121_TFT` und `SED1386_151_TFT` (Breite, Höhe, Bpp, Rotation). Hintergrundbild `\Windows\PxC_800x600.bmp`.
- Netzwerk (`Comm\LAN90001\Parms\TcpIp`): IpAddress 10.225.96.10, Subnetmask 255.255.255.0, Gateway 0.0.0.0; zusätzlich gespeicherte DHCP-Werte 10.1.1.40 / 10.1.1.199, Domain-Einträge „fritz.box“ und „lan“. Ob DHCP ein- oder ausgeschaltet ist, ist aus den Texten nicht ablesbar (Zahlenwert).
- Seriell: Verbindungen „COM1: 57600“ und „COM1: 9600“, ActiveSync-Verbindung „COM1_Suetron“.
- Dienste: `Services\FTPD` (FTPD.Dll), MSMQ.
- Versionen: „MONA V1.41I.45“, „ProVisIT V2.3 Build 39“, ProductId „80855.622 V.103.103.0141.230“. ProVisIt lädt beim Start `\CfDisk\KW_ProVisIt\demo.vwt`.
- Es gibt einen Eintrag „PasswordProtection/Password“ für das Servicetool (Wert hier nicht notiert).

### Entpackte ROM-Dateien: `rom-entpackt/` (24.12.2026)
- Alle 145 Module und 130 Dateien entpackt mit `github.com/KodaSec/wince-extractor` (Python, LZX). Nötige Anpassungen: das Abbild ab 0x100100 als eigene Datei ausgeschnitten, in der Arbeitskopie bei +0x48 den fehlenden ROMHDR-Dateioffset (0x00F48B6C) eingetragen, Aufruf mit `-o 0`, Tippfehler `e32_units` → `e32_unit` im Skript behoben. Das Original `cp312-flash.bin` wurde nicht verändert.
- Kontrolle: alle 130 Dateien haben die im Inhaltsverzeichnis genannte Größe; Stichproben (`PxC_800x600.bmp` 800×600, Schriften, `explorer.exe`/`nk.exe` als „PE32 … Windows CE 4.20, ARMv4“) werden korrekt erkannt. Die Module sind aus ROM-Abschnitten wieder zusammengesetzt; ob sie so lauffähig wären, ist nicht geprüft.
- `mona_default.ini` ist wie `mona_user.ini` auf der CF-Karte verschleiert (gleicher Anfang) und wurde nicht entschlüsselt. `default.fdf` ist die Werks-Registry in Binärform.
- Aus den Programmtexten:
  - `selectddi.exe`: prüft per „CheckSED“, ob der Epson-Grafikbaustein vorhanden ist, und trägt dann `sed1386.dll` oder `sa2video.dll` (PXA-interne Grafik) als Treiber ein; gibt „DisplID = %d“ aus.
  - `cflaunch.exe`: wartet auf `\CfDisk`, auf eine IP-Adresse an LAN90001 und öffnet `\CfDisk\cflaunch.tst`; kalibriert den Touch, wenn keine Kalibrierdaten vorhanden sind; startet danach die unter „CFLaunch/startpathNN“ eingetragenen Programme.
  - `AppStarter.exe`: kopiert `visit.ini` von der Karte, prüft auf „IBS G4 Master“ (INTERBUS-Karte) und startet ProVisIt/OPC, ohne Projekt die Demo.

### Serielle Schnittstelle des Bootloaders (aus dem Code, 24.12.2026)
Disassembliert mit capstone, Bootloader-Abbild `cp312-bootloader.bin`.
- **Einstellung:** Die Startroutine (0x1870–0x1980) initialisiert alle drei UARTs des PXA255 gleich: LCR=0x80, Teiler DLL=0x18 (24), DLH=0, dann LCR=0x03, FCR=0x07, UART-Enable. Teiler 24 bei 14,7456 MHz → **38400 Baud, 8N1**.
- **Port der Startmeldungen:** Bei 0x1984 liest der Code ein Byte an 0xA0F30319 (RAM). Ist es 0xA5 → Ausgabe auf **BTUART** (0x40200000), sonst auf **STUART** (0x40700000). Darüber läuft der Text ab „*******Beginning System Initialization*******“. Der FFUART (0x40100000) wird initialisiert, aber von diesen frühen Ausgaberoutinen (0x1990–0x2180) nicht benutzt.
- **Pins** (GAFR1_L = 0x699A8058, Tabelle bei 0x1568): FFUART GPIO34 RXD / GPIO39 TXD (+CTS 35, DTR 40, RTS 41); BTUART GPIO42 RXD / GPIO43 TXD (+CTS 44, RTS 45); STUART GPIO46 RXD / GPIO47 TXD.
- **Offen:** auf welchen Stecker der Platine STUART und BTUART geführt sind; welche Schnittstelle die spätere Stufe des Bootloaders (C-Teil, „press any key to enter monitor program“) benutzt – dort habe ich keine UART-Adresse als Konstante gefunden.
- Bezug zu den alten Mitschnitten in `research/seriell/`: bei 38400 Baud kamen dort 4× 0xFF bzw. 1× 0x00, kein Text → vermutlich am falschen Anschluss gemessen.

## Nachträge 25.12.2026

- **Prüfsumme nachgerechnet:** 32-Bit-Summe über die 0x3D2B07 Doppelwörter ab 0x100100 = 0x19B7778D, identisch mit
  der Meldung des Bootloaders („CHECKSUM OK dwCRCRam=19B7778D"). Das Betriebssystem-Abbild in `cp312-flash.bin` ist
  damit bitgenau gesichert. (Oben stand noch „Container-Prüfsumme nicht nachgerechnet".)
- **`nk-test/`:** `nk.bin` = rohes Abbild (ab 0x100100, 16 034 844 Byte); `nk_paket.bin` = dasselbe im Paketformat
  „B000FF"; `pack_nk.py` erzeugt das Paket. Nur das Paketformat startet von der CF-Karte vollständig
  (als `\CfDisk\nk.bin`). Einzelheiten: `../README.md` Abschnitt 6 und `../research/CHRONIK.md`.
- **Bootloader:** Die Debug-Konsole (STUART, 38400 Baud) liegt auf der 4-poligen PicoBlade-Leiste; der Bootloader
  hat ein Monitorprogramm (Befehlsliste in `../README.md` Abschnitt 4).
- **Autostart:** `cflaunch.exe` liest `HKLM\CFLaunch\startpath00…09`; `AppStarter.exe` startet OPCRegister, mona
  und PROVISIT (Ablauf in `../research/CHRONIK.md`).
- `hold.tcl` und `toggle.tcl`: halten bzw. schalten ein Adressbit über JTAG, zum Messen mit dem Multimeter.
