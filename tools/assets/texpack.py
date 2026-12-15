#!/usr/bin/env python3
"""The texture pack (docs/ASSETS.md, stage 1) from a built game folder.

    python3 tools/assets/texpack.py dump  GAME_FOLDER OUT_DIR
        (GAME_FOLDER: the built folder, DISC1.BIN in it, or one with ACE.BPH/BPB)
        every distinct image as <hash>.png (its own palette), to make
        replacements from
    python3 tools/assets/texpack.py build GAME_FOLDER [--textures DIR]
        writes GAME_FOLDER/TEXPACK.BIN; DIR holds replacements named
        <hash>.png, 1, 2 or 4 times the original's size

resub_build.py builds the pack too (--textures DIR for replacements).
Both work on the user's own files only; nothing they write is shipped.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from ac3lib import texpack  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('dump', 'build'))
    ap.add_argument('game')
    ap.add_argument('out', nargs='?')
    ap.add_argument('--textures')
    a = ap.parse_args()
    found = texpack.collect(a.game, log=print)
    if a.cmd == 'dump':
        if not a.out:
            sys.exit('dump needs OUT_DIR')
        texpack.dump(found, a.out, log=print)
    else:
        texpack.build(found, os.path.join(a.game, 'TEXPACK.BIN'), a.textures, log=print)


if __name__ == '__main__':
    main()
