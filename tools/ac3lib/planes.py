"""PLANES.BIN: the aircraft of the player's own Ace Combat 2 as ones he can fly
(docs/AIRCRAFT_IMPORT.md, "Flying them"; logic/planes.c reads it).

A flying model of Ace Combat 3 for the player is five parts in twelve pieces: the
nozzles' glow; the hull; what moves with the stick (as it is, rolled right and
left, pulled and pushed); the air brakes (shut, open); the rudders (as they are,
right, left). Ace Combat 2 has the hull and up to ten parts with a hinge each.
Those of its aircraft it only shows are one piece: here tail and canards are
taken out of it where the model allows, and the light's normals are made.

file: 'AC3P', u32 version (1), planes, size; for each a record of 640 bytes:
    0   char model[16], name[24], long[32]
    72  u8 like (1..36, whose sounds and roles it has), family, version, tls (its charges), stall-free 0
    77  u8 guns, weapons, default gun, default weapon, 4 guns, 4 weapons (the hangar's lists, 80111A54h)
    96  the hangar's measures, 24 bytes; 120 flight performance, 140 bytes
    260 the player's definition, 168 bytes; 428 wingtips, 16 bytes
    444 u32 at, size: the hangar's pictures (TIMs), model; the flight's pictures, models
"""
import math
import os
import struct

from . import ac2, plate, unitset

RECORD, VERSION, UNIT = 640, 1, .0508           # (metres a unit of the models)
FA, ATTACKER, ADVANCED, FIGHTER, STRATO = 0, 1, 2, 3, 4

# Ratings of Ace Combat 2's official guide book: power, defence, mobility,
# stability, climb, against aircraft, against ground; missiles; km/h
# (https://acecombat.wiki.gg/wiki/Ace_Combat_2/Aircraft).
_BOOK = {
    'A-4': (30, 20, 20, 90, 20, 40, 60, 80, 1600), 'F-4': (50, 30, 30, 70, 40, 40, 40, 64, 2000), 'KF-C7': (50, 30, 20, 80, 40, 40, 40, 64, 2000),
    'A-6': (40, 40, 30, 70, 30, 40, 80, 80, 1800), 'F-16': (70, 30, 40, 60, 50, 60, 60, 64, 2200), 'X-29': (70, 30, 40, 60, 50, 60, 60, 64, 1400),
    'A-10': (20, 70, 50, 100, 20, 40, 90, 80, 1200), 'MiG-29': (70, 40, 50, 60, 80, 60, 60, 64, 2200), 'F-14': (80, 60, 50, 70, 80, 60, 60, 72, 2200),
    'F-117A': (60, 60, 40, 50, 60, 60, 80, 80, 1900), 'R-M01': (70, 40, 50, 40, 70, 60, 60, 64, 2200), 'EF-2000': (80, 40, 60, 30, 80, 70, 60, 64, 2200),
    'F/A-18E': (80, 50, 60, 60, 80, 60, 90, 72, 2300), 'Su-35': (90, 60, 80, 70, 90, 80, 80, 80, 2400), 'YF-23A': (90, 60, 60, 90, 80, 80, 80, 64, 2300),
    'YF-22': (80, 50, 70, 100, 90, 80, 80, 88, 2200), 'MiG-21': (40, 30, 30, 50, 40, 40, 40, 64, 1800), 'SF-35': (60, 40, 40, 70, 50, 40, 60, 64, 2000),
    'Su-25': (30, 80, 60, 80, 20, 60, 90, 80, 1400), 'TND-F3': (70, 40, 50, 100, 70, 60, 80, 72, 2100), 'MiG-31': (90, 90, 30, 70, 100, 90, 60, 72, 2500),
    'SF-39': (80, 30, 90, 50, 80, 80, 70, 64, 2200), 'F-15S': (90, 60, 80, 70, 100, 80, 80, 80, 2500), 'XFA-27': (100, 100, 100, 70, 100, 100, 100, 88, 2600),
    # Never the player's in that game. Of the first four Ace Combat 5 has ratings, put into the
    # book's scale by the nineteen aircraft both games have (docs/AIRCRAFT_IMPORT.md); the FALKEN
    # takes three hits where others take two. The other five are ours, after their nearest kin.
    'ADF-01': (90, 90, 100, 80, 100, 100, 90, 88, 2600), 'MIRAGE': (80, 30, 40, 60, 80, 60, 50, 60, 2200), 'F-2A': (60, 50, 50, 70, 60, 60, 80, 72, 2100),
    'F-15E': (70, 60, 50, 80, 80, 60, 90, 76, 2500), 'VIGGEN': (70, 40, 40, 70, 60, 50, 70, 64, 2100), 'AV-8B': (40, 40, 40, 60, 30, 40, 70, 72, 1600),
    'YAK-141': (60, 40, 50, 50, 70, 60, 60, 64, 1900), 'A-7E': (30, 40, 30, 80, 20, 40, 80, 80, 1700), 'SR-71': (100, 60, 20, 50, 100, 30, 30, 64, 3500),
}

# AC3's own performance records (800B3AC8h) by its ratings, which are the hangar's chart
_PITCH = (2, 36, 28, 12, 220), (4.5, 44, 36, 12, 300), (7, 48, 44, 16, 340), (11, 52, 48, 16, 360), (15, 68, 52, 20, 400)                       # mobility: up, down, yaw, roll
_STEADY = (2, 388, 120), (3.5, 524, 140), (7, 684, 180), (10, 768, 245), (14, 850, 300)                                                      # stability: response, damping
_PUSH = (1, 800, 1750), (2, 900, 1848), (5, 1200, 2400), (8, 1650, 2580), (10, 2000, 2660), (12, 2200, 2700), (15, 2500, 2780)               # power: thrust, its limit
_REACH = (6.5, 768), (8, 788), (11, 808), (12, 828), (13.5, 848)                                                                            # attack
_SPEED = ((1540, 131072, 212992, 225280, 217088), (2324, 188416, 323584, 339968, 327680), (2856, 282624, 360448, 417792, 397312),            # km/h: five speeds
          (3304, 335872, 385024, 483328, 409600), (3920, 360448, 491520, 573440, 458752))
