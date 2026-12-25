# Chronik und Fotoverzeichnis – Phoenix Contact CP 312 ETH (2730682)

> Arbeitsprotokoll in zeitlicher Reihenfolge: erst das Verzeichnis der Fotos in `bilder/`, dann alle Messungen,
> Vermutungen und Ergebnisse, wie sie entstanden sind – auch die Irrwege. Die Zusammenfassung steht in
> `../README.md`. Diese Datei hieß bis 25.12.2026 `fotos/INDEX.md`; Ordnernamen im Text wurden auf die jetzige
> Struktur umgeschrieben (`bilder/`, `research/`, `tools/`, `firmware/`, `docs/`).

Originale, Dateinamen unverändert (Aufnahmezeit). Gesichtet am 18.12.2026.

## 01_hauptplatine_uebersicht
| Datei | Inhalt |
|---|---|
| 20261217_222909.jpg | Gesamtansicht Hauptplatine Sütron 11772.020 (Aufkleber „Typ 76772.031“, „GPR xxxxxxx“), INTERBUS-Karte abgenommen, CF-Karte steckt |
| 20261217_222910.jpg | dito, zweite Aufnahme |

## 02_hauptplatine_details
| Datei | Inhalt |
|---|---|
| 20261217_222921.jpg | Anschlüsse unten links: USB-B (Device), 2× USB-A (Host), Sub-D 9 RS232 (X4), Aufdruck „11772.020 BS SUETRON“, Loch „GND“ |
| 20261217_222925.jpg | CF-Slot, Xilinx-FPGA (PX000010), PXA255, Steckplatz INTERBUS-Karte, SMSC LAN91C111 |
| 20261217_222926.jpg | dito, andere Belichtung |
| 20261217_222930.jpg | Schräg: SDRAM/Flash oben, **2×10-Wannenstecker an der oberen Kante** (Funktion unklar, Pin 1/3/5 = GND), Xilinx, PXA255 |
| 20261217_222934.jpg | Anschlüsse unten links, schräg |
| 20261217_222937.jpg | Netzteilbereich: 4× 220 µF/50 V, Spulen 330/220, Reset-Taster, roter Kondensator, Versorgungsklemme X1 |

## 03_zusatzplatine_11744
| Datei | Inhalt |
|---|---|
| 20261217_222915.jpg | Zusatzplatine 11744.060 (Aufkleber 76744.030 / xxxxxxxx): LM2673S-12 (12 V), 2× ALVC164245, Stecker zur Hauptplatine |
| 20261217_222916.jpg | dito |
| 20261217_222941.jpg | Nahaufnahme, Messlöcher „3.3V“ und „5V“, Elko 470 µF/16 V, Spule 330 |

## 04_interbus_master
| Datei | Inhalt |
|---|---|
| 20261218_072832.jpg | INTERBUS-Master-Karte montiert, Blende mit LEDs FCRUN, READY/RUN, FAIL, BSA, PF, SYSFAIL und Buchsen PRG, REMOTE |
| 20261218_072839.jpg | Blende Nahaufnahme |
| 20261218_072852.jpg | Karte ausgebaut, Bestückungsseite: Prozessor mit Aufkleber „12/46F“, RECOM RSS-0505 (galv. Trennung), ADM202, Sno. 20000xxxxx, MGC-Lizenzaufkleber (Firmware-RTOS) |
| 20261218_072855.jpg | dito, andere Lage |
| 20261218_072858.jpg | dito |
| 20261218_072859.jpg | dito |

## 05_rahmen_typenschild_schalter
| Datei | Inhalt |
|---|---|
| 20261218_072940.jpg | Rückwand/Rahmen komplett: Beschriftung X1–X10, Typenschild |
| 20261218_072941.jpg | dito |
| 20261218_072945.jpg | X4 (RS232), X3, X2, Reset, X1 (⏚ / 0V / +24VDC), WinCE-.NET-4.2-Pro-Lizenzaufkleber, MAC 00-A0-45-xx-xx-xx |
| 20261218_072947.jpg | dito, nah |
| 20261218_072951.jpg | Betriebsartenschalter Run / Stop / Reset (SPS) |
| 20261218_072952.jpg | dito |

## Typenschild (aus 072940)
Typ 2730682 · CP312 ETH · HW/SW 00/103 · Un 24 V DC · In 0,8 A · MAC 00-A0-45-xx-xx-xx · Nr. xxxxxxxx

## 06_interbus_master_unterseite
| Datei | Inhalt |
|---|---|
| 20261218_140253.jpg | INTERBUS-Karte Gegenseite: Motorola MC68332ACAG20 (CPU), 2× Samsung SRAM, Buchsen PRG/REMOTE, LED-Reihe, roter 2×5-Stecker |
| 20261218_140254.jpg | dito |
| 20261218_140256.jpg | dito |

## 07_hauptplatine_unterseite
| Datei | Inhalt |
|---|---|
| 20261218_140627.jpg | Unterseite 11772.020 gesamt: **Epson S1D13806F00A2 (Display-Controller)**, 4× ZMD UL634H256SC (nvSRAM, Retain), MAX3232 (RS232), LVC16245, grünes Folienkabel (Fronttastatur), J4 mit 5 schwarzen Adern, Übertrager „DIGI U6.A“ (LAN) |
| 20261218_140631.jpg | Nah: J4 (5-polig, schwarze Adern), Folienkabel, ZMD-nvSRAM, Loch „GND“ |
| 20261218_140634.jpg | Folienkabel-Stecker, Rand |
| 20261218_140638.jpg | Epson S1D13806, **LM2673S-3.3** und **LM2679S-5.0** (3,3/5-V-Regler), gelbe Polyfuse PX250 (Eingangssicherung), Unterseite 11744.060 mit grauem Flachkabel zum Display und 5-poligem Stecker (schwarze Adern) |
| 20261218_140639.jpg | dito |
| 20261218_140642.jpg | Regler LM2673S-3.3 / LM2679S-5.0, Polyfuse, Nah |
| 20261218_140700.jpg | Lötseite Aufdruck „SUETRON 11772.020 LS“, „031“, 2×5-Lötpunkte (bedrahtetes Bauteil der Oberseite) |
| 20261218_140703.jpg | dito |
| 20261218_140729.jpg | Schräg: Kante mit RJ45, Kabel |

## 08_display_kabel
| Datei | Inhalt |
|---|---|
| 20261218_140648(0).jpg | Kabelführung: graues Flachkabel 11744 → Display, schwarze Adern |
| 20261218_140648.jpg | dito, Unterseite 11744.060 mit 5-poligem Stecker |
| 20261218_140656.jpg | Kabel, Unterseite Hauptplatine mit ZMD-nvSRAM |
| 20261218_140810.jpg | Display-Rückseite: LG.Philips **LB121S02 (A2)**, Aufkleber 6091L-0152C 050411 JPP |
| 20261218_140815.jpg | Typenschild LB121S02 (A2), LG.Philips LCD |
| 20261218_140816.jpg | dito |

## 09_inverter_touch_panel
| Datei | Inhalt |
|---|---|
| 20261218_150554.jpg | Touch-Folie: oranges Flexkabel mit 4-poligem Stecker (→ schwarzes 4-adriges Kabel → J4 Hauptplatine) |
| 20261218_150555.jpg | dito |
| 20261218_151034.jpg | **CCFL-Inverter TDK CXA-0217** (Platine PCU-P027A, Controller TL1451): CN1 Eingang (schwarze Adern → 11744), CN2/CN3 Hochspannung zu den Röhren (rosa/weiß) |
| 20261218_151036.jpg | Inverter, andere Seite, TDK-Logo, 2. Röhrenstecker |
| 20261218_151037.jpg | Inverter im Gehäuse |
| 20261218_151038.jpg | dito |
| 20261218_151041.jpg | Panel-Rand, Source-Platine |
| 20261218_151044.jpg | Panel „LB121S02-A2 (Source PWB)“ |
| 20261218_151047.jpg | Panel-Flexkabel 6B50L-0064A |
| 20261218_151050.jpg | Panel-Anschluss (41-polig) |

## 10_analyse
| Datei | Inhalt |
|---|---|
| xilinx_tq144_jtag_pins.png | Ausschnitt aus 20261217_222925.jpg, Xilinx **XCR3128XL** (CoolRunner-XPLA3-CPLD, TQ144, -10C, Typ unter Aufkleber PX000010 abgelesen) mit markierten JTAG-Pins laut Datenblatt DS016 Tab. 4: 4 TDI, 20 TMS, 89 TCK, 104 TDO, 13 PORT_EN. Noch nicht durchgemessen. |

## JTAG – Stand 23.12.2026
- **Weiße 8-polige Steckerleiste** neben dem Betriebsartenschalter (oben links auf 20261217_222925.jpg, neben UCB1400): Durchgang gemessen zu XCR3128XL **TDI (Pin 4), TMS (Pin 20), TCK (Pin 89)** → das ist der JTAG-Anschluss. Welcher Steckerpin welches Signal trägt, ist noch nicht notiert.
- Offen: TDO (Pin 104), PORT_EN (Pin 13), GND, 3,3 V, restliche Pins; ob der PXA255 in derselben Kette hängt.
- Raster: JST ZH (1,5 mm) passt nicht (7-poliger ZH-Stecker passt knapp nicht auf die 8-polige Leiste) → vermutlich 1,25 mm (Molex PicoBlade o. ä.), noch nicht mit passendem Stecker bestätigt.
- 2×10-Wannenstecker: nur die ersten 3 Pins der oberen Reihe sind GND, passt zu keinem Standard-JTAG; nach obiger Messung nicht der JTAG-Anschluss, Funktion weiter unklar.

### Belegung weiße 8-polige Leiste (1,25 mm, Molex-PicoBlade-Stecker passt) – Messung 24.12.2026
Zählung: Pin 1 = Ende zu den 4 LEDs / zur Platinenkante, Pin 8 = Ende zum CF-Slot.

| Pin | Signal | Nachweis |
|---|---|---|
| 1 | **5 V** | gemessen (Bus Pirate VREF zeigt 5 V) |
| 2 | **TDO** (10-kΩ-Pull-up nach 3,3 V) | IDCODE 0x0488B093 per Bus Pirate gelesen, 24.12.2026; kein direkter Durchgang zu XCR3128XL Pin 104 gemessen (evtl. gepuffert) |
| 3 | TDI | Durchgang zu XCR3128XL Pin 4 (Korrektur 24.12.2026) |
| 4 | Reset, Low-aktiv | folgt Reset-Taster; Low ziehen per Bus Pirate löst Reset aus |
| 5 | unbekannt (TDO-Kandidat) | |
| 6 | TMS | Durchgang zu XCR3128XL Pin 20, nachgemessen |
| 7 | GND | gemessen, 0,11 Ω |
| 8 | TCK | Durchgang zu XCR3128XL Pin 89, nachgemessen |

Hinweis: In den Messnotizen weiter unten steht Pin 3 noch als „unbekannt/PORT_EN-Vermutung" und Pin 2 als TDI; gültig ist diese Tabelle. TDI, TMS und TCK verhalten sich gleich: im Betrieb hart Low, im Reset 3,2 V.

Achtung: Pin 1 führt 5 V, die JTAG-Pegel von CPLD/PXA255 sind 3,3 V – Pin 1 nicht als Pegelreferenz für einen Adapter verwenden.

Ruhepegel an der Leiste (Gerät an, am Bus Pirate abgelesen, 24.12.2026): Pin 2 (TDI) 3,2 V · Pin 3 0 V · Pin 4 2,7 V · Pin 5 2,7 V · Pin 6 (TMS) 0 V · Pin 8 (TCK) 0 V → 3,3-V-Bus. Vermutung, ungeprüft: Pin 3 = PORT_EN (Pull-down).

