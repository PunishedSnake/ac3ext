#!/usr/bin/env python3
"""Summary of a debug build's frame log (DBGFRAMES.CSV, gs_debug.c).

    python3 tools/tests/dbg_report.py DBGFRAMES.CSV [--skip 600] [--compare OTHER.CSV]

Frame pacing (how many frames took 2 fields, the game's 30 fps, and how
many took longer), then each timing column's median, 95th and 99th
percentile and maximum (ms), and the per-frame GS traffic. --skip drops
the first fields (boot, loading). --compare prints a second log beside
the first, with the change in the medians.
"""
import argparse
import csv


def load(path, skip):
    """the log's presents merged into game frames: a present that drew
    nothing (draw 0) is added to the frame before it"""
    rows = []
    for r in csv.DictReader(open(path)):
        if int(r['field']) < skip:
            continue
        if rows and int(r.get('draw_cs', '1')) == 0:
            last = rows[-1]
            for k, v in r.items():
                if k not in ('field', 'map', 'slots'):
                    last[k] = str(int(last[k]) + int(v))
            continue
        rows.append(dict(r))
    return rows


def pct(vals, p):
    if not vals:
        return 0.0
    s = sorted(vals)
    return s[min(len(s) - 1, int(len(s) * p / 100))]


def summary(rows):
    out = {}
    fields = [int(r['fields']) for r in rows]
    out['frames'] = len(rows)
    out['2 fields'] = sum(1 for f in fields if f <= 2)   # (guest fields per game frame)
    out['3+ fields'] = sum(1 for f in fields if f > 2)
    for col in rows[0].keys() if rows else []:
        if col.endswith('_cs'):
            v = [int(r[col]) / 100.0 for r in rows]
            out[col[:-3]] = (pct(v, 50), pct(v, 95), pct(v, 99), max(v))
        elif col in ('packets', 'qwords', 'tex_bytes', 'missed_vblanks', 'native_drawn'):
            v = [int(r[col]) for r in rows]
            out[col] = (pct(v, 50), pct(v, 95), pct(v, 99), max(v))
    return out


def main():
    p = argparse.ArgumentParser()
    p.add_argument('log')
    p.add_argument('--skip', type=int, default=600)
    p.add_argument('--compare')
    a = p.parse_args()
    s1 = summary(load(a.log, a.skip))
    s2 = summary(load(a.compare, a.skip)) if a.compare else None
    print('frames %d: %d at 2 fields, %d slower%s' % (s1['frames'], s1['2 fields'], s1['3+ fields'],
          '   | other: %d: %d at 2, %d slower' % (s2['frames'], s2['2 fields'], s2['3+ fields']) if s2 else ''))
    print('%-14s %9s %9s %9s %9s' % ('column', 'median', 'p95', 'p99', 'max') + ('   other median   change' if s2 else ''))
    for k, v in s1.items():
        if not isinstance(v, tuple):
            continue
        line = '%-14s %9.2f %9.2f %9.2f %9.2f' % ((k,) + v)
        if s2 and k in s2:
            o = s2[k][0]
            line += '   %12.2f %+8.2f' % (o, o - v[0])
        print(line)


if __name__ == '__main__':
    main()