_HURT = (3, 3, 29), (6, 2, 24), (10, 2, 19), (13, 1, 17), (15, 1, 16)                                                                      # armour: what a bullet, a missile takes of 100


def _along(table, x):
    if x <= table[0][0]:
        return table[0][1:]
    for a, b in zip(table, table[1:]):
        if x <= b[0]:
            return tuple(p + (q - p) * (x - a[0]) / (b[0] - a[0]) for p, q in zip(a[1:], b[1:]))
    return table[-1][1:]


def _scale(low, middle, high):
    """the book's 20 to 100 into AC3's 1 to 15: through the mean of the eight aircraft both games
    have (F-16, F-15S, F-22, F/A-18, MiG-29, EF-2000, Su-35, F-117) and each scale's ends"""
    return lambda x: max(1, min(15, round(_along(((20, low), middle, (100, high)), x)[0])))


_POWER, _ATTACK, _STABILITY = _scale(1, (78, 7), 12), _scale(2, (71, 6.8), 15), _scale(2, (62, 7), 15)
_MOBILITY, _ARMOUR = _scale(2, (58, 7), 14), _scale(2, (47, 7), 15)

# model, name, of the book; (hangar aircraft, or ac2._MISSIONS' name); role; length, span, height in cm, kg;
# engines: afterburner, thrust vectoring; guns, weapons (first: the usual one); mark
_V, _H, _C = 0, 1, 2                            # the hangar's cards: Vulcan, heavy machine gun, cannon
_AIR, _GROUND, _BOTH, _BEST = (1, 2), (1, 3), (1, 2, 3), (1, 2, 4)
_OURS, _ZOE = 'SCARFACE', 'Z.O.E.'
_PLANES = [
    [('A-4E', 'Skyhawk', 'A-4', 0, ATTACKER, 1222, 838, 457, 11136, 0, 0, (_H,), _GROUND, _OURS)],
    [('F-4E', 'Phantom II', 'F-4', 1, FIGHTER, 1920, 1171, 502, 28030, 1, 0, (_V,), _AIR, _OURS)],
    [('KF-C7', 'Kfir', 'KF-C7', 2, FA, 1565, 822, 455, 16500, 1, 0, (_H,), _BOTH, _OURS)],
    [('A-6E', 'Intruder', 'A-6', 3, ATTACKER, 1669, 1615, 493, 27400, 0, 0, (_V,), _GROUND, _OURS)],
    [('F-16C', 'Fighting Falcon', 'F-16', 4, FIGHTER, 1506, 996, 488, 19187, 1, 0, (_V,), _AIR, _OURS)],
    [('X-29A', 'Grumman', 'X-29', 5, FIGHTER, 1466, 829, 436, 8070, 1, 0, (_V,), _AIR, _OURS),
     ('X-29A', 'Splinter', 'X-29', 'X-29A SPLINTER', FIGHTER, 1466, 829, 436, 8070, 1, 0, (_V,), _AIR, _OURS)],
    [('A-10A', 'Thunderbolt II', 'A-10', 6, ATTACKER, 1626, 1753, 447, 22700, 0, 0, (_C, _H), _GROUND, _OURS)],
    [('MiG-29A', 'Fulcrum', 'MiG-29', 7, FIGHTER, 1732, 1136, 473, 18000, 1, 0, (_C,), _AIR, _OURS)],
    [('F-14D', 'Tomcat', 'F-14', 8, FIGHTER, 1913, 1954, 488, 33725, 1, 0, (_V,), _AIR, _OURS),
     ('F-14', 'Z.O.E.', 'F-14', 'F-14 Z.O.E.', FIGHTER, 1913, 1954, 488, 33725, 1, 0, (_V,), _AIR, _ZOE)],
    [('F-117A', 'Nighthawk', 'F-117A', 9, ATTACKER, 2009, 1321, 378, 23814, 0, 0, (_V,), _GROUND, _OURS)],
    [('R-M01', 'Rafale M', 'R-M01', 10, FA, 1527, 1080, 534, 24500, 1, 0, (_H,), _BOTH, _OURS)],
    [('EF-2000', 'Typhoon', 'EF-2000', 11, FIGHTER, 1596, 1095, 528, 23500, 1, 0, (_H,), _AIR, _OURS)],
    [('F/A-18E', 'Super Hornet', 'F/A-18E', 12, FA, 1831, 1362, 488, 29937, 1, 0, (_V,), _BOTH, _OURS),
     ('F/A-18E', 'Z.O.E.', 'F/A-18E', 'F/A-18 Z.O.E.', FA, 1831, 1362, 488, 29937, 1, 0, (_V,), _BOTH, _ZOE)],
    [('Su-35', 'Super Flanker', 'Su-35', 13, FIGHTER, 2218, 1470, 632, 34000, 1, 0, (_C,), _BEST, _OURS)],
    [('YF-23A', 'Black Widow II', 'YF-23A', 14, FIGHTER, 2060, 1330, 430, 29029, 1, 0, (_V,), _BEST, _OURS)],
    [('F-22', 'Raptor', 'YF-22', 15, FIGHTER, 1892, 1356, 508, 38000, 1, 1, (_V,), _BEST, _OURS),
     ('YF-22', 'Z.O.E.', 'YF-22', 'YF-22 Z.O.E.', FIGHTER, 1966, 1311, 539, 26308, 1, 1, (_V,), _BEST, _ZOE)],
    [('MiG-21bis', 'Fishbed', 'MiG-21', 16, FIGHTER, 1450, 715, 413, 10400, 1, 0, (_C,), _AIR, _OURS)],
    [('SF-35', 'Draken', 'SF-35', 17, FA, 1535, 940, 389, 12270, 1, 0, (_C,), _BOTH, _OURS)],
    [('SF-37', 'Viggen', 'VIGGEN', 'SF-37 VIGGEN', FA, 1640, 1060, 590, 20000, 1, 0, (_C,), _BOTH, _OURS)],
    [('SF-39', 'Gripen', 'SF-39', 21, FA, 1410, 840, 450, 14000, 1, 0, (_H,), _BOTH, _OURS)],
    [('Su-25', 'Frogfoot', 'Su-25', 18, ATTACKER, 1553, 1436, 480, 19300, 0, 0, (_C,), _GROUND, _OURS)],
    [('TND-F3', 'Tornado', 'TND-F3', 19, FIGHTER, 1868, 1391, 595, 27986, 1, 0, (_H,), _BOTH, _OURS)],
    [('MiG-31', 'Foxhound', 'MiG-31', 20, STRATO, 2269, 1346, 615, 46200, 1, 0, (_C,), _BEST, _OURS)],
    [('F-15S/MTD', 'Eagle', 'F-15S', 22, FIGHTER, 1943, 1305, 563, 30845, 1, 1, (_V,), _BEST, _OURS),
     ('F-15S/MTD', 'Z.O.E.', 'F-15S', 'F-15S Z.O.E.', FIGHTER, 1943, 1305, 563, 30845, 1, 1, (_V,), _BEST, _ZOE)],
    [('F-15E', 'Strike Eagle', 'F-15E', 'F-15E STRIKE EAGLE', FA, 1943, 1305, 563, 36740, 1, 0, (_V,), _BOTH, _OURS)],
    [('M-2000C', 'Mirage 2000', 'MIRAGE', 'MIRAGE 2000', FIGHTER, 1436, 913, 520, 17000, 1, 0, (_H,), _AIR, _OURS)],
    [('F-2A', 'Viper Zero', 'F-2A', 'F-2A', FA, 1552, 1113, 496, 22100, 1, 0, (_V,), _BOTH, _OURS)],
    [('A-7E', 'Corsair II', 'A-7E', 'A-7E CORSAIR II', ATTACKER, 1406, 1180, 490, 19050, 0, 0, (_V,), _GROUND, _OURS)],
    [('AV-8B', 'Harrier II', 'AV-8B', 'AV-8B HARRIER II', ATTACKER, 1412, 925, 355, 14100, 0, 0, (_H,), _GROUND, _OURS)],
    [('Yak-141', 'Freestyle', 'YAK-141', 'YAK-141 FREESTYLE', FIGHTER, 1836, 1010, 500, 19500, 1, 1, (_C,), _AIR, _OURS)],
    [('SR-71A', 'Blackbird', 'SR-71', 'SR-71A BLACKBIRD', STRATO, 3274, 1694, 564, 78018, 1, 0, (_V,), (1,), _OURS)],
    [('XFA-27', 'Scarface One', 'XFA-27', 23, ADVANCED, 0, 0, 0, 26000, 1, 1, (_V, _C), _BEST, _OURS)],
    [('ADF-01', 'FALKEN', 'ADF-01', 'ADF-01 FALKEN', ADVANCED, 2400, 1592, 564, 23300, 1, 1, (_C, 3), (5, 1, 2, 4), _ZOE)],
]
TLS_CHARGES = 14                                # (the FALKEN's in Ace Combat 5 and Zero)

