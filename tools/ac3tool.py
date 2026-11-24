#!/usr/bin/env python3
"""AC3ext disc tool: inspect Ace Combat 3 (JP) disc images and build recompiler profiles.

  ac3tool.py info DISC                       files, stream index summary, module table
  ac3tool.py extract DISC FILE OUT           copy one ISO file out of the image
  ac3tool.py unpack-bpb DISC OUTDIR          decode every ACE.BPB entry (Ulz + nested containers)
  ac3tool.py make-profile OUT --disc LABEL=PATH [--disc LABEL=PATH ...]
  ac3tool.py verify-profile PROFILE DISC [DISC ...]

DISC is a .bin or .cue of a single-track MODE2/2352 image. Nothing here writes to the image.
"""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ac3lib import modules, packs, profile  # noqa: E402
from ac3lib.disc import Disc  # noqa: E402


def cmd_info(a):
    d = Disc(a.disc)
    print(f'{d.path}\n  volume {d.volume}, {d.sectors} sectors, boot {d.boot_exe()}')
    for name, (lba, size) in sorted(d.files.items(), key=lambda kv: kv[1][0]):
        print(f'  {name:<16} lba {lba:>7} size {size:>10}')
    if 'ACE.SPH' in d.files:
        s = packs.sph_entries(d.read('ACE.SPH'))
        e = s['entries']
        print(f"  ACE.SPH: disc {s['disc']}, build {s['date']}, {len(e)} streams, "
              f"{sum(x['here'] for x in e)} on this disc")
    if 'ACE3.BIN' in d.files:
        for r in modules.module_table(d.read('ACE3.BIN')):
            print(f"  module {r['id']:>2}: {r['start']:#010x}-{r['end']:#010x} exports @ {r['exports']:#010x}")


def cmd_extract(a):
    with open(a.out, 'wb') as f:
        f.write(Disc(a.disc).read(a.file))


def cmd_unpack(a):
    d = Disc(a.disc)
    bph, bpb = d.read('ACE.BPH'), d.read('ACE.BPB')
    os.makedirs(a.outdir, exist_ok=True)
    counts = {'ulz': 0, 'raw': 0}

    def visit(path, kind, data):
        counts[kind] += 1
        if kind == 'raw' or a.keep_ulz:
            name = path.replace('/', '_') + ('.ulz.bin' if kind == 'ulz' else '.bin')
            with open(os.path.join(a.outdir, name), 'wb') as f:
                f.write(data)

    for e in packs.bph_entries(bph):
        packs.walk(bpb[e['offset']:e['offset'] + e['size']], f"{e['index']:03d}", visit)
    print(f"decoded {counts['ulz']} Ulz blobs, wrote {counts['raw']} leaves to {a.outdir}")


def cmd_make(a):
    discs = [tuple(x.split('=', 1)) for x in a.disc]
    p = profile.make(discs, a.game_id)
    with open(a.out, 'w') as f:
        json.dump(p, f, indent=2)
        f.write('\n')
    print(f"wrote {a.out}: {len(p['images'])} images, {len(p['disc_set'])} disc(s)")


def cmd_merge(a):
    from ac3lib.merge import merge_discs
    merge_discs(a.disc1, a.disc2, a.out)


def cmd_verify(a):
    with open(a.profile) as f:
        p = json.load(f)
    ok = True
    for path, msg, good in profile.verify(p, a.discs):
        print(f"{'OK  ' if good else 'FAIL'} {os.path.basename(path)}: {msg}")
        ok &= good
    print('ALL OK' if ok else 'FAILURES')
    return 0 if ok else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('info'); s.add_argument('disc'); s.set_defaults(fn=cmd_info)
    s = sub.add_parser('extract'); s.add_argument('disc'); s.add_argument('file'); s.add_argument('out')
    s.set_defaults(fn=cmd_extract)
    s = sub.add_parser('unpack-bpb'); s.add_argument('disc'); s.add_argument('outdir')
    s.add_argument('--keep-ulz', action='store_true', help='also write decoded Ulz payloads')
    s.set_defaults(fn=cmd_unpack)
    s = sub.add_parser('make-profile'); s.add_argument('out')
    s.add_argument('--disc', action='append', required=True, metavar='LABEL=PATH')
    s.add_argument('--game-id', default='SLPS-02020'); s.set_defaults(fn=cmd_make)
    s = sub.add_parser('merge-discs', help='one image with both discs\' streams (no disc swap)')
    s.add_argument('disc1'); s.add_argument('disc2'); s.add_argument('out'); s.set_defaults(fn=cmd_merge)
    s = sub.add_parser('verify-profile'); s.add_argument('profile'); s.add_argument('discs', nargs='+')
    s.set_defaults(fn=cmd_verify)
    a = ap.parse_args()
    return a.fn(a) or 0


if __name__ == '__main__':
    sys.exit(main())
