#!/usr/bin/env python3
"""A rich model of an aircraft -> one with Ace Combat 3's budget: 308 triangles,
156 points, one picture of 128 x 128 texels with three palettes of 16 colours,
and two lesser models for the distance (docs/AIRCRAFT_IMPORT.md).

    python3 tools/aircraft/make.py MODEL.ac --name F14 --preview f14.png
    python3 tools/aircraft/make.py MODEL.obj --nose=-z --length 19.1 \\
            --units UNITS.BIN --type 4 --out NEW_UNITS.BIN      (a test: in the place of type 4)

MODEL: AC3D (.ac, FlightGear's) or Wavefront (.obj with its .mtl). It must be
yours to use: docs/AIRCRAFT_IMPORT.md says which licences do, and what they ask
for. Nothing of another game belongs in this repository, however reduced.

Needs numpy, scipy, scikit-image, Pillow and a C compiler (skin.c).
"""
import argparse
import ctypes
import hashlib
import math
import os
import re
import struct
import subprocess
import sys
import tempfile

import numpy as np
from PIL import Image

UNIT = .2032                                     # metres to one of the game's units
BUDGET = ((308, 156), (196, 100), (56, 30))      # triangles, points: what the game's own have, near to far
SIDE = 128
CLEAR = -2                                       # "texture" of glass
SKIP = ('gear|wheel|pilot|cockpit|inside|interior|tank|aim|mk-|pylon|halo|light|store|hook|well|brace|panel|instr|hud|seat|ejec|refuel|strut|vapor|'
        'flame|afterb|reheat|contrail|smoke|shadow|fx|muzzle|ladder|shock|sleeve|compass|link|catbar|downlock|pitot|antenn|convexhull|slimmer|grids|'
        'strobe|tyre|tire|axle|jambe|train|roue|piston|leg|bay|chute|missile|bomb|screen|stick|throttle|hydraul|oleo|fork|scissor|dash|glare|uc-')
GLASS = 'canop|glass|wind|verr'

_here = os.path.dirname(os.path.abspath(__file__))
_lib = None


def lib():
    global _lib
    if not _lib:
        src = os.path.join(_here, 'skin.c')
        so = os.path.join(tempfile.gettempdir(), 'ac3skin_%s.so' % hashlib.sha1(open(src, 'rb').read()).hexdigest()[:12])
        if not os.path.exists(so):
            subprocess.run([os.environ.get('CC', 'cc'), '-O3', '-shared', '-fPIC', src, '-o', so + '.new', '-lm'], check=True)
            os.replace(so + '.new', so)
        _lib = ctypes.CDLL(so)
    return _lib


def _p(a):
    return a.ctypes.data_as(ctypes.c_void_p)


def nearest(tris, w, h):
    """(which triangle, how near, two weights) of each of w x h pixels."""
    t = np.ascontiguousarray(tris, np.float32)
    i, z = np.empty((h, w), np.int32), np.empty((h, w), np.float32)
    a, b = np.zeros((h, w), np.float32), np.zeros((h, w), np.float32)
    lib().zbuf(_p(t), len(t), w, h, _p(i), _p(z), _p(a), _p(b))
    return i, z, a, b


# ---- reading ----

class Rich:
    """triangles (n,3,3) in metres: x to the tail, y up, z to a side; uv (n,3,2);
    colour (n,3) 0..1; page (n): a number in `pages`, or CLEAR"""

    def __init__(self):
        self.t, self.uv, self.colour, self.page, self.pages = [], [], [], [], {}

    def add(self, corners, uv, colour, page):
        for j in range(1, len(corners) - 1):
            self.t.append((corners[0], corners[j], corners[j + 1]))
            self.uv.append((uv[0], uv[j], uv[j + 1]))
            self.colour.append(colour)
            self.page.append(page)

    def done(self):
        self.t, self.uv = np.array(self.t, float).reshape(-1, 3, 3), np.array(self.uv, float).reshape(-1, 3, 2)
        self.colour, self.page = np.array(self.colour, float).reshape(-1, 3), np.array(self.page, int)
        return self

    def keep(self, which):
        self.t, self.uv, self.colour, self.page = self.t[which], self.uv[which], self.colour[which], self.page[which]


