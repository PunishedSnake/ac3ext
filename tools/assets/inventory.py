#!/usr/bin/env python3
"""Inventory of the game's data pack (ACE.BPH / ACE.BPB) from your own game folder.

    python3 tools/assets/inventory.py GAMEDIR [--csv OUT.csv]

Walks every pack entry (nested containers, Ulz-compressed blobs) and sorts
the leaves into kinds: TIM images by depth (with their pixel and palette
rectangles), and the rest by their first word, grouped. Prints a summary per
kind and per top-level entry; --csv writes one row per leaf (path, kind,
bytes, TIM geometry) for the asset migration (docs/ASSETS.md).

Only reads your files; writes nothing but the CSV you ask for. The CSV
describes the game's data and stays on your machine.
"""
import argparse
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from ac3lib import packs  # noqa: E402

TIM_DEPTH = {0: 4, 1: 8, 2: 16, 3: 24, 8: 4, 9: 8}


def tim_info(b):
    """(depth, clut rect or None, pixel rect) of a TIM, or None."""
    if len(b) < 8:
        return None
    magic, flags = struct.unpack_from('<II', b)
    if magic != 0x10 or flags not in TIM_DEPTH:
        return None
    depth, at, clut = TIM_DEPTH[flags], 8, None
    try:
        if flags & 8:
            size, x, y, w, h = struct.unpack_from('<I4H', b, at)
            clut = (x, y, w, h)
            at += size
        size, x, y, w, h = struct.unpack_from('<I4H', b, at)
    except struct.error:
        return None
    width = w * {4: 4, 8: 2, 16: 1, 24: 1}[depth] if depth != 24 else w * 2 // 3
    return depth, clut, (x, y, w, h, width)


def kind_of(b):
    t = tim_info(b)
    if t:
        return 'TIM%d' % t[0]
    if len(b) < 4:
        return 'tiny'
    return 'raw %08x' % struct.unpack_from('<I', b)[0]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('game')
    ap.add_argument('--csv')
    ap.add_argument('--top', type=int, default=20, help='raw header groups to list')
    a = ap.parse_args()
    bph = open(os.path.join(a.game, 'ACE.BPH'), 'rb').read()
    bpb = open(os.path.join(a.game, 'ACE.BPB'), 'rb').read()
    rows, count, size, example = [], collections.Counter(), collections.Counter(), {}
    per_entry = collections.defaultdict(collections.Counter)

    def visit(path, k, b):
        if k == 'ulz' or packs.is_container(b):
            return
        kind = kind_of(b)
        count[kind] += 1
        size[kind] += len(b)
        example.setdefault(kind, path)
        per_entry[path.split('/')[0]][kind.split(' ')[0]] += 1
        t = tim_info(b)
        rows.append([path, kind, len(b)] + ([t[0], t[2][0], t[2][1], t[2][4], t[2][3]] + (list(t[1]) if t[1] else []) if t else []))

    entries = packs.bph_entries(bph)
    errors = 0
    for e in entries:
        try:
            packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(e['index']), visit)
        except Exception:
            errors += 1
    tims = {k: v for k, v in count.items() if k.startswith('TIM')}
    raws = {k: v for k, v in count.items() if k.startswith('raw')}
    print('%d pack entries, %d leaves, %d unreadable entries' % (len(entries), sum(count.values()), errors))
    print('\nimages')
    for k in sorted(tims):
        print('  %-6s %7d  %8.1f MB' % (k, tims[k], size[k] / 1e6))
    print('\nother data: %d leaves, %.1f MB, %d header groups; largest groups:'
          % (sum(raws.values()), sum(size[k] for k in raws) / 1e6, len(raws)))
    for k, n in sorted(raws.items(), key=lambda kv: -size[kv[0]])[:a.top]:
        print('  %-14s %6d  %8.1f MB  e.g. %s' % (k, n, size[k] / 1e6, example[k]))
    if a.csv:
        with open(a.csv, 'w', newline='') as f:
            w = csv.writer(f)
            w.writerow(['path', 'kind', 'bytes', 'depth', 'x', 'y', 'width', 'height', 'clut_x', 'clut_y', 'clut_w', 'clut_h'])
            w.writerows(rows)
        print('\nwrote %s (%d rows)' % (a.csv, len(rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
