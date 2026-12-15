"""TEXPACK.BIN: the game's images, recognised by content (docs/ASSETS.md, stage 1).

Every TIM in ACE.BPB becomes one record, keyed by a 64-bit hash of its pixel
block: the same bytes the game hands LoadImage, so the runtime recognises an
image wherever the game puts it (the same VRAM spots hold different images
from mission to mission). A record can carry a replacement image, an integer
2x or 4x upscale (or a recolour at 1x), stored as PSMCT16: the GS's own
15-bit format, uploaded as is (the GS swizzles on transfer).

The pack is made from the user's own game files by the builder and never
ships with the project.

File layout (little-endian):
    0   'TPK1'
    4   u32 record count N
    8   u32 offset of the replacement data
    12  u32 0
    16  N records of 24 bytes, sorted by hash:
        u64 hash, u16 w, u16 h (VRAM halfwords), u8 depth (4, 8, 16),
        u8 scale (0: no replacement), u16 flags (0), u32 data offset
        (from the replacement data's start), u32 data size
    then the replacement data, each image 16-byte aligned.

Hash (runtime: runtime/src/texpack.c, which must match): FNV-1a style over
little-endian 64-bit words of the pixel block, zero-padded to 8 bytes:
    h = 0xcbf29ce484222325; for each word: h = (h ^ word) * 0x100000001b3
"""
import os
import struct
import zlib

from . import packs

MAGIC = b'TPK1'
REC = struct.Struct('<QHHBBHII')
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
        if flags & 8:
            size, _, _, cw, ch = struct.unpack_from('<I4H', b, at)
            pal = list(struct.unpack_from('<%dH' % (cw * ch), b, at + 12))
            at += size
        size, _, _, w, h = struct.unpack_from('<I4H', b, at)
        px = b[at + 12:at + 12 + w * h * 2]
    except struct.error:
        return None
    if not w or not h or len(px) != w * h * 2:
        return None
    return {'depth': depth, 'palette': pal, 'w': w, 'h': h, 'pixels': px}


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
    """(w, h, RGBA bytes) of an 8-bit RGB or RGBA, non-interlaced PNG."""
    b = open(path, 'rb').read()
    if b[:8] != b'\x89PNG\r\n\x1a\n':
        raise ValueError('not a PNG')
    at, idat, w = 8, b'', None
    while at < len(b):
        n, = struct.unpack_from('>I', b, at)
        k, d = b[at + 4:at + 8], b[at + 8:at + 8 + n]
        if k == b'IHDR':
            w, h, bits, ctype, _, _, inter = struct.unpack('>IIBBBBB', d)
            if bits != 8 or ctype not in (2, 6) or inter:
                raise ValueError('needs an 8-bit RGB or RGBA PNG, not interlaced')
        elif k == b'IDAT':
            idat += d
        at += 12 + n
    bpp = 4 if ctype == 6 else 3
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
        out += line if bpp == 4 else b''.join(bytes(line[i:i + 3]) + b'\xff' for i in range(0, stride, 3))
        prev = line
    return w, h, bytes(out)


def to_ct16(w, h, rgba):
    """PSMCT16 texels: 5:5:5, bit 15 set on opaque texels (the PS1's STP bit,
    which the runtime's texture alpha setup reads as 'drawn'); alpha under
    128 becomes 0000, the PS1's transparent colour."""
    out = bytearray(w * h * 2)
    for i in range(w * h):
        r, g, b, a = rgba[i * 4:i * 4 + 4]
        v = 0 if a < 128 else (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 | 0x8000
        struct.pack_into('<H', out, i * 2, v)
    return bytes(out)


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
            px = to_ct16(w, h, rgba)
            reps[k] = (scale, len(data), len(px))
            data += px + bytes(-len(px) % 16)
    keys = sorted(found)
    head = 16 + REC.size * len(keys)
    head += -head % 16
    with open(out_path, 'wb') as f:
        f.write(MAGIC + struct.pack('<III', len(keys), head, 0))
        for k in keys:
            t = found[k]
            s, off, size = reps.get(k, (0, 0, 0))
            f.write(REC.pack(k, t['w'], t['h'], t['depth'], s, 0, off, size))
        f.write(bytes(head - f.tell()))
        f.write(data)
    if log:
        log(f'texture pack: {out_path}: {len(keys)} images, {len(reps)} replaced ({len(data) / 1e6:.1f} MB)')
    return len(keys), len(reps)