Bus Pirate 6 an der Leiste, 24.12.2026 (IO0=Pin 2, IO1=Pin 3, IO2=Pin 4, IO3=Pin 5, IO4=Pin 6, IO5=Pin 8, GND=Pin 7, Pin 1 offen, VOUT 3,3 V nur als Referenz):
- `bluetag jtag -c 6` zweimal: kein Gerät gefunden. Hand-TAP im DIO-Mode (TMS=IO4, TCK=IO5): Pin 3 konstant 0, Pin 4/5 konstant 1.
- **Nicht aussagekräftig:** Pin 3, 6 (TMS) und 8 (TCK) liegen hart auf 0 V. Mit 10-kΩ-Pull-up des BP bleiben sie auf 0,0 V; aktiv High getrieben erreichen sie nur 0,2 V bei ca. 17 mA (≈ 12 Ω gegen GND). TMS/TCK haben die Bausteine also nie erreicht.
- Offen: Kurzschluss im selbst gecrimpten Kabel (Pin 6/7/8 liegen nebeneinander, 7 = GND) oder Leitungen auf der Platine tatsächlich auf GND bzw. aktiv Low getrieben. Die Ruhepegel 0 V für Pin 6/8 von oben sind deshalb ungesichert.
- Pin 4/5: 2,7 V bei abgeschaltetem BP, 3,2 V bei eingeschalteter BP-Referenz → schwache Pull-ups auf der Platine.
- Widerstandsmessung, Gerät aus, Kabel gesteckt (24.12.2026): Pin 3, 6 und 8 jeweils **10 kΩ** gegen Pin 7; Pin 7 gegen GND 0,11 Ω. Kein Kurzschluss in Kabel oder Platine. Im Betrieb liegen dieselben Leitungen bei ≈ 12 Ω gegen GND → werden bei eingeschaltetem Gerät aktiv auf Low gehalten (Quelle noch unbekannt).
- Pegel bei gedrücktem Reset-Taster (BP6, 24.12.2026, ohne BP-Pull-ups): Pin 2 3,2 V · **Pin 3 3,2 V** · **Pin 4 0,0 V** (auch mit 10-kΩ-Pull-up 0,0 V) · Pin 5 3,2 V · **Pin 6 (TMS) 3,2 V** · **Pin 8 (TCK) 3,2 V**. Im Betrieb dagegen Pin 3/6/8 = 0 V, Pin 4 = High. → Pin 4 folgt dem Reset-Taster (Reset-Leitung, Low-aktiv). Pin 3/6/8 sind im Reset High trotz 10 kΩ nach GND, werden also auch dann von einem Baustein getrieben oder kräftig hochgezogen.
- Reset gedrückt, TCK (Pin 8) per BP auf Low gezogen: geht auf 0,0 V, nach Loslassen wieder 3,2 V → im Reset ist TCK nur hochgezogen, nicht getrieben; Takten ist im Reset möglich.
- Hand-TAP bei gedrücktem Reset (TMS=IO4, TCK=IO5, 40 Bit nach Shift-DR): Pin 3 konstant 1, Pin 4 konstant 0 (Reset), Pin 5 konstant 1 → kein IDCODE auf Pin 3/4/5. Offen: PORT_EN (CPLD Pin 13) und TDO (Pin 104) noch nicht durchgemessen.
- Reset vom Bus Pirate aus (IO2 = Pin 4 nur Low ziehen `a 2`, loslassen `@ 2`, nie High treiben): funktioniert, Pin 3/6/8 gehen dabei auf 3,2 V wie beim Taster. Nach dem Loslassen ist TCK in 3 von 3 Läufen schon bei der ersten Abfrage nach 40 ms wieder Low und bleibt es (45 s beobachtet). → Pin 3/6/8 folgen der Reset-Leitung praktisch sofort und invertiert; das spricht für Logik auf der Platine, nicht für Software.
- Vermutung, ungeprüft: Pin 3 = PORT_EN des CPLD (invertierter Reset); im Betrieb sind CPLD-Pin 20/89 normale Ausgänge (Low), im Reset JTAG-Eingänge. Dagegen spricht bisher: im Reset kein IDCODE auf Pin 5.
- 24.12.2026: XCR3128XL Pin 104 (TDO) gegen Leiste Pin 2 und Pin 5: jeweils 11,6 MΩ (Angabe „mOhm“, als Megaohm gelesen) → keine direkte Verbindung. TDO des CPLD liegt nicht auf der Leiste. Vermutung, ungeprüft: CPLD-TDO geht weiter zum TDI des PXA255, dessen TDO kommt auf Pin 2 oder 5 zurück.
- 24.12.2026: XCR3128XL Pin 104 (TDO-Pin) laut Leiterbahnverfolgung zum linken IC direkt oberhalb des breiten Steckers (Steckplatz INTERBUS-Karte). Auf 20261217_222925.jpg dort lesbar: links TI-Logo „…55D… / ALVC16…“, rechts „…6K / …245“ (Rest unter Aufkleber „Typ 76772.031“) → sehr wahrscheinlich SN74ALVC164245 (16-Bit-Pegelwandler 3,3 V ↔ 5 V), wie der voll lesbare Baustein „ALVC164245“ daneben. Folgerung: Pin 104 wird im Design als normaler I/O zur INTERBUS-Karte benutzt; JTAG am CPLD wäre dann nur mit PORT_EN = High aktiv. Ob die weiße Leiste ein JTAG-Anschluss ist, ist damit wieder offen.
- 24.12.2026: XCR3128XL Pin 13 (PORT_EN): keine Verbindung nach GND, **10 kΩ gegen 3,3 V** (Pull-up). Pin 12 und 14 haben Durchgang nach GND (laut Datenblatt I/O-Pins, Zählung noch nicht an Pin 3/17 gegengeprüft). Leiste Pin 2 hat ebenfalls 10 kΩ gegen 3,3 V → Verdacht: Pin 2 = PORT_EN, noch nicht durchgemessen.
- 24.12.2026: XCR3128XL Pin 13 (PORT_EN) gegen Leiste Pin 2: keine Verbindung (OL). Pin 13 endet an einem Widerstandsnetzwerk oberhalb des CPLD (10-kΩ-Pull-up nach 3,3 V) → PORT_EN liegt dauerhaft auf High, JTAG am CPLD ist freigeschaltet; PORT_EN ist nicht auf der Leiste. Leiste Pin 2 bleibt unbekannt (eigener 10-kΩ-Pull-up).

### Ergebnis 24.12.2026: weiße Leiste = JTAG des Xilinx XCR3128XL, nur bei gehaltenem Reset
- Bus Pirate 6, DIO-Mode, VOUT 3,3 V als Referenz, Reset über Pin 4 Low gehalten, TAP von Hand getaktet (TMS = Pin 6, TCK = Pin 8, TDI = Pin 3 unbeschaltet High): auf **Pin 2** kommt nach Test-Logic-Reset/Shift-DR zweimal identisch **IDCODE 0x0488B093**, danach nur Einsen. Pin 5 bleibt konstant 1.
- 0x…093 = Herstellercode Xilinx. Eine Drittquelle nennt für den XCR3128XL das Muster 0xX4888XXX; gelesen wurde …488B…, Abweichung in zwei Bits (Bedeutung ungeklärt, evtl. Gehäusecode).
- Nach den 32 Bit folgen nur Einsen → genau ein Baustein in der Kette. **Der PXA255 hängt nicht an dieser Leiste**; sein JTAG ist weiter nicht gefunden.
- Im laufenden Betrieb sind TDI/TMS/TCK hart Low, JTAG geht dann nicht. Pin 5 weiter unbekannt.

### 2×10-Wannenstecker: Rastermaß (Schätzung aus Foto, 24.12.2026)
Aus 20261217_222925.jpg, Maßstab über das SDRAM-Gehäuse (TSOP-54, 22,2 mm lang): 10 Pins einer Reihe spannen ca. 12 mm, Gehäusebreite ca. 17 mm → Raster ca. **1,27 mm**, nicht 2,54 mm wie zuerst angenommen. Noch nicht am Gerät nachgemessen (Reihenabstand ebenfalls offen).

### 2×10-Stecker an der oberen Kante: Bauform (Nahaufnahmen 24.12.2026)
Fotos in `bilder/11_stecker_2x10/`: 20261224_163731.jpg (schräg von oben), 163734 (unscharf), 163753 (frontal in die Öffnung, Markierung „1“ links), 163758 (schräg, Stifte gut sichtbar).
- Stiftleiste im Kragen, 2 × 10 runde Stifte, Raster 1,27 mm (gemessen: Pin 1–10 = 11,4 mm), Reihenabstand aus Foto 163753 ebenfalls ca. 1,27 mm. Hoher Sockel, Kragen mit Aussparungen an den Ecken einer Längsseite, keine Kodiernut in der Mitte.
- Passt nach Form und Maßzeichnung zur Serie **Samtec TFM** (.050" × .050" Header, runde Stifte Ø 0,46 mm, hohe Bauformen bis 11 mm): wäre **TFM-110-xx-S-D**. Nicht bestätigt (kein Herstelleraufdruck gelesen). Kontrollmaße laut Samtec-Datenblatt für 10 Positionen: Außenlänge 15,9 mm, Außenbreite 5,7 mm.
- Gegenstücke laut Samtec: Buchse SFM (Platine), Kabel SFSD (Einzeladern, z. B. SFSD-10-28-G-xx.xx-S, einseitig konfektioniert).

### Zweite weiße 8-polige Leiste (rechts neben dem LAN91C111) – Idee 24.12.2026, noch nicht gemessen
- Auf 20261217_222926.jpg / 222925.jpg: gleiche Bauform und Polzahl wie die JTAG-Leiste des Xilinx, sitzt unterhalb der aufgesteckten Display-Platine (76744.030), rechts neben dem LAN-Baustein SMSC LAN91C111 (nicht am LAN-Port), in Reichweite des PXA255, direkt am Netzteilbereich (Elkos 16 V / 50 V). Daneben ein Einzelwiderstand (Aufdruck soweit lesbar „103“ = 10 kΩ) und ein Vierfach-Widerstandsnetzwerk.
- Vermutung des Nutzers, ungeprüft: JTAG des PXA255. Dafür spricht: gleicher Steckertyp, Widerstände wie bei Pull-ups. Dagegen/offen: Lage am Netzteil, es kann auch eine Versorgungs- oder Service-Schnittstelle sein.
- Vor dem Anschluss des Bus Pirate: alle 8 Pins mit dem Multimeter messen (Gerät aus: Durchgang nach GND; Gerät an: Spannung), weil dort mehr als 5 V anliegen könnten.
- Messung 24.12.2026 (Gerät aus, Zählung wie beim PicoBlade-Kabel der ersten Leiste): **Pin 1 ↔ Messpunkt „3.3V“: 0 Ω** (also 3,3 V statt 5 V wie an der ersten Leiste), **Pin 7 = GND**. Versorgung und Masse liegen damit an denselben Positionen wie bei der Xilinx-JTAG-Leiste. Pins 2–6 und 8 noch nicht gemessen.
- Messung 24.12.2026 (Gerät aus, gegen GND): Pin 2: 2,4 MΩ · Pin 3: 100 kΩ · Pin 4: 5,6 MΩ · Pin 5: 10 kΩ · Pin 6: 100 kΩ · Pin 8: 100 kΩ. Die drei 100-kΩ-Pins (3, 6, 8) liegen auf den Positionen, die an der ersten Leiste TDI, TMS, TCK sind (dort je 10 kΩ). Gegenmessung gegen 3,3 V steht aus (im ausgeschalteten Zustand kann ein Wert gegen GND auch über einen Pull-up und die 3,3-V-Schiene zustande kommen).
- Messung 24.12.2026 (Gerät aus): Pins 2–6 und 8 gegen den 3,3-V-Messpunkt ergeben nach Angabe des Nutzers etwa dieselben Werte wie gegen GND → im ausgeschalteten Zustand nicht unterscheidbar, ob Pull-up oder Pull-down (die 3,3-V-Schiene ist stromlos niederohmig mit GND verbunden). Klärung über Spannungsmessung im Betrieb.
- Pin 4 (zweite Leiste) ↔ Pin 4 (erste Leiste): 2,5 MΩ → keine direkte Verbindung; Pin 4 der zweiten Leiste ist nicht dieselbe Reset-Leitung.
- Messung 24.12.2026 (Gerät an, Multimeter): **Pin 4 führt 5 V**; die übrigen Pins liegen laut Nutzer „bei 3,3 V und darunter“ (Einzelwerte noch nicht notiert). Folge: Ader 4 nicht an den Bus Pirate anschließen (wie Ader 1 offen lassen).
- Bus Pirate 6, 24.12.2026, Gerät an, nur gelesen (VOUT 3,3 V als Referenz, Ader 1 und 4 offen): Ader 2: 0,0 V · Ader 3: 2,9 V · Ader 5: 3,2 V · Ader 6: 2,9 V · Ader 8: 0,0 V. (Ohne VOUT zeigt der BP 2,3 / 2,5 / 2,2 V – Messartefakt der unversorgten Puffer.) Anders als an der Xilinx-Leiste wird hier im Betrieb nichts hart auf Low gehalten.

### Ergebnis 24.12.2026: zweite weiße Leiste = JTAG des PXA255 (im laufenden Betrieb, ohne Reset)
- Hand-TAP mit dem Bus Pirate 6 (Skript `tap3.py`, DIO-Modus, VOUT 3,3 V als Referenz): TMS = Ader 6 (IO4), TCK = Ader 8 (IO5), TDI (Ader 3) nicht getrieben, TDO gelesen an Ader 2 (IO0). Test-Logic-Reset, dann Shift-DR, 40 Bit gelesen.
- **Ader 2 liefert in 2 von 2 Läufen IDCODE 0x69264013**, danach nur Einsen → ein Baustein in der Kette. 0x69264013 ist der IDCODE, den die OpenOCD-Konfiguration für den PXA255 nennt. Ader 5 blieb konstant 1.
- Belegung zweite Leiste (Zählung wie beim PicoBlade-Kabel der ersten Leiste):

| Pin | Signal |
|---|---|
| 1 | 3,3 V (0 Ω zum Messpunkt „3.3V“) |
| 2 | **TDO** (IDCODE gelesen) |
| 3 | **TDI** (bestätigt durch OpenOCD-IR-Prüfung, siehe unten) |
| 4 | 5 V im Betrieb – nicht an den Bus Pirate |
| 5 | **nTRST** (bestätigt 24.12.2026, siehe unten), 10 kΩ Pull-up, Ruhepegel 3,2 V |
| 6 | **TMS** |
| 7 | GND |
| 8 | **TCK** |

