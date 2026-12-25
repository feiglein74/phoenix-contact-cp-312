#!/usr/bin/env python3
"""Packt ein rohes Windows-CE-Abbild (Speicherabbild ab 0x80000000) ins Paketformat "B000FF",
das der Bootloader des CP 312 ETH als \\CfDisk\\nk.bin startet.
Aufruf: pack_nk.py ROH.bin PAKET.bin"""
import struct, sys
START, LAUNCH, CH = 0x80000000, 0x80001000, 0x10000
raw = open(sys.argv[1], "rb").read()
out = bytearray(b"B000FF\n" + struct.pack("<II", START, len(raw)))
for o in range(0, len(raw), CH):
    d = raw[o:o + CH]
    out += struct.pack("<III", START + o, len(d), sum(d) & 0xFFFFFFFF) + d
out += struct.pack("<III", 0, LAUNCH, 0)
open(sys.argv[2], "wb").write(out)
print(len(out), "Byte geschrieben")