# Of those that game only shows: nozzle x, y, z, half width, half height; and what moves:
# (kind, |x| from, to, z from, to, hinge z)
_SHOWN = {
    'F-14 Z.O.E.': ((30, 6, -126, 8, 8), [('tail', 40, 98, -140, -52, -96)]),
    'F/A-18 Z.O.E.': ((10, 2, -102, 5, 5), [('tail', 20, 70, -124, -46, -82)]),
    'YF-22 Z.O.E.': ((13, -1, -84, 9, 5), [('tail', 38, 82, -110, -32, -66)]),
    'F-15S Z.O.E.': ((16, 5, -88, 8, 7), [('canard', 30, 72, 62, 124, 92)]),
    'ADF-01 FALKEN': ((44, -2, -128, 8, 6), [('canard', 28, 80, 60, 106, 88)]),
    'MIRAGE 2000': ((0, -12, -144, 9, 9), []),
    'SF-37 VIGGEN': ((0, 0, -86, 11, 11), []),
    'X-29A SPLINTER': ((0, -4, -104, 5, 5), [('canard', 18, 42, 36, 78, 60)]),
    'AV-8B HARRIER II': ((0, 0, -100, 5, 5), []),
    'YAK-141 FREESTYLE': ((0, 8, -60, 10, 10), [('tail', 30, 62, -114, -62, -86)]),
    'F-2A': ((0, 0, -88, 8, 8), [('tail', 22, 62, -94, -44, -68)]),
    'A-7E CORSAIR II': ((0, -14, -112, 8, 8), [('tail', 12, 58, -124, -66, -92)]),
    'F-15E STRIKE EAGLE': ((14, 1, -76, 8, 8), [('tail', 34, 90, -98, -32, -64)]),
    'SR-71A BLACKBIRD': ((82, 2, -156, 16, 16), [('fin', 66, 82, -178, -68, -116)]),
}


# ---- models: points; faces (points, normals, texture words) ----

