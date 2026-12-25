# Serielle Mitschnitte

Dateiname = Uhrzeit des Beginns (HHMMSS) und Inhalt. Alle Mitschnitte sind Rohdaten.

| Datei | Anschluss | Inhalt |
|---|---|---|
| `220158_*`, `220713_*`, `071601_*`, `071943_*`, `072018_*` | frühe Versuche mit verschiedenen Geschwindigkeiten, vor der Reparatur | siehe `../BEFUND-software.md`; überwiegend leer |
| `085907_x4_boot_38400.bin`, `090218_x4_swap_boot_38400.bin` | X4 | 0 Byte – an X4 kommt beim Start nichts |
| `094304_x4_com1_9600.bin`, `094417_x4_com1oder2_9600.bin` | X4, 9600 8N1 | `dir`-Ausgabe aus Windows CE → X4 = COM1 |
| `105506_debug_boot_38400.bin` | Debug-Leiste | erstes Startprotokoll (endet bei der Kartenerkennung) |
| `110227_debug_monitor_38400.bin` | Debug-Leiste | Einstieg ins Monitorprogramm, Befehlsliste |
| `110454_debug_monitor_a_i_o_f.bin` | Debug-Leiste | Monitorbefehle a, i, o, dann Start mit f |
| `112924_debug_boot_nk_von_karte.bin` | Debug-Leiste | Start mit rohem `nk.bin` von der Karte – bleibt hängen |
| `113420_debug_boot_flash_vollstaendig.bin` | Debug-Leiste | **vollständiger Start aus dem Flash** (Vergleichsprotokoll) |
| `114012_debug_boot_nk_paket_von_karte.bin` | Debug-Leiste | **vollständiger Start von der Karte** im Paketformat |

Debug-Leiste: 38400 Baud 8N1, 3,3-V-Pegel. Gesendet wurden nur ein Leerzeichen (Monitor) und die Befehle a, i, o, f.

In den Mitschnitten sind Seriennummer, Gerätename, die letzten drei Bytes der MAC-Adresse (auch das zugehörige
EEPROM-Wort) und die per DHCP bezogenen Adressen nachträglich ersetzt worden (`x` bzw. `192.0.2.x`). Sonst sind es
die unveränderten Rohdaten.
