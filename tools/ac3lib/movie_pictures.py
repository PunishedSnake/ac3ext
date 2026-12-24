"""Small pictures for the Movie Player's list (game/logic/ports/o2_a/movie_page.c).

THUMBS.BIN: 'AC3T', a count, the movies' numbers (the game's own, a u32 each),
then for each 56 x 84 texels of sixteen bits: what the box beside the list
holds. They are frames of the player's own movies, or, with the AppenDisc,
the pictures its Movie Player has for the same list.

The movies are streams 0 to 13 and 486 of ACE.SPB, a frame in 4 or 5 sectors:
32 bytes ahead of each part ({u8, u8 part, u16 parts, u16, u16 frames left, u16
width, u16 height ...}), 2,016 bytes of the frame. The frame is a PlayStation
"version 3" bitstream: MPEG-1's coefficients (table B.14), the DC as a
difference (B.12, B.13), macroblocks column by column. (Version 2, the
AppenDisc's film: the DC as it is.)
"""
import math
import struct


WIDE, HIGH = 56, 84
# movie, its stream, the frame, the AppenDisc's picture for it (from 0)
MOVIES = [(1, 486, 24, 13), (2, 0, 220, 0), (4, 1, 0, 1), (6, 2, 4, 2), (8, 3, 23, 3), (9, 4, 49, 4), (10, 5, 250, None), (11, 6, 78, 5), (18, 7, 60, 6),
          (19, 8, 1, 7), (21, 9, 6, 8), (23, 10, 8, 9), (25, 11, 4, 10), (27, 12, 11, 11), (28, 13, 2, 12)]

FILM_PICTURE = (5, 487, 1950, None)     # the AppenDisc's film (appendisc.py), in a place of the table the game does not use

_AC = '''11 0 1;011 1 1;0100 0 2;0101 2 1;00101 0 3;00111 3 1;00110 4 1;000110 1 2;000111 5 1;000101 6 1;000100 7 1;0000110 0 4;0000100 2 2;0000111 8 1;0000101 9 1
00100110 0 5;00100001 0 6;00100101 1 3;00100100 3 2;00100111 10 1;00100011 11 1;00100010 12 1;00100000 13 1;0000001010 0 7;0000001100 1 4;0000001011 2 3
0000001111 4 2;0000001001 5 2;0000001110 14 1;0000001101 15 1;0000001000 16 1;000000011101 0 8;000000011000 0 9;000000010011 0 10;000000010000 0 11
000000011011 1 5;000000010100 2 4;000000011100 3 3;000000010010 4 3;000000011110 6 2;000000010101 7 2;000000010001 8 2;000000011111 17 1;000000011010 18 1
000000011001 19 1;000000010111 20 1;000000010110 21 1;0000000011010 0 12;0000000011001 0 13;0000000011000 0 14;0000000010111 0 15;0000000010110 1 6
0000000010101 1 7;0000000010100 2 5;0000000010011 3 4;0000000010010 5 3;0000000010001 9 2;0000000010000 10 2;0000000011111 22 1;0000000011110 23 1
0000000011101 24 1;0000000011100 25 1;0000000011011 26 1;0000000000010100 6 3;0000000000011010 11 2;0000000000011001 12 2;0000000000011000 13 2
0000000000010111 14 2;0000000000010110 15 2;0000000000010101 16 2;0000000000011111 27 1;0000000000011110 28 1;0000000000011101 29 1;0000000000011100 30 1
0000000000011011 31 1'''
_codes = {c: (int(r), int(v)) for c, r, v in (e.split() for line in _AC.split('\n') for e in line.split(';'))}
_codes.update({format(31 - k, '014b'): (0, 16 + k) for k in range(16)})
_codes.update({format(24 - k, '015b'): (0, 32 + k) for k in range(9)})
_codes.update({format(31 - k, '015b'): (1, 8 + k) for k in range(7)})
_codes.update({format(19 - k, '016b'): (1, 15 + k) for k in range(4)})
_DC = [['100', '00', '01', '101', '110', '1110', '11110', '111110', '1111110', '11111110'],
       ['00', '01', '10', '110', '1110', '11110', '111110', '1111110', '11111110', '111111110']]
_dc = [{c: n for n, c in enumerate(t)} for t in _DC]
_ZIGZAG = [0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
           35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63]
_QUANT = [2, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
          22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58, 26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83]
_COS = [[(math.sqrt(0.125) if u == 0 else 0.5) * math.cos((2 * x + 1) * u * math.pi / 16) for u in range(8)] for x in range(8)]


