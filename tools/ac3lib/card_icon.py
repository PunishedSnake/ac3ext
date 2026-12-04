"""PS2 memory card Browser assets for the Re-Sublimation save directory.

icon.sys (title, colours, lights) and two icons, made on the user's machine
from the user's own game data (never stored in the repository):

  RESUB.ICN   the MiG-33 (UPEO), the save's normal icon
  RAVEN.ICN   the X-49 Night Raven, shown once a pilot on the card has
              reached all five endings (platform/ps2/card_store.c picks)

Each is the game's own aircraft model (ACE.BPB, the record the hangar loads)
with its own texture, posed in a gentle climbing bank. Without the game's
data (or if a model cannot be read) the original emblem below is used.

The aircraft record (ACE.BPB entry 66 + aircraft id; MiG-33 77, X-49 92):
  0  Ulz container of 12 model parts. Part header: u16 0, u16 radius, then
     u32 offsets of three vertex streams (the same vertices at three
     precisions; the last is finest), the normals (0 = unlit part), the
     triangle list and the quad list.
       vertex stream: u32 count, then groups of three vertices in five
         words, as GTE RTPT loads them: x0 y0 | x1 y1 | x2 y2 | z0 z1 | z2 -
       normals: s16 x y z pad, 4096 = 1
       lit polygon (24 bytes): u32 -, u32 vertex indices (4 bytes), u32
         normal indices, then u0 v0 clut, u1 v1 tpage, u2 v2 (u3 v3)
     Parts 1 (airframe), 2 (tailplanes, first of five poses), 7 (nozzles,
     first of two) and 9 (rudders, first of three) make the whole aircraft;
     0 is the afterburner flame.
  2  Ulz container of TIMs: 0 is the 4-bit texture page (256 x 256) with
     its CLUT rows; a polygon's clut field picks the row.
Coordinates are the PS1's: x right, y down, z forward (the nose).

Format notes: psdevwiki "ICN files" and "icon.sys" (layout as in tools of
the PS2 homebrew scene).
"""
import math
import struct

ORANGE, AMBER, NAVY, STEEL, CYAN = (127, 66, 12), (110, 84, 30), (16, 26, 44), (70, 82, 96), (20, 96, 110)


def _emblem():
    tris = []

    def tri(a, b, c, col):
        tris.append((a, b, c, col))

    def quad(a, b, c, d, col):
        tri(a, b, c, col)
        tri(a, c, d, col)

    # delta arrowhead: nose at +y, notch at the tail, raised spine (z)
    nose, lt, rt, notch = (0, 1.0, 0), (-0.72, -0.62, 0), (0.72, -0.62, 0), (0, -0.30, 0)
    spine_f, spine_r = (0, 0.55, 0.16), (0, -0.22, 0.12)
    for side, wing in ((-1, lt), (1, rt)):
        a, b = (nose, spine_f) if side < 0 else (spine_f, nose)
        tri(a, b, wing, ORANGE if side < 0 else AMBER)
        a, b = (spine_f, spine_r) if side < 0 else (spine_r, spine_f)
        tri(a, b, wing, AMBER if side < 0 else ORANGE)
        a, b = (spine_r, notch) if side < 0 else (notch, spine_r)
        tri(a, b, wing, ORANGE)
        # underside
        a, b = (wing, nose) if side < 0 else (nose, wing)
        tri(a, b, notch, NAVY)
    # ring
    n, r0, r1 = 24, 1.12, 1.22
    for i in range(n):
        t0, t1 = 2 * math.pi * i / n, 2 * math.pi * (i + 1) / n
        p = [(r * math.cos(t), r * math.sin(t), z) for t in (t0, t1) for r in (r0, r1) for z in (-0.03, 0.03)]
        col = CYAN if i % 2 else STEEL
        quad(p[1], p[5], p[7], p[3], col)          # front
        quad(p[0], p[2], p[6], p[4], col)          # back
    return tris


def _pose(p):
    """Tilt the emblem towards the viewer, slightly banked."""
    x, y, z = p
    a, b = math.radians(-35), math.radians(15)
    y, z = y * math.cos(a) - z * math.sin(a), y * math.sin(a) + z * math.cos(a)
    x, y = x * math.cos(b) - y * math.sin(b), x * math.sin(b) + y * math.cos(b)
    return (x * 0.9, -y * 0.9 - 0.15, z)   # Browser: y down