def read_ac(path, skip, glass):
    text = open(path, errors='replace').read().split('\n')
    rich, mats, i = Rich(), [], 0
    while i < len(text) and not text[i].startswith('OBJECT'):
        m = re.match(r'MATERIAL.*? rgb\s+(\S+)\s+(\S+)\s+(\S+).*trans\s+(\S+)', text[i])
        if m:
            mats.append(tuple(float(x) for x in m.groups()))
        i += 1

    def thing(i, turn, off, out):
        loc, rot, tex, rep, at, v, name = np.zeros(3), np.eye(3), -1, (1, 1), (0, 0), None, ''
        i += 1
        while i < len(text):
            w = text[i].split(None, 1)
            k = w[0] if w else ''
            if k == 'name':
                name = w[1].strip().strip('"')
                out = out or bool(re.search(skip, name, re.I))
            elif k == 'loc':
                loc = np.array([float(x) for x in w[1].split()])
            elif k == 'rot':
                rot = np.array([float(x) for x in w[1].split()]).reshape(3, 3).T
            elif k == 'texture':
                tex = rich.pages.setdefault(w[1].strip().strip('"'), len(rich.pages))
            elif k == 'texrep':
                rep = tuple(float(x) for x in w[1].split())
            elif k == 'texoff':
                at = tuple(float(x) for x in w[1].split())
            elif k == 'data':
                i += 1
            elif k == 'numvert':
                n = int(w[1])
                v = np.array([[float(x) for x in text[i + 1 + j].split()[:3]] for j in range(n)]).reshape(-1, 3)
                v = v @ (turn @ rot).T + off + turn @ loc
                i += n
            elif k == 'numsurf':
                for _ in range(int(w[1])):
                    i += 1
                    while not text[i].startswith('SURF'):
                        i += 1
                    kind, mat = int(text[i].split()[1], 16), 0
                    while not text[i].startswith('refs'):
                        if text[i].startswith('mat'):
                            mat = int(text[i].split()[1])
                        i += 1
                    n = int(text[i].split()[1])
                    refs = [text[i + 1 + j].split() for j in range(n)]
                    i += n
                    clear = mats[mat][3] > .3
                    if out or kind & 15 or n < 3 or clear and not re.search(glass, name, re.I):
                        continue
                    rich.add([v[int(r[0])] for r in refs], [(float(r[1]) * rep[0] + at[0], float(r[2]) * rep[1] + at[1]) for r in refs],
                             (.16, .2, .27) if clear else mats[mat][:3], CLEAR if clear else tex)
            elif k == 'kids':
                n = int(w[1])
                i += 1
                turn2, off2 = turn @ rot, off + turn @ loc
                for _ in range(n):
                    i = thing(i, turn2, off2, out)
                return i
            i += 1
        return i
    thing(i, np.eye(3), np.zeros(3), False)
    return rich.done()


