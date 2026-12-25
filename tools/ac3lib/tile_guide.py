"""What the tiles of TILES.BIN are and how they go together, for the Mission
Builder (docs/MAP_FORMAT.md, "The guide").

Three things, worked out here because the game has not the time for them:

- the group each tile belongs to (a coast, a city's tower blocks, a runway).
  One set of each place is sorted by hand below, by tile numbers; the same
  place at another hour has other numbers, so its tiles take the group of the
  one that shows most of the same texels. Water and height settle the rest;
- the kinds of ground of a set and the kind at each corner of its tiles. The
  game's maps were laid by such a rule: twelve tiles take one kind of ground
  into another, by which of their corners are which. The kinds are read off
  the map: corners that meet there are of one kind;
- the structures on the map: what stands on one kind of ground and touches
  nothing else, so that it can be put down whole somewhere else.

Tile numbers here say nothing about what a tile looks like; nothing of the
game's is in this file.
"""
import struct

GROUPS = ('SEA', 'SHALLOWS', 'COAST', 'PLAINS', 'FOREST', 'HILLS', 'MOUNTAINS', 'RIVERS', 'DESERT', 'SNOW', 'CITY',
          'TOWERS', 'INDUSTRY', 'HARBOUR', 'AIRFIELD', 'ROADS', 'FACILITIES', 'UNDERGROUND')
SEA, SHALLOWS, COAST, PLAINS, FOREST, HILLS, MOUNTAINS, RIVERS, DESERT, SNOW, CITY, TOWERS, INDUSTRY, HARBOUR, AIRFIELD, ROADS, \
    FACILITIES, UNDERGROUND = range(18)
GREEN, WOODS, EARTH = 32, 33, 34    # open land: plains (woods), hills or mountains by its height; EARTH: bare as well

NO_KIND = 255
KINDS, FLAT, STAMPS, SWATCH = 14, 13, 40, 16