def make_icn():
    tris = _emblem()
    out = bytearray(struct.pack('<IIIfI', 0x10000, 1, 7, 1.0, len(tris) * 3))
    for a, b, c, col in tris:
        pts = [_pose(p) for p in (a, b, c)]
        u = [pts[1][i] - pts[0][i] for i in range(3)]
        v = [pts[2][i] - pts[0][i] for i in range(3)]
        nrm = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
        ln = math.sqrt(sum(x * x for x in nrm)) or 1.0
        for p in pts:
            out += struct.pack('<4h', *(round(x * 4096) for x in p), 0)
            out += struct.pack('<4h', *(round(x / ln * 4096) for x in nrm), 0)
            out += struct.pack('<2h', 2048, 2048)
            out += bytes((*col, 128))
    out += struct.pack('<IIfII', 1, 1, 1.0, 0, 1)      # animation header: one still frame
    out += struct.pack('<IIff', 0, 1, 0.0, 1.0)         # frame 0: one key
    out += struct.pack('<H', 0xFFFF) * (128 * 128)      # white texture: vertex colours show
    return bytes(out)


# ---- the game's aircraft ---------------------------------------------------

AIRCRAFT_PARTS = (1, 2, 7, 9)
MIG_33, X_49 = 77, 92     # ACE.BPB records (66 + aircraft id)
TEX = 128                  # ICN texture size
# The Browser's icon convention, followed by the console's own and by games'
# icons: the model stands on y = 0 and rises into negative y (y is down),
# centred on x and z. ICN units: 4096 = 1. The public icon viewers tuned on
# retail icons aim at the middle of a typical one: mymcplus pivots its view
# 2.5 units above the floor, babyno's ps2mc-browser looks at 2 units up
# (camera at (0, -2, -10), 50 degree field of view). So icons are about 4
# to 5 units tall; ours are 4.5, the middle at 2.25.
HEIGHT = 4.5               # the posed aircraft's height
WIDTH = 4.5                # its widest extent across x or z (it turns about y)


def _tim4(data):
    """A 4-bit TIM: (index rows, CLUT rows, CLUT y)."""
    clen, _cx, cy, cw, ch = struct.unpack_from('<IHHHH', data, 8)
    clut = [list(struct.unpack_from('<%dH' % cw, data, 20 + 2 * cw * r)) for r in range(ch)]
    at = 8 + clen
    _ilen, _ix, _iy, iw, ih = struct.unpack_from('<IHHHH', data, at)
    words = struct.unpack_from('<%dH' % (iw * ih), data, at + 12)
    rows = []
    for y in range(ih):
        row = []
        for w in words[y * iw:(y + 1) * iw]:
            row += (w & 15, w >> 4 & 15, w >> 8 & 15, w >> 12)
        rows.append(row)
    return rows, clut, cy


def _part(data):
    """(vertices, normals, polygons) of one model part; polygons are
    (vertex indices, normal indices, uvs, CLUT y)."""
    offs = struct.unpack_from('<6i', data, 4)
    stream = offs[2]
    count = struct.unpack_from('<I', data, stream)[0]
    verts, at = [], stream + 4
    while len(verts) < count:
        g = struct.unpack_from('<9h', data, at)
        at += 20
        for k in range(3):
            if len(verts) < count:
                verts.append((g[2 * k], g[2 * k + 1], g[6 + k]))
    if offs[3] <= 0:
        raise ValueError('unlit part')
    nend = min(o for o in offs[4:] if o > offs[3])
    normals = [struct.unpack_from('<3h', data, o) for o in range(offs[3], nend, 8)]
    polys = []
    for list_at, quad in ((offs[4], False), (offs[5], True)):
        if list_at <= 0:
            continue
        for i in range(struct.unpack_from('<i', data, list_at)[0]):
            w = struct.unpack_from('<6I', data, list_at + 4 + 24 * i)
            n = 4 if quad else 3
            vi = [w[1] >> 8 * k & 255 for k in range(n)]
            if not quad:
                vi[2] = w[1] >> 16
            ni = [w[2] >> 8 * k & 255 for k in range(n)]
            uv = [(w[3] & 255, w[3] >> 8 & 255), (w[4] & 255, w[4] >> 8 & 255), (w[5] & 255, w[5] >> 8 & 255)]
            if quad:
                uv.append((w[5] >> 16 & 255, w[5] >> 24))
            polys.append((vi, ni, uv, w[3] >> 22))
    return verts, normals, polys