def read_obj(path, skip, glass):
    rich, v, vt, mats, mat, out = Rich(), [], [(0., 0.)], {}, None, False
    for line in open(path, errors='replace'):
        w = line.split()
        if not w:
            continue
        if w[0] == 'v':
            v.append([float(x) for x in w[1:4]])
        elif w[0] == 'vt':
            vt.append((float(w[1]), float(w[2]) if len(w) > 2 else 0.))
        elif w[0] in 'og':
            out = bool(re.search(skip, ' '.join(w[1:]), re.I))
        elif w[0] == 'mtllib':
            new = None
            try:
                lines = open(os.path.join(os.path.dirname(path), line.split(None, 1)[1].strip()), errors='replace').read().split('\n')
            except OSError:
                lines = []
            for x in (y.split() for y in lines):
                if x and x[0] == 'newmtl':
                    new = mats.setdefault(' '.join(x[1:]), {'c': (.7, .7, .7), 'd': 1., 'p': -1})
                elif x and new and x[0] == 'Kd':
                    new['c'] = tuple(float(q) for q in x[1:4])
                elif x and new and x[0] in ('d', 'Tr'):
                    new['d'] = float(x[1]) if x[0] == 'd' else 1 - float(x[1])
                elif x and new and x[0] == 'map_Kd':
                    new['p'] = rich.pages.setdefault(x[-1], len(rich.pages))
        elif w[0] == 'usemtl':
            mat = ' '.join(w[1:])
        elif w[0] == 'f' and not out:
            m, ix = mats.get(mat, {'c': (.7, .7, .7), 'd': 1., 'p': -1}), [x.split('/') for x in w[1:]]
            clear = m['d'] < .7 or bool(re.search(glass, mat or '', re.I))
            at = [int(x[0]) for x in ix]
            uv = [int(x[1]) if len(x) > 1 and x[1] else 0 for x in ix]
            rich.add([v[a - 1 if a > 0 else a] for a in at], [vt[u] for u in uv], (.16, .2, .27) if clear else m['c'], CLEAR if clear else m['p'])
    return rich.done()


def upright(rich, nose, up, length):
    """turns it to x tail, y up; `length` in metres when its own measure is another"""
    axis = {'x': 0, 'y': 1, 'z': 2}

    def along(name):
        e = np.zeros(3)
        e[axis[name[-1]]] = -1 if name[0] == '-' else 1
        return e
    back, top = -along(nose), along(up)
    turn = np.stack([back, top, np.cross(back, top)])
    rich.t = rich.t @ turn.T
    p = rich.t.reshape(-1, 3)
    lo, hi = p.min(0), p.max(0)
    rich.t = rich.t - [0, 0, (lo[2] + hi[2]) / 2]
    if length:
        rich.t = rich.t * (length / (hi[0] - lo[0]))


def outside(t, side=700):
    """which triangles one of forty cameras round it sees"""
    p = t.reshape(-1, 3)
    c, ok = (p.min(0) + p.max(0)) / 2, np.zeros(len(t), bool)
    r, g = np.linalg.norm(p - c, axis=1).max(), math.pi * (3 - 5 ** .5)
    for k in range(40):
        y = 1 - (k + .5) / 20
        s = math.sqrt(1 - y * y)
        d = np.array([s * math.cos(g * k), y, s * math.sin(g * k)])
        a = np.cross(d, [0., 1, .01])
        a /= np.linalg.norm(a)
        b = np.cross(d, a)
        q = np.stack([((t - c) @ a / r + 1) * side / 2, ((t - c) @ b / r + 1) * side / 2, (t - c) @ d], -1)
        ids = nearest(q, side, side)[0]
        ok[np.unique(ids[ids >= 0])] = True
    return ok


# ---- the shape ----

