# TODO — Phoenix Contact CP 312 ETH

Stand 25.12.2026. Das Gerät läuft; offen ist der Weg zum Panel für Home Assistant und einige Hardwarefragen.

## 1. Panel an Home Assistant anbinden
**Status:** offen
- `panel.ini` auf den eigenen MQTT-Broker umstellen (eigener Benutzer nur für das Panel; das Passwort liegt im
  Klartext auf der Karte und ist per FTP ohne Anmeldung lesbar).
- Anmeldung mit Benutzer und Passwort testen (eingebaut, nie gegen einen echten Broker gelaufen).
- Belegung der zwölf Tasten festlegen, Automationen in Home Assistant schreiben.

## 2. Panel ausbauen
**Status:** offen
- Zeilenumbruch für lange Beschriftungen, Werteanzeigen (Temperatur, Uhr), mehrere Seiten, Abdunkeln.
- Diagnosemeldungen (`cp312/debug`) wieder entfernen oder abschaltbar machen.
- Entscheiden, ob die Herstellerprogramme weiter mitstarten sollen (`startpath00`).

## 3. Batterie und Uhr
**Status:** offen – Deckel ist noch ab
- Batterie anschließen; prüfen, ob „no batt found" aus dem Startprotokoll verschwindet und die Uhr ein
  Ausschalten übersteht.

## 4. Netzwerk
**Status:** offen
- Feste Adresse im Router (das Gerät bezieht sie per DHCP).
- Ports 1962 und 4777 den Herstellerprogrammen zuordnen.
- Der FTP-Dienst ist anonym und schreibbar – für den Dauerbetrieb überdenken.

## 5. Ungeklärte Hardwarefragen
- Zählrichtung der 4-poligen Debug-Leiste festhalten.
- Pin 5 der ersten 8-poligen Leiste; COM2; Funktion von Folientaste 4; warum Folientaste 5 nichts zeigt.
- Monitorbefehle `c` (Konfigurationsmenü) und `h` (Hardwaretest) ansehen – erst klären, was sie verändern.
- Warum das Display bei den ersten Starts dunkel blieb; kurzer Versorgungseinbruch nach dem Löten.
- Dauerhaltbarkeit der nachgelöteten Stelle N4 (Adressbit-Test `tools/jtag/abits.tcl` gelegentlich wiederholen).
- USB-Buchse X8 meldet sich am PC nicht an.

## 6. Mögliche Erweiterungen
- Verändertes Windows-CE-Abbild von der Karte starten (Weg ist erprobt, siehe `README.md` Abschnitt 6).
- Linux auf dem Gerät: nicht begonnen; bräuchte eigenen Vorspann und Hardwarebeschreibung.
- VNC-Betrachter `view.exe` ist gebaut, aber nie auf dem Gerät getestet.