def _bake(polys, tex_rows, clut, clut_y, gain=1.0):
    """The texture as the polygons see it (each area through its own CLUT
    row), 256 x 256 BGR555 halved to TEX x TEX; gain brightens it."""
    page = [[0] * 256 for _ in range(256)]
    for _vi, _ni, uv, cy in polys:
        row = clut[(cy - clut_y) % len(clut)]
        for t in ((0, 1, 2), (1, 3, 2)) if len(uv) == 4 else ((0, 1, 2),):
            (ax, ay), (bx, by), (cx, cy2) = (uv[k] for k in t)
            d = (by - cy2) * (ax - cx) + (cx - bx) * (ay - cy2)
            x0, x1 = max(min(ax, bx, cx) - 1, 0), min(max(ax, bx, cx) + 1, 255)
            y0, y1 = max(min(ay, by, cy2) - 1, 0), min(max(ay, by, cy2) + 1, 255)
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if d:   # inside, or within a texel of an edge (the GPU's rounding)
                        px, py = x + 0.5, y + 0.5
                        l0 = ((by - cy2) * (px - cx) + (cx - bx) * (py - cy2)) / d
                        l1 = ((cy2 - ay) * (px - cx) + (ax - cx) * (py - cy2)) / d
                        if min(l0, l1, 1 - l0 - l1) < -1.5 / max(abs(d) ** 0.5, 1):
                            continue
                    page[y][x] = row[tex_rows[y][x]]
    out = []
    for y in range(0, 256, 256 // TEX):
        for x in range(0, 256, 256 // TEX):
            r = g = b = 0
            for c in (page[y][x], page[y][x + 1], page[y + 1][x], page[y + 1][x + 1]):
                r, g, b = r + (c & 31), g + (c >> 5 & 31), b + (c >> 10 & 31)
            r, g, b = (min(31, round(c / 4 * gain)) for c in (r, g, b))
            out.append(0x8000 | b << 10 | g << 5 | r)
    return out


def _rotate(p, pitch, roll, yaw, spin=0.0):
    """spin about the aircraft's own nose axis (a barrel roll), nose up by
    pitch, bank by roll, then turn by yaw to show it three-quarters on
    (y down: negative y is up)."""
    x, y, z = p
    c, s = math.cos(spin), math.sin(spin)
    x, y = x * c - y * s, x * s + y * c
    c, s = math.cos(pitch), math.sin(pitch)
    y, z = y * c - z * s, y * s + z * c
    c, s = math.cos(roll), math.sin(roll)
    x, y = x * c - y * s, x * s + y * c
    c, s = math.cos(yaw), math.sin(yaw)
    return (x * c + z * s, y, -x * s + z * c)


class Pose:
    """One animation shape: angles in degrees, lift in ICN units (negative
    is up, after sizing)."""
    def __init__(self, pitch=55, roll=-20, yaw=-35, spin=0, lift=0.0):
        self.pitch, self.roll, self.yaw, self.spin = (math.radians(a) for a in (pitch, roll, yaw, spin))
        self.lift = lift

    def apply(self, p):
        return _rotate(p, self.pitch, self.roll, self.yaw, self.spin)


# The three icons icon.sys names, as shape cycles the Browser loops, with
# the loop's length in the ICN's frame units (about 30 a second in the
# BIOS Browser, measured in PCSX2). Shape weights are tent functions
# between consecutive shapes (each frame of the ICN animation lists one
# shape's weight over time), so the model morphs linearly from pose to pose.
# What the Browser shows when: the list icon in the list and on the copy
# and delete menus; the copy icon while a copy runs (it flies from one card
# to the other, a few seconds); the delete icon while the save is deleted
# (well under a second as the Browser shrinks it away).
LIST_POSES = [Pose(), Pose(roll=-30, lift=-0.12)]                  # a slow, gentle sway
COPY_POSES = [Pose(spin=a) for a in range(0, 360, 45)]             # a barrel roll in the climb
DELETE_POSES = [Pose(pitch=55 - 18 * i, spin=50 * i, lift=0.35 * i * i / 7) for i in range(8)]   # stall, spin, fall
ICON_ANIMATIONS = ((LIST_POSES, 120), (COPY_POSES, 160), (DELETE_POSES, 30))


def _animation(shapes, frames):
    if shapes == 1:
        return struct.pack('<IIfII', 1, 1, 1.0, 0, 1) + struct.pack('<IIff', 0, 1, 0.0, 1.0)
    step = frames / shapes
    out = bytearray(struct.pack('<IIfII', 1, frames, 1.0, 0, shapes))
    for k in range(shapes):
        keys = [(i * step, 1.0 if i % shapes == k else 0.0) for i in range(shapes + 1)]
        out += struct.pack('<II', k, len(keys)) + b''.join(struct.pack('<ff', *key) for key in keys)
    return bytes(out)


def aircraft_icn(record, gain=1.0, poses=None, frames=60):
    """An ICN of the game's aircraft model (an ACE.BPB entry), one shape per
    pose (default: the list icon's). Size and placement come from the
    first pose, so every icon of a set starts from the same picture. gain
    brightens the texture (the X-49's near-black finish would vanish against
    the Browser's dark background)."""
    from . import packs, ulz
    poses = poses or [Pose()]
    if record[:4] == ulz.MAGIC:
        record = ulz.decompress(record)[0]
    if not packs.is_container(record):
        raise ValueError('not an aircraft record')

    def child(b, i):
        n = struct.unpack_from('<I', b)[0]
        offs = list(struct.unpack_from('<%dI' % n, b, 4)) + [len(b)]
        c = b[offs[i]:offs[i + 1]]
        return ulz.decompress(c)[0] if c[:4] == ulz.MAGIC else c

    models, textures = child(record, 0), child(record, 2)
    tex_rows, clut, clut_y = _tim4(child(textures, 0))
    verts, normals, polys = [], [], []
    for n in AIRCRAFT_PARTS:
        v, nm, p = _part(child(models, n))
        vb, nb = len(verts), len(normals)
        verts += v
        normals += nm
        polys += [([vb + i for i in vi], [nb + i for i in ni], uv, cy) for vi, ni, uv, cy in p]
    if not polys:
        raise ValueError('no polygons')
    texture = _bake(polys, tex_rows, clut, clut_y, gain)

    # sized and placed by the Browser's convention from the first pose:
    # standing on y = 0, centred on x and z
    base = [poses[0].apply(v) for v in verts]
    lo = [min(v[k] for v in base) for k in range(3)]
    hi = [max(v[k] for v in base) for k in range(3)]
    scale = min(HEIGHT / (hi[1] - lo[1]), WIDTH / max(hi[0] - lo[0], hi[2] - lo[2]))
    # turns pivot on the aircraft's centre, not on the floor point
    centre = [(a + b) / 2 for a, b in zip(lo, hi)]
    floor = (hi[1] - centre[1]) * scale
    shapes = []
    for pose in poses:
        shapes.append([[(c - centre[k]) * scale + (floor * -1 + pose.lift if k == 1 else 0)
                        for k, c in enumerate(pose.apply(v))] for v in verts])
    nrm = [poses[0].apply([c / 4096 for c in n]) for n in normals]

    corners = []
    for vi, ni, uv, _cy in polys:
        for t in ((0, 1, 2), (1, 3, 2)) if len(vi) == 4 else ((0, 1, 2),):
            corners += [(vi[k], nrm[ni[k]] if ni[k] < len(nrm) else (0, -1, 0), uv[k]) for k in t]
    out = bytearray(struct.pack('<IIIfI', 0x10000, len(shapes), 7, 1.0, len(corners)))
    clamp = lambda v: max(-32768, min(32767, round(v * 4096)))
    for v, n, (u, t) in corners:
        for shape in shapes:
            out += struct.pack('<4h', *(clamp(c) for c in shape[v]), 0)
        out += struct.pack('<4h', *(clamp(c) for c in n), 0)
        out += struct.pack('<2h', round((u + 0.5) * 16), round((t + 0.5) * 16))   # 4096 = the whole page
        out += bytes((128, 128, 128, 128))
    out += _animation(len(shapes), frames)
    out += struct.pack('<%dH' % (TEX * TEX), *texture)
    return bytes(out)


def _sjis_fullwidth(text):
    out = bytearray()
    for ch in text:
        if ch == ' ':
            code = 0x8140
        elif '0' <= ch <= '9':
            code = 0x824F + ord(ch) - ord('0')
        elif 'A' <= ch <= 'Z':
            code = 0x8260 + ord(ch) - ord('A')
        elif ch == '-':
            code = 0x815D
        elif ch == ':':
            code = 0x8146
        else:
            code = 0x8148   # ？
        out += bytes((code >> 8, code & 255))
    return out


CARD_ICONS = ('RESUB.ICN', 'COPY.ICN', 'DEL.ICN')   # on the card: list, copy, delete


def make_icon_sys(icon_names=CARD_ICONS, line1='ACE COMBAT 3', line2='RE-SUBLIMATION'):
    sys_ = bytearray(964)
    sys_[0:4] = b'PS2D'
    title = _sjis_fullwidth(line1) + _sjis_fullwidth(line2)
    struct.pack_into('<H', sys_, 6, len(_sjis_fullwidth(line1)))   # second line starts here
    struct.pack_into('<I', sys_, 12, 64)                            # background transparency
    for i, c in enumerate(((4, 8, 16), (40, 20, 4), (4, 10, 20), (16, 28, 40))):   # corner colours
        struct.pack_into('<4I', sys_, 16 + 16 * i, *c, 0)
    lights = ((0.0, -0.4, -1.0), (0.6, 0.2, -0.6), (-0.6, 0.4, -0.4))
    for i, d in enumerate(lights):
        struct.pack_into('<4f', sys_, 80 + 16 * i, *d, 0.0)
    for i, c in enumerate(((0.9, 0.85, 0.8), (0.9, 0.55, 0.25), (0.3, 0.5, 0.6))):
        struct.pack_into('<4f', sys_, 128 + 16 * i, *c, 0.0)
    struct.pack_into('<4f', sys_, 176, 0.35, 0.35, 0.4, 0.0)       # ambient
    sys_[192:192 + len(title)] = title
    for off, name in zip((260, 324, 388), icon_names):             # list, copy, delete icons
        sys_[off:off + len(name)] = name.encode()
    return bytes(sys_)


# Game folder files: the MiG-33's list, copy and delete icons, then the
# X-49's (card_store.c copies a set to the card's CARD_ICONS).
ICON_SETS = (
    (MIG_33, 'MiG-33', 1.0, ('RESUB.ICN', 'RESUBC.ICN', 'RESUBD.ICN')),
    (X_49, 'X-49', 1.8, ('RAVEN.ICN', 'RAVENC.ICN', 'RAVEND.ICN')),
)


def write_assets(folder, bph=None, bpb=None, log=print):
    """icon.sys and both aircraft's list, copy and delete icons into folder,
    from the game's ACE.BPH/ACE.BPB (bytes); without them, or if a model
    cannot be read, the original emblem."""
    import os
    from . import packs
    with open(os.path.join(folder, 'icon.sys'), 'wb') as f:
        f.write(make_icon_sys())
    for record, label, gain, names in ICON_SETS:
        icons = [None] * 3
        if bph and bpb:
            try:
                data = packs.bpb_entry(bph, bpb, record)
                icons = [aircraft_icn(data, gain, poses, frames) for poses, frames in ICON_ANIMATIONS]
            except (ValueError, IndexError, struct.error) as e:
                log(f'  {label} model unreadable ({e}); its icons are the emblem')
        for name, icn in zip(names, icons):
            with open(os.path.join(folder, name), 'wb') as f:
                f.write(icn or make_icn())