def skin(t, cell):
    """One closed skin round it, one half: (points, triangles, which points lie
    in the middle plane, which triangles are of something thin). What few ways
    lead out of (an intake, a wheel well) counts as filled."""
    from scipy import ndimage as nd
    from skimage import measure
    p = t.reshape(-1, 3)
    lo = p.min(0) - 4 * cell
    half = int(math.ceil(np.abs(p[:, 2]).max() / cell)) + 4
    n = np.ceil((p.max(0) - lo) / cell).astype(int) + 4
    lo[2], n[2] = -cell * half, 2 * half
    shape = tuple(int(x) for x in n)
    g, q = np.zeros(shape, np.uint8), np.ascontiguousarray((t - lo) / cell, np.float32)
    lib().voxels(_p(q), len(q), *shape, _p(g))
    g = g > 0
    g |= g[:, :, ::-1]
    wall, ways = nd.binary_dilation(g).astype(np.uint8), np.zeros(shape, np.uint8)
    lib().ways(_p(wall), *shape, _p(ways))
    solid = ~(nd.binary_dilation(ways >= 4) & ~g)
    part, k = nd.label(solid, np.ones((3, 3, 3)))
    solid = part == 1 + int(np.argmax(nd.sum(solid, part, range(1, k + 1))))
    soft = nd.gaussian_filter(np.concatenate([solid[:, :, half - 3:half], solid[:, :, half:]], 2).astype(np.float32), .8)[:, :, 2:]
    v, f, _, _ = measure.marching_cubes(soft, .4)
    v = v.astype(np.float64)
    v[:, :2] = (v[:, :2] + .5) * cell + lo[:2]
    v[:, 2] = (v[:, 2] - .5) * cell                                     # 0: between the two middle cells
    f = f[(v[f][:, :, 2] > 1e-9).any(1)]
    v[v[:, 2] < 0, 2] = 0
    v, f = _used(v, f)
    if np.einsum('ij,ij->', v[f[:, 0]], np.cross(v[f[:, 1]], v[f[:, 2]])) < 0:
        f = f[:, ::-1]                                                  # (every face looks outwards)
    r = max(2, int(round(.22 / cell)))
    y, x, z = np.ogrid[-r:r + 1, -r:r + 1, -r:r + 1]
    part = solid[:, :, half - r - 1:]
    thick = nd.binary_dilation(nd.binary_dilation(nd.distance_transform_edt(part) > r, x * x + y * y + z * z <= r * r))
    at = np.clip(np.floor((v[f].mean(1) - lo) / cell).astype(int), 0, n - 1)
    at[:, 2] = np.clip(at[:, 2] - (half - r - 1), 0, part.shape[2] - 1)
    return v, f, (v[:, 2] == 0).astype(np.int32), ~thick[at[:, 0], at[:, 1], at[:, 2]]


def _used(v, f):
    used = np.unique(f)
    m = -np.ones(len(v), int)
    m[used] = range(len(used))
    return v[used], m[f]


def fold(v, f, mid, weight, tris, points):
    """The whole aircraft with at most so many triangles and points."""
    v, f = v.astype(np.float64).copy(), np.array(f, np.int32, order='C')
    kind, w = np.zeros(len(v), np.int32), np.ascontiguousarray(weight, np.float64)
    n = lib().fold(_p(v), len(v), _p(f), len(f), _p(mid), _p(w), tris, points, _p(kind))
    used = np.unique(f[:n])
    kind = kind[used] > 0
    a, b = _used(v, f[:n])
    a[kind, 2] = 0
    r = np.arange(len(a))
    r[~kind] = len(a) + np.arange((~kind).sum())
    return np.concatenate([a, a[~kind] * [1, 1, -1]]), np.concatenate([b, r[b][:, ::-1]])


# ---- the picture ----

def _normals(t):
    n = np.cross(t[:, 1] - t[:, 0], t[:, 2] - t[:, 0])
    return n / (np.linalg.norm(n, axis=1)[:, None] + 1e-12)


