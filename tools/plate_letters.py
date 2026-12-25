#!/usr/bin/env python3
"""Draw the letters of the hangar's name plates (tools/ac3lib/plate_data.py) and
the TLS's weapon card (game/logic/tls_card.h).

    python3 tools/plate_letters.py [ANTON.ttf BARLOW_SEMI_CONDENSED_BOLD.ttf]

The hangar shows an aircraft's name as a picture out of the game's packs. The
builder makes one for each aircraft of another game (tools/ac3lib/planes.py), in
Anton, whose shapes are near to the game's own (SIL Open Font License,
docs/FONTS.md). It has no font renderer: here are the letters, 48 rows for a
capital, one bit a dot, and it shrinks them. Needs Pillow; the builder does not.
"""
import base64
import math
import os
import sys
import zlib

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ANTON = '/usr/share/fonts/truetype/google-fonts/ofl/anton/Anton-Regular.ttf'
BARLOW = os.path.join(ROOT, 'tools/fonts/BarlowSemiCondensed_700Bold.ttf')
LETTERS = ''.join(map(chr, range(33, 127)))
CAPITAL, UNDER = 48, 14                 # rows above the line, and under it


def letters(path):
    size = 10
    while ImageFont.truetype(path, size).getbbox('H', anchor='ls')[1] > -CAPITAL:
        size += 1
    font, rows, out, wide = ImageFont.truetype(path, size), CAPITAL + UNDER, b'', []
    for c in LETTERS:
        w = round(font.getlength(c))
        im = Image.new('1', (w, rows))
        ImageDraw.Draw(im).text((0, CAPITAL), c, 1, font, anchor='ls')
        wide.append(w)
        out += im.tobytes()
    text = base64.b64encode(zlib.compress(out, 9)).decode()
    with open(os.path.join(ROOT, 'tools/ac3lib/plate_data.py'), 'w') as f:
        f.write('"""Letters of Anton (Copyright 2020 The Anton Project Authors, SIL Open Font License 1.1,\n'
                'docs/FONTS.md) for name plates; made by tools/plate_letters.py."""\n'
                'CAPITAL, UNDER = %d, %d\nWIDE = %r\nBITS = (\n' % (CAPITAL, UNDER, tuple(wide)))
        f.writelines("    '%s'\n" % text[i:i + 150] for i in range(0, len(text), 150))
        f.write(')\n')


def card(path):
    """48 x 88 dots of two bits, each twice as wide as high: a lens, its beam, and the name"""
    k = 8
    im = Image.new('L', (96 * k, 88 * k))
    d = ImageDraw.Draw(im)
    x, y = 26 * k, 30 * k
    for r, c in ((19, 255), (15, 0), (12, 170), (9, 0), (6, 255)):
        d.ellipse((x - r * k, y - r * k, x + r * k, y + r * k), fill=c)
    d.polygon([(x, y - 3.2 * k), (90 * k, y - 5.5 * k), (90 * k, y + 5.5 * k), (x, y + 3.2 * k)], fill=255)
    for s in (-1, 1):
        d.polygon([(x + 21 * k, y + s * 9 * k), (90 * k, y + s * 10 * k), (90 * k, y + s * 12 * k)], fill=170)
    for a in range(100, 261, 32):
        c, s = math.cos(math.radians(a)), math.sin(math.radians(a))
        d.line([(x + 21 * k * c, y + 21 * k * s), (x + 25 * k * c, y + 25 * k * s)], fill=255, width=2 * k)
    font = ImageFont.truetype(path, 25 * k)
    d.text((48 * k, 69 * k), 'TLS', 255, font, anchor='mm')
    im = im.resize((48, 88), Image.BOX)
    dots = [min(3, (v + 42) // 85) for v in im.getdata()]
    rows = [sum(dots[48 * r + 16 * w + i] << 2 * i for i in range(16)) for r in range(88) for w in range(3)]
    with open(os.path.join(ROOT, 'game/logic/tls_card.h'), 'w') as f:
        f.write('/* The card of the TLS in the hangar, 48 x 88 dots of two bits (tools/plate_letters.py) */\n'
                '#pragma once\nstatic const unsigned k_tls_card[88][3] = {\n')
        f.writelines('    ' + ' '.join('{ 0x%08X, 0x%08X, 0x%08X },' % tuple(rows[3 * (r + q):3 * (r + q) + 3]) for q in range(min(4, 88 - r))) + '\n' for r in range(0, 88, 4))
        f.write('};\n')
    return im


if __name__ == '__main__':
    letters(sys.argv[1] if len(sys.argv) > 1 else ANTON)
    card(sys.argv[2] if len(sys.argv) > 2 else BARLOW)
