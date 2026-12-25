# Werkzeuge: Compiler für Windows CE (ARM), eigene Programme, JTAG-Skripte – Stand 25.12.2026

## Was hier liegt

| Pfad | Inhalt |
|---|---|
| `panel/` | eigener MQTT-Client für das Gerät (`panel.c`, `mqtt.h`), Beschreibung in `panel/LIESMICH.md` |
| `hallo/hallo.c` | Testprogramm mit einem Meldungsfenster |
| `vncview/` | VNCView (github.com/wolfgangB33r/VNCView, MIT-Lizenz, Stand a4970f0 vom 22.09.2016) mit drei Anpassungen für Windows CE 4.2; die Änderungen allein stehen in `vncview_ce42.patch`: `ctype.h` in `win/conmgr.cpp` ergänzt; Vollbildgröße in `win/ui.cpp` über `GetSystemMetrics` statt `MonitorFromWindow`; `win/Resource.h` als Verweis auf `resource.h` |
| `ergebnis/` | fertige Programme: `hallo.exe`, `panel.exe`, `view.exe` |
| `jtag/` | OpenOCD-Konfiguration `pxa.cfg` und Messskripte (`abits.tcl` Adressbit-Test, `settle.tcl` Einschwingzeit, `hold.tcl`/`toggle.tcl` Adressbit halten bzw. umschalten) |
| `pack_nk.py` | packt ein rohes Windows-CE-Abbild ins Paketformat „B000FF" für den Start von der CF-Karte |
| `cegcc/` | **nicht im Repository:** der Compiler und seine Bibliotheken, siehe unten |

## Compiler einrichten (`cegcc/`, nicht im Repository)

- `cegcc/opt/mingw32ce/` – CeGCC „mingw32ce" 0.59.1 (GCC 4.4.0, 32-Bit-Linux-Programme), entpackt aus
  `mingw32ce-0.59.1.tar.bz2` (SourceForge-Projekt cegcc, SHA-256
  `dd7e08204330323fb392b83aeb16abdf9d165eeebd9bcb93dc7f9560b8027470`). Das Archiv enthält den Pfad `opt/mingw32ce/`.
- `cegcc/lib32/` – `libmpfr.so.1` und `libgmp.so.3` (32 Bit), aus den Debian-Archivpaketen
  `libmpfr1ldbl_2.3.1.dfsg.1-2_i386.deb` und `libgmp3c2_4.3.2+dfsg-1_i386.deb` (archive.debian.org) mit
  `dpkg-deb -x` entpackt und aus `usr/lib/` hierher kopiert. Der Compiler braucht sie; am System wird nichts
  installiert. Voraussetzung ist ein Linux, das 32-Bit-Programme ausführt.

## Aufruf des Compilers

    W=$PWD/tools   # vom Projektordner aus
    export PATH=$W/cegcc/opt/mingw32ce/bin:$PATH LD_LIBRARY_PATH=$W/cegcc/lib32
    arm-mingw32ce-gcc -O2 -o hallo.exe $W/hallo/hallo.c

Eine Meldung „ld.so: … cannot be preloaded … wrong ELF class" bei jedem Aufruf ist harmlos (eine
64-Bit-Vorladebibliothek des Rechners passt nicht zu 32-Bit-Programmen).

## VNCView bauen

    cd $W/vncview
    for f in view.cpp vnc.cpp win/*.cpp; do arm-mingw32ce-g++ -w -c -O2 -DUNICODE -D_UNICODE -I win -o $(basename ${f%.*}).o $f; done
    arm-mingw32ce-gcc -w -c -O2 -o d3des.o d3des.c
    (cd win && arm-mingw32ce-windres -I . -o ../res.o view.rc)
    arm-mingw32ce-g++ -static-libgcc -o view.exe *.o -lws2 && arm-mingw32ce-strip view.exe

## Geprüft / nicht geprüft

- `view.exe` ist ein PE-Programm für Windows CE, ARMv4, und braucht nur `COREDLL` und `WS2`.
  Alle 69 aus COREDLL benötigten Funktionen stehen in der Exportliste der `coredll.dll` aus dem Flash-Abbild
  (`firmware/rom-entpackt/coredll.dll`); `ws2.dll` ist im Abbild vorhanden.
- **Nicht geprüft:** ob das Programm auf dem Gerät startet und ob es mit einem VNC-Server zusammenarbeitet.
  Aufruf laut Liesmich des Autors: `view.exe -F -R -P passwort adresse` (`-F` Vollbild, `-R` neu verbinden).