def paint(rich, pages, near):
    """(texels, palettes, a function (points, triangles) -> uv, palette of each):
    the rich model photographed from above, from below and from the side"""
    from scipy import ndimage as nd
    lo, hi, big, ss = near.min(0), near.max(0), SIDE, 6
    hs = int(np.clip(round(1.25 * (hi[1] - lo[1]) / (hi[0] - lo[0]) * big), 20, 40))
    ht = (big - hs) // 2
    rows = ((0, ht), (ht, ht), (2 * ht, big - 2 * ht))
    sx = (big - 1.) / (hi[0] - lo[0])

    def place(q, k):
        h = rows[k][1]
        x = (q[..., 0] - lo[0]) * sx + .5
        return x, np.abs(q[..., 2]) * (h - 1.) / hi[2] + .5 if k < 2 else (hi[1] - q[..., 1]) * (h - 1.) / (hi[1] - lo[1]) + .5

    n = _normals(rich.t)
    texels, palettes = np.zeros((big, big), np.uint8), np.zeros((3, 16, 3))
    for k, (top, h) in enumerate(rows):
        # (a wing seen on its edge would hide the side behind it)
        ix = np.flatnonzero((np.abs(n[:, 1]) > .25 if k < 2 else np.abs(n[:, 2]) > .3) & (rich.t[:, :, 2].mean(1) >= -.02))
        t = rich.t[ix]
        x, y = place(t, k)
        i, z, a, b = nearest(np.stack([x * ss, y * ss, (t[..., 1], -t[..., 1], t[..., 2])[k]], -1), big * ss, h * ss)
        m = i >= 0
        j = ix[i[m]]
        colour = rich.colour[j] * 255.
        for number, page in pages.items():
            q = rich.page[j] == number
            g = rich.uv[j[q]]
            w = g[:, 0] + a[m][q][:, None] * (g[:, 1] - g[:, 0]) + b[m][q][:, None] * (g[:, 2] - g[:, 0])
            colour[q] = page[((1 - w[:, 1]) % 1 * page.shape[0]).astype(int) % page.shape[0], (w[:, 0] % 1 * page.shape[1]).astype(int) % page.shape[1]]
        full, seen, depth = np.zeros((h * ss, big * ss, 3)), m.astype(float), np.where(m, z, 0.)
        full[m] = colour
        round_ = nd.gaussian_filter(depth, 2.5 * ss) / (nd.gaussian_filter(seen, 2.5 * ss) + 1e-6)     # hollows are darker
        full *= np.clip(1 - .55 * np.clip((round_ - depth) / .35, 0, 1), .45, 1)[..., None]
        many = seen.reshape(h, ss, big, ss).sum((1, 3))
        small = full.reshape(h, ss, big, ss, 3).sum((1, 3)) / np.maximum(many, 1)[..., None]
        fill = nd.distance_transform_edt(many <= ss * ss * .3, return_distances=False, return_indices=True)
        q = Image.fromarray(np.clip(small[fill[0], fill[1]], 0, 255).astype(np.uint8)).quantize(16, Image.Quantize.MEDIANCUT, kmeans=4, dither=Image.Dither.NONE)
        palettes[k] = np.array((q.getpalette() + [0] * 48)[:48], float).reshape(16, 3)
        texels[top:top + h] = np.array(q)

    def lay(a, b):
        n = _normals(a[b])
        face = np.where(np.abs(n[:, 2]) > .72, 2, np.where(n[:, 1] >= 0, 0, 1))
        uv = np.zeros((len(b), 3, 2))
        for k, (top, h) in enumerate(rows):
            x, y = place(a[b[face == k]], k)
            uv[face == k] = np.stack([np.clip(x, 0, big - 1), top + np.clip(y, 0, h - 1)], -1)
        return uv, face
    return texels, palettes, lay


# ---- the game's own form ----

def packed(a, b, uv, face, drop=-4., ahead=6.):
    """(a flying unit's model as docs/MAP_FORMAT.md has it, its radius)"""
    p = np.stack([a[:, 2], -a[:, 1], -a[:, 0]], 1) / UNIT + [0, drop, ahead]
    n = np.cross(a[b[:, 1]] - a[b[:, 0]], a[b[:, 2]] - a[b[:, 0]])
    size = np.linalg.norm(n, axis=1)
    corner = np.zeros_like(a)
    for k in range(3):
        np.add.at(corner, b[:, k], n)
    corner /= np.linalg.norm(corner, axis=1)[:, None] + 1e-12
    n /= size[:, None] + 1e-12
    m = np.cross(p[b[:, 1]] - p[b[:, 0]], p[b[:, 2]] - p[b[:, 0]])
    over = (m * np.stack([n[:, 2], -n[:, 1], -n[:, 0]], 1)).sum(1) > 0       # (the game's faces turn the other way)

    def light(q):                                                           # as bright as the game's own from each side
        return int(np.clip((74 if q[1] > 0 else 40) * abs(q[1]) + 78 * abs(q[2]) + 46 * abs(q[0]), 24, 120))

    def stream(scale):
        q = np.rint(p * scale).astype(int)
        out = struct.pack('<I', len(q))
        q = np.concatenate([q, np.zeros((-len(q) % 3, 3), int)])
        for i in range(0, len(q), 3):
            out += struct.pack('<6h4h', *q[i:i + 3, :2].reshape(-1), *q[i:i + 3, 2], 0)
        return out
    tris = struct.pack('<I', len(b))
    for t, ix in enumerate(b):
        order, c = (0, 2, 1) if over[t] else (0, 1, 2), []
        for k in order:
            c.append(0x34000000 | light(corner[ix[k]] if corner[ix[k]] @ n[t] > .7 else n[t]) * 0x010101)
        w = [int(uv[t][k][0]) | int(uv[t][k][1]) << 8 for k in order]
        tris += struct.pack('<8I', 0, sum(int(ix[k]) << 8 * s for s, k in enumerate(order)), *c, w[0] | int(face[t]) << 16, w[1], w[2])
    head, body = [], b''
    for scale in (1, 2, 4):
        head.append(28 + len(body))
        body += stream(scale)
    at, radius = 28 + len(body), int(np.abs(p * 4).max())
    return struct.pack('<7I', radius << 16, *head, 0, at + 4, at) + body + struct.pack('<I', 0) + tris, radius