class Piece:
    def __init__(self, points, normals, faces):
        self.points, self.normals, self.faces = points, normals, faces

    def moved(self, by):
        return Piece([tuple(p[k] + by[k] for k in range(3)) for p in self.points], self.normals, self.faces)


def _lit(data, at):
    """a lit model or part of the hangar: 4 bytes, points, normals, polygons, their two offsets"""
    tris, quads, kind, magic, npoints, nnormals, _, normals, polys = struct.unpack_from('<6B3H', data, at)
    if magic != 0x59 or kind != 0x40:
        raise ValueError('no lit model at %X' % at)
    points = [struct.unpack_from('<3h', data, at + 12 + 8 * i) for i in range(npoints)]
    lights = [struct.unpack_from('<3h', data, at + normals + 8 * i) for i in range(nnormals)]
    faces, p = [], at + polys
    for i in range(tris + quads):
        n = 3 if i < tris else 4
        faces.append((tuple(data[p:p + n]), tuple(data[p + 4:p + 4 + n]), struct.unpack_from('<%dI' % n, data, p + 8)))
        p += 8 + 4 * n
    return Piece(points, lights, faces)


def _shown(data, at):
    """a model of the missions, with normals of its own"""
    tris, quads, kind, magic, npoints, _, polys = struct.unpack_from('<6BH', data, at)
    if magic != 0x59 or kind not in (0x20, 0x30):
        raise ValueError('no model at %X' % at)
    points, faces, p = [struct.unpack_from('<3h', data, at + 8 + 8 * i) for i in range(npoints)], [], at + polys
    for i in range(tris + quads):
        n = 3 if i < tris else 4
        q = p + 4 + 4 * (n if kind == 0x30 else 1)
        faces.append((tuple(data[p:p + n]), None, struct.unpack_from('<%dI' % n, data, q)))
        p = q + 4 * n
    return _with_normals(Piece(points, [], faces))


def _facing(points, face):
    a, b, c = (points[i] for i in face[:3])
    u, v = [b[k] - a[k] for k in range(3)], [c[k] - a[k] for k in range(3)]
    n = u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]
    size = math.sqrt(sum(k * k for k in n))
    return tuple(-k / size for k in n) if size else (0, -1, 0), size      # (outwards)


