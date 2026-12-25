"""Pictures of words for the hangar (planes.py): the letters of plate_data.py, shrunk to fit."""
import base64
import zlib

from .plate_data import BITS, CAPITAL, UNDER, WIDE

_ROWS = CAPITAL + UNDER
_glyphs = {}


def _glyph(c):
    """(width, the columns of its dots, each a number with a bit a row)"""
    if not _glyphs:
        data, at = zlib.decompress(base64.b64decode(BITS)), 0
        for k, w in enumerate(WIDE):
            row = (w + 7) // 8
            columns = [0] * w
            for r in range(_ROWS):
                for x in range(w):
                    if data[at + row * r + x // 8] >> (7 - x % 8) & 1:
                        columns[x] |= 1 << r
            _glyphs[chr(33 + k)] = w, columns
            at += row * _ROWS
    return _glyphs.get(c, (CAPITAL // 4, [0] * (CAPITAL // 4)))


def width(text, high, narrow=1.0):
    return sum(_glyph(c)[0] for c in text) * high / CAPITAL * narrow


def write(page, wide, x, line, text, high, narrow=1.0, most=None):
    """`text` with capitals `high` rows high on the line, from x on (a number: its left end; 'middle'),
    into page (rows of 0 to 1); no wider than `most`"""
    if most:
        narrow = min(narrow, most / width(text, high))
    step, across = CAPITAL / high, CAPITAL / high / narrow
    all_of_it = width(text, high, narrow)
    left = (wide - all_of_it) / 2 if x == 'middle' else x
    columns = [c for t in text for c in _glyph(t)[1]]
    for px in range(max(0, int(left)), min(wide, int(left + all_of_it) + 2)):
        a, b = (px - left) * across, (px + 1 - left) * across
        some = [columns[k] for k in range(max(0, int(a)), min(len(columns), max(int(a) + 1, int(b + .5))))]
        if not some:
            continue
        for py in range(int(line - high) - 1, min(len(page), int(line + UNDER / step) + 1)):
            p, q = CAPITAL - (line - py) * step, CAPITAL - (line - py - 1) * step
            p, q = max(0, int(p + .5)), min(_ROWS, int(q + .5))
            if q > p >= 0 and py >= 0:
                mask = (1 << q) - (1 << p)
                page[py][px] = min(1.0, page[py][px] + sum(bin(c & mask).count('1') for c in some) / ((q - p) * (b - a)))