def into_units(units, kind, details, texels, palettes):
    """UNITS.BIN with the aircraft in the place of flying type `kind`: how that one flies and fights stays"""
    d = bytearray(units)
    n, = struct.unpack_from('<I', d, 8)
    r = next(r for r in range(16, 16 + 256 * n, 256) if d[r] == 0 and d[r + 1] == kind)
    body, at = b'', []
    for model, _ in details:
        at.append(len(body))
        body += model
    c = np.clip(np.rint(palettes / 8.25), 0, 31).astype(int)
    c = c[..., 0] | c[..., 1] << 5 | c[..., 2] << 10
    c[c == 0] = 0x0421                                                      # (0 is a hole)
    where = []
    pair = texels.reshape(-1, 2)
    for part in (body, (pair[:, 0] | pair[:, 1] << 4).astype(np.uint8).tobytes(), c.astype('<u2').tobytes()):
        d += bytes(-len(d) % 64)
        where.append(len(d))
        d += part
    d[r + 2:r + 4] = bytes((1, len(palettes)))
    struct.pack_into('<4IHBB', d, r + 4, where[0], len(body), where[1], where[2], details[0][1], len(at), 0)
    struct.pack_into('<4I', d, r + 24, *(at + at[-1:] * 4)[:4])
    struct.pack_into('<I', d, 12, len(d))
    return bytes(d)


def picture(a, b, uv, page, turn, tip, size=(520, 340)):
    w, h = size[0] * 2, size[1] * 2
    t = a[b]
    d = np.array([math.cos(tip) * math.cos(turn), math.sin(tip), math.cos(tip) * math.sin(turn)])
    x = np.cross([0, 1., 0], d)
    x /= np.linalg.norm(x)
    y, c = np.cross(d, x), (a.min(0) + a.max(0)) / 2
    q = np.stack([(t - c) @ x, -((t - c) @ y), (t - c) @ d], -1)
    p = q.reshape(-1, 3)
    s = .92 * min(w / np.ptp(p[:, 0]), h / np.ptp(p[:, 1]))
    q[..., :2] = (q[..., :2] - (p[:, :2].min(0) + p[:, :2].max(0)) / 2) * s + [w / 2, h / 2]
    i, _, u, v = nearest(q, w, h)
    n = _normals(t)
    lit = .45 + .6 * np.clip(n @ (np.array([-.35, .85 if tip > 0 else -.6, .4]) / 1.0), 0, 1)
    m = i >= 0
    j, out = i[m], np.zeros((h, w, 3)) + (18, 24, 40)
    g = uv[j]
    at = g[:, 0] + u[m][:, None] * (g[:, 1] - g[:, 0]) + v[m][:, None] * (g[:, 2] - g[:, 0])
    out[m] = np.clip(page[at[:, 1].astype(int).clip(0, SIDE - 1), at[:, 0].astype(int).clip(0, SIDE - 1)] * lit[j][:, None], 0, 255)
    return Image.fromarray(out.astype(np.uint8)).resize(size, Image.Resampling.LANCZOS)