- Offen: TDI durch Schreiben bestätigen (z. B. BYPASS/IR-Länge 5 Bit), Funktion Pin 5, Reset-Leitung für den Debugger (liegt nicht auf dieser Leiste; Reset gibt es an Pin 4 der ersten Leiste).
- 24.12.2026, Umverdrahtung für den CMSIS-DAP-Modus des Bus Pirate (feste Belegung): Ader 2 (TDO) → IO4, Ader 6 (TMS) → IO5, Ader 8 (TCK) → IO6, Ader 3 (TDI) → IO7, Ader 7 → GND, Adern 1, 4, 5 offen. Hand-TAP an den neuen Pins (`tap4.py`): wieder 2× IDCODE 0x69264013 → Verdrahtung stimmt.
- Erster OpenOCD-Versuch (0.12.0, nur Kettenscan, 100 kHz) schlug fehl: „all zeroes“. Ursache laut Firmware-Quelltext (`src/binmode/binmodes.c`, Eintrag CMSIS-DAP: `reset_to_hiz = true`, `psu_en_voltage = 0`): beim Wechsel in den Modus wird die BP-Versorgung abgeschaltet, die IO-Puffer haben dann keine Referenz. Abhilfe: Ader 1 (3,3 V des Geräts) an VOUT/VREF des Bus Pirate; dann am BP **kein `W`** mehr schalten.
- 24.12.2026, mit Ader 1 (3,3 V) an VOUT/VREF des Bus Pirate: **OpenOCD 0.12.0 über Bus Pirate 6 (CMSIS-DAP, 100 kHz) findet den PXA255**: „tap/device found: 0x69264013 (mfg: 0x009 (Intel), part: 0x9264, ver: 0x6)“, IR-Länge 5, IR-Capture 0x01 wie erwartet → damit ist auch **TDI = Pin 3 bestätigt** (IR-Prüfung läuft über TDI→TDO). Nur Kettenscan, kein Zugriff auf den Prozessor, kein Reset.
- Aufruf: `openocd -c "adapter driver cmsis-dap" -c "cmsis_dap_vid_pid 0x1209 0x7331" -c "cmsis_dap_backend usb_bulk" -c "transport select jtag" -c "reset_config none" -c "adapter speed 100" -c "jtag newtap pxa255 cpu -irlen 5 -expected-id 0x69264013" -c init -c scan_chain -c shutdown` (vorher am BP `binmode` → 9; danach nichts mehr ans Terminal senden).
- Offen für echtes Debuggen: `target/pxa255.cfg` von OpenOCD vermerkt „both TRST and SRST are *required* for debug“ → nSRST (Pin 4 der ersten Leiste → BP IO3) und nTRST (Kandidat Pin 5 dieser Leiste → BP IO2, ungeprüft) werden gebraucht.
- 24.12.2026, **Pin 5 = nTRST bestätigt** (Ader 5 an BP IO2, OpenOCD mit `reset_config none`, Leitung direkt über `cmsis-dap cmd 0x10 …` (DAP_SWJ_Pins, Bit 5) geschaltet): losgelassen → Kette gefunden (0x69264013); auf Low → „scan chain interrogation failed: all zeroes“; wieder losgelassen → Kette wieder gefunden. Hinweis: mit `reset_config trst_only` und `adapter assert trst` bricht OpenOCD 0.12 bei einem Scan mit einer Assertion ab (`jtag_trst == 0`); dabei blieb nTRST einige Sekunden Low, bis der nächste Lauf sie losließ.
- 24.12.2026, nSRST: BP IO3 an Pin 4 der **ersten** Leiste (Ruhepegel 3,2 V). OpenOCD 0.12.0 mit `-f target/pxa255.cfg` und `reset_config trst_and_srst separate srst_nogate trst_open_drain srst_open_drain`: `init` (setzt das Gerät über nTRST+nSRST zurück) klappt, Kette danach gefunden. **`reset halt` scheitert in 2 von 2 Versuchen**: beim Laden des Debug-Handlers (`xscale_load_ic(): loading miniIC at 0xfe000820 … 0xfe000960`) bricht die USB-Verbindung ab („CMD_DAP_JTAG_SEQ failed“, I/O-Fehler) und der Bus Pirate meldet sich neu am USB an (Gerätenummer wechselt) → der Bus Pirate stürzt an dieser Stelle ab bzw. startet neu. Ursache nicht untersucht (Firmware-Build Branch `test/uart-tap-pr340`). Debug-Log: `openocd_reset_halt_d3_20261224.log` im Projektordner.
- Nach dem Abbruch stand TCK (Ader 8) bei 2,9 V statt 0,0 V; nach einem weiteren `init` (nTRST+nSRST-Puls) und `shutdown` wieder 0,0 V, Pegel wie vor dem Versuch. Kein Speicher gelesen, nichts geschrieben.

### Ergebnis 24.12.2026: PXA255 über JTAG angehalten (`reset halt` funktioniert)
- Ursache des vorigen Abbruchs (Analyse der Sitzung „Status der Pull Requests“, hier am Gerät bestätigt): kein Absturz des Bus Pirate, sondern eine von der Firmware ausgelöste **USB-Neuanmeldung ca. 0,5 s nach dem Schließen des Terminal-Ports** (Firmware `src/pirate.c`, `src/msc_disk.c`, Upstream-Commit 03d8ebb5 „hard eject USB MSD“). `dmesg` zeigt dazu jeweils „USB disconnect“ und ~0,75 s später ein neues Gerät. Der CMSIS-DAP-Modus bleibt dabei aktiv. Kurze Scans waren vorher fertig, `reset halt` nicht.
- Abhilfe: nach `binmode` → 9 und Schließen des Terminals **einige Sekunden warten**, dann erst OpenOCD starten (und weiterhin nichts ans Terminal senden).
- Damit, OpenOCD 0.12.0, `-f target/pxa255.cfg`, `reset_config trst_and_srst separate srst_nogate trst_open_drain srst_open_drain`, 300 kHz: `reset halt` → „target halted in ARM state due to debug-request, current mode: Supervisor, cpsr: 0x880000d3 pc: 0x00000000, MMU: disabled, D-Cache: disabled, I-Cache: disabled“.
- `mdw 0x0 16`: erstes Wort **0xea0003fe** (ARM-Sprungbefehl, Ziel 0x1000), die folgenden 15 Worte 0x00000000. Danach `reset run` (Gerät bootet normal weiter), nichts geschrieben.
- Auffällig, nicht untersucht: beim `init` dieses Laufs meldete der erste Kettenscan einmal „all zeroes“, der Scan innerhalb von `reset halt` war wieder in Ordnung.
- Verdrahtung dafür: zweite Leiste Pin 1 → BP VOUT/VREF, Pin 2 → IO4, Pin 3 → IO7, Pin 5 → IO2, Pin 6 → IO5, Pin 7 → GND, Pin 8 → IO6, Pin 4 offen; erste Leiste Pin 4 → IO3.

### 24.12.2026: Interner Flash über JTAG ausgelesen
- 32 MB ab 0x00000000 gesichert als `firmware/cp312-flash.bin` (Einzelheiten, Lesefehler an den 512-kB-Grenzen und deren Korrektur: `research/FLASH_ANALYSE.md`). Nur gelesen, Gerät danach mit `reset run` neu gestartet.

### 24.12.2026: Was der Prozessor nach dem Reset tut (über JTAG beobachtet)
Methode: OpenOCD `reset run`, dann zu festen Zeiten `halt`, Register lesen, `resume`. Alle Beobachtungen **mit angeschlossenem Debugger**; ob das Gerät sich ohne Debugger gleich verhält, ist nicht geprüft.
- 0,2–1,2 s: PC 0x00001488, 2,3–3,4 s: PC 0x00001FD0 (frühe Startroutine im Flash, MMU aus).
- ab ca. 5 s dauerhaft (bis 61 s geprüft): MMU und Caches an, **Abort-Modus, PC 0x0000000C** (lr_abt 0x10, spsr_abt = Abort-Modus) → Endlosschleife aus Prefetch-Aborts, der Bootloader steht.
- Erster Fehler (mit `xscale vector_catch dabt`, 3 Läufe gleich): **Data Abort**, lr_abt 0x8C08D508 → Befehl `str r5,[r6],#4` bei 0x8C08D500 (Datei-Offset 0x15500, Bootloader-RAM-Basis 0x8C078000) in der Funktion mit dem Text „ClearSEDBuffer:fbp=0x%X, numberofdwords=0x%X“. fbp = 0xA8400000 (phys. 0x14200000, Bildspeicher des Epson-Grafikbausteins), 0x50000 Worte; FAR = r6 = **0xA8500000**, also genau beim Übergang in den nächsten 1-MB-Abschnitt. FSR gelesen 0xFE (nicht gedeutet).
- Übersetzungstabelle (TTB 0xA0000000) an der Stelle gültig: L1[0xA85] = 0x14300402 (Section, phys. 0x14300000), ebenso 0xA82–0xA87.
- Wiederholt man den Befehl (PC = lr−8, CPSR = SPSR), läuft er durch; der Bootloader macht weiter und bricht dann in einer anderen Schleife (lr_abt 0x8C095294) erneut ab, jeweils beim ersten Zugriff auf einen neuen 1-MB-Abschnitt: FAR 0xB6300000, 0xB6400000, 0xB6500000, 0xB6600000, 0xB6700000 (Lesen des Flashs über 0xB6xxxxxx).
- Die spätere Bootloader-Stufe benutzt den STUART: beim Halt r2 = 0xA6900000 (virtuell für 0x40700000), r3 = 0x0A.
- Offen: Ursache. Auffällig ist die Parallele zu den Lesefehlern beim Flash-Auslesen (falsche Daten nach jeder 512-kB-Grenze). Mögliche Erklärungen, beide ungeprüft: Hardwarefehler an den oberen Adressleitungen des Busses – oder ein Effekt des Debuggers.

### 24.12.2026: Fehler eingegrenzt – Adressleitung 19 (MA19) stellt sich nur im Millisekundenbereich ein
Messung über JTAG (`reset halt`, MMU aus, einzelne Wortzugriffe auf den Flash, 2,75 ms pro Zugriff):
- Je Adressbit 2…24: Wort an Adresse A (eingeschwungen) lesen, dann sofort an A mit umgeschaltetem Bit, und umgekehrt, 12 Versuche. **Nur Bit 19 (0x80000) fehlerhaft: 12/12**, alle anderen Bits 0/12. Der fehlerhafte Zugriff liefert jeweils den Inhalt der **alten** Adresse (ganzes 32-Bit-Wort, also beide Flash-Bausteine).
- Einschwingzeit Bit 19: **0→1 ca. 21–27 ms** (9–14 Zugriffe), **1→0 ca. 10–12 ms** (4–6 Zugriffe). Ein Zugriff plus 5 ms Pause: noch falsch; plus 20 ms: richtig.
- Das erklärt die Lesefehler beim Flash-Abbild (nach jeder 512-kB-Grenze) und passt zu den Data Aborts des Bootloaders an den 1-MB-Grenzen (dort fällt Bit 19 von 1 auf 0, direkt danach liest der Prozessor seine Übersetzungstabelle aus dem SDRAM – Deutung, nicht einzeln nachgewiesen).
- Folgerung: Die Leitung MA19 wird am Flash praktisch nicht getrieben (hochohmige Verbindung/Unterbrechung). Wo, ist offen: Lötstelle des PXA255 (BGA), Leiterbahn/Durchkontaktierung oder ein Serienwiderstand. Noch nicht gemessen: Durchgang der Leitung 19 zwischen den Bausteinen im Vergleich zu den Nachbarleitungen.
- Messskripte: `tools/jtag/abits.tcl`, `tools/jtag/settle.tcl`, Adapterkonfiguration `tools/jtag/pxa.cfg`.

## Datenblätter der Speicherbausteine und Messpunkt für MA19 (25.12.2026)

Abgelegt in `docs/datenblaetter/` (aus dem Netz geladen, Kopien von Drittseiten):

- `samsung_k4s561632e_sdram.pdf` – Samsung SDRAM 256Mb E-die, Rev. 1.5 Mai 2004, Pinbelegung auf Seite „PIN CONFIGURATION"
- `intel_28f128k3c_strataflash_290737-009_2005.pdf` – Intel StrataFlash K3/K18, Order Number 290737-009 (dazu ältere Ausgabe -004 von 2002)
- `intel_pxa255_developers_manual_278693.pdf` – PXA255 Developer's Manual 278693-002, Kapitel 6 Memory Controller

Aus den Dokumenten gelesen:

- SDRAM K4S561632E, TSOP54, 0,8 mm Raster: **A9 = Pin 34**, A8 = Pin 33, A10 = Pin 22, A11 = Pin 35, GND (VSS) = Pin 28, 41, 54, 3,3 V (VDD) = Pin 1, 14, 27.
- PXA255-Handbuch Tabelle 6-9 (normale Adressierung, 2x13x9): MA24 = BA1, MA23 = BA0, MA22 = A12, MA21 = A11, MA20 = A10, **MA19 = A9**, MA18 = A8 … MA10 = A0. Tabelle 6-10 (SA1111-Adressierung) weicht nur bei MA24–MA22 ab, MA19 = A9 gilt auch dort.
- Der Flash 28F128K3 wird laut Datenblatt nur in BGA-Gehäusen geliefert (64-Ball Easy BGA oder 56-Ball VF BGA) – dort ist nichts messbar.

