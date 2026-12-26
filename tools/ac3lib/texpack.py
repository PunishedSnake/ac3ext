"""TEXPACK.BIN: the game's images, recognised by content (docs/ASSETS.md, stage 1).

Every TIM in ACE.BPB becomes one record, keyed by a 64-bit hash of its pixel
block: the same bytes the game hands LoadImage, so the runtime recognises an
image wherever the game puts it (the same VRAM spots hold different images
from mission to mission). A record can carry a replacement image, an integer
2x or 4x upscale (or a recolour at 1x), stored in the GS's own formats:
indexed PSMT4 (16 colours) or PSMT8 (256) with a 15-bit palette when the
image has that few colours or is quantised to them, which takes a quarter
or half of the memory of PSMCT16 (EE and GS memory are what limits a pack
on a PS2: a 2x aircraft skin is 512x512).

The pack is made from the user's own game files by the builder and never
ships with the project.

File layout (little-endian):
    0   'TPK1'
    4   u32 record count N
    8   u32 offset of the replacement data
    12  u32 0
    16  N records of 32 bytes, sorted by hash:
        u64 hash, u64 palette hash (the image's first palette: its first
        16 or 256 colours, fewer if its palette row is shorter, as they sit in
        VRAM; 0 for 16-bit images), u16 w, u16 h (VRAM halfwords),
        u8 depth (4, 8, 16), u8 scale (0: no replacement), u16 flags (low
        byte the replacement's format: 0 PSMCT16, 1 PSMT8, 2 PSMT4, 3 and 4
        below; high byte the palette hash's length in 16 colours), u32 data offset
        (from the replacement data's start), u32 data size
    then the replacement data, each image 16-byte aligned: PSMCT16 texels;
    or a palette (256 or 16 15-bit colours, in order) and the indices
    (PSMT8 a byte each; PSMT4 two a byte, the left one in the low half).

A replacement is drawn only while the polygon's palette row holds the
palette it was made with (the runtime hashes palette rows as they load), so
palette swaps of the same pixels keep the original.

Hash (runtime: runtime/src/texpack.c, which must match): FNV-1a style over
little-endian 64-bit words of the pixel block, zero-padded to 8 bytes:
    h = 0xcbf29ce484222325; for each word: h = (h ^ word) * 0x100000001b3
"""
import os
import struct
import zlib

from . import packs

MAGIC = b'TPK2'
REC = struct.Struct('<QQHHBBHII')
TIM_DEPTH = {0: 4, 1: 8, 2: 16, 8: 4, 9: 8}
M64 = (1 << 64) - 1


def pixel_hash(data):
    h = 0xcbf29ce484222325
    n = len(data)
    if n % 8:
        data = data + bytes(8 - n % 8)
    for (w,) in struct.iter_unpack('<Q', data):
        h = ((h ^ w) * 0x100000001b3) & M64
    return h


