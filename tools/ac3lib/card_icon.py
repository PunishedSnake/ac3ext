"""PS2 memory card Browser assets for the Re-Sublimation save directory.

icon.sys (title, colours, lights) and RESUB.ICN: an original emblem, a
faceted delta arrowhead over a thin ring, vertex-coloured (no texture), so
nothing of the game's art is used. Format notes: psdevwiki "ICN files" and
"icon.sys" (layout as in tools of the PS2 homebrew scene).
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


def make_icon_sys(icon_name='RESUB.ICN', line1='ACE COMBAT 3', line2='RE-SUBLIMATION'):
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
    for off in (260, 324, 388):                                     # list, copy, delete icons
        sys_[off:off + len(icon_name)] = icon_name.encode()
    return bytes(sys_)


def write_assets(folder):
    import os
    with open(os.path.join(folder, 'icon.sys'), 'wb') as f:
        f.write(make_icon_sys())
    with open(os.path.join(folder, 'RESUB.ICN'), 'wb') as f:
        f.write(make_icn())
