#!/usr/bin/env python3
"""Prepare the AC3ext game folder from your two Ace Combat 3: Electrosphere discs.

    python3 tools/prepare_gamefiles.py DISC1 DISC2 -o OUTDIR [--elf build/ac3ext.elf]

DISC1/DISC2 are your own disc images (.bin or .cue, single-track MODE2/2352),
Japanese v1.1 as dumped or with an English patch (Load Word Team, Project NEMO)
applied to both. The order does not matter: the discs say which is which.

What it does:
  1. checks both images are the two discs of the same AC3 build,
  2. tells you which AC3ext profile (aot/*.json) the code matches, i.e. which
     ac3ext.elf build goes with these files,
  3. writes OUTDIR/ACE3.BIN (the game executable, from disc 1),
  4. writes OUTDIR/DISC1.BIN: disc 1 with disc 2's streams joined in, so the
     game never asks for a disc swap,
  5. verifies the joined image sector by sector against both discs,
  6. optionally copies ac3ext.elf next to them.

OUTDIR is then the whole game folder: copy it to a USB drive as mass:/AC3EXT/
for real hardware, or point PCSX2's host: at it. An existing MEMCARD1.MCR
(your saves) is never touched. Needs ~1.4 GB free; your images are only read.

The joined image and the executable come from your discs: keep them for your
own use, never share them (the English patch authors ask the same).
"""
import argparse
import glob
import json
import os
import shutil
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ac3lib import packs, profile  # noqa: E402
from ac3lib.disc import Disc, SECTOR  # noqa: E402
from ac3lib.merge import disc_number, merge_discs, verify_merged  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def die(msg):
    print(f'error: {msg}', file=sys.stderr)
    sys.exit(1)


def identify(path):
    """Which aot/*.json profile the disc's code matches: (name, all checks ok, disc hash listed)."""
    found = []
    for pj in sorted(glob.glob(os.path.join(ROOT, 'aot', '*.json'))):
        with open(pj) as f:
            p = json.load(f)
        res = profile.verify(p, [path])
        code_ok = all(ok for _, msg, ok in res if msg != 'disc hash listed')
        listed = any(ok for _, msg, ok in res if msg == 'disc hash listed')
        found.append((os.path.basename(pj), code_ok, listed))
    return found


class Progress:
    def __init__(self, label):
        self.label, self.t0, self.last = label, time.time(), -1

    def __call__(self, done, total):
        pct = done * 100 // total
        if pct != self.last:
            self.last = pct
            rate = done / max(time.time() - self.t0, 1e-3) / 1e6
            print(f'\r  {self.label}: {pct:3d}%  ({done / 1e6:,.0f} / {total / 1e6:,.0f} MB, {rate:.0f} MB/s)',
                  end='', flush=True)
            if done >= total:
                print()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('disc_a', help='one disc image (.bin/.cue)')
    ap.add_argument('disc_b', help='the other disc image (.bin/.cue)')
    ap.add_argument('-o', '--out', required=True, help='game folder to create/update')
    ap.add_argument('--elf', help='also copy this ac3ext.elf into the folder')
    ap.add_argument('--no-verify', action='store_true', help='skip the sector-by-sector check of the joined image')
    ap.add_argument('--force', action='store_true', help='continue even if no AC3ext profile matches the code')
    a = ap.parse_args()

    # 1. which disc is which
    try:
        discs = {}
        for p in (a.disc_a, a.disc_b):
            d = Disc(p)
            discs.setdefault(disc_number(d), []).append(d)
    except (OSError, ValueError) as e:
        die(str(e))
    if sorted(discs) != [1, 2] or len(discs[1]) != 1:
        die('need disc 1 and disc 2 of Ace Combat 3 (got disc numbers '
            + ', '.join(str(n) for n in sorted(discs)) + ')')
    d1, d2 = discs[1][0], discs[2][0]
    print(f'disc 1: {d1.path}\n        {d1.sectors} sectors, volume {d1.volume}')
    print(f'disc 2: {d2.path}\n        {d2.sectors} sectors, volume {d2.volume}')

    s1, s2 = packs.sph_entries(d1.read('ACE.SPH')), packs.sph_entries(d2.read('ACE.SPH'))
    if s1['date'] != s2['date'] or len(s1['entries']) != len(s2['entries']):
        die(f"the discs are from different builds (stream index {s1['date']} vs {s2['date']})")
    exe = d1.read('ACE3.BIN')
    if 'ACE3.BIN' not in d2.files or d2.read('ACE3.BIN') != exe:
        print('note: ACE3.BIN differs between the discs (one patched, the other not?); disc 1\'s is used')

    # 2. which AC3ext build these files belong to
    ids = identify(d1.path)
    match = [n for n, ok, _ in ids if ok]
    for n, ok, listed in ids:
        print(f"  profile {n:<18} code {'matches' if ok else 'does not match'}"
              f"{', known dump' if listed else ''}")
    if match:
        print(f'-> use an ac3ext.elf built from {match[0]}')
    elif a.force:
        print('warning: no profile matches this code; ac3ext.elf will not run it correctly')
    else:
        die('no AC3ext profile matches this disc\'s code (wrong game version, or a patch applied to only '
            'one disc?). Use --force to write the files anyway.')

    # space
    n2 = (d2.extent('ACE.SPB')[1] + 2047) // 2048
    need = (d1.sectors + n2) * SECTOR + len(exe) + (64 << 20)
    os.makedirs(a.out, exist_ok=True)
    free = shutil.disk_usage(a.out).free
    if free < need:
        die(f'{a.out}: {free / 1e9:.2f} GB free, need {need / 1e9:.2f} GB')

    # 3. executable
    tmp = os.path.join(a.out, 'ACE3.BIN.tmp')
    with open(tmp, 'wb') as f:
        f.write(exe)
    os.replace(tmp, os.path.join(a.out, 'ACE3.BIN'))
    print(f'wrote ACE3.BIN ({len(exe)} bytes)')

    # 4. joined image (written next to the target, renamed when complete and checked)
    target = os.path.join(a.out, 'DISC1.BIN')
    if os.path.abspath(target) in (os.path.abspath(d1.path), os.path.abspath(d2.path)):
        die('the output folder holds one of the input images under the name DISC1.BIN; choose another folder')
    tmp = target + '.tmp'
    try:
        merge_discs(d1.path, d2.path, tmp, log=lambda m: print('  ' + m), progress=Progress('joining'))
        # 5. verify
        if not a.no_verify:
            print('  verifying the joined image ...')
            if verify_merged(d1.path, d2.path, tmp, log=lambda m: print('  ' + m)):
                die(f'verification failed; the unfinished image is left as {tmp}')
        os.replace(tmp, target)
    except (OSError, ValueError) as e:
        die(str(e))
    print(f'wrote DISC1.BIN ({os.path.getsize(target) / 1e9:.2f} GB)')

    # 6. the port itself
    if a.elf:
        shutil.copyfile(a.elf, os.path.join(a.out, 'ac3ext.elf'))
        print('copied ac3ext.elf')

    stale = [n for n in ('ACE.BPB', 'ACE.BPH', 'ACE.SPB', 'ACE.SPH') if os.path.exists(os.path.join(a.out, n))]
    if stale:
        print('note: ' + ', '.join(stale) + ' in the folder are no longer needed (everything is read from DISC1.BIN)')
    if os.path.exists(os.path.join(a.out, 'MEMCARD1.MCR')):
        print('kept your MEMCARD1.MCR')
    print(f'\ndone: {a.out} is ready. Real hardware: copy it to the USB drive as AC3EXT (mass:/AC3EXT/).')


if __name__ == '__main__':
    main()