def _fits_window(model, long=345, wide=158):
    """a model for the hangar's window, smaller if it would not fit"""
    w = struct.unpack_from('<7I', model)
    n, = struct.unpack_from('<I', model, w[3])
    points = []
    for k in range(n):
        g = struct.unpack_from('<9h', model, w[3] + 4 + 20 * (k // 3))
        points.append((g[2 * (k % 3)], g[2 * (k % 3) + 1], g[6 + k % 3]))
    share = min(long / max(abs(p[2]) for p in points), wide / max(abs(p[0]) for p in points))
    if share >= 1:
        return model
    out, points = bytearray(model), [tuple(c * share for c in p) for p in points]
    struct.pack_into('<I', out, 0, round((w[0] >> 16) * share) << 16)
    for at, scale in zip(w[1:4], (.25, .5, 1)):
        stream = ac2._stream(points, scale)
        out[at:at + len(stream)] = stream
    return bytes(out)


def _with_normals(piece):
    """smooth where faces meet at less than 50 degrees; at most 256 different ones"""
    flat = [_facing(piece.points, f[0]) for f in piece.faces]
    where, around = {}, {}
    for i, p in enumerate(piece.points):
        where[i] = p
    for (face, _, _), (n, size) in zip(piece.faces, flat):
        for i in face:
            around.setdefault(where[i], []).append((n, size))
    for fine in (24, 16, 11, 8, 5, 3):
        known, normals, faces = {}, [], []
        for (face, _, uv), (n, _) in zip(piece.faces, flat):
            of = []
            for i in face:
                s = [0, 0, 0]
                for m, size in around[where[i]]:
                    if sum(a * b for a, b in zip(n, m)) > .64:
                        s = [a + b * size for a, b in zip(s, m)]
                size = math.sqrt(sum(a * a for a in s)) or 1
                key = tuple(round(a / size * fine) for a in s)
                if key not in known:
                    size = math.sqrt(sum(a * a for a in key)) or 1
                    known[key] = len(normals)
                    normals.append(tuple(round(4096 * a / size) for a in key))
                of.append(known[key])
            faces.append((face, tuple(of), uv))
        if len(normals) <= 256:
            break
    return Piece(piece.points, normals, faces)


def _cut(piece, x0, x1, z0, z1, side):
    """(what lies in the box on one side, the rest)"""
    def there(i):
        x, _, z = piece.points[i]
        return x0 <= x * side <= x1 and z0 <= z <= z1
    parts = []
    for inside in (True, False):
        faces = [f for f in piece.faces if all(there(i) for i in f[0]) == inside]
        points = sorted({i for f in faces for i in f[0]})
        lights = sorted({i for f in faces for i in f[1]})
        p, q = {i: k for k, i in enumerate(points)}, {i: k for k, i in enumerate(lights)}
        parts.append(Piece([piece.points[i] for i in points], [piece.normals[i] for i in lights],
                           [(tuple(p[i] for i in f[0]), tuple(q[i] for i in f[1]), f[2]) for f in faces]))
    return parts


def _about(points, hinge, angle, axis):
    """turned about a hinge along x (angle: what is behind it goes up) or along y (goes right)"""
    c, s, out = math.cos(math.radians(angle)), math.sin(math.radians(angle)), []
    for x, y, z in points:
        x, y, z = x - hinge[0], y - hinge[1], z - hinge[2]
        if axis == 'x':
            y, z = y * c + z * s, z * c - y * s
        else:
            x, z = x * c - z * s, z * c + x * s
        out.append((x + hinge[0], y + hinge[1], z + hinge[2]))
    return out


class Part:
    """pieces that are drawn together, in their poses"""
    def __init__(self, poses):
        self.points, self.normals, self.faces = [[] for _ in range(poses)], [], []

    def add(self, piece, hinge=None, axis='x', angles=()):
        a, b = len(self.points[0]), len(self.normals)
        for k, to in enumerate(self.points):
            to += _about(piece.points, hinge, angles[k], axis) if hinge and angles[k] else piece.points
        self.normals += piece.normals
        self.faces += [(tuple(i + a for i in f[0]), tuple(i + b for i in f[1]), f[2]) for f in piece.faces]


def _model(points, normals=None, faces=None):
    if normals is not None and not faces:       # (nothing there: the game has such a part as one face without size)
        points, normals, faces = [(0, 0, 0)] * 3, [(0, -4096, 0)], [((0, 0, 0), (0, 0, 0), (0, 0, 0))]
    if len(points) > 165 or normals and len(normals) > 256:
        raise ValueError('a part of %d points and %d normals' % (len(points), len(normals or [])))
    body, head = b'', [round(max(abs(c) for p in points for c in p)) << 16]
    for scale in (.25, .5, 1):
        head.append(28 + len(body))
        body += ac2._stream(points, scale)
    if normals is None:
        return struct.pack('<4I', *head) + b'\xFF' * 12 + body
    head.append(28 + len(body))
    body += b''.join(struct.pack('<4h', *n, 0) for n in normals)
    for n in (3, 4):
        some = [f for f in faces if len(f[0]) == n]
        head.append(28 + len(body))
        body += struct.pack('<I', len(some))
        for p, q, uv in some:
            last = uv[2] & 0xFFFF | (uv[3] & 0xFFFF) << 16 if n == 4 else uv[2] & 0xFFFF
            body += struct.pack('<I4B4B3I', 0, *(p + (0,) * (4 - n)), *(q + (0,) * (4 - n)), uv[0], uv[1], last)
    return struct.pack('<7I', *head) + body


def _pack_models(parts):
    """the twelve models of the player's pack: glow, hull, five of the stick, two of the brakes, three of the rudders"""
    hull, stick, brakes, rudders = parts
    glow = struct.pack('<7I', 0, *(28 + 24 * k for k in range(3)), 0, 100, 104) + b''.join(struct.pack('<I10h', 3, *[0] * 10) for _ in range(3)) + bytes(8)
    models = [glow, _model(hull.points[0], hull.normals, hull.faces)]
    for part in (stick, brakes, rudders):
        first = _model(part.points[0], part.normals, part.faces)
        models.append(first)
        for pose in part.points[1:]:
            models.append(_model(pose if part.faces else [(0, 0, 0)] * 3))
    at, out = 4 + 4 * len(models), b''
    head = struct.pack('<I', len(models))
    for m in models:
        head += struct.pack('<I', at + len(out))
        out += m
    return head + out


_ROLL, _PULL, _CANARD, _RUDDER, _BRAKE = 14, 12, 10, 15, 42


def _hangar(data):
    """the four parts of one of its 24"""
    h, u = struct.unpack_from('<82h', data, 0), struct.unpack_from('<82H', data, 0)
    parts = Part(1), Part(5), Part(2), Part(3)
    hull, stick, brakes, rudders = parts
    hull.add(_lit(data, u[21]))
    there = {k: _lit(data, u[k]) for k in range(22, 33) if u[k]}
    tail = 28 in there
    for k, piece in there.items():
        hinge = tuple(-c for c in h[36 + 3 * (k - 23):39 + 3 * (k - 23)]) if k > 22 else (0, 0, 0)
        piece = piece.moved(hinge)
        right = 1 if sum(p[0] for p in piece.points) > 0 else -1
        if k in (24, 25, 28, 29):
            canard = hinge[2] > 20
            pull = -_CANARD if canard else 0 if k < 28 and tail else _PULL
            roll = right * (_ROLL if k < 28 or not 24 in there else _ROLL / 2)
            stick.add(piece, hinge, 'x', (0, roll, -roll, pull, -pull))
        elif k in (26, 27):
            rudders.add(piece, hinge, 'y', (0, _RUDDER, -_RUDDER))
        elif k in (23, 32):
            size = [max(p[c] for p in piece.points) - min(p[c] for p in piece.points) for c in (0, 1)]
            if size[0] < size[1]:               # (a plate on the fuselage's side)
                brakes.add(piece, hinge, 'y', (0, right * _BRAKE))
            else:
                brakes.add(piece, hinge, 'x', (0, _BRAKE if k == 23 else -_BRAKE))
        else:                                   # nozzles; the wings of F-14, Tornado and XFA-27, spread
            brakes.add(piece)
    return parts, (h[8], h[9], h[10], h[11], h[12])


def _one_piece(piece, name):
    parts, (nozzle, moving) = (Part(1), Part(5), Part(2), Part(3)), _SHOWN[name]
    for kind, x0, x1, z0, z1, z in moving:
        for side in (-1, 1):
            some, piece = _cut(piece, x0, x1, z0, z1, side)
            if not some.faces:
                raise ValueError('%s has no %s there' % (name, kind))
            root = min(some.points, key=lambda p: abs(p[0]))
            hinge = root[0], root[1], z
            if kind == 'fin':
                parts[3].add(some, hinge, 'y', (0, _RUDDER, -_RUDDER))
            else:
                roll, pull = side * _ROLL / 2, _PULL if kind == 'tail' else -_CANARD
                parts[1].add(some, hinge, 'x', (0, roll, -roll, pull, -pull))
    parts[0].add(piece)
    return parts, nozzle


# ---- pictures ----

def _tim(clut, picture):
    (cx, cy, colours), (x, y, w, h, texels) = clut, picture
    rows = len(colours) // 16
    return struct.pack('<2I', 0x10, 8) + struct.pack('<I4H', 12 + 2 * len(colours), cx, cy, 16, rows) + struct.pack('<%dH' % len(colours), *colours) \
        + struct.pack('<I4H', 12 + len(texels), x, y, w, h) + texels


def _directory(items):
    at, head, body = 4 + 4 * len(items), struct.pack('<I', len(items)), b''
    for i in items:
        head += struct.pack('<I', at + len(body))
        body += i + bytes(-len(i) % 4)
    return head + body


def _four_bits(page, of=lambda v: round(15 * v)):
    return b''.join(bytes(of(r[x]) | of(r[x + 1]) << 4 for x in range(0, len(r), 2)) for r in page)


def _grey(k):
    return k | k << 5 | k << 10


_ON_CARD = [0x20] + [((62 * k // 30) >> 1) | ((62 * k // 30) >> 1) << 5 | (58 * k // 30 >> 1) << 10 for k in range(2, 30, 2)] + [0x77FF, 0x0020]
_ON_CARD = (_ON_CARD[:15] + [0x77FF])[:16]      # black to the card's own cream
_ON_BLACK = [0] + [0x8000 | _grey(1 + 22 * k // 15) for k in range(1, 16)]
_LOGO = [0] + [0x8000 | _grey(2 * k + 1) for k in range(1, 16)]


def _silhouette(models):
    """the outline from above, 40 x 40 dots of 16 greys, nose up"""
    points = [p for m in models for p in m.points[0]]
    x1, z0, z1 = max(abs(p[0]) for p in points), min(p[2] for p in points), max(p[2] for p in points)
    n = 160
    scale = min(148 / (z1 - z0), 74 / x1)
    top = (n - (z1 - z0) * scale) / 2
    mask, line = [0] * n, [0] * n               # rows of bits

    def at(p):
        return n / 2 + p[0] * scale, top + (z1 - p[2]) * scale

    def run(rows, y, a, b):
        a, b = max(0, int(a + .5)), min(n, int(b + .5))
        if 0 <= y < n and b > a:
            rows[y] |= (1 << b) - (1 << a)
    for m in models:
        for face, _, _ in m.faces:
            q = [at(m.points[0][i]) for i in face]
            up, _ = _facing(m.points[0], face)
            for t in [(q[0], q[1], q[2])] + ([(q[1], q[3], q[2])] if len(q) == 4 else []):
                for y in range(max(0, int(min(p[1] for p in t))), min(n, int(max(p[1] for p in t)) + 1)):
                    x = [a[0] + (b[0] - a[0]) * (y + .5 - a[1]) / (b[1] - a[1]) for a, b in zip(t, t[1:] + t[:1]) if (a[1] <= y + .5) != (b[1] <= y + .5)]
                    if len(x) == 2:
                        run(mask, y, min(x), max(x))
            if abs(up[1]) < .5 and max(m.points[0][i][1] for i in face) - min(m.points[0][i][1] for i in face) > .1 * x1:      # a fin on edge
                a, b = min(q, key=lambda p: p[1]), max(q, key=lambda p: p[1])
                for y in range(int(a[1]), int(b[1]) + 1):
                    x = a[0] + (b[0] - a[0]) * (y + .5 - a[1]) / max(1, b[1] - a[1])
                    run(line, y, x - 1.5, x + 1.5)
    inner = mask
    for _ in range(5):                          # its edge, five of the fine dots wide
        inner = [(inner[y - 1] if y else 0) & (inner[y + 1] if y < n - 1 else 0) & inner[y] & inner[y] << 1 & inner[y] >> 1 for y in range(n)]
    edge = [(m & ~i) | f & m for m, i, f in zip(mask, inner, line)]
    page = [[sum(bin(edge[4 * y + k] >> 4 * x & 15).count('1') for k in range(4)) / 16 for x in range(40)] for y in range(40)]
    return _four_bits(page)


def _words(plane, km):
    model, name, _, _, _, length, span, high, weight = plane[:9]
    mark = plane[-1]

    def page(w, h):
        return [[0.0] * w for _ in range(h)]
    card = page(92, 44)
    plate.write(card, 92, 'middle', 24, model, 20, .8, 88)
    plate.write(card, 92, 'middle', 39, name, 12.5, .8, 86)
    line = page(156, 24)
    plate.write(line, 156, 1, 20, '%s %s' % (model, name), 19, .8, 153)
    a, b = page(140, 12), page(140, 12)
    plate.write(a, 140, 1, 9, 'length:%.2fm  span:%.2fm  height:%.2fm' % (length / 100, span / 100, high / 100), 7.5, .8, 138)
    plate.write(b, 140, 1, 9, 'weights:%dkg  max speed:%dkm/h' % (weight, km), 7.5, .8, 138)
    logo = page(76, 36)
    plate.write(logo, 76, 'middle', 23, mark, 13, .9, 72)
    for y in (6, 7, 28, 29):
        logo[y][2:74] = [1.0] * 72
    return [_tim((416, 52, _ON_CARD), (832, 468, 23, 44, _four_bits(card, lambda v: round(15 * (1 - v))))),
            _tim((432, 55, _ON_BLACK), (832, 256, 39, 24, _four_bits(line))),
            _tim((432, 55, _ON_BLACK), (855, 280, 35, 12, _four_bits(a))),
            _tim((432, 55, _ON_BLACK), (855, 292, 35, 12, _four_bits(b))),
            _tim((400, 2, _LOGO), (877, 448, 19, 36, _four_bits(logo)))]


def _half(texels):
    """256 x 256 to 128 x 128: of four the one that is there most often, else the first"""
    out = bytearray(8192)
    for y in range(128):
        for x in range(128):
            some = [texels[128 * (2 * y + j) + x] >> 4 * i & 15 for j in (0, 1) for i in (0, 1)]
            best = max(some, key=some.count)
            out[64 * y + x // 2] |= best << 4 * (x & 1)
    return bytes(out)


# ---- the records ----

def _performance(book, own, km):
    """AC3's 140 bytes: those of its aircraft it is like, with its own numbers; and the chart's five"""
    power, defence, mobility, stability, _, air, ground, missiles, _ = book
    chart = _POWER(power), _ATTACK((air + ground) / 2), _STABILITY(stability), _MOBILITY(mobility), _ARMOUR(defence)
    f = bytearray(own)
    struct.pack_into('<4i', f, 0, *(round(v / 4) * 4 for v in _along(_PITCH, chart[3])))
    response, damping = _along(_STEADY, chart[2])
    struct.pack_into('<i', f, 16, round(response))
    struct.pack_into('<i', f, 0x70, round(damping))
    push, limit = _along(_PUSH, chart[0])
    struct.pack_into('<3i', f, 0x48, round(push), round(limit), round(limit * .242))
    low, high, top, cruise = _along(_SPEED, km) if km >= _SPEED[0][0] else (v * km / _SPEED[0][0] for v in _SPEED[0][1:])
    stall = 53248 if km >= 2000 else 49152 if km >= 1540 else 45056
    struct.pack_into('<5i', f, 0x30, round(low), round(high), stall, round(top), round(cruise))
    struct.pack_into('<2i', f, 116, round(_along(_REACH, chart[1])[0]), missiles)
    racks = 2 if chart[4] <= 5 else 4 if chart[4] <= 9 else 6
    struct.pack_into('<2h', f, 124, racks, racks)
    bullet, missile = next(h[1:] for h in _HURT if chart[4] <= h[0])
    struct.pack_into('<2h', f, 136, bullet, missile)
    return bytes(f), chart


def _definition(parts, nozzle, burner, vector):
    """the player's 168 bytes: camera, flames, gun and launchers"""
    points = [p for m in parts for p in m.points[0]]
    half, nose, tail = max(abs(p[0]) for p in points), max(p[2] for p in points), -min(p[2] for p in points)
    # Ace Combat 3's stand as far from the eye behind them, tail to eye, as they are wide, within bounds
    back = min(175, (tail + min(max(1.94 * half, 184), 296)) / 4)
    x, y, z, w, h = nozzle
    engines = 1 if not x else 2
    d = [792, 168, 0, -round(back / 5), -round(back), 0, (engines if burner else 0) | (0x100 if vector else 0), 0, 24768, 16, 12368, 192]
    turn = 10 if vector else 0
    for s in (-1, 1):
        d += [s * x, y - h, z, s * turn, s * x + w, y, z, -s * turn, s * x, y + h, z, s * turn, s * x - w, y, z, -s * turn]
    long = 105 + 5 * min(w, 14)
    for s in (-1, 1):
        d += [s * x, y, z + 6, 0, s * x, y, z - long, 0]
    d += [0, 256, 0, 10, 0, 70, 0, 45, 0, 120, 0, 110]                  # drops of rain, as most of its aircraft have them
    d += [0, 0, round(nose * .7 * 64), 0]
    for s in (-1, 1):
        d += [round(s * half * .35 * 64), 1024, -1024, 0]
    # wingtips: the outermost point behind the middle
    tip = max(points, key=lambda p: (abs(p[0]) > .93 * half, -p[2]))
    ends = [round(-abs(tip[0]) * 128), round(tip[1] * 128), round(tip[2] * 128), 0]        # (512 to a unit of the world)
    return struct.pack('<84h', *(max(-32768, min(32767, v)) for v in d)), struct.pack('<8h', *(max(-32768, min(32767, v)) for v in ends + [-ends[0]] + ends[1:]))


def planes(path, exe, log=None):
    """[(the record's fields as bytes, its four blobs)]; exe: the game's program, ACE3.BIN"""
    a, out, kept = ac2.Archive(path), [], {}
    base, = struct.unpack_from('<I', exe, 0x18)

    def of_exe(address, size):
        return exe[address - base + 0x800:][:size]
    models = of_exe(0x800234F8, 38)
    # player_def (mission_init.c): the performance record of each of its models
    records = {1: 3, 2: 4, 3: 7, 4: 8, 5: 9, 6: 10, 7: 11, 8: 19, 9: 12, 10: 1, 11: 2, 16: 13, 17: 18}
    shown = {m[2]: m for m in ac2._MISSIONS}
    for f, versions in enumerate(_PLANES):
        for v, plane in enumerate(versions):
            model, name, book, where, role, length, span, high, weight, burner, vector, guns, weapons, _ = plane
            try:
                if isinstance(where, int):
                    data = a.file(ac2.HANGAR + where)
                    parts, nozzle = _hangar(data)
                    vram, like = ac2._vram(data), ac2._HANGAR[where][2]
                    texels = b''.join(bytes(vram[2048 * (256 + y) + 2 * 704:][:128]) for y in range(256))
                    palettes = bytes(vram[2048 * 490:][:128])
                    detail = data, struct.unpack_from('<3H', data, 156)[2]
                    side, clut = 256, {0x7A80 + k: k for k in range(4)}
                    preview = ac2.model(*detail)
                    squares, small, colours = None, texels, palettes
                    kinds = clut
                else:
                    number, unit, _, _, like = shown[where]
                    if number not in kept:
                        data = a.file(number)
                        kept[number] = data, ac2._vram(data)
                    data, vram = kept[number]
                    units, = struct.unpack_from('<I', data, 12)
                    at = units + struct.unpack_from('<3I', data, units + 4 + 12 * unit)[2]
                    preview = ac2.model(data, at)
                    (moved,), squares, texels, palettes = unitset._pack([preview], True, vram)
                    side, small, colours, preview = 128 if squares == 1 else 256, texels, palettes, moved
                    piece = _shown(data, at)
                    words = [struct.unpack_from('<3I', moved, uv) for _, _, uv in unitset._lists(moved, True)]
                    piece.faces = [(p, n, (w[0], w[1], w[2] & 0xFFFF) + ((w[2] >> 16,) if len(p) == 4 else ())) for (p, n, _), w in zip(piece.faces, words)]
                    parts, nozzle = _one_piece(piece, where)
                    kinds = {k: k for k in range(8)}
                like = like or 16
                if side == 128:                 # (into a page of 256 dots a row)
                    texels = b''.join(texels[64 * y:64 * y + 64] + bytes(64) for y in range(128)) + bytes(16384)
                else:
                    small = _half(texels)

                def words_of(uv):               # texture words in flight: page 27, palettes from (336, 312) on
                    return (uv[0] & 0xFFFF | (0x4E15 + 0x40 * kinds[uv[0] >> 16]) << 16, uv[1] & 0xFFFF | 0x3B0000) + tuple(uv[2:])
                for part in parts:
                    part.faces = [(p, n, words_of(uv)) for p, n, uv in part.faces]
                flight = _pack_models(parts)
                page = bytearray(_fits_window(preview))       # texture words in the hangar: page 28, half the size, palettes from (1008, 248) on
                for _, corners, uv in unitset._lists(page, True):
                    w = struct.unpack_from('<3I', page, uv)
                    if side == 256:
                        w = [t & 0xFFFF0000 | (t & 0xFFFF) >> 1 & 0x7F7F for t in w]
                        if corners == 4:
                            w[2] = w[2] & 0xFFFF | (w[2] >> 17 & 0x7F7F) << 16
                    struct.pack_into('<3I', page, uv, w[0] & 0xFFFF | (0x3E3F + 0x40 * kinds[w[0] >> 16]) << 16, w[1] & 0xFFFF | 0x3C0000, w[2])
                shades = []                     # (all in the same grey light there, whatever sky they were drawn for)
                for _, corners, uv in unitset._lists(page, True):
                    shades += [(x, (77 * page[x] + 151 * page[x + 1] + 28 * page[x + 2]) / 256) for x in range(uv - 4 * corners, uv, 4)]
                mean = sum(light for _, light in shades) / len(shades)
                for x, light in shades:
                    page[x:x + 3] = bytes([min(186, round(light * ac2.DAYLIGHT / mean))]) * 3
                if len(page) > 0x4000 or len(flight) > 27000:
                    raise ValueError('too large: %d, %d bytes' % (len(page), len(flight)))
            except (ValueError, struct.error, KeyError) as e:
                if log:
                    log('  %s %s cannot be flown: %s' % (model, name, e))
                continue
            km = _BOOK[book][8]
            if not length:                      # (an invention: as its model is)
                p = [q for m in parts for q in m.points[0]]
                length, span, high = (round(100 * UNIT * (max(q[k] for q in p) - min(q[k] for q in p))) for k in (2, 0, 1))
                plane = plane[:5] + (length, span, high) + plane[8:]
            flying, chart = _performance(_BOOK[book], of_exe(struct.unpack('<I', of_exe(0x800B3AC8 + 4 * records[models[like]], 4))[0], 140), km)
            definition, tips = _definition(parts, nozzle, burner, vector)
            armour = 0 if chart[4] <= 5 else 1 if chart[4] <= 9 else 2
            measures = struct.pack('<6B3hih6B', 1, *chart, length, span, high, weight, km, armour, role, 0, 0, 0, 0)
            tls = TLS_CHARGES if 5 in weapons else 0
            choice = struct.pack('<12B', len(guns), len(weapons), guns[0], weapons[0], *(guns + (0,) * 4)[:4], *(weapons + (0,) * 4)[:4])
            colours = list(struct.unpack('<%dH' % (len(palettes) // 2), palettes)) + [0] * (128 - len(palettes) // 2)
            pictures = _directory([_tim((336, 312, colours), (704, 256, 64, 256, bytes(texels))),
                                   _tim((432, 509, [0] + [0x8000 | _grey(1 + k * 22 // 15) for k in range(1, 16)]), (438, 464, 10, 40, _silhouette(parts)))])
            hangar = _directory([_tim((1008, 248, colours), (768, 256, 32, 128, bytes(small)))] + _words(plane, km))
            caps = '%s %s' % (model.upper(), name.upper())
            record = struct.pack('<16s24s32s5B12s', model.upper().encode()[:15], name.upper().encode()[:23], caps.encode()[:31], like, f, v, tls, 0, choice)
            record = record.ljust(96, b'\0') + measures + flying + definition + tips
            out.append((record, (hangar, bytes(page), pictures, flight)))
    return out


def build(path, exe, to, log=print):
    some = planes(path, exe, log)
    if len(some) > 160 - 37:  # roster.h, the next ID belongs to an ace
        raise ValueError('PLANES.BIN exceeds aircraft IDs 37..159')
    at, records, body = 16 + RECORD * len(some), b'', b''
    for record, blobs in some:
        for b in blobs:
            body += bytes(-len(body) % 64)
            record += struct.pack('<2I', at + len(body), len(b))
            body += b
        records += record.ljust(RECORD, b'\0')
    with open(to + '.new', 'wb') as f:
        f.write(struct.pack('<4s3I', b'AC3P', VERSION, len(some), at + len(body)) + records + body)
    os.replace(to + '.new', to)
    log('Ace Combat 2: %d aircraft to fly, PLANES.BIN (%.1f MB)' % (len(some), (at + len(body)) / 1e6))
    return len(some)