Markiertes Foto: `bilder/10_analyse/sdram_tsop54_ma19_pins.png` (Ausschnitt aus 20261217_222925.jpg; Pin-1-Kerbe beider SDRAM unten links, Pin 34 = 7. Beinchen von rechts in der oberen Reihe).

Daraus: MA19 ist am SDRAM an **Pin 34** messbar, Vergleichsleitung MA18 an Pin 33. Das gilt, wenn das Board nach dem Handbuch verdrahtet ist – am Board selbst noch nicht nachgemessen.

### Adressbit-Test wiederholt (25.12.2026)

Gleicher Test wie am 24.12. (`tools/jtag/abits.tcl`, Bits 2–24, je 12 Versuche): wieder nur **Bit 19 mit 12/12 Fehlern**, alle anderen 0/12. Pegel vorher am Bus Pirate: VOUT 3,3 V, IO2 3,2 V, IO3 3,2 V, IO5 2,9 V, IO7 2,9 V. Der Fehler ist also über Aus-/Einschalten hinweg stabil.

### MA19 am SDRAM gemessen (25.12.2026)

Prozessor über JTAG angehalten, Flash-Adresse 10×/s gelesen, ein Adressbit alle 5 s umgeschaltet (`tools/jtag/toggle.tcl`), Brymen-Multimeter (Bargraph) am SDRAM, Gleichspannung gegen GND:

- Bit 18 umgeschaltet, Pin 33 (A8 = MA18): schwingt im 5-s-Takt – Messmethode und Verdrahtung MA18 → A8 bestätigt.
- Bit 19 umgeschaltet, Basis 0x00801230 (Nachbarn MA18, MA21 fest 0): Pin 33 und Pin 35 auf 0 V, **Pin 34 (A9 = MA19) schwingt im 5-s-Takt, erreicht aber nur etwa 0,8 V** statt 3,3 V.
- Erster Lauf (Basis 0x00a01230, dabei lag MA21 = Pin 35 fest auf 3,3 V): Pin 34 „einigermaßen fest auf 3,3 V" abgelesen. Nicht geklärt; möglich ist ein Verrutschen auf Pin 35 – Vermutung.

Folgerung: MA19 kommt auch am SDRAM nur sehr hochohmig an (mit 10 MΩ Messgerätelast nur ca. 0,8 V, das entspricht grob 30 MΩ Quellwiderstand – Rechnung, nicht gemessen). Flash und SDRAM sehen also beide die schwache Leitung; die Unterbrechung liegt vor beiden, also am Prozessor (BGA-Lötstelle von MA19, Via/Leiterbahn direkt dahinter) oder in einem Serienwiderstand zwischen Prozessor und Bus, falls es dort einen gibt (nicht geprüft).
- Drucktest (Bit 19 dauerhaft auf 1, `tools/jtag/hold.tcl`, Messgerät an Pin 34): Druck auf den PXA255 hebt den Pegel von ca. 0,8 V bis in Richtung 2 V. Der Übergangswiderstand ist also druckabhängig → mechanische Kontaktstelle am Prozessor, sehr wahrscheinlich die BGA-Lötstelle von MA19. Voller Pegel wird durch Drücken nicht erreicht.

### Lage der Kugel von MA19 unter dem PXA255 (25.12.2026)

Quelle: `docs/datenblaetter/intel_pxa255_emts_278805-002.pdf` (Electrical, Mechanical, and Thermal Specification, Order Number 278805-002, Kopie von einer Drittseite), Tabelle 5 und Figure 2.

- **MA[19] = Kugel P2**, MA[18] = R1, MA[20] = R3. Gehäuse 17 × 17 mm, 16 × 16 Kugeln, Raster 1,0 mm, Reihen A–T (ohne I, O, Q, S).
- Draufsicht laut Zeichnung: A1 an der Ecke mit Goldmarke und Punkt, Spalten 1–16 von dort entlang der einen Kante, Reihen A–T entlang der anderen.
- Auf dem Board (Foto 20261217_222925.jpg) liegt die A1-Ecke unten rechts. P2 liegt damit **oben rechts: 2 mm von der rechten und 3 mm von der oberen Kante** des grünen Trägers, zweite Kugelreihe von außen.
- Markiertes Foto: `bilder/10_analyse/pxa255_bga_ma19_kugel.png`. Das Kugelraster ist aus den Trägerkanten gerechnet, nicht gesehen; Lagefehler durch die Perspektive geschätzt unter 0,5 mm.
- Direkt an dieser Ecke sitzen Widerstandsnetzwerke (oben vier mit Aufdruck 220, rechts weitere). Ob MA19 durch eines davon läuft, ist nicht gemessen.

## 13_betrieb (25.12.2026)
| Datei | Inhalt |
|---|---|
| 20261225_084745.jpg | Gerät von vorn im Betrieb nach der Reparatur (Aufnahme 08:47): Display zeigt den Hintergrund mit Phoenix-Contact-Logos, wie er seit dem ersten erfolgreichen Start erscheint (Angabe des Nutzers; kein Bildschirmschoner). Ob er vom Hersteller oder vom Vorbesitzer eingerichtet wurde, ist nicht geprüft. LED „PLC" leuchtet grün, darunter die fünf Folientasten. Ohne Metadaten gespeichert; Vorlage für `bilder/hero.jpg`. |

## 12_rueckseite_pxa255 (25.12.2026)
| Datei | Inhalt |
|---|---|
| 20261225_071353.jpg | Rückseite unter dem PXA255: Via-Feld des BGA (vier Blöcke), Epson S1D13806 oben, ZMD UL634H256SC unten, Platinenausschnitt rechts |
| 20261225_071357.jpg | dito, näher: 4 Widerstandsnetzwerke „220" in einer Reihe unter dem Via-Feld, 5 in einer Spalte rechts davon, ein Netzwerk „102" und Einzelwiderstand „22R0" |
| 20261225_071358.jpg | dito, schärfstes Bild: Leiterbahnen vom Via-Feld zu den Netzwerken einzeln verfolgbar |
| 20261225_071401.jpg | Weiter gefasst: Via-Feld, Netzwerke, zwei ZMD-nvSRAM |

Aus den Fotos gelesen:

- Unter dem Prozessor hat praktisch jede Kugel ein durchgehendes Via, auf der Rückseite frei zugänglich (blanke Ringe).
- Vom Via-Feld laufen Leiterbahnen in 9 Vierfach-Netzwerke mit Aufdruck 220 (22 Ω) = 36 Serienwiderstände. Auf der Bestückungsseite sitzen an derselben Prozessorecke weitere 220er-Netzwerke.
- Welches Via zu Kugel P2 (MA19) gehört und ob MA19 durch eines dieser Netzwerke läuft, ist aus den Fotos **nicht** sicher bestimmt: Die Zuordnung Vorder-/Rückseite (Spiegelrichtung) habe ich nicht verlässlich klären können. Das muss gemessen werden.

### Via-Feld der Rückseite den Kugeln zugeordnet (25.12.2026)

Angabe des Nutzers: Die Rückseitenfotos sind gegenüber der Vorderseite oben/unten gespiegelt – die Ecke mit P2 liegt vorne oben rechts, hinten unten rechts. Damit auf der Rückseite: Spalte 1 rechts, Reihe T unten.

Markiertes Foto: `bilder/10_analyse/pxa255_rueckseite_vias_ma19.png` (rechter unterer Block aus 20261225_071358.jpg, Reihen J–T, Spalten 8–2, Signalnamen aus Tabelle 5 des Datenblatts).

- Kontrolle der Zuordnung: Die Versorgungskugeln R8, R6, R4, R2, T2, N2, L2 (VSSN/VCCN) haben im Foto genau an diesen Stellen Vias ohne abgehende Leiterbahn. Das passt, elektrisch nachgemessen ist es nicht.
- **An der Stelle von P2 (MA19) gibt es kein Via.** Auch R1 (MA18), R3 (MA20), K2 (MA9), M2 (MD21) und die ganze Spalte 1 haben keins. Diese Leitungen verlassen den Prozessor also auf der Bestückungsseite.
- Mit Via und Leiterbahn zur Rückseite z. B.: N3 = MA16, M3 = MA15, L3 = MA13, P4 = MA25, P5 = MA23.
- Folgerung: MA19 ist von der Rückseite aus nicht direkt am Prozessor erreichbar. Der nächste zugängliche Punkt liegt auf der Vorderseite an der Ecke oben rechts (dort sitzen 220er-Netzwerke) – welcher Anschluss, ist noch zu messen.
- Markiertes Foto der Vorderseite: `bilder/10_analyse/pxa255_vorderseite_netzwerke.png` (Ausschnitt aus 20261217_222925.jpg). Neun 220er-Netzwerke an der Prozessorecke, von mir N1–N9 nummeriert (kein Bestückungsaufdruck): N1–N4 über dem Prozessor von links nach rechts, N5–N9 rechts daneben von oben nach unten. N4 und N5 liegen am nächsten an Kugel P2. Annahme, nicht gemessen: Die dem Prozessor zugewandten Anschlüsse sind die Prozessorseite, die abgewandten (mit den Vias) die Busseite.
- Gemessen vom Nutzer (stromlos): Pin 34 des SDRAM (MA19) hat Verbindung zu **N4, Widerstand ganz rechts** (der Ecke mit P2 am nächsten). Wert über den Widerstand noch nicht notiert.

### Fehler an MA19 verschwunden (25.12.2026, ca. 07:40)

- Nutzer misst nach dem Antasten von N4 (rechter Widerstand) plötzlich 3,3 V an SDRAM Pin 34 und am Netzwerk.
- Adressbit-Test (`tools/jtag/abits.tcl`) direkt danach: **alle Bits 2–24 mit 0/12 Fehlern, auch Bit 19.**
- Startbeobachtung über JTAG (Reset, dann kurz anhalten): 0,2–1,2 s PC 0x1488; 2,3–3,4 s PC 0x1FD0; 5,5–20,8 s PC 0x8C094FB8…0x8C095298 im Supervisor-Modus (Bootloader im RAM, kein Abort mehr); bei 30,9 s PC 0xFFFF0018, IRQ-Modus – hohe Vektoradresse, also läuft nicht mehr der Bootloader, sondern sehr wahrscheinlich der Windows-CE-Kern (Deutung).
- Vorher hing das Gerät ab ca. 5 s dauerhaft im Abort-Modus bei PC 0xC.
- Ursache damit: Kontaktfehler am rechten Widerstand von N4 (Lötstelle oder Bauteil), durch Druck der Prüfspitze vorerst wieder geschlossen. **Nicht repariert** – die Stelle sollte nachgelötet werden.

### Gerät läuft und antwortet im Netz (25.12.2026, ca. 07:55)

