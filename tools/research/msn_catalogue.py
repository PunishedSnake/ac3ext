#!/usr/bin/env python3
"""Catalogue of the game's missions from the mission records dump.

    python3 tools/research/msn_catalogue.py DIR [--fields]

DIR holds one file per mission (m<N>.txt), the "msn:" lines a test build
logs at each mission's start (mission_records_dump in
game/logic/mission_init.c; run each mission with the hidden setting
research_mission=N+1, see docs/MISSION_BUILDER.md). Prints:

  - the tile sets, each with its maps (by the hash of the grid) and the
    missions on them. A tile set is a group of missions whose tile models
    mostly have the same geometry (the "tile geo" lines: one hash per model,
    of its counts and vertices; the GPU packets are left out, as the game
    sets their texture placement and colours per mission). Two missions
    share a set when at least SAME (80%) of the models present in both
    agree; each set lists, per mission, the models that differ from the
    set's first mission (mission-specific variants);
  - per mission: aircraft and ground unit counts, the AI modes used, the
    aircraft models and their sides;
  - with --fields: for each byte of the aircraft, AI, type and performance
    records, the values seen and how often (to tell flags, indexes and
    numbers apart).

The input and output are made from the user's game: keep them local.
"""
import collections
import os
import re
import sys

AI_MODES = {0: 'default', 1: 'default (1)', 2: 'attack unit', 3: 'default (3)', 4: 'escort unit', 5: 'path', 6: 'track',
            7: 'special', 8: 'wait end', 9: 'chase', 10: 'chase'}


SAME = 0.8


def parse(path):
    m = {'air': [], 'ground': [], 'bytes': collections.defaultdict(list)}
    for line in open(path, errors='replace'):
        line = line.strip()
        if not line.startswith('msn:'):
            continue
        g = re.match(r'msn: mission (-?\d+): (\d+) areas, (\d+) links, (\d+) aircraft, (\d+) ground units', line)
        if g:
            m['mission'], m['areas'], m['links'], m['na'], m['ng'] = map(int, g.groups())
            continue
        g = re.match(r'msn: map grid (\w+) \((\d+) tiles used\), (\d+) tile models, air models (-?\d+), ground models (-?\d+), records (-?\d+)', line)
        if g and 'grid' not in m:
            m['grid'], m['tiles_used'], m['set_models'], m['air_models'], m['ground_models'], m['records'] = (
                g.group(1), int(g.group(2)), int(g.group(3)), int(g.group(4)), int(g.group(5)), int(g.group(6)))
            continue
        g = re.match(r'msn: tile geo +(\d+):((?: [0-9A-F]{8}){16})', line)
        if g:
            geo = m.setdefault('geo', {})
            base = int(g.group(1))
            if base in geo.get('_bases', ()):   # (a mission that logs twice: keep the first)
                continue
            geo.setdefault('_bases', set()).add(base)
            for j, h in enumerate(g.group(2).split()):
                if h != '00000000':
                    geo[base + j] = h
            continue
        g = re.match(r'msn: air (\d+): side (\d+) model (\d+) hp\? (\d+) pos (-?\d+) (-?\d+) (-?\d+) .* flags (\w+) type (\d+) beh (\d+)', line)
        if g:
            i, side, model, lvl, x, y, z, flags, typ, beh = g.groups()
            m['air'].append({'i': int(i), 'side': int(side), 'model': int(model), 'level': int(lvl),
                             'pos': (int(x), int(y), int(z)), 'flags': int(flags, 16), 'type': int(typ), 'beh': int(beh)})
            continue
        g = re.match(r'msn: (air type|air beh|air ai|ground|ground type|ground route|area|link) (\d+):((?: [0-9A-F]+)+)', line)
        if g:
            kind, i, hexes = g.groups()
            data = bytes.fromhex(''.join(hexes.split()))
            m['bytes'][kind].append((int(i), data))
            if kind == 'ground':
                m['ground'].append(data)
    return m


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    d = sys.argv[1]
    missions = {}
    for name in sorted(os.listdir(d), key=lambda n: int(re.sub(r'\D', '', n) or 0)):
        if not re.match(r'm\d+\.txt$', name):
            continue
        m = parse(os.path.join(d, name))
        if 'mission' not in m:
            continue
        missions.setdefault(m['mission'], m)   # (a mission without records falls back to Mission 1: keep the first)

    for m in missions.values():
        m['geo'] = {k: v for k, v in m.get('geo', {}).items() if k != '_bases'}
    order = sorted(missions)
    leader = {}                       # mission -> the first mission of its set
    for k in order:
        g = missions[k]['geo']
        for first in dict.fromkeys(leader.values()):
            f = missions[first]['geo']
            both = set(g) & set(f)
            if g and both and sum(g[i] == f[i] for i in both) >= SAME * len(both):
                leader[k] = first
                break
        else:
            leader[k] = k
    sets = collections.defaultdict(lambda: collections.defaultdict(list))
    for k in order:
        sets[leader[k]][missions[k].get('grid', '?')].append(k)
    print(f'{len(missions)} missions, {len(sets)} tile sets, {len({m.get("grid") for m in missions.values()})} maps\n')
    for first, maps in sets.items():
        f = missions[first]['geo']
        print(f'tile set {len([s for s in sets if s <= first])} (first mission {first}, {len(f)} models): {len(maps)} map(s)')
        for g, ks in maps.items():
            print(f'  map {g} ({missions[ks[0]].get("tiles_used", "?")} tiles used): missions {", ".join(map(str, ks))}')
        for k in (k for ks in maps.values() for k in ks if k != first):
            gk = missions[k]['geo']
            diff = sorted(i for i in set(gk) | set(f) if gk.get(i) != f.get(i))
            print(f'    mission {k}: {len(diff)} model(s) differ' + (f' ({", ".join(map(str, diff[:12]))}{" ..." if len(diff) > 12 else ""})' if diff else ''))
    print()
    print('mission  air  gnd  areas links  air models  ground models  AI modes (aircraft)          sides (allied/enemy/neutral)')
    for k, m in sorted(missions.items()):
        modes = collections.Counter()
        for i, data in m['bytes'].get('air ai', []):
            if i >= 2 and i < m['na']:
                modes[AI_MODES.get(data[0], f'mode {data[0]}')] += 1
        sides = collections.Counter(a['side'] for a in m['air'] if a['i'] >= 2)
        print(f'{k:7d} {m["na"]:4d} {m["ng"]:4d} {m["areas"]:6d} {m["links"]:5d} {m.get("air_models", "?"):11} {m.get("ground_models", "?"):14}  '
              f'{", ".join(f"{n} {c}" for n, c in modes.most_common()):28s} {sides[0]}/{sides[1]}/{sides[2]}')

    if '--fields' in sys.argv:
        for kind in ('air type', 'air beh', 'air ai', 'ground', 'ground type', 'ground route'):
            seen = collections.defaultdict(collections.Counter)
            for m in missions.values():
                for i, data in m['bytes'].get(kind, []):
                    if kind.startswith('air') and i < 2:
                        continue
                    for b, v in enumerate(data):
                        seen[b][v] += 1
            if not seen:
                continue
            print(f'\n{kind}: byte: distinct values (most common)')
            for b in sorted(seen):
                c = seen[b]
                print(f'  {b:2d}: {len(c):3d}  ' + ' '.join(f'{v:02X}x{n}' for v, n in c.most_common(8)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