def frame(stream, width, height):
    """The rows of a frame's picture, each a list of (r, g, b)."""
    quant, version = struct.unpack_from('<HH', stream, 4)
    if version not in (2, 3):
        raise ValueError(f'movie frame: version {version}')
    words = struct.unpack_from(f'<{(len(stream) - 8) // 2}H', stream, 8)
    bits = ''.join(format(w, '016b') for w in words)
    at = 0
    last = [0, 0, 0]
    columns, rows = (width + 15) // 16, (height + 15) // 16
    y_plane = [[0.0] * (16 * columns) for _ in range(16 * rows)]
    chroma = [[[0.0] * (8 * columns) for _ in range(8 * rows)] for _ in range(2)]
    for column in range(columns):
        for row in range(rows):
            for b in range(6):
                table = _dc[1 if b < 2 else 0]
                if version == 2:                    # (the value itself)
                    v = int(bits[at:at + 10], 2)
                    at += 10
                    last[min(b, 2)] = v - ((v & 512) << 1)
                    size = 0
                else:
                    n = 2
                    while bits[at:at + n] not in table:
                        n += 1
                        if n > 10:
                            raise ValueError('movie frame: no such DC')
                    size = table[bits[at:at + n]]
                    at += n
                if size:
                    v = int(bits[at:at + size], 2)
                    at += size
                    last[min(b, 2)] += 4 * (v if v >> (size - 1) else v - (1 << size) + 1)
                coefficients = [(0, last[min(b, 2)] * _QUANT[0])]
                k = 0
                while bits[at:at + 2] != '10':
                    if bits[at:at + 6] == '000001':
                        run, level = int(bits[at + 6:at + 12], 2), int(bits[at + 12:at + 22], 2)
                        level -= (level & 512) << 1
                        at += 22
                    else:
                        n = 2
                        while bits[at:at + n] not in _codes:
                            n += 1
                            if n > 16:
                                raise ValueError('movie frame: no such coefficient')
                        run, level = _codes[bits[at:at + n]]
                        at += n
                        if bits[at] == '1':
                            level = -level
                        at += 1
                    k += run + 1
                    if k > 63:
                        raise ValueError('movie frame: a block too long')
                    coefficients.append((_ZIGZAG[k], level * _QUANT[_ZIGZAG[k]] * quant / 8))
                at += 2
                half = [[0.0] * 8 for _ in range(8)]        # [v][x]
                for place, c in coefficients:
                    v, u = place >> 3, place & 7
                    for x in range(8):
                        half[v][x] += c * _COS[x][u]
                if b < 2:
                    plane, x0, y0 = chroma[b], 8 * column, 8 * row
                else:
                    plane, x0, y0 = y_plane, 16 * column + 8 * (b & 1), 16 * row + 8 * (b >> 2)
                for y in range(8):
                    cos = _COS[y]
                    plane[y0 + y][x0:x0 + 8] = [sum(cos[v] * half[v][x] for v in range(8)) for x in range(8)]
    red, blue = chroma
    out = []
    for y in range(height):
        line = []
        for x in range(width):
            l, cr, cb = y_plane[y][x] + 128, red[y >> 1][x >> 1], blue[y >> 1][x >> 1]
            line.append((l + 1.402 * cr, l - 0.3437 * cb - 0.7143 * cr, l + 1.772 * cb))
        out.append(line)
    return out


def shrink(rows):
    """The middle of a picture, in the 4:3 the box shows, as its texels."""
    height, width = len(rows), len(rows[0])
    across = min(width, height * 4 / 3)           # (a texel of the movie is square)
    left = (width - across) / 2
    out = []
    for y in range(HIGH):
        y0, y1 = y * height // HIGH, max((y + 1) * height // HIGH, y * height // HIGH + 1)
        for x in range(WIDE):
            x0, x1 = int(left + x * across / WIDE), int(left + (x + 1) * across / WIDE)
            cells = [rows[j][i] for j in range(y0, y1) for i in range(x0, max(x1, x0 + 1))]
            v = 0
            for c in range(3):
                mean = sum(p[c] for p in cells) / len(cells)
                v |= min(31, max(0, int(mean * 31 / 255 + 0.5))) << (5 * c)
            out.append(v or 1)                    # (0 would be a hole)
    return struct.pack(f'<{WIDE * HIGH}H', *out)


def movie_frame(disc, stream, number):
    """(bitstream, width, height) of a movie's frame on the joined disc."""
    from .merge import _sph_entries               # (which has the film's reader, which has this)
    _, entries = _sph_entries(disc.read('ACE.SPH'))
    a, start = entries[stream]
    base = disc.extent('ACE.SPB')[0]
    seen, parts, size = -1, [], (0, 0)
    for k in range(a & 0x7FFFF):
        s = disc.raw(base + start + k)
        if s[18] & 4:                             # (its sound)
            continue
        part, count = s[25], struct.unpack_from('<H', s, 26)[0]
        if part == 0:
            seen += 1
            if seen > number:
                break
            parts, size = [], struct.unpack_from('<HH', s, 32)
        if seen == number:
            parts.append(s[24 + 32:24 + 2048])
            if len(parts) == count:
                return b''.join(parts), size[0], size[1]
    raise ValueError(f'movie stream {stream}: no frame {number}')


def write(disc, path, appen=None, log=print):
    """appen: the AppenDisc's pictures (appendisc.pictures), or None."""
    numbers, pictures = [], []
    for movie, stream, number, theirs in MOVIES + ([FILM_PICTURE] if appen else []):
        try:
            if appen and theirs is not None:
                picture = appen[theirs]
            else:
                picture = shrink(frame(*movie_frame(disc, stream, number)))
        except ValueError as e:
            log(f'movie {movie}: no picture ({e})')
            continue
        numbers.append(movie)
        pictures.append(picture)
    with open(path, 'wb') as f:
        f.write(struct.pack(f'<4sI{len(numbers)}I', b'AC3T', len(numbers), *numbers) + b''.join(pictures))
    log(f'{len(pictures)} pictures for the Movie Player' + (" (the AppenDisc's)" if appen else ''))