# a mission of each place: what its tiles are but for these numbers, and these
_R = range
BY_HAND = {
    1: (CITY, {ROADS: [(14, 17), (41, 43), (48, 50), (53, 55), (61, 89), (138, 139), (141, 141), (205, 208), (211, 213), (215, 229),
                       (256, 259), (297, 300), (308, 308), (314, 322)],
               FACILITIES: [(39, 39), (44, 44), (47, 47), (52, 52), (90, 94), (115, 118), (146, 149), (176, 185)],
               RIVERS: [(261, 269), (272, 272), (275, 278)],
               WOODS: [(24, 38), (270, 270), (279, 280), (310, 313), (323, 403), (406, 406), (408, 408), (410, 410), (413, 413), (417, 427),
                       (430, 432)]}),
    2: (GREEN, {FACILITIES: [(1, 7), (17, 18), (26, 26), (29, 29), (79, 80), (374, 374), (382, 382), (407, 407), (418, 418), (422, 422),
                             (427, 427)],
                CITY: [(20, 21), (386, 388), (395, 397), (403, 404), (447, 448), (455, 456), (463, 465), (471, 472)],
                AIRFIELD: [(41, 43), (46, 49), (52, 54), (60, 65), (68, 73), (77, 78)]}),
    3: (WOODS, {FACILITIES: [(1, 2), (4, 31), (33, 38), (58, 78), (143, 155)], RIVERS: [(49, 57), (170, 254), (257, 260)]}),
    4: (CITY, {AIRFIELD: [(10, 15), (57, 59)], FACILITIES: [(5, 9), (16, 20)], SHALLOWS: [(280, 283)], WOODS: [(159, 162), (179, 279), (284, 297)]}),
    6: (MOUNTAINS, {PLAINS: [(66, 81)], FACILITIES: [(15, 16), (34, 37), (40, 43)]}),
    8: (CITY, {ROADS: [(1, 4), (28, 50), (57, 64)], FACILITIES: [(21, 23), (53, 56), (390, 397)], INDUSTRY: [(200, 226)],
               WOODS: [(6, 7), (9, 12), (184, 199), (227, 310), (405, 420)], HARBOUR: [(314, 329), (349, 365), (367, 367), (370, 370), (372, 377)]}),
    9: (MOUNTAINS, {}),
    10: (SNOW, {COAST: [(1, 18), (101, 135), (264, 278), (280, 319)], AIRFIELD: [(33, 35), (322, 327), (333, 336), (339, 341), (344, 346), (350, 351)],
                FACILITIES: [(19, 32), (36, 38), (328, 332), (337, 338), (342, 343), (347, 349), (352, 360)]}),
    11: (CITY, {GREEN: [(1, 2), (6, 7), (89, 90), (93, 95), (137, 137), (147, 147), (171, 252)],
                COAST: [(128, 136), (138, 146), (148, 150), (168, 170), (225, 228), (277, 303)], ROADS: [(3, 5), (10, 11), (29, 29), (96, 96), (217, 220)],
                AIRFIELD: [(31, 39), (69, 79), (97, 99)], INDUSTRY: [(61, 68), (80, 88)], FACILITIES: [(101, 102), (113, 127)],
                WOODS: [(253, 276), (304, 332)]}),
    12: (DESERT, {ROADS: [(1, 12), (141, 152)], HILLS: [(16, 71)], RIVERS: [(154, 183)],
                  FACILITIES: [(195, 199), (203, 207), (210, 216), (219, 223), (227, 231)]}),
    15: (CITY, {HARBOUR: [(1, 27), (315, 317), (326, 335)], FACILITIES: [(28, 71)], ROADS: [(92, 93), (97, 98), (149, 150), (154, 156), (336, 351), (375, 376), (383, 383)],
                GREEN: [(198, 275), (302, 314)]}),
    16: (WOODS, {SHALLOWS: [(138, 175)]}),
    23: (FACILITIES, {MOUNTAINS: [(344, 358)], PLAINS: [(359, 367)]}),
    28: (EARTH, {FACILITIES: [(3, 11), (56, 70), (73, 78), (80, 84), (86, 87), (89, 94), (96, 96)], DESERT: [(36, 51)], MOUNTAINS: [(24, 35), (377, 401)]}),
    29: (EARTH, {FACILITIES: [(1, 6), (10, 10), (13, 13)], SHALLOWS: [(340, 342)]}),
    30: (WOODS, {CITY: [(1, 136)], AIRFIELD: [(35, 37)]}),
    31: (WOODS, {SHALLOWS: [(1, 3), (154, 195)]}),
    32: (UNDERGROUND, {CITY: [(24, 42), (44, 151), (169, 203), (405, 419)], ROADS: [(3, 7), (9, 23), (152, 168), (204, 225), (236, 238), (241, 272), (352, 404)]}),
    36: (WOODS, {CITY: [(1, 136)], AIRFIELD: [(35, 37)]}),
    38: (WOODS, {SHALLOWS: [(164, 201)]}),
    46: (WOODS, {SHALLOWS: [(1, 38)], CITY: [(39, 174)], AIRFIELD: [(73, 75)]}),
    51: (WOODS, {CITY: [(1, 136)], AIRFIELD: [(35, 37)]}),
    55: (UNDERGROUND, {}),
    57: (WOODS, {CITY: [(1, 136)], AIRFIELD: [(35, 37)]}),
}


def _by_hand(mission, n):
    usual, rest = BY_HAND[mission]
    out = [usual] * n
    for g, spans in rest.items():
        for a, b in spans:
            for t in _R(a, min(b, n) + 1):
                out[t - 1] = g
    return out


def _signature(tile):
    """The texels a tile shows: each quad's page and the box of its corners."""
    out = {}
    for page, uv in tile['texels']:
        key = (page, min(uv[0::2]) >> 4, min(uv[1::2]) >> 4, max(uv[0::2]) >> 4, max(uv[1::2]) >> 4)
        out[key] = out.get(key, 0) + 1
    return out


def _groups(sets):
    votes = {}                                      # (page, box): {group: how many quads of sorted tiles}
    for s in sets:
        mission = next((m for m in s['missions'] if m in BY_HAND), None)
        s['hand'] = _by_hand(mission, s['ntiles']) if mission is not None else None
        for t, tile in enumerate(s['look']):
            tile['sig'] = _signature(tile)
            if s['hand']:
                for key, n in tile['sig'].items():
                    v = votes.setdefault(key, {})
                    v[s['hand'][t]] = v.get(s['hand'][t], 0) + n
    unknown = 0
    sorted_maps = [s for s in sets if s['hand']]
    for s in sets:
        # what stands at the same places of the sorted map of the same country
        there, like = {}, None
        if not s['hand']:
            like = max(sorted_maps, key=lambda o: _alike(s, o), default=None)
            if like is None or _alike(s, like) <= 0.6:
                like = None
            else:
                for a, c in zip(s['cells'], like['cells']):
                    if 0 < a <= s['ntiles'] and 0 < c <= like['ntiles']:
                        v = there.setdefault(a, {})
                        v[like['hand'][c - 1]] = v.get(like['hand'][c - 1], 0) + 1
        groups = []
        for t, tile in enumerate(s['look']):
            g = s['hand'][t] if s['hand'] else None
            if g is None:
                v = {}
                for key, n in tile['sig'].items():
                    seen = votes.get(key, {})
                    whole = sum(seen.values())
                    for k, m in seen.items():
                        v[k] = v.get(k, 0) + n * m / whole
                v = v or there.get(t + 1)
                g = max(v, key=lambda k: (v[k], -k)) if v else like['hand'][t] if like and t < like['ntiles'] else None
                if g is None:
                    unknown += 1
                    r, gr, bl = tile['rgb']
                    g = SNOW if min(r, gr, bl) > 170 else GREEN if gr >= max(r, bl) else CITY
            groups.append(_settle(g, tile, s))
        s['groups'] = groups
    return unknown


