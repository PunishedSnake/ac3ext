#!/usr/bin/env python3
"""Make a bootable PS2 disc image from a built Re-Sublimation game folder.

    python3 tools/resub_image.py GAME_FOLDER --elf ac3native.elf [-o OUT_BASE]

Writes OUT_BASE.iso (default: next to the folder, named AC3_RESUB): an
ISO9660 DVD image.
  - DVD-R: burn it (a modded console boots it);
  - OPL, internal HDD: install it with hdl_dump / HDL Batch Installer;
  - OPL, USB or SMB: put it in the DVD folder;
  - PCSX2: boot it directly.
The game data is too large for a CD (DISC1.BIN alone is ~1.3 GB).
tools/resub_build.py --image does the same right after building the folder.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ac3lib.iso import write_disc_image  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('folder', help='the game folder resub_build.py made')
    ap.add_argument('--elf', help='the game ELF (default: the folder\'s ac3ext.elf)')
    ap.add_argument('-o', '--out', help='output path without extension')
    a = ap.parse_args()
    elf = a.elf or os.path.join(a.folder, 'ac3ext.elf')
    if not os.path.exists(elf):
        sys.exit(f'error: no game ELF ({elf}): give --elf')
    out = a.out or os.path.join(os.path.dirname(os.path.abspath(a.folder)), 'AC3_RESUB')
    last = [-1]

    def progress(p):
        if p // 5 != last[0]:
            last[0] = p // 5
            print(f'image: {p}%', flush=True)
    write_disc_image(a.folder, out, elf, log=lambda m: print(m, flush=True), progress=progress)
    print(f'done: {out}.iso')


if __name__ == '__main__':
    main()
