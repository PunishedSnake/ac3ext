#!/usr/bin/env python3
"""Packs a release's files (the GitHub Actions release job runs this).

    python3 tools/package_release.py ELF OUTDIR

writes into OUTDIR:
    ac3native.elf        the game
    ac3resub-tools.zip   ac3resub.py and the builder tools (resub_build,
                         resub_gui, resub_image, ac3lib/, music/, the texture
                         pack tool), the docs
                         they point to and the license
    SHA256SUMS           of both (ac3resub.py checks them)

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


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    elf, outdir = sys.argv[1:]
    os.makedirs(outdir, exist_ok=True)
    shutil.copyfile(elf, os.path.join(outdir, 'ac3native.elf'))
    zpath = os.path.join(outdir, 'ac3resub-tools.zip')
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED) as z:
        for m in members():
            info = zipfile.ZipInfo.from_file(os.path.join(REPO, m), 'ac3resub/' + m.replace(os.sep, '/'))
            info.compress_type = zipfile.ZIP_DEFLATED
            with open(os.path.join(REPO, m), 'rb') as f:
                z.writestr(info, f.read())
    with open(os.path.join(outdir, 'SHA256SUMS'), 'w') as s:
        for name in ('ac3native.elf', 'ac3resub-tools.zip'):
            with open(os.path.join(outdir, name), 'rb') as f:
                s.write(f'{hashlib.sha256(f.read()).hexdigest()}  {name}\n')
    print(f'{outdir}: ac3native.elf, ac3resub-tools.zip ({len(members())} files), SHA256SUMS')


if __name__ == '__main__':
    main()
