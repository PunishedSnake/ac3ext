#!/usr/bin/env python3
"""Draw the letters of the hangar's name plates (tools/ac3lib/plate_data.py) and
the TLS's weapon card (game/logic/tls_card.h), what stands on JAILBREAK's key
(game/logic/jailbreak_art.h), and on that of two players (game/logic/duo_art.h).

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
JAIL_W, JAIL_H = 24, 60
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


def fitted(text, path, w, h):                   # its ink over all of w x h
    font = ImageFont.truetype(path, 400)
    x0, y0, x1, y1 = font.getbbox(text)
    im = Image.new('L', (x1 - x0, y1 - y0))
    ImageDraw.Draw(im).text((-x0, -y0), text, 255, font)
    return im.resize((w, h), Image.BOX)


def greys(f, im, name, w):                      # rows of four bits a dot, two more dots at the end
    dots = [(v * 15 + 127) // 255 for v in im.getdata()]
    for y in range(im.height):
        row = dots[w * y:w * (y + 1)] + [0, 0]
        f.write('    { ' + ','.join('0x%02X' % (row[2 * x] | row[2 * x + 1] << 4) for x in range(w // 2 + 1)) + ' },\n')
    f.write('};\n')


def duo(anton, barlow):
    """the same for 2P, its name in one line as N and S have it; and what its page asks, 80 x 20"""
    k = 16
    box = Image.new('L', (24 * k, 47 * k // 2))
    ImageDraw.Draw(box).rounded_rectangle((k, 0, 23 * k - 1, 47 * k // 2 - 1), 3 * k, fill=255)
    im = Image.new('L', (JAIL_W, JAIL_H))
    im.paste(box.resize((24, 47), Image.BOX), (0, 0))
    im.paste(0, (3, 5), fitted('2P', anton, 18, 37))
    im.paste(fitted('DUO', barlow, 16, 9), (4, 50))
    ask = Image.new('L', (80, 20))
    ask.paste(fitted('Choose a mode.', anton, 78, 20), (0, 0))
    with open(os.path.join(ROOT, 'game/logic/duo_art.h'), 'w') as f:
        f.write('/* 2P in a box, and its name, as jailbreak_art.h has J; what the page behind it asks (tools/plate_letters.py) */\n'
                '#pragma once\nenum { DUO_ASK_W = 80, DUO_ASK_H = 20 };\nstatic const unsigned char k_duo[60][24 / 2 + 1] = {\n')
        greys(f, im, 'k_duo', 24)
        f.write('static const unsigned char k_duo_ask[DUO_ASK_H][DUO_ASK_W / 2 + 1] = {\n')
        greys(f, ask, 'k_duo_ask', 80)
    return im, ask


def jailbreak(anton, barlow):
    """what is on the slots page's key J, as the game has N and S: 24 x 60 dots of sixteen greys, each twice as
    wide as high; a round box with a fat letter left out of it, the name below in two lines"""
    k = 16
    box = Image.new('L', (24 * k, 37 * k // 2))
    ImageDraw.Draw(box).rounded_rectangle((k, 0, 23 * k - 1, 37 * k // 2 - 1), 3 * k, fill=255)
    im = Image.new('L', (JAIL_W, JAIL_H))
    im.paste(box.resize((24, 37), Image.BOX), (0, 0))
    im.paste(0, (3, 4), fitted('J', anton, 18, 29))
    im.paste(fitted('JAIL', barlow, 18, 9), (3, 39))
    im.paste(fitted('BREAK', barlow, 21, 9), (2, 49))
    with open(os.path.join(ROOT, 'game/logic/jailbreak_art.h'), 'w') as f:
        f.write('/* J in a box, and its name: %d x %d dots of four bits, 0 nothing (tools/plate_letters.py) */\n'
                '#pragma once\nenum { JAIL_W = %d, JAIL_H = %d };\nstatic const unsigned char k_jail[JAIL_H][JAIL_W / 2 + 1] = {\n' % (JAIL_W, JAIL_H, JAIL_W, JAIL_H))
        greys(f, im, 'k_jail', JAIL_W)
    return im


if __name__ == '__main__':
    letters(sys.argv[1] if len(sys.argv) > 1 else ANTON)
    card(sys.argv[2] if len(sys.argv) > 2 else BARLOW)
    jailbreak(sys.argv[1] if len(sys.argv) > 1 else ANTON, sys.argv[2] if len(sys.argv) > 2 else BARLOW)
    duo(sys.argv[1] if len(sys.argv) > 1 else ANTON, sys.argv[2] if len(sys.argv) > 2 else BARLOW)