def _alike(s, o):
    """How much of two maps is as high as the other above its sea."""
    n, same = 0, 0
    for i in range(0, 65536, 37):
        a, c = s['cells'][i], o['cells'][i]
        if 0 < a <= s['ntiles'] and 0 < c <= o['ntiles']:
            a, c = s['look'][a - 1], o['look'][c - 1]
            if a['water'] == c['water'] == 255:
                continue                            # (sea is sea anywhere)
            n += 1
            same += abs(s['level'] - a['top'] - o['level'] + c['top']) < 48 and abs(a['water'] - c['water']) < 24
    return same / n if n > 60 else 0


def _settle(g, tile, s):
    water, rise = tile['water'], s['level'] - tile['top']           # (y down)
    if g in (UNDERGROUND, FACILITIES, ROADS, AIRFIELD, SHALLOWS, HARBOUR) and water < 250:
        return g
    if water >= 235:
        return SEA if len(tile['texels']) <= 8 else SHALLOWS
    if g == RIVERS:
        return RIVERS
    if water > 12:
        if not s['wide']:                           # (no open sea on that map)
            return RIVERS
        return HARBOUR if g in (CITY, TOWERS, INDUSTRY) else COAST
    if g in (GREEN, WOODS, EARTH):
        spread, (r, gr, b) = tile['foot'] - tile['top'], tile['rgb']
        rock = g != EARTH and gr < 1.05 * max(r, b)
        return MOUNTAINS if rise > 1900 or spread > 1400 or (rock and (rise > 620 or spread > 260)) else HILLS if rise > 620 or spread > 260 else \
            FOREST if g == WOODS else PLAINS
    if g == CITY and tile['foot'] - tile['top'] > 520:
        return TOWERS
    return g


def _find(up, a):
    root = a
    while up[root] != root:
        root = up[root]
    while up[a] != root:
        up[a], a = root, up[a]
    return root


def _kinds(s):
    """s['corners']: the kind at each tile's four corners (x + 2 z), s['kinds']:
    [group, height, how many corners, the tiles that are all of it]."""
    grid, look, n = s['cells'], s['look'], s['ntiles']
    beside, below = {}, {}
    for i, a in enumerate(grid):
        if i & 255 != 255:
            k = a << 9 | grid[i + 1]
            beside[k] = beside.get(k, 0) + 1
        if i < 65280:
            k = a << 9 | grid[i + 256]
            below[k] = below.get(k, 0) + 1
    count = [0] * (n + 1)
    for a in grid:
        if a <= n:
            count[a] += 1
    s['count'] = count
    up = list(range(4 * (n + 1)))
    joined = set()
    for pairs, meet in ((beside, ((1, 0), (3, 2))), (below, ((2, 0), (3, 1)))):
        for k, many in pairs.items():
            a, c = k >> 9, k & 511
            if many < 2 or not 0 < a <= n or not 0 < c <= n:
                continue
            for i, j in meet:
                h = look[a - 1]['corner'][i]
                if h is not None and h == look[c - 1]['corner'][j]:
                    joined.update((4 * a + i, 4 * c + j))
                    up[_find(up, 4 * a + i)] = _find(up, 4 * c + j)
    # the open sea, whatever the phase of its picture, is one kind
    wet = {}
    for t in range(1, n + 1):
        h = look[t - 1]['corner']
        if look[t - 1]['water'] == 255 and h[0] is not None and h.count(h[0]) == 4 and count[t]:
            for i in range(4):
                joined.add(4 * t + i)
                up[_find(up, 4 * t + i)] = _find(up, wet.setdefault(h[0], 4 * t))
    members = {}
    for c in joined:
        members.setdefault(_find(up, c), []).append(c)
    whole = {}
    for t in range(1, n + 1):
        if count[t] and all(4 * t + i in joined for i in range(4)):
            r = {_find(up, 4 * t + i) for i in range(4)}
            if len(r) == 1:
                whole.setdefault(r.pop(), []).append(t)
    if not any(len(members[r]) >= 24 for r in whole):
        return _one_kind(s)
    best = sorted(whole, key=lambda r: (-len(members[r]), r))[:KINDS]
    best = [r for r in best if len(members[r]) >= 8]
    kinds, number = [], {}
    for r in best:
        tiles = sorted(whole[r], key=lambda t: (-count[t], t))
        group = {}
        for t in tiles:
            group[s['groups'][t - 1]] = group.get(s['groups'][t - 1], 0) + count[t]
        g = max(group, key=lambda k: (group[k], -k))
        usual, g = g, CITY if g in (TOWERS, INDUSTRY, ROADS) else g
        number[r] = len(kinds)
        kinds.append((g, look[tiles[0] - 1]['corner'][0], len(members[r]), [t for t in tiles if s['groups'][t - 1] == usual][:FLAT]))
    s['kinds'] = kinds
    s['corners'] = [tuple(number.get(_find(up, 4 * t + i), NO_KIND) if 4 * t + i in joined else NO_KIND for i in range(4)) for t in range(1, n + 1)]


