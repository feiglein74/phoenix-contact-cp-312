---
title: Phoenix Contact CP 312 ETH — repair, reverse engineering, Home Assistant panel
---

Repair and reverse-engineering notes for a **Phoenix Contact CP 312 ETH** (order no. 2730682), an industrial
touch operator panel with INTERBUS interface, built by Sütron around 2006: Intel PXA255, 64 MB RAM, 32 MB
flash, 800×600 touch display, Ethernet, CompactFlash, Windows CE 4.2.

![The repaired CP 312 ETH running again: 800 × 600 touch display showing the Phoenix Contact logo background it has come up with since the first successful boot, five membrane keys and the PLC/SYS LEDs below](bilder/hero.jpg)

<img src="bilder/hauptplatine.jpg" alt="Main board of the CP 312 ETH: Intel PXA255, Xilinx CPLD, SMSC LAN91C111, CompactFlash card, piggyback board on the right" width="640">

## What you will find here

- **Connector pinouts** — JTAG of the PXA255 and of the Xilinx CPLD on two unlabeled 8-pin Molex PicoBlade
  headers, and the debug console (38400 8N1, 3.3 V) on a 4-pin header
- **Fault finding over JTAG** — an address-bit test with OpenOCD and a Bus Pirate that led to one bad solder
  joint at a 22 Ω series resistor network on address line MA19
- **Bootloader monitor** — the "CP3 System Monitor" behind `press any key to enter monitor program`, with its
  command list and which commands write
- **Boot from CF card** — the bootloader starts `nk.bin` from the card root if it is a Windows CE `B000FF`
  package, leaving the flash untouched
- **Flash dump analysis** — layout of the 32 MB flash, the unpacked Windows CE 4.2 image (145 modules,
  130 files), checksum verified against the bootloader's own
- **Own software for Windows CE 4.2 on ARM** — CeGCC toolchain setup and a 13 kB MQTT client with twelve
  touch buttons, started through the vendor's autostart mechanism

## The short story

The unit arrived not booting. A JTAG address-bit test showed that address line MA19 settled only after
milliseconds, so the bootloader crashed at every 1 MB boundary. The cause was a bad joint at one resistor of
a series resistor network next to the CPU. After resoldering it, the panel has been running again since
2026-12-25: display, touch, front keys, Ethernet and CF card. It now autostarts a self-written MQTT panel;
connecting that to Home Assistant is the next step.

## Documents (German)

| Document | Content |
|---|---|
| [Overview](README.md#deutsch) | start here: device, state, access, boot sequence, changes made |
| [Chronicle](research/CHRONIK.md) | every measurement and dead end in order, with the photo index |
| [Flash analysis](research/FLASH_ANALYSE.md) | how the flash was read, its layout, the unpacked image, the bootloader |
| [Early software findings](research/BEFUND-software.md) | CF card and manuals, as of 2026-12-24 |
| [Serial captures](research/seriell/LIESMICH.md) | boot logs from the debug console, list of capture files |
| [Tools]({{ site.github.repository_url }}/tree/main/tools) | JTAG scripts, `pack_nk.py`, the MQTT panel source |
| [Sources](QUELLEN.md) | manufacturer documents and tools used |

Manufacturer manuals, datasheets and the device firmware are not published here (copyright).

Source and photos: [{{ site.github.repository_nwo }}]({{ site.github.repository_url }}) ·
License: CC BY-SA 4.0 for own content, see [LICENSE](LICENSE.md).