- Nutzer: LINK an der Netzwerkbuchse. Laptop eth0 direkt verbunden (100 Mbit), vorübergehend 10.225.96.20/24 (`nmcli device modify eth0 …`, nicht dauerhaft gespeichert).
- `ping 10.225.96.10`: 3/3 Antworten, TTL 128, MAC **00:a0:45:xx:xx:xx** (Herstellerkennung 00:a0:45 = Phoenix Contact).
- Offene TCP-Ports (nur eine kleine Auswahl geprüft): **21** (FTP, Meldung „220 Service ready for new user."), **80**, **135**. Geschlossen: 23, 139, 445, 502, 102, 8080 u. a.
- Damit läuft Windows CE mit Netzwerk; die Adresse stimmt mit der gespeicherten Registry überein. Display bleibt dunkel (Ursache offen).
- Lötstelle N4 rechts ist weiterhin nicht nachgelötet.
- FTP: anonyme Anmeldung wird angenommen („230 User logged in"), `SYST` meldet „Windows_CE version 4.20". Das Wurzelverzeichnis ist leer; Wechsel nach /CfDisk oder /windows wird abgelehnt (550). Laut gespeicherter Registry (`Comm\FTPD`) ist das FTP-Verzeichnis `\CfDisk\cfroot`, anonym erlaubt.

### Neustart mit Original-CF-Karte (25.12.2026, ca. 08:10)

- Karte im Betrieb gesteckt: keine erkennbare Änderung (FTP weiter leer). Nach Aus-/Einschalten mit Karte:
- Ping 3/3. FTP-Wurzel zeigt jetzt einen Ordner **`webs`** (Datum 27.08.2003 20:31, leer). In der Sicherung der Karte gab es weder `cfroot` noch `webs` → das Gerät hat den Ordner sehr wahrscheinlich selbst auf der Karte angelegt (Datum = nicht gestellte Uhr; Deutung).
- TCP-Ports 1–20000 (nmap, Connect-Scan): offen **21** (FTP), **80** (HTTP, alle probierten Pfade 404), **135** (RPC/DCOM), **1962**, **4777**. Alle anderen geschlossen.
- Ob 1962 und 4777 auch ohne Karte offen sind, ist nicht geprüft (der Durchlauf ohne Karte wurde durch den Neustart unterbrochen).
- Hinweis: Die vorübergehende Laptop-Adresse 10.225.96.20 geht bei jedem Link-Verlust (Neustart des Geräts) verloren und muss neu gesetzt werden.
- Upload-Test: `test.htm` (87 Byte) anonym per FTP nach `/webs/` geladen (226 ok, Datei bleibt auf der Originalkarte unter `\CfDisk\cfroot\webs\test.htm`). Abruf über **http://10.225.96.10/test.htm liefert die Datei (200)**. Der Webserver auf Port 80 liefert also aus `cfroot\webs` aus; anonymes Hochladen ist erlaubt. Dateidatum auf dem Gerät: 01.06.1999 12:03 → Uhr des Geräts ist nicht gestellt.

### Nach dem Nachlöten von N4 (25.12.2026)

- Erste Pegelmessung nach dem Löten: Ader 1 (3,3 V) nur 1,4 V, nTRST/Reset 2,6 V, TMS/TDI 2,3 V → Versorgung eingebrochen, kein JTAG-Test gefahren. Ursache nicht geklärt (vom Nutzer behoben, was genau, ist nicht notiert).
- Zweite Messung: 3,2 V / 3,2 V / 3,2 V / 2,9 V / 2,9 V wie vor dem Löten. Adressbit-Test (`abits.tcl`): **alle Bits 2–24 mit 0/12 Fehlern**, keine Brücke zwischen Adressleitungen erkennbar.
- Nach einem Start über JTAG (`reset run`) antwortete das Gerät über 2,5 min nicht auf Ping, obwohl der Startverlauf normal aussah (ab 30 s PC 0xFFFF0018). Nach Aus-/Einschalten von Hand: **Ping 3/3, Webserver liefert test.htm (200)**. Folgerung: Ein Start unter dem Debugger stört Windows CE (vermutlich die vom Debugger belegten Vektoren – nicht einzeln nachgewiesen); für Funktionstests immer von Hand neu starten. Die nachgelötete Stelle N4 hält bisher.
- Laptop: eth0 hat jetzt 10.225.96.20/24 im Profil „Wired connection 1" (vom Nutzer gesetzt).

### Gerät läuft vollständig (25.12.2026)

Angabe des Nutzers: Display zeigt die Boot-Meldung, lädt Windows CE und zeigt ein Bild; die Fronttasten öffnen Fenster, die sich per Touch wieder schließen lassen. Damit funktionieren Display, Hintergrundbeleuchtung, Touch, Fronttastatur und Netzwerk. Warum das Display bei den Starts davor dunkel blieb, ist nicht geklärt.

Zusammenfassung des Defekts: Kontaktfehler am rechten Widerstand des 22-Ω-Netzwerks N4 (Serienwiderstand der Adressleitung MA19, Bestückungsseite, Ecke oben rechts am PXA255). Gefunden über Adressbit-Test per JTAG → Messung an SDRAM Pin 34 → Verfolgung zum Netzwerk. Behoben durch Nachlöten.
- Angabe des Nutzers: Im Deckel des Geräts sitzt eine Batterie, äußerlich ohne Auslaufspuren, noch nicht gemessen. Typ und Zweck (vermutlich Uhr) nicht geprüft. Die Uhr des Geräts stand beim Test auf 1999.
- Batterie in den Fotos: `bilder/05_rahmen_typenschild_schalter/20261218_072940.jpg` und `…072945.jpg` zeigen den Deckel von außen mit Aufkleber „Battery inside (optional)" und einem rot/schwarzen Kabel mit kleinem weißem 2-poligem Stecker, das aus dem Deckelinneren kommt. Die Batterie selbst (Innenseite, Aufdruck) ist auf keinem der vorhandenen Fotos zu sehen. Wo der Stecker auf der Hauptplatine sitzt, ist nicht notiert.
- Batterie (Angabe des Nutzers): Sony CR24xx (genaue Nummer nicht abgelesen), Nennspannung 3 V, gemessen **3,0 V im Leerlauf**. Unter Last nicht gemessen.

### USB-Buchse X8 („USB Device Diagnose") am Laptop (25.12.2026)

- Gerät läuft, USB-B-Kabel von X8 an den Laptop. Kernelmeldungen: „new full-speed USB device", danach mehrfach „Device not responding to setup address", „device not accepting address, error -71", „unable to enumerate USB device". In `lsusb` erscheint nichts.
- Deutung: Der Laptop erkennt ein angestecktes Full-Speed-Gerät (Pull-up an D+ vorhanden), das Gerät beantwortet aber die Anmeldung nicht. In der gespeicherten Registry finde ich zwei serielle Treiber (COM1, COM2, `xsc1bd_serial.Dll`), aber keinen Treiber für die USB-Geräteseite – vermutlich bedient Windows CE diese Buchse gar nicht (nur per Textsuche geprüft).

### Seriell an X4 mit USB-RS232-Adapter (25.12.2026)

- Adapter FTDI FT232R (`/dev/ttyUSB0`) an X4, nur gelauscht. Steuerleitungen am Adapter CTS/DSR/DCD/RI alle inaktiv.
- Mitschnitt `research/seriell/085907_x4_boot_38400.bin` über einen kompletten Neustart: **0 Byte**. Da auch bei falscher Baudrate Datenmüll ankäme, liegt auf der Empfangsleitung des Adapters gar kein Signal. Mögliche Gründe: Sende-/Empfangsleitung vertauscht (Nullmodem nötig) oder die Bootloader-Schnittstelle (STUART) liegt nicht auf X4. Nicht geklärt.
- Mit getauschtem TX/RX (Angabe des Nutzers): `research/seriell/090218_x4_swap_boot_38400.bin` über einen Neustart ebenfalls **0 Byte**. Damit kommt an X4 beim Start in keiner der beiden Beschaltungen etwas an. Folgerung: Der Starttext des Bootloaders (laut Code auf STUART) liegt sehr wahrscheinlich nicht auf X4; X4 dürfte eine der beiden anderen Schnittstellen sein (Vermutung: FFUART = COM1), die erst spricht, wenn ein Programm sie öffnet.

### Gerät im Hausnetz unter 192.0.2.172 (25.12.2026, ca. 09:20)

Der Nutzer hat das Gerät an sein Netz gehängt und die Adresse genannt. Vom Laptop (WLAN 198.51.100.178, über den Router 198.51.100.1): Ping 3/3, TTL 127 (ein Router dazwischen); `http://192.0.2.172/test.htm` liefert die heute hochgeladene Testdatei; FTP meldet „Windows_CE version 4.20"; Ports 21, 80, 135, 1962, 4777 offen. Es ist also dasselbe Gerät. Ob die Adresse per DHCP kam oder fest eingestellt wurde, ist nicht notiert. Die Direktverbindung 10.225.96.10 ↔ Laptop eth0 besteht nicht mehr.
- Angabe des Nutzers: Die Funktion „ipconfig" der Oberfläche öffnet eine Eingabeaufforderung (cmd), führt ipconfig aus und bleibt offen. Von dort lässt sich `explorer.exe` starten – damit besteht Zugriff auf Kommandozeile und Windows-Explorer, ohne den Entwicklungsmodus umzuschalten.
- Angabe des Nutzers: Auch die klassische Windows-CE-Systemsteuerung lässt sich öffnen.
- Systemsteuerung → System → Speicher (Angabe des Nutzers): Windows sieht **45768 kB RAM**. Schieber ganz links: 2048 kB zugeteilt / 600 kB belegt; andere Seite 43720 kB zugeteilt / 14208 kB belegt (2048 + 43720 = 45768). Deutung: links Datenspeicher (RAM-Dateisystem), rechts Programmspeicher → rund 29,5 MB frei für Programme. Bestückt sind 2 × 32 MB SDRAM = 65536 kB; die Differenz von ca. 19,8 MB dürfte das ins RAM kopierte Betriebssystem-Abbild (ROMHDR: ca. 15,3 MB ab 0x80000000) plus reservierte Bereiche sein – Rechnung, nicht gemessen.
- Speicher-Manager (Angabe des Nutzers): PCMCIA/CF 64 MB, eine Partition – passt zur gesicherten Karte (FAT16, 61 MB).
- Systemsteuerung → PC-Verbindung (Angabe des Nutzers): „connect using COM1_Suetron"; unter „Change" wird keine Schnittstelle zur Auswahl angeboten (INTERBUS-Karte dabei nicht gesteckt).
- Handbuch `um_de_cp_312_eth_6908_de_02.pdf`, Kap. 3: **X4** = RS-232, „nur für Debugging, Monitoring oder einen Protokolldrucker", nicht galvanisch getrennt (die Belegungstabelle dort beschreibt eine 25-polige Buchse: 2 TD, 3 RD, 4 RTS, 5 CTS, 7 SGND – am Gerät ist X4 9-polig, die Tabelle passt also nicht direkt). **PRG** (INTERBUS-Karte, 9-polige Stiftleiste) = RS-232-Programmierschnittstelle für INTERBUS-Diagnose mit PC WORX (Diag+): 2 TxD, 3 RxD, 5 GND, 7 RTS, 8 CTS. **REMOTE** (9-polige Buchse) = INTERBUS-Fernbus, galvanisch getrennt: 1 DO, 2 DI, 3 GNDi, 4 GND, 5 +5 V extern, 6 /DO, 7 /DI, 8 +5 V intern – keine PC-Schnittstelle.

### X4 als serielle Schnittstelle von Windows CE bestätigt (25.12.2026, 09:43)

Nutzer gibt an der Eingabeaufforderung des Geräts `dir > COM1:` (und ggf. `dir > COM2:`) ein; Mitschnitt `research/seriell/094304_x4_com1_9600.bin` (FTDI-Adapter an X4, TX/RX wie beim zweiten Boot-Versuch getauscht, 9600 Baud 8N1): 619 Byte, sauber lesbar, genau ein Verzeichnislisting von `\` (Network, CfDisk, Application Data, profiles, My Documents, Program Files, Temp, Windows; 1 482 756 Byte frei). Damit: X4 funktioniert, Ausgabe ohne eigene Einstellung läuft mit **9600 Baud 8N1**. Welcher der beiden Befehle das Listing geliefert hat (COM1 oder COM2), ist aus dem Mitschnitt nicht zu erkennen.
- Eingrenzung (`research/seriell/094417_x4_com1oder2_9600.bin`): Nach Ausgabe nur auf `COM2:` kamen an X4 in ca. 40 s **0 Byte**; nach dem nächsten Befehl des Nutzers (laut Absprache auf `COM1:`) kam wieder ein Verzeichnislisting (617 Byte). Folgerung: **X4 = COM1**, 9600 Baud 8N1 als Vorgabe. Wohin COM2 führt, ist offen.

### VNC-Betrachter für Windows CE auf ARM – Recherche (25.12.2026)

- **VNCView** (Smartlab / github.com/wolfgangB33r/VNCView): „Simple VNC Viewer written for low profile WindowsCE devices", C++, MIT-Lizenz, letzter Stand 2016. Aufruf `view.exe -P passwort adresse`, Optionen `-F` Vollbild, `-R` neu verbinden. Im Repository liegt **nur Quelltext**, keine fertigen Programme, keine Releases; die Projektdatei enthält keine Windows-CE-Zielplattform. Die Herstellerseite nennt Binaries für ARM, ein Download-Link dazu war dort nicht zu finden.
- **VNC Viewer 3.3.2 für Handheld-PC** (HPC:Factor): fertige Programme für ältere CE-Geräte; die Seite ließ sich von hier nicht abrufen, Prozessor/CE-Version daher ungeprüft.
- **.NET VNC Viewer**: braucht .NET Compact Framework – im Flash-Abbild nicht vorhanden (keine `mscoree`/`netcf`-Datei in `rom_inhalt.txt`).
- Am Laptop ist kein Compiler für Windows CE (cegcc) installiert und in den Paketquellen nicht zu finden.
- Nichts davon heruntergeladen oder auf dem Gerät ausprobiert.

### Compiler für Windows CE eingerichtet, VNCView gebaut (25.12.2026)

Im Ordner `tools/` (Einzelheiten in `tools/LIESMICH.md`): CeGCC mingw32ce 0.59.1 (GCC 4.4.0) läuft am Laptop; Testprogramm und VNCView (`tools/ergebnis/view.exe`, 26 kB) übersetzt. VNCView braucht nur COREDLL und WS2, alle benötigten COREDLL-Funktionen sind in der `coredll.dll` des Geräts vorhanden. Auf dem Gerät noch nicht gestartet.
- `hallo.exe` (19158 Byte) und `view.exe` (26112 Byte) per FTP nach `/webs/` auf dem Gerät (192.0.2.172) geladen, zurückgelesen und bitgleich. Auf dem Gerät: `\CfDisk- **`hallo.exe` läuft auf dem Gerät** (Angabe des Nutzers: Fenster mit dem Meldungstext erscheint). Damit erzeugt der Compiler in `tools/` lauffähige Programme für dieses Gerät.

### Eigener MQTT-Client `panel.exe` gebaut (25.12.2026)

Quelltext und Beschreibung in `tools/panel/` (`LIESMICH.md` dort). `panel.exe` (12800 Byte) und eine Test-`panel.ini` liegen auf dem Gerät in `\CfDisk\cfroot\webs\`; die Test-Einstellung zeigt auf einen Test-Broker am Laptop (198.51.100.178, Port 1884, ohne Anmeldung). Auf dem Gerät noch nicht gestartet.

### Bootloader-Schnittstelle: Kugeln der seriellen Schnittstellen (25.12.2026)

Aus dem PXA255-Datenblatt (EMTS, Kugelliste): STUART TXD = **C15**, RXD = B15; BTUART TXD = D13, RXD = B13; FFUART TXD = E13, RXD = A13. Im Rückseitenfoto markiert: `bilder/10_analyse/pxa255_rueckseite_vias_uart.png` (linker oberer Block des Via-Felds, Reihe A oben, Spalte 16 links). Zuordnung aus dem Datenblatt und der bekannten Lage von P2 abgeleitet, **nicht gemessen**; Plausibilitätshinweis: an der Stelle von C16 (VSS) führt eine Leiterbahn zu einem Kondensator. Wohin C15 führt, ist offen.

Ader 4 der ersten weißen Leiste = Reset-Leitung für den Debugger (IO3 des Bus Pirate); nur für JTAG-Sitzungen nötig.

### Adressbit-Test über JTAG wiederholt (25.12.2026, nach dem Bau von panel.exe)

Vor dem Test: Gerät antwortete nicht auf Ping (192.0.2.172), Pegel am Bus Pirate aber normal (Ader 1 3,2 V, nTRST 3,2 V, nRESET 3,2 V, TMS 2,9 V, TDI 2,9 V, TDO/TCK 0 V). Test `abits.tcl`: Prozessor erkannt (0x69264013), Halt nach Reset in Ordnung, **alle Adressbits 2–24 mit 0/12 Fehlern**, auch Bit 19. Danach per `reset run` unter dem Debugger weitergelaufen; für Netzwerkbetrieb von Hand aus- und einschalten.

### Debug-Schnittstelle gefunden: Startprotokoll mitgeschnitten (25.12.2026)

Vom Nutzer gefunden und an `/dev/ttyUSB0` angeschlossen (Stecker/Stift noch nachzutragen). Mitschnitt `research/seriell/105506_debug_boot_38400.bin` (6185 Byte, **38400 Baud 8N1**, sauber lesbar, nur gelesen). Inhalt in Stichworten:

- Bootloader: „Microsoft Windows CE Ethernet Bootloader 3.3 for TESIPAN PXA255 (Jun 19 2006)", Debug-Ausgabe auf STUART; MemClk 99,53 MHz, Run Mode = 4 × MemClk; „HW_IDENT 64MB"; Display-Kennung 9 (SED1386).
- „NVRAM 128 kBytes found", „SRAM 0 kBytes found"; Flash 128 MBit StrataFlash K3; LAN91C111 Rev. 2, erst Werks-MAC 00:07:92:FF:FF:AC, dann aus dem EEPROM 00:A0:45:xx:xx:xx.
- **„press any key to enter monitor program ..."** – der Bootloader hat ein Monitorprogramm, erreichbar per Tastendruck auf dieser Schnittstelle (nicht ausprobiert, es wurde nichts gesendet).
- Startreihenfolge: erst `nk.bin` auf der CF-Karte (nicht vorhanden), dann internes Flash ab 0xB6200100, Abbild 15 MB, Prüfsumme in Ordnung, Sprung nach 0xA1001000.
- Kern: „Windows CE Kernel for ARM Built on Nov 7 2003"; Zusatz-RAM 0x81000000–0x83000000 (32 MB).
- **„IOCTL_HAL_INIT_RTC - no batt found"**, Uhr wird auf das Kerneldatum zurückgesetzt (passt zum Dateidatum 1999 per FTP).
- Registry aus dem Flash gelesen (268789 Byte); **„REGINIT : DHCP activated"**; Gerätename CP312_000xxxxx, „CP312-ETH WinCE 4.2".
- Mitschnitt endet nach der Erkennung der CF-Karte („PHOENIX CONTACT IBS CF FLASH STANDARD").

Nach diesem Start antwortete 192.0.2.172 nicht auf Ping (Ursache offen; bei DHCP kann die Adresse gewechselt haben).

**Ort der Debug-Schnittstelle (Angabe des Nutzers, 25.12.2026):** die dritte weiße Leiste, **4-poliger PicoBlade**. Gemessene Ruhepegel in der Reihenfolge des Nutzers: +3,3 V, GND, 3,3 V, 0 V. Deutung: der dritte Stift (Ruhepegel 3,3 V) ist die Sendeleitung des Geräts (STUART TXD), der vierte (0 V) die Empfangsleitung; durch den lesbaren Mitschnitt ist die Sendeleitung bestätigt, die Empfangsleitung noch nicht (es wurde nichts gesendet). Von welchem Ende der Nutzer gezählt hat, ist nicht festgehalten.

Zur Meldung „no batt found": Die Batterie war bei diesem Start nicht angeschlossen (Angabe des Nutzers: sie sitzt im Deckel, der wegen der Fehlersuche noch offen ist). Die Meldung sagt also nichts über den Zustand der Batterie oder der Uhrenschaltung.

### Monitorprogramm des Bootloaders erreicht (25.12.2026)

Mitschnitt `research/seriell/110227_debug_monitor_38400.bin`. Bei „press any key to enter monitor program ..." ein Leerzeichen gesendet → **Empfangsleitung bestätigt** (vierter Stift des 4-poligen PicoBlade). Es erscheint „CP3 System Monitor" mit Eingabezeichen `>`:

| Taste | Bedeutung laut Hilfetext |
|---|---|
| a | display ATA card info |
| c | enter config menue |
| d <adr> | enter memory dump menu |
| f | load OS from internal flash |
| i | identify FLASH Memory |
| l | load OS from ATA card |
| o | display DOS Filesystem Info |
| p | FW_UPD from CF-Card |
| q | FW_UPD over ethernet (BootP) |
| r | list ATA card tuples |
| s <adr> | display ATA data sectors |
| t | dump Boot File cluster chain |
| u | Restore default registry |
| v | set ResetBootStat Register to a user defined value |
| w <adr> | enter write to memory menu |
| z | load ZIP-OS from internal flash |
| h | Hardwaretest |
| ? | show this help text |

Außer dem Leerzeichen wurde nichts gesendet. Schreibende Befehle (p, q, u, v, w) nicht ohne Absprache benutzen; `c` und `h` sind ungeprüft.

**Monitorbefehle a, i, o, f** (Mitschnitt `research/seriell/110454_debug_monitor_a_i_o_f.bin`):
- `a`: CF-Karte, 125184 Blöcke zu 512 Byte = 62592 KB, LBA, 978/4/32, Kennung „Rev 1.00 64MB CHH"; eine Partition (Typ 06, aktiv, Blöcke 0x20–0x1E860).
- `i`: „Intel StrataFlash Memory, 128 MBit Device / SyncFlash K3 (32 MBytes total)".
- `o`: Dateisystem der Karte: 31296 Cluster zu 4 Sektoren, 512 Wurzeleinträge.
- `f`: lädt das 15-MB-Abbild aus dem Flash, Prüfsumme in Ordnung, startet Windows CE; danach antwortet 192.0.2.172 wieder auf Ping.

**`panel.exe` läuft auf dem Gerät** (25.12.2026): Laut Protokoll des Test-Brokers meldet sich 192.0.2.172 als `cp312` an (MQTT 3.1.1, letzter Wille gesetzt), sendet `cp312/status`, abonniert `cp312/set/#`, erhält die gespeicherten Beschriftungen und sendet bei Berührung `cp312/press`. Anzeige auf dem Display vom Nutzer noch nicht beschrieben.
- Vom Nutzer bestätigt: Anzeige wie erwartet, oben rechts „verbunden". Mitgeschrieben: Berührungen der Tasten 2 und 1 (je zweimal), Umschalten durch die Gegenstelle am Laptop. **Von den Fronttasten kam keine Meldung auf `cp312/key`** (ob sie gedrückt wurden, ist nicht bekannt).

### Folientasten im Rahmen (25.12.2026)

Angaben des Nutzers: Taste 1 ruft die Bildschirmtastatur auf, Taste 2 schaltet zwischen Desktop und Anwendung um, Taste 3 öffnet das Service-Menü (dort steckt „ipconfig"), Taste 4 trägt ein Maus-Symbol, Taste 5 ein Auge und ein Helligkeitssymbol (bisher keine Reaktion beobachtet).

Bedient werden sie von `matrixscanner.exe` aus dem Abbild (Texte darin: Registry-Zweige `Drivers\Matrixscanner_57/_104/_121/_151` mit `ScanCodeKey%d`, „Hotkey", „Servicetool", „Display Control" mit „Contrast"/„Brightness", Passwortabfrage für Tasten).

Mit der Diagnosefassung von `panel.exe` mitgeschrieben (11:15:40): `syskeydown 18`, `syskeyup 27`, `keyup 18`, danach verliert das Panel Aktivierung und Fokus. Das ist Alt+Esc (Fensterwechsel) und passt zu Taste 2 – **diese Taste kommt also als normale Tastatureingabe beim Programm an**. Von den anderen Tasten kam in diesem Lauf keine Tastenmeldung an; welche davon gedrückt wurden, ist nicht festgehalten.
- Korrektur (Beobachtung des Nutzers): Taste 2 blendet das Panel **nicht** aus. Das Panel bleibt sichtbar oben; man sieht nur die Fenster-Animation des anderen Programms (hier die Eingabeaufforderung). Das Panel verliert dabei laut Diagnose die Tastatureingabe, nicht die Anzeige.

### Test „nk.bin von der Karte" vorbereitet (25.12.2026)

- Der Bootloader lädt, wenn vorhanden, `nk.bin` aus dem Hauptverzeichnis der CF-Karte („ATA-Image") statt des Abbilds im Flash; Format laut Texten nicht eindeutig (blockweises Laden in den Speicher).
- **Sicherung bestätigt:** Die 32-Bit-Summe über die 0x3D2B07 Doppelwörter des Abbilds in `firmware/cp312-flash.bin` ab 0x100100 ergibt 0x19B7778D – genau den Wert, den der Bootloader beim Start meldet („CHECKSUM OK dwCRCRam=19B7778D"). Das gesicherte Betriebssystem-Abbild ist damit bitgenau.
- `firmware/nk-test/nk.bin` (16 034 844 Byte, SHA-256 0d54751c…8bf5a222): dieses Abbild unverändert, ohne den 0x100 Byte langen Container-Kopf. Per FTP nach `\CfDisk\cfroot\nk.bin` geladen (FTP reicht nicht ins Hauptverzeichnis der Karte). Muss am Gerät nach `\CfDisk\nk.bin` verschoben werden. Noch nicht gestartet; ob der Bootloader dieses rohe Format annimmt, ist offen.

### Start von der Karte ausprobiert (25.12.2026)

`nk.bin` vom Nutzer nach `\CfDisk\nk.bin` verschoben. Mitschnitt `research/seriell/112924_debug_boot_nk_von_karte.bin`:
- Bootloader findet die Datei („File 'nk.bin' : Start Sektor : 0000049F"), meldet **„Downloading .NB0 file"**, lädt 0x7A58 Blöcke von der Karte, „Image Transfer Complete", Sprung nach 0xA1001000. Das rohe Abbild ohne Container-Kopf wird also angenommen. Eine Prüfsumme wird auf diesem Weg nicht gemeldet.
- Der Kern startet und lädt Treiber (INTERBUS-Treiber mit „NODE_INIT_FAIL" – Zusatzkarte nicht angeschlossen, LAN91C111, USB-Host, Grafik 800×600×16).
- Unterschied zum Start aus dem Flash: „OEMGetExtensionDRAM : ImgSize = **0 MB**" (aus dem Flash: 15 MB); die Zeile „CLEANBOOT Clearing RAM" fehlt.
- Letzte Zeilen: HID-Meldungen, „HID_Set: CursorState = 1"; danach kommt nichts mehr. Nutzer: Start langsamer, wirkt nicht vollständig. Kein Ping auf 192.0.2.172 (auch 1–2 Minuten später nicht).
- Ein vollständiges Vergleichsprotokoll eines Starts aus dem Flash fehlt noch (frühere Mitschnitte enden bei der Kartenerkennung).

### Vergleich: Start aus dem Flash (über Monitor `f`) gegen Start von der Karte (25.12.2026)

Mitschnitt `research/seriell/113420_debug_boot_flash_vollstaendig.bin` (Leerzeichen, dann `f`; Gerät danach per Ping erreichbar). Ab dem Kernstart sind beide Protokolle Zeile für Zeile gleich, mit zwei Ausnahmen:
- „OEMGetExtensionDRAM : ImgSize = 15 MB" (Flash) gegen „ImgSize = 0 MB" (Karte);
- der Start von der Karte endet nach „HID_Set: CursorState = 1". Aus dem Flash folgen noch: „Matrixscanner started", „LioCheckCf1Disk", „CFLaunch started", „Found calibration data", „AppStarter" (kopiert `\CfDisk\KW_ProVisIt\visit.ini`, „detected IBS G4 Master", Projekt `\CfDisk\KW_ProVisIt\demo.vwt`), DHCP-Adresse 192.0.2.172, Gateway 192.0.2.1, Rechnername CP312_000xxxxx.

Deutung (nicht bewiesen): Beim Laden als rohes Abbild („.NB0") trägt der Bootloader die Abbildgröße nicht ein; der Kern teilt daraufhin den Speicher anders ein und bleibt vor dem Start der Anwendungen stehen. Der Bootloader kennt laut Texten auch das Windows-CE-Paketformat („Downloading .BIN file", Kennung „B000FF"); ob er damit die Größe einträgt, ist ungeprüft.

**Achtung:** Solange `\CfDisk\nk.bin` auf der Karte liegt, bleibt jeder normale Start so hängen; aus dem Flash startet das Gerät dann nur über das Monitorprogramm (`f`).

### Zweiter Versuch vorbereitet: nk.bin im Windows-CE-Paketformat (25.12.2026)

`firmware/nk-test/nk_paket.bin` (16 037 811 Byte, SHA-256 6946d19f…7f1edba2): dasselbe Abbild im Paketformat „B000FF" – Kopf mit Startadresse 0x80000000 und Länge, 245 Blöcke zu 64 KB mit Bytesumme, Schlusssatz mit Einsprung 0x80001000. Gegenprobe (wieder ausgepackt) bitgleich mit dem rohen Abbild. Per FTP als `\CfDisk\cfroot\nk.bin` hochgeladen und zurückgelesen (bitgleich). Muss am Gerät nach `\CfDisk\nk.bin` verschoben werden. Noch nicht gestartet; Blockgröße und Adressen sind meine Annahme.

### Start von der Karte gelungen (25.12.2026)

Mitschnitt `research/seriell/114012_debug_boot_nk_paket_von_karte.bin`, mit `nk.bin` im Paketformat in `\CfDisk`: „Downloading .BIN file", „Image start 0x80000000 length 0x00F4AC1C", 0x7A5D Blöcke von der Karte, „End of image. Launch address=80001000h", „StartOS(): ImgSize = 15MB", pTOC gefunden, „Checksums verified correct", CLEANBOOT, Sprung nach 0xA1001000. Der Kern meldet „ImgSize = 15 MB", der Start läuft vollständig durch (Matrixscanner, CFLaunch, AppStarter, DHCP 192.0.2.172); Gerät per Ping erreichbar.

**Ergebnis:** Das Gerät startet ein Windows-CE-Abbild im Paketformat „B000FF" von der CF-Karte, ohne das Flash zu verändern. Das rohe Format scheitert an der fehlenden Größenangabe. Werkzeug zum Umpacken: `tools/pack_nk.py` (64-KB-Blöcke, Bytesumme je Block, Start 0x80000000, Einsprung 0x80001000). Zurzeit liegt die unveränderte Kopie des Originals als `\CfDisk\nk.bin` auf der Karte; das Gerät startet damit bei jedem Einschalten von der Karte (etwas langsamer als aus dem Flash).

### Autostart des Herstellers untersucht (25.12.2026)

`cflaunch.exe` (aus dem Abbild, disassembliert): kalibriert bei Bedarf den Touch, wartet auf `\CfDisk` (öffnet dazu `\CfDisk\cflaunch.tst`) und auf eine IP-Adresse an LAN90001, öffnet dann **`HKEY_LOCAL_MACHINE\CFLaunch`** und liest nacheinander die Zeichenketten **`startpath00` … `startpath09`**. Jeder vorhandene Eintrag wird als Programm gestartet (Text hinter „.exe" als Parameter); fehlende Nummern werden übersprungen. In der Registry des Geräts steht nur `startpath00 = \windows\AppStarter.exe` (startet ProVisIt/OPC, ohne Projekt die Demo).

Folgerung: Ein Eintrag `startpath01 = \CfDisk\cfroot\webs\panel.exe` würde das Panel nach Karte und Netzwerk automatisch starten. Die Registry liegt im Flash (Bereich um 0x80000); eine Änderung muss dorthin gesichert werden, sonst ist sie nach dem Ausschalten weg. Noch nichts geändert.

### Was `AppStarter.exe` tut (disassembliert, 25.12.2026)

Reihenfolge im Code (Texte und Aufrufe in Code-Reihenfolge gelesen; Verzweigungen nur grob nachvollzogen):
1. `SetupCfDisk`: wenn eine Karte steckt, fehlende Vorgaben von `\windows` auf die Karte kopieren und Ordner anlegen: `\CfDisk\mona_user.ini`, **`\CfDisk\cfroot`** (legt den Ordner an), `\CfDisk\KW_ProVisIt\VisIt.ini`, `…\demo.vwt`, `\CfDisk\KW_OPC20\OpcProject\CP3xx.opc`.
2. Registry-Zweige anlegen, falls sie fehlen: `SOFTWARE\Suetron\RemanentMemory` (Werte „PLC", „Visu", „Reserved"), `SOFTWARE\KW-Software\…\RegKey` für ProVisIt 2.3 und ProConOS OPC Server 2.0 (fest einprogrammierte Schlüsseltexte, hier nicht wiedergegeben).
3. `\CfDisk\KW_ProVisIt\visit.ini` nach `\windows` kopieren.
4. Im Zweig „detected IBS G4 Master": startet **`\windows\OPCRegister`**, dann **`\windows\mona`**, dann **`\windows\PROVISIT`** mit dem zuletzt benutzten Projekt aus der Registry (`LastProjectFilePath`, Parameter `/R /F`); fehlt das Projekt oder beim ersten Lauf: `\CfDisk\KW_ProVisIt\demo.vwt /R /F`.
5. Startet einen Hintergrundfaden, der das zuletzt geöffnete Projekt in die Registry schreibt.
Was im Zweig „no IBS G4 Master detected" gestartet wird, ist nicht nachvollzogen; im Startprotokoll dieses Geräts erscheint „detected IBS G4 Master".

### Autostart des Panels eingerichtet (25.12.2026)

Vom Nutzer in RegEdit eingetragen: `HKEY_LOCAL_MACHINE\CFLaunch`, `startpath01 = \CfDisk\cfroot\webs\panel.exe`. Beobachtung des Nutzers nach dem Neustart: Das Panel startet von selbst und erscheint früher als die beiden Herstellerprogramme. (Dass die Registry dafür ins Flash gesichert wurde, ergibt sich daraus, dass der Eintrag den Neustart überstanden hat; auf welchem Weg gesichert wurde, ist hier nicht festgehalten.)

### Unkenntlich gemacht für die Veröffentlichung (25.12.2026)

- In allen Texten und Mitschnitten ersetzt: Seriennummer des Geräts, Seriennummer der INTERBUS-Karte (auch im Gerätenamen), die letzten drei Bytes der MAC-Adresse (auch das EEPROM-Wort im Startprotokoll), die Adressen aus dem Hausnetz (`192.0.2.x` steht für das Netz des Geräts, `198.51.100.x` für das des Laptops).
- In Fotos geschwärzt: Typenschild (Strichcode, Nummer, hinterer Teil der MAC-Adresse) und die Nummern auf dem Windows-CE-Lizenzaufkleber in `bilder/05_rahmen_typenschild_schalter/20261218_072940`, `…072941`, `…072945`, `…072947`; der Seriennummern-Aufkleber der INTERBUS-Karte in `bilder/04_interbus_master/20261218_072852`, `…072855`, `…072858`, `…072859`. Diese acht Fotos sind dabei neu gespeichert worden (aufrecht, ohne Metadaten).
- Ebenfalls unkenntlich gemacht: die laufenden Nummern auf den Aufklebern der Hauptplatine („GPR …") und der Zusatzplatine (zweite Zeile unter „76744.030"), im Text und in 12 Fotos (`bilder/01_…/20261217_222909`, `…222910`; `bilder/02_…/…222925`, `…222926`, `…222930`, `…222934`, `…222937`; `bilder/03_…/…222915`, `…222916`, `…222941`; `bilder/04_…/20261218_072832`, `…072839`). Die Typnummern 76772.031 und 76744.030 sind lesbar geblieben. Auch diese Fotos sind neu gespeichert worden.
- Nicht geschwärzt: Aufkleber auf Display (LG.Philips, Strichcodes), Touch-Folie (S/N) und Inverter.

### Ton: Summer-Funktion in der Hersteller-Bibliothek (25.12.2026, abends)

Frage des Nutzers: Hat das Gerät einen Piepser oder Lautsprecher? Befund aus dem entpackten Abbild, nichts am Gerät gemessen:

- **Kein Lautsprecher-Weg:** Im Abbild fehlen `waveapi.dll` und ein Audiotreiber (`ceconfig.h` nennt sie zwar als Bestandteile, die Dateien sind in der Modulliste nicht vorhanden). Die mitgelieferten `.wav`-Dateien sind damit ohne Wirkung. Im Anwenderhandbuch 6908 kommt kein Wort zu Ton, Summer oder Lautsprecher vor.
- **Summer-Funktion vorhanden:** `cp3api.dll` exportiert `?CP3Buzzer@@YAXG@Z` (`void CP3Buzzer(unsigned short)`). Laut Disassemblat ruft sie `KernelIoControl` mit dem Code 0x0101284C auf; der Kern (`nk.exe`, Routine bei 0x800402B4) schreibt den übergebenen Wert, um 6 Bit nach links geschoben, als 16-Bit-Wort an die virtuelle Adresse **0xAB900018**. Bedeutung der Bits unbekannt (an/aus, Tonhöhe oder Dauer).
- Kein Programm im Abbild nennt `CP3Buzzer` beim Namen; ob eines die Funktion über die Ordnungszahl benutzt, ist nicht geprüft.
- **Offen:** ob ein Summer bestückt ist. Auf den Fotos habe ich keinen sicher erkannt.
- Testprogramm `tools/buzzer/buzzer.c` (gebaut als `tools/ergebnis/buzzer.exe`, per FTP nach `/webs/` geladen): ohne Angabe die Werte 1, 2, 4 … 512 je 0,5 s, mit Zahl diesen Wert 1 s lang. 
- **Erster Lauf (Nutzer, 25.12.2026 abends): zwei Töne gehört** – ein Summer ist also vorhanden. Welche der zehn Schritte tönten, ist nicht sicher (Vermutung des Nutzers: die ersten beiden). Das Programm zeigt deshalb jetzt vor jedem Wert eine Meldung (Werte 1, 2, 3, 4, 8 … 512, je 1 s).
- **Zweiter Lauf (Nutzer): Werte 1, 2 und 3 geben je einen Ton, von 1 nach 3 höher werdend; ab Wert 4 bleibt der Summer stumm.** Damit sind die beiden unteren Bits des Arguments (Registerbits 6 und 7) die Tonwahl: 0 = aus, 1 = tief, 2 = mittel, 3 = hoch. Die Werte 4 bis 512 (Registerbits 8 bis 15 einzeln) bewirken hörbar nichts. Tonhöhen in Hertz nicht gemessen.

### Helligkeit und Abdunkeln (25.12.2026, abends)

- `cp3api.dll` exportiert `CP3SetBrightness`/`CP3GetBrightness` und `CP3SetContrast`/`CP3GetContrast` (je ein Zeiger auf ein Byte). Laut Disassemblat (Kern-Aufrufe 0x01012828/0x0101282C bzw. 0x01012820/0x01012824) schreibt der Kern `32 − Wert` an die virtuellen Adressen 0xA6E00004 (Helligkeit) und 0xA6D00004 (Kontrast). Vermutung, nicht belegt: das sind die Tastverhältnis-Register der beiden PWM-Kanäle des PXA255.
- Versuch über das Panel (`cp312/set/brightness` 32, 24, 16, 8, 0 im Abstand von 5 s, 19:46:42 bis 19:47:07): laut Nutzer wird das Display zu kleineren Werten hin dunkler, „aber nur Nuancen", und war nie ganz aus.
- Im Abbild gibt es die Systemsteuerungsseite für die Hintergrundbeleuchtung (`cplmain.cpl`, Registry `ControlPanel\BackLight` mit `ACTimeout`/`BatteryTimeout`), aber keinen Beleuchtungstreiber in der Modulliste; ob die Seite etwas bewirkt, ist nicht geprüft.
- Offen: ein Weg, die Beleuchtung ganz abzuschalten. Nächster Versuch: Anfrage an den Bildschirmtreiber `sed1386.dll` über `ExtEscape` (im Panel als `cp312/set/video` eingebaut, noch nicht gelaufen).
- Abfrage des Bildschirmtreibers über das Panel (`cp312/set/video = ?`, 19:53:31): `query set=0 get=0` – `sed1386.dll` unterstützt das Abschalten über `ExtEscape` (SETPOWERMANAGEMENT) nicht. Helligkeit beim Start des Panels: 32.
- Registeradressen des Grafikbausteins aus der gespeicherten Registry im Flash (`Drivers\Display\SED1386_121_TFT`): `RegBase` = 0x14000000, `MemBase` = 0x14200000, `MediaPlug` = 0x14001000.
- Aus dem Datenblatt des S1D13806 (X28B-A-001-13, Abschnitte 8.4 und 6.4; gelesen über eine Kopie im Netz): REG[000h] liest 1Ch (Produktcode 000111b, Revision 00b). REG[004h]/[005h] legen GPIO0–12 als Ein- oder Ausgang fest (1 = Ausgang), REG[008h]/[009h] setzen bzw. lesen sie. REG[040h] Bit 7 schaltet nur die Bilddaten auf null. REG[1F0h] Bit 0 schaltet den Stromsparmodus ein (Bit 4 muss 1 bleiben; danach kein Speicherzugriff), REG[1F1h] meldet den Zustand, REG[1FCh] Bit 0 schaltet die LCD-Signale ein und aus. **Der Baustein hat keinen eigenen Anschluss für die Displayversorgung oder die Beleuchtung**; wenn die Beleuchtung über ihn geschaltet wird, dann über einen der GPIO-Anschlüsse. Welcher das wäre, ist offen.
- Im Panel als Diagnose eingebaut, noch nicht gelaufen: `cp312/set/s1d` (`r` = Register 000, 001, 004, 005, 008, 009, 040, 1F0, 1F1, 1FC melden; `w ADR WERT` = ein Byte schreiben).
- Register des S1D13806 über das Panel gelesen (20:04:23): `000=1C 001=00 004=00 005=00 008=00 009=00 040=05 1F0=10 1F1=00 1FC=01`. Die Kennung 1Ch stimmt mit dem Datenblatt überein, der Zugriff aus einem normalen Programm auf 0x14000000 funktioniert also. **Alle 13 GPIO-Anschlüsse des Grafikbausteins sind Eingänge** – die Beleuchtung wird nicht über ihn geschaltet.
- Adresstabelle des Kerns (`nk.exe`, Dateioffset 0x1A88) gelesen: virtuell 0xAB900000 = physikalisch 0x08000000 (CPLD-Register, dort auch der Summer bei +0x18); virtuell 0xA6200000 = physikalisch 0x40000000 (Prozessorregister). Damit sind 0xA6D00004 und 0xA6E00004 die Tastverhältnis-Register von PWM0 (Kontrast) und PWM1 (Helligkeit) – die Vermutung von oben ist bestätigt.
- Startcode des Kerns (ab virtuell 0x80001300, Tabelle bei 0x8000152C): GPDR0 = 0xC3E39080, GPDR1 = 0x00BFAB82, GAFR0_L = 0x81004000, GAFR0_U = 0xA500001A, GAFR1_L = 0x699A8058, GAFR1_U = 0x00058AAA. Daraus abgelesen: GPIO16/17 sind die PWM-Ausgänge; **GPIO21 bis GPIO25 sind die einzigen Ausgänge der ersten beiden Bänke ohne Sonderfunktion** und damit Kandidaten für das Ein-/Ausschalten der Beleuchtung. Die dritte Bank (GPIO64–80) habe ich aus dem Code nicht abgelesen. Nichts davon ist am Gerät geprüft.
- Im Panel als Diagnose eingebaut, noch nicht gelaufen: `cp312/set/gpio` (`r` = Register melden, `p N MS` = Ausgang N kurz umschalten und selbsttätig zurücksetzen).
- GPIO-Register des PXA255 über das Panel gelesen (20:09:29, Gerät im Betrieb, Beleuchtung an): GPLR0–2 = 147DF3AD 29FFDFFF 03DFECE8; GPDR0–2 = C3E39880 00BFAB82 0001C000; GAFR0_L = 81004000, GAFR0_U = A500001A, GAFR1_L = 699A9558, GAFR1_U = 00058AAA, GAFR2_L = A0000000 (GAFR2_U in der Meldung abgeschnitten). Gegenüber dem Startcode ist zusätzlich GPIO11 Ausgang. **Ausgänge ohne Sonderfunktion und ihr Pegel: GPIO11 = 0, GPIO21 = 1, GPIO22 = 1, GPIO23 = 0, GPIO24 = 0, GPIO25 = 0.** In der dritten Bank sind nur GPIO78–80 Ausgänge (78 und 79 als Chip-Select; 80 vermutlich ebenso, nicht gelesen). Welcher der sechs die Beleuchtung schaltet, ist noch nicht ausprobiert.
- Umschaltversuch über das Panel (`cp312/set/gpio = p N 2000`, 20:10:37 bis 20:11:46): GPIO21 und GPIO22 je 2 s auf 0, GPIO11, GPIO23, GPIO24 und GPIO25 je 2 s auf 1, jeweils selbsttätig zurückgesetzt; das Panel blieb online. **Laut Nutzer passierte bei keinem der sechs etwas am Display.** Die Beleuchtung wird also nicht über einen dieser Prozessor-Ausgänge geschaltet. Was die sechs Ausgänge schalten, ist offen.
- **Bootloader, Einschalten der Anzeige (Disassemblat, Ladeadresse 0x8C078000 aus den Verweisen auf die Meldungstexte bestimmt):** Die Routine bei 0x8C08C7DC (Meldung „Initializing SED1386 Graphic-Controller") liest den Display-Typ aus CPLD-Register +0x14 (Bits 4–7; bei diesem Gerät 9) und ruft am Ende 0x8C08D928 auf. Diese setzt für PWM0 und PWM1 je Steuerwert 16, Tastverhältnis 16, Periode 255 und **löscht im CPLD-Register +0x10 (physikalisch 0x08000010, 16 Bit) erst die Bits 7 und 5, nach einer Wartezeit für die Display-Typen 8 bis 11 die Bits 7, 6 und 5**. Die Gegenroutine bei 0x8C08DA00 setzt die PWM-Register auf 0 und setzt in +0x10 nacheinander Bit 6 und Bit 5 und löscht Bit 7. Daraus gefolgert, nicht am Gerät geprüft: Display-Versorgung und Beleuchtung hängen an den Bits 5 bis 7 von CPLD +0x10, bei diesem Display-Typ bedeutet „gelöscht" eingeschaltet. Welches Bit die Beleuchtung ist, zeigt erst der Versuch.
- Im Kern beschreibt eine Routine CPLD +0x16 mit 1 und setzt danach GPIO21 (0x8003EB84); Zweck unbekannt, sieht nach Neustart aus – nicht anfassen.
- Im Panel als Diagnose eingebaut: `cp312/set/mem` (`r16 ADR N` lesen, `w16 ADR WERT` schreiben, `p16 ADR WERT MS` kurz ändern und zurücksetzen; auch mit 8 und 32 Bit).
- CPLD-Register über das Panel gelesen (`cp312/set/mem = r16 08000000 10`, 20:16:01 und 20:16:07): untere Bytes von +0x00 bis +0x1E: FF 03 40 04/02 00 8F 01 0F 10 00 93 01 00 00 00 00 (das obere Byte wechselt zwischen den Lesungen und ist offenbar nicht belegt; +0x06 las einmal 04, einmal 02). +0x14 = 93 passt zum Display-Typ 9, +0x10 = 10 heißt Bits 5 bis 7 gelöscht. Ab +0x20 kam einmal 0000, einmal F260 – dort liegt vermutlich nichts.
- **Versuch am Gerät (20:18 bis 20:20, je ein Bit von CPLD +0x10 für 3 s gesetzt, vom Panel selbst zurückgesetzt, Beobachtung des Nutzers):**

  | Bit | geschriebener Wert | Wirkung |
  |---|---|---|
  | 5 | 0x30 | Bildschirm weiß, Beleuchtung bleibt an |
  | 6 | 0x50 | **alles aus** (zweimal ausgeführt; beim ersten Mal vom Nutzer als „aus" gemeldet) |
  | 7 | 0x90 | nichts zu sehen |

  Damit ist Bit 6 von CPLD +0x10 (physikalisch 0x08000010) der Schalter für die Hintergrundbeleuchtung: 0 = an, 1 = aus. Das Panel blieb bei allen Versuchen am Netz. Stromaufnahme nicht gemessen.
- Ins Panel eingebaut (noch nicht auf dem Gerät gelaufen): Zustand „aus" setzt Bit 6, Aufwecken löscht es; siehe `tools/panel/LIESMICH.md`.
- Fertige Fassung am Gerät geprüft (20:22 bis 20:25): Beleuchtung per MQTT aus und an; mit `dimafter = 10` schaltet das Panel selbst ab (20:24:37) und geht bei Berührung wieder an (20:24:39), ohne dass dabei ein Tastendruck gemeldet wird; spätere Berührungen lösen normal aus. Der Touch arbeitet also auch bei ausgeschalteter Beleuchtung. Vom Nutzer so beobachtet und bestätigt.


### Front-LEDs (PLC blinkt im Sekundentakt) – Suche, Stand 25.12.2026, 21:00

Ziel: die blinkende PLC-LED abschalten. **Noch nicht gefunden.** Geprüft und ausgeschlossen:

- `cp3api.dll` `CP3LedOpen`/`CP3LedState` → `localio.dll` (Tabelle mit 64 LEDs, Blink-Thread mit 500 ms) → Kern-IOCTL 0x01012804 → 8 Byte (invertiert) nach Kern-RAM 0x8C13FD08 (physisch 0xA013FD08). Die Tastenabfrage des Kerns (0x8003FE48) gibt je Spalte (Auswahl in CPLD +0x06) die unteren 4 Bit davon auf CPLD +0x0A aus. Am Gerät: `led 1 1 1` setzt Spalte 1 Bit 0 (Puffer `FF FE FF …`), LED 2 ändert nichts; an den Front-LEDs keine sichtbare Wirkung. Der Puffer war komplett `FF`, während PLC blinkte → die Front-LEDs hängen nicht an dieser Matrix.
- CPLD +0x0A Bit 6/7 kommen aus dem Kern-Statusbyte 0xACF3031B (physisch 0xA0F3031B, steht auf `40`); auf `00` und `C0` gesetzt (je 6 s): keine Wirkung. Zurückgelesen wird +0x0A nicht als Ausgabewert.
- CPLD +0x0E (Bootloader schreibt beim Start 1, 3, 7; im Betrieb `0F`): 0, 1, 3, 7 je 6 s: keine Wirkung.
- CPLD +0x08 (`CP3WriteIO`; Bootloader schreibt dort 1 bzw. 2 in Fehler-Endlosschleifen): Bit 0, 1, 2 je 5 s: keine Wirkung (Bit 2 vom Nutzer nicht ausdrücklich bestätigt).
- Schnelle Abtastung (etwa 8 je Sekunde, 5 bis 6 s): kein PXA-GPIO und kein CPLD-Register +0x00…+0x1E wechselt im Sekundentakt. Was wechselt: GPIO 7/12/16/28/31 (Takte, PWM, AC97), GPIO 58–77 unregelmäßig, CPLD +0x06 (Spaltenauswahl), +0x0A.
- Messfehler bis 20:55: das Testskript tastete durch einen Empfangs-Timeout von 1 s fast genau im Sekundentakt ab; die früheren langsamen Abtastungen sagen über ein 1-Hz-Blinken nichts aus. Erst die schnelle Abtastung oben zählt.

Offen: ob das Blinken schon vor dem Start von Windows CE beginnt (dann CPLD/Bootloader) oder erst danach (dann ein Programm); welcher Baustein die LED auf der Platine treibt.

Nachtrag 21:05: Startablauf laut Nutzer: im roten Bootloader blinken PLC und SYS, dann beide aus, dann beginnt PLC zu blinken, erst danach erscheint Windows. Der Bootloader hat eine Testroutine (0x8C08822C), deren Meldungen die beschreibbaren CPLD-Register benennen (Zuordnung aus der Reihenfolge der Prüfungen im Code):

| Offset | Name im Bootloader | Befund |
|---|---|---|
| +0x06 | `KbdOut` | Spaltenauswahl der Tastenabfrage |
| +0x08 | `wPlcOut` | nimmt nur die unteren 4 Bit an (`FF` geschrieben, liest `0F`); alle vier 6 s gesetzt, Wirkung vom Nutzer nicht mehr bestätigt |
| +0x0A | `wLedOut` | Bit 0–3 LED-Matrix, Bit 6/7 ohne Wirkung; Bit 4/5 schreibt der Kern immer als 0 – **ungeprüft** (Kern überschreibt das Register laufend) |
| +0x0C | `wBCR` | liest `01`, **ungeprüft** |
| +0x12 | `wRtcOut` | liest `00`, **ungeprüft** |
| +0x18 | `wBeep` | Summer |

Eingänge laut derselben Routine: +0x00 `KBD IN`/`PLC IN`, +0x02 KeySwitch und Batt_OK, +0x04 CPLD- und IBS-Revision, +0x14 `LCD_IDENT`/`HW_IDENT`/IBS-IDs. +0x0E ist ein Fortschrittsregister (Bootloader und Kern schreiben 1, 3, 7, 15), lässt sich schreiben und zurücklesen, wirkt nicht auf die LEDs. Vom Nutzer auf nach Neujahr vertagt. Am Gerät zurückgestellt: +0x08 = 0, +0x0E = `0F`, Statusbyte = `40`.