def _one_kind(s):
    """A map without such a rule is a pattern of 4, 8 or 16 tiles a side with
    things laid into it: that pattern, uneven as it may be, is its one kind."""
    look, count, cells, n = s['look'], s['count'], s['cells'], s['ntiles']
    s['kinds'], s['corners'], s['pattern'] = [], [(NO_KIND,) * 4] * n, None
    for size in (4, 8, 16):
        votes = [{} for _ in range(size * size)]
        for i, a in enumerate(cells):
            v = votes[(i >> 8) % size * size + i % size]
            v[a] = v.get(a, 0) + 1
        tile = [max(v, key=lambda a: (v[a], -a)) for v in votes]
        if sum(v[a] for v, a in zip(votes, tile)) < 0.3 * 65536 or not all(0 < a <= n for a in tile):
            continue
        h = [look[a - 1]['corner'] for a in tile]

        def meets(z, x):
            a, e, u = h[z * size + x], h[z * size + (x + 1) % size], h[(z + 1) % size * size + x]
            return a[1] == e[0] and a[3] == e[2] and a[2] == u[0] and a[3] == u[1]
        if all(meets(z, x) for z in range(size) for x in range(size)):
            break
    else:
        return
    group = {}
    for a in tile:
        group[s['groups'][a - 1]] = group.get(s['groups'][a - 1], 0) + 1
    seen = sorted(set(tile), key=lambda a: (max(look[a - 1]['corner']) - min(look[a - 1]['corner']), len(look[a - 1]['texels']), a))
    heights = sorted(h for a in tile for h in look[a - 1]['corner'])
    s['kinds'].append((max(group, key=lambda g: (group[g], -g)), heights[len(heights) // 2], 4 * len(seen), seen[:FLAT]))
    s['pattern'] = (size, tile)
    for a in seen:
        s['corners'][a - 1] = (0,) * 4


def _swatches(s):
    """How the map lays each kind where nothing else is: a square of it, 16, 8
    or 4 tiles a side, that begins at a multiple of its size. A phase of the
    ground's picture, a repeating pattern, comes with it."""
    s['swatches'] = []
    if s.get('pattern'):
        s['swatches'].append(s['pattern'])
        return
    for k in range(len(s['kinds'])):
        whole = [False] + [c == (k,) * 4 for c in s['corners']]
        best = (0, [])
        for size in (16, 8, 4):
            seen = {}
            for z in range(0, 256, size):
                for x in range(0, 256, size):
                    at = [256 * (z + j) + x + i for j in range(size) for i in range(size)]
                    if all(s['cells'][i] <= s['ntiles'] and whole[s['cells'][i]] for i in at[::7]) and all(whole[s['cells'][i]] for i in at):
                        seen[(x, z)] = [s['cells'][i] for i in at]
                        if len(seen) > 40:
                            break
                if len(seen) > 40:
                    break
            if seen:                                # the one with most different tiles
                at = max(sorted(seen), key=lambda p: len(set(seen[p])))
                best = (size, seen[at])
                break
        s['swatches'].append(best)


def _stamps(s):
    """What stands by itself on one kind of ground: (x, z, w, h, kind, group)."""
    grid, corners, n = s['cells'], s['corners'], s['ntiles']
    if not s['kinds']:
        s['stamps'] = []
        return
    odd = bytearray(65536)
    for i, a in enumerate(grid):
        odd[i] = 0 < a <= n and NO_KIND in corners[a - 1]
    seen, out = bytearray(65536), []
    for start in range(65536):
        if not odd[start] or seen[start]:
            continue
        part, seen[start] = [start], 1
        for i in part:
            x, z = i & 255, i >> 8
            for dz in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if 0 <= x + dx < 256 and 0 <= z + dz < 256:
                        j = i + dx + 256 * dz
                        if odd[j] and not seen[j]:
                            seen[j] = 1
                            part.append(j)
        xs, zs = [i & 255 for i in part], [i >> 8 for i in part]
        x0, x1, z0, z1 = min(xs) - 1, max(xs) + 1, min(zs) - 1, max(zs) + 1
        if x0 < 0 or z0 < 0 or x1 > 255 or z1 > 255 or x1 - x0 > 47 or z1 - z0 > 47:
            continue
        around = {}
        for z in range(z0, z1 + 1):
            for x in range(x0, x1 + 1):
                if x in (x0, x1) or z in (z0, z1):
                    a = grid[256 * z + x]
                    for c in corners[a - 1] if 0 < a <= n else (NO_KIND,):
                        around[c] = around.get(c, 0) + 1
        if len(around) > 1 and max(around.values()) < 0.97 * sum(around.values()):
            continue
        kind = max(around, key=around.get)
        if kind == NO_KIND:
            continue
        what = {}
        for i in part:
            g = s['groups'][grid[i] - 1]
            what[g] = what.get(g, 0) + 1
        out.append((len(part), x0 + 1, z0 + 1, x1 - x0 - 1, z1 - z0 - 1, kind, max(what, key=lambda g: (what[g], -g))))
    # one of each look, the large ones first
    best, looks = [], set()
    for many, x, z, w, h, kind, g in sorted(out, key=lambda o: (-o[0], o[1:])):
        look = tuple(grid[256 * (z + j) + x + i] for j in range(h) for i in range(w))
        if look in looks:
            continue
        looks.add(look)
        best.append((x, z, w, h, kind, g))
    s['stamps'] = best[:STAMPS]


def make(sets):
    """Adds 'guide' (bytes) to each set; returns how many tiles nobody could place.

    The guide: u8 kinds, u8 stamps, u16 0; the sky and light of the set's own
    mission (312 bytes, the pack's descriptor); KINDS kinds of 32 bytes: u8
    group, u8 tiles, s16 height, u16 tiles[13], u16 swatch (its size, 0: none;
    100h: it is a pattern, not level);
    STAMPS structures of 8 bytes:
    u8 x, z, w, h on the set's map, kind around, group, 0, 0; the
    swatches, KINDS of 256 u16; then for each tile 6 bytes: group, u8 kind at its corners (x + 2 z), u8 how often on the
    map (255: so or more)."""
    for s in sets:
        s['cells'] = [v & 511 for v in struct.unpack('<65536H', s['grid'])]
        s['wide'] = sum(s['look'][a - 1]['water'] > 250 for a in s['cells'] if 0 < a <= s['ntiles']) > 9000
    unknown = _groups(sets)
    for s in sets:
        _kinds(s)
        _swatches(s)
        _stamps(s)
        out = struct.pack('<2BH', len(s['kinds']), len(s['stamps']), 0) + s['sky'][:312].ljust(312, b'\0')
        for (g, h, _, tiles), (size, _) in zip(s['kinds'], s['swatches']):
            out += struct.pack('<2Bh14H', g, len(tiles), h, *(tiles + [0] * FLAT)[:FLAT], size | (0x100 if s.get('pattern') else 0))
        out += b'\0' * 32 * (KINDS - len(s['kinds']))
        for st in s['stamps']:
            out += bytes(st) + b'\0\0'
        out += b'\0' * 8 * (STAMPS - len(s['stamps']))
        for k in range(KINDS):
            tiles = s['swatches'][k][1] if k < len(s['kinds']) else []
            out += struct.pack('<256H', *(tiles + [0] * 256)[:256])
        for t in range(s['ntiles']):
            out += bytes((s['groups'][t], *s['corners'][t], min(255, s['count'][t + 1])))
        s['guide'] = out
    return unknown