def make(path, skip=SKIP, glass=GLASS, nose='-x', up='y', length=0, paints=None, log=print):
    """(models [(points, triangles, uv, palette of each)], texels, palettes)"""
    rich = (read_ac if path.lower().endswith('.ac') else read_obj)(path, skip, glass)
    if not len(rich.t):
        raise SystemExit('nothing of the model is left: see --skip')
    upright(rich, nose, up, length)
    rich.keep(outside(rich.t))
    pages = {}
    for name, number in rich.pages.items():
        for p in ([os.path.join(paints, os.path.basename(name))] if paints else []) + [os.path.join(os.path.dirname(path), name), os.path.join(os.path.dirname(path), os.path.basename(name))]:
            try:
                pages[number] = np.array(Image.open(p).convert('RGB')).astype(float)
                break
            except OSError:
                pass
        else:
            if (rich.page == number).any():
                log('no picture: ' + name)
    size = np.ptp(rich.t.reshape(-1, 3), axis=0)
    log('%d triangles seen from outside, %.1f x %.1f x %.1f m (length, height, span)' % (len(rich.t), *size))
    v, f, mid, thin = skin(rich.t, max(.02, size[0] / 400))
    weight, g = np.where(thin, 3., 1.), rich.t[rich.page == CLEAR].reshape(-1, 3)
    if len(g):
        c = v[f].mean(1)                                                    # the canopy's shape counts for more
        weight *= np.where(((c > g.min(0) - .1) & (c < g.max(0) + .1)).all(1), 4, 1)
    shapes = [fold(v, f, mid, weight, *b) for b in BUDGET]
    texels, palettes, lay = paint(rich, pages, shapes[0][0])
    out = [(a, b, *lay(a, b)) for a, b in shapes]
    log('made: ' + ', '.join('%d triangles, %d points' % (len(b), len(a)) for a, b, _, _ in out))
    return out, texels, palettes


def shown(texels, palettes, models):
    """the picture in its colours: which rows are which palette's, from the first model"""
    which = np.zeros(SIDE, int)
    for _, _, uv, face in models[:1]:
        for k in (1, 2):
            if (face == k).any():
                which[int(uv[face == k][:, :, 1].min()):] = k
    return palettes[which[:, None], texels]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('model')
    p.add_argument('--name', default='')
    p.add_argument('--nose', default='-x', help='where its nose points: -x (FlightGear), x, z, -z, y, -y')
    p.add_argument('--up', default='y', help='y or z')
    p.add_argument('--length', type=float, default=0, help='metres, when its own measure is another')
    p.add_argument('--skip', default=SKIP, help='parts left out, by their names (a regular expression)')
    p.add_argument('--also-skip', default='')
    p.add_argument('--glass', default=GLASS)
    p.add_argument('--paint', help='a folder whose pictures go before the model\'s')
    p.add_argument('--preview')
    p.add_argument('--units', help='the UNITS.BIN of your own copy')
    p.add_argument('--type', type=int, default=4, help='whose place it takes there (4: F-15S/MT)')
    p.add_argument('--out')
    a = p.parse_args()
    models, texels, palettes = make(a.model, a.skip + ('|' + a.also_skip if a.also_skip else ''), a.glass, a.nose, a.up, a.length, a.paint)
    if a.preview:
        page, sheet = shown(texels, palettes, models), Image.new('RGB', (1560, 680))
        for row, (turn, tip) in enumerate(((2.45, .5), (2.6, -.5))):
            for k, m in enumerate(models):
                sheet.paste(picture(m[0], m[1], m[2], page, turn, tip), (520 * k, 340 * row))
        sheet.save(a.preview)
    if a.units:
        if not a.out or os.path.abspath(a.out) == os.path.abspath(a.units):
            p.error('--units needs --out, another file')
        done = into_units(open(a.units, 'rb').read(), a.type, [packed(*m) for m in models], texels, palettes)
        open(a.out, 'wb').write(done)
        print('%s: type %d is %s now' % (a.out, a.type, a.name or os.path.basename(a.model)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
