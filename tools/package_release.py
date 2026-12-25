#!/usr/bin/env python3
"""Packs a release's files (the GitHub Actions release job runs this).

    python3 tools/package_release.py ELF OUTDIR [CONSOLE_ELF]

writes into OUTDIR:
    ac3native.elf        the game
    ac3resub-tools.zip   ac3resub.py and the builder tools (resub_build,
                         resub_gui, resub_image, ac3lib/, music/, the texture
                         pack tool), the docs
                         they point to and the license
    ac3resub-complete.zip  the tools and the game together: unpack it and start
                         ac3resub.py, nothing is looked for online but the
                         soundtrack step's Python packages; with CONSOLE_ELF
                         (a CONSOLE=1 build) that one too, to pick in the window
    SHA256SUMS           of the first two (ac3resub.py checks them)

Nothing in a release is made from game data: the ELF reads the game's files
at run time, and the tools only process the user's own discs.
"""
import hashlib
import os
import shutil
import sys
import zipfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FILES = ['ac3resub.py', 'LICENSE', 'README.md', 'docs/BUILDING.md',
         'tools/resub_build.py', 'tools/resub_gui.py', 'tools/resub_image.py',
         'tools/music/match_remaster.py', 'tools/music/xa_dump.c',
         'tools/assets/texpack.py', 'docs/ASSETS.md']
DIRS = ['tools/ac3lib']


def members():
    out = [f for f in FILES if os.path.isfile(os.path.join(REPO, f))]
    for d in DIRS:
        for root, dirs, files in os.walk(os.path.join(REPO, d)):
            dirs[:] = [x for x in dirs if x != '__pycache__']
            out += [os.path.relpath(os.path.join(root, f), REPO) for f in sorted(files) if f.endswith('.py')]
    return sorted(out)


def pack(zpath, extra=()):
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED) as z:
        for path, name in [(os.path.join(REPO, m), m.replace(os.sep, '/')) for m in members()] + list(extra):
            info = zipfile.ZipInfo.from_file(path, 'ac3resub/' + name)
            info.compress_type = zipfile.ZIP_DEFLATED
            with open(path, 'rb') as f:
                z.writestr(info, f.read())


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    elf, outdir = sys.argv[1:3]
    console = sys.argv[3:]
    os.makedirs(outdir, exist_ok=True)
    shutil.copyfile(elf, os.path.join(outdir, 'ac3native.elf'))
    pack(os.path.join(outdir, 'ac3resub-tools.zip'))
    pack(os.path.join(outdir, 'ac3resub-complete.zip'), [(elf, 'ac3native.elf')] + [(c, 'ac3native-console.elf') for c in console])
    with open(os.path.join(outdir, 'SHA256SUMS'), 'w') as s:
        for name in ('ac3native.elf', 'ac3resub-tools.zip'):
            with open(os.path.join(outdir, name), 'rb') as f:
                s.write(f'{hashlib.sha256(f.read()).hexdigest()}  {name}\n')
    print(f'{outdir}: ac3native.elf, ac3resub-tools.zip ({len(members())} files), ac3resub-complete.zip, SHA256SUMS')


if __name__ == '__main__':
    main()