def parse_tim(b):
    """dict(depth, palette (list of u16) or None, w, h, pixels bytes) or None."""
    if len(b) < 20:
        return None
    magic, flags = struct.unpack_from('<II', b)
    if magic != 0x10 or flags not in TIM_DEPTH:
        return None
    depth, at, pal = TIM_DEPTH[flags], 8, None
    try:
        pal_row = b''
        if flags & 8:
            size, _, _, cw, ch = struct.unpack_from('<I4H', b, at)
            pal = list(struct.unpack_from('<%dH' % (cw * ch), b, at + 12))
            pal_row = b[at + 12:at + 12 + min(cw, 16 if flags & 3 == 0 else 256) * 2]
            at += size
        size, _, _, w, h = struct.unpack_from('<I4H', b, at)
        px = b[at + 12:at + 12 + w * h * 2]
    except struct.error:
        return None
    if not w or not h or len(px) != w * h * 2:
        return None
    return {'depth': depth, 'palette': pal, 'w': w, 'h': h, 'pixels': px,
            'pal_hash': pixel_hash(pal_row) if pal_row and depth < 16 else 0, 'pal_n': len(pal_row) // 32}


def texel_width(t):
    return t['w'] * {4: 4, 8: 2, 16: 1}[t['depth']]


def collect(game, log=None):
    """{hash: tim} for every distinct TIM pixel block of a game folder: its
    ACE.BPH / ACE.BPB files, or the ones inside its DISC1.BIN."""
    if os.path.exists(os.path.join(game, 'ACE.BPB')):
        bph = open(os.path.join(game, 'ACE.BPH'), 'rb').read()
        bpb = open(os.path.join(game, 'ACE.BPB'), 'rb').read()
    else:
        from .disc import Disc
        d = Disc(os.path.join(game, 'DISC1.BIN'))
        bph, bpb = d.read('ACE.BPH'), d.read('ACE.BPB')
    return collect_packs(bph, bpb, log)


def collect_packs(bph, bpb, log=None):
    found, seen = {}, [0]

    def visit(path, k, b):
        if k == 'ulz' or packs.is_container(b):
            return
        t = parse_tim(b)
        if not t:
            return
        seen[0] += 1
        t['path'] = path
        found.setdefault(pixel_hash(t['pixels']), t)

    for e in packs.bph_entries(bph):
        try:
            packs.walk(bpb[e['offset']:e['offset'] + e['size']], str(e['index']), visit)
        except Exception:
            pass
    if log:
        log(f'texture pack: {seen[0]} images, {len(found)} distinct')
    return found


def rgba_of(t):
    """The image in RGBA (its own palette; palette entry 0000 is transparent)."""
    w, h, px, d, pal = texel_width(t), t['h'], t['pixels'], t['depth'], t['palette']
    out = bytearray(w * h * 4)
    for y in range(h):
        for x in range(w):
            if d == 4:
                c = px[(y * t['w'] * 2) + x // 2] >> (4 * (x & 1)) & 15
                v = pal[c] if pal and c < len(pal) else c * 0x0842
            elif d == 8:
                c = px[y * t['w'] * 2 + x]
                v = pal[c] if pal and c < len(pal) else (c >> 3) * 0x0421
            else:
                v = struct.unpack_from('<H', px, (y * w + x) * 2)[0]
            o = (y * w + x) * 4
            out[o:o + 4] = bytes(((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31,
                                  0 if v == 0 else 255))
    return w, h, bytes(out)


def write_png(path, w, h, rgba):
    raw = b''.join(b'\0' + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))

    def chunk(k, d):
        return struct.pack('>I', len(d)) + k + d + struct.pack('>I', zlib.crc32(k + d) & 0xffffffff)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def read_png(path):
    """(w, h, RGBA bytes) of an 8-bit PNG that is not interlaced."""
    b = open(path, 'rb').read()
    if b[:8] != b'\x89PNG\r\n\x1a\n':
        raise ValueError('not a PNG')
    at, idat, w, palette, clear = 8, b'', None, b'', b''
    while at < len(b):
        n, = struct.unpack_from('>I', b, at)
        k, d = b[at + 4:at + 8], b[at + 8:at + 8 + n]
        if k == b'IHDR':
            w, h, bits, ctype, _, _, inter = struct.unpack('>IIBBBBB', d)
            if bits != 8 or ctype not in (0, 2, 3, 4, 6) or inter:
                raise ValueError('needs a PNG of 8 bits a channel, not interlaced')
        elif k == b'PLTE':
            palette = d
        elif k == b'tRNS':
            clear = d
        elif k == b'IDAT':
            idat += d
        at += 12 + n
    bpp = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    raw, stride = zlib.decompress(idat), w * bpp
    out, prev = bytearray(), bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            c = prev[i - bpp] if i >= bpp else 0
            up = prev[i]
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + up) & 255
            elif f == 3:
                line[i] = (line[i] + (a + up) // 2) & 255
            elif f == 4:
                p = a + up - c
                pa, pb, pc = abs(p - a), abs(p - up), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        if ctype == 3:
            out += b''.join(palette[3 * i:3 * i + 3] + (clear[i:i + 1] or b'\xff') for i in line)
        elif ctype in (0, 4):
            out += b''.join(bytes(line[i:i + 1]) * 3 + (bytes(line[i + 1:i + 2]) if bpp == 2 else b'\xff') for i in range(0, stride, bpp))
        else:
            out += line if bpp == 4 else b''.join(bytes(line[i:i + 3]) + b'\xff' for i in range(0, stride, 3))
        prev = line
    return w, h, bytes(out)


def stp_of(t):
    """Each texel's STP bit (bit 15 of its colour), which the PS1 reads as
    'blend' on a semi-transparent polygon: the replacement keeps them."""
    w, h, px, d, pal = texel_width(t), t['h'], t['pixels'], t['depth'], t['palette']
    out = bytearray(w * h)
    for y in range(h):
        for x in range(w):
            if d == 4:
                c = px[(y * t['w'] * 2) + x // 2] >> (4 * (x & 1)) & 15
                v = pal[c] if pal and c < len(pal) else 0
            elif d == 8:
                c = px[y * t['w'] * 2 + x]
                v = pal[c] if pal and c < len(pal) else 0
            else:
                v = struct.unpack_from('<H', px, (y * w + x) * 2)[0]
            out[y * w + x] = v >> 15
    return out


def to_ct16(w, h, rgba, stp=None, scale=1, src_w=0):
    """PSMCT16 texels: 5:5:5 with the original texel's STP bit (stp, one per
    original texel, src_w wide, scale times smaller); alpha under 128
    becomes 0000, the PS1's transparent colour (an opaque texel that would
    come out 0000 becomes 0001)."""
    out = bytearray(w * h * 2)
    for i in range(w * h):
        r, g, b, a = rgba[i * 4:i * 4 + 4]
        if a < 128:
            v = 0
        else:
            bit = stp[(i // w // scale) * src_w + (i % w) // scale] if stp is not None else 1
            v = (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 | bit << 15
            v = v or 1
        struct.pack_into('<H', out, i * 2, v)
    return bytes(out)


FMT_CT16, FMT_T8, FMT_T4, FMT_I4, FMT_I8 = 0, 1, 2, 3, 4


def _median_cut(colors, n):
    """colors: {ct16: count}; at most n representative colours (CT16) and a
    map from each colour to its index."""
    boxes = [list(colors)]
    def rgb(v):
        return (v & 31, v >> 5 & 31, v >> 10 & 31)
    while len(boxes) < n:
        best, axis, spread = -1, 0, -1
        for i, b in enumerate(boxes):
            if len(b) < 2:
                continue
            for a in range(3):
                vals = [rgb(v)[a] for v in b]
                sp = max(vals) - min(vals)
                if sp > spread:
                    best, axis, spread = i, a, sp
        if best < 0:
            break
        b = sorted(boxes.pop(best), key=lambda v: rgb(v)[axis])
        half = len(b) // 2
        boxes += [b[:half], b[half:]]
    pal, index = [], {}
    for b in boxes:
        w = sum(colors[v] for v in b)
        avg = [sum(rgb(v)[a] * colors[v] for v in b) // w for a in range(3)]
        stp = 1 if sum(colors[v] for v in b if v & 0x8000) * 2 >= w else 0
        c = avg[0] | avg[1] << 5 | avg[2] << 10 | stp << 15
        if b and all(v == 0 for v in b):
            c = 0
        for v in b:
            index[v] = len(pal)
        pal.append(c)
    return pal, index


def encode(ct16, w, h):
    """The smallest native format for w x h PSMCT16 texels: (format, bytes)."""
    texels = struct.unpack('<%dH' % (w * h), ct16)
    colors = {}
    for v in texels:
        colors[v] = colors.get(v, 0) + 1
    if len(colors) <= 16:
        pal = sorted(colors)
        index = {v: i for i, v in enumerate(pal)}
        fmt = FMT_T4
    else:
        if len(colors) <= 256:
            pal = sorted(colors)
            index = {v: i for i, v in enumerate(pal)}
        else:
            if 0 in colors:   # (the transparent colour keeps an entry of its own)
                rest = {v: c for v, c in colors.items() if v}
                pal, index = _median_cut(rest, 255)
                index[0] = len(pal)
                pal.append(0)
            else:
                pal, index = _median_cut(colors, 256)
        fmt = FMT_T8
    n = 16 if fmt == FMT_T4 else 256
    pal = pal + [0] * (n - len(pal))
    out = bytearray(struct.pack('<%dH' % n, *pal))
    if fmt == FMT_T8:
        out += bytes(index[v] for v in texels)
    else:
        idx = [index[v] for v in texels]
        out += bytes(idx[i] | (idx[i + 1] << 4 if i + 1 < len(idx) else 0) for i in range(0, len(idx), 2))
    return fmt, bytes(out)


def original_indices(t, ct16, w, h, scale):
    """If every texel of the replacement has the colour of the original
    texel it covers (through the image's own palette), the original indices
    at the new size: (FMT_I4 or FMT_I8, bytes); else None."""
    if t['depth'] == 16 or not t['palette']:
        return None
    px, pal, sw = t['pixels'], t['palette'], t['w'] * 2
    texels = struct.unpack('<%dH' % (w * h), ct16)
    out = []
    for y in range(h):
        for x in range(w):
            ox, oy = x // scale, y // scale
            if t['depth'] == 4:
                c = px[oy * sw + ox // 2] >> (4 * (ox & 1)) & 15
            else:
                c = px[oy * sw + ox]
            if texels[y * w + x] != (pal[c] if c < len(pal) else 0):
                return None
            out.append(c)
    if t['depth'] == 8:
        return FMT_I8, bytes(out)
    return FMT_I4, bytes(out[i] | (out[i + 1] << 4 if i + 1 < len(out) else 0) for i in range(0, len(out), 2))


def dump(found, folder, log=None):
    """Each distinct image as <hash>.png, for making replacements."""
    os.makedirs(folder, exist_ok=True)
    for k, t in sorted(found.items()):
        w, h, rgba = rgba_of(t)
        write_png(os.path.join(folder, '%016x.png' % k), w, h, rgba)
    if log:
        log(f'texture pack: wrote {len(found)} images to {folder}')


def build(found, out_path, replace_dir=None, log=None):
    """Writes TEXPACK.BIN; replacements are <hash>.png in replace_dir at 1x, 2x or 4x."""
    reps, data = {}, bytearray()
    if replace_dir and os.path.isdir(replace_dir):
        for name in sorted(os.listdir(replace_dir)):
            stem, ext = os.path.splitext(name)
            try:
                k = int(stem, 16)
            except ValueError:
                continue
            if ext.lower() != '.png' or k not in found:
                if ext.lower() == '.png' and log:
                    log(f'texture pack: {name}: no image with that hash, skipped')
                continue
            t = found[k]
            try:
                w, h, rgba = read_png(os.path.join(replace_dir, name))
            except (ValueError, zlib.error) as e:
                if log:
                    log(f'texture pack: {name}: {e}, skipped')
                continue
            tw = texel_width(t)
            scale = w // tw
            if scale not in (1, 2, 4) or w != tw * scale or h != t['h'] * scale:
                if log:
                    log(f'texture pack: {name}: {w}x{h} is not 1, 2 or 4 times {tw}x{t["h"]}, skipped')
                continue
            ct = to_ct16(w, h, rgba, stp_of(t), scale, tw)
            idx = original_indices(t, ct, w, h, scale)
            if idx is not None:
                fmt, px = idx
            else:
                fmt, px = encode(ct, w, h)
            reps[k] = (scale, len(data), len(px), fmt)
            data += px + bytes(-len(px) % 16)
    keys = sorted(found)
    head = 16 + REC.size * len(keys)
    head += -head % 16
    with open(out_path, 'wb') as f:
        f.write(MAGIC + struct.pack('<III', len(keys), head, 0))
        for k in keys:
            t = found[k]
            s, off, size, fmt = reps.get(k, (0, 0, 0, 0))
            f.write(REC.pack(k, t['pal_hash'], t['w'], t['h'], t['depth'], s, fmt | t['pal_n'] << 8, off, size))
        f.write(bytes(head - f.tell()))
        f.write(data)
    if log:
        log(f'texture pack: {out_path}: {len(keys)} images, {len(reps)} replaced ({len(data) / 1e6:.1f} MB)')
    return len(keys), len(reps)
