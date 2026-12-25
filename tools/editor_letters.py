#!/usr/bin/env python3
"""Draw the letters of the Mission Builder's editor and of the first screen
(game/logic/editor_letters.c).

    python3 tools/editor_letters.py [FONT_DIR]

Three pages of 256 x 256 texels in 16 greys, for a picture of 640 x 480: Barlow
Semi Condensed SemiBold for what is read, Oswald Medium for headlines, M PLUS
1p Medium for the Japanese letters editor_words.c needs (all SIL Open Font
License, docs/FONTS.md), the languages' names in the last two at twice the size,
and the pad's signs, drawn here. FONT_DIR as for
menu_faces.py.
"""
import io
import os
import re
import sys

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import menu_faces                                                   # noqa: E402

ROOT = menu_faces.ROOT
WORDS = os.path.join(ROOT, 'game/logic/editor_words.c')
OUT = os.path.join(ROOT, 'game/logic/editor_letters.c')
FINE = 8
LATIN = ''.join(map(chr, range(33, 127))) + 'àèéìòùÀÈÉÌÒÙ×°'
HEAD = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/:.,!?&+()\'ÀÈÉÌÒÙ'
BIG = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-.\'ÇÑÉÊÜÖÄÃÕ', '日本語'
TEXT_ROWS, TEXT_MIDDLE, HEAD_ROWS, HEAD_MIDDLE, BIG_ROWS, BIG_MIDDLE = 17, 8, 20, 10, 38, 19


def japanese():
    rows = re.findall(r'\{ "(?:[^"\\]|\\.)*", "([^"]*)", "[^"]*" \}', open(WORDS, encoding='utf-8').read())
    names = re.findall(r'"([^"]*[\u3040-\u9fff\uff00-\uffef][^"]*)"', open(WORDS, encoding='utf-8').read())
    return ''.join(sorted(c for c in set(''.join(rows + names)) if ord(c) > 0x2000))


def glyph(font, c, rows, base, width=1.0):
    box = font.getbbox(c, anchor='ls')
    left = box[0] / FINE
    im = Image.new('L', (int((box[2] - box[0]) + 2 * FINE), rows * FINE), 0)
    ImageDraw.Draw(im).text((-box[0] + FINE // 4, base * FINE), c, font=font, fill=255, anchor='ls')
    w = -(-im.width // FINE)
    canvas = Image.new('L', (w * FINE, rows * FINE), 0)
    canvas.paste(im, (0, 0))
    small = canvas.resize((w, rows), Image.BOX)
    while small.width > 1 and small.crop((small.width - 1, 0, small.width, rows)).getbbox() is None:
        small = small.crop((0, 0, small.width - 1, rows))
    return small, max(1, round(font.getlength(c) / FINE - max(0, left) * 0 + 0.2))


def sign(n):
    """the pad's buttons, 17 rows high like the text"""
    f, rows = FINE, TEXT_ROWS
    names = {5: 'L1', 6: 'R1', 7: 'L2', 8: 'R2', 11: 'L3', 12: 'R3', 14: 'START', 15: 'SELECT'}
    w = 16 if n < 5 else 18 if n in (5, 6, 7, 8) else 17 if n in (11, 12) else 32 if n == 14 else 36 if n == 15 else 17
    im = Image.new('L', (w * f, rows * f), 0)
    d = ImageDraw.Draw(im)
    cx, cy, t = 7.5 * f, 8 * f, int(1.7 * f)

    def poly(points, width):
        d.line([(int(x), int(y)) for x, y in points], fill=255, width=width, joint='curve')
    if n == 1:
        poly([(cx, cy - 6 * f), (cx + 6.2 * f, cy + 4.6 * f), (cx - 6.2 * f, cy + 4.6 * f), (cx, cy - 6 * f), (cx + 6.2 * f, cy + 4.6 * f)], t)
    elif n == 2:
        d.ellipse([cx - 6 * f, cy - 6 * f, cx + 6 * f, cy + 6 * f], outline=255, width=t)
    elif n == 3:
        d.line([cx - 5 * f, cy - 5 * f, cx + 5 * f, cy + 5 * f], fill=255, width=t + 2)
        d.line([cx - 5 * f, cy + 5 * f, cx + 5 * f, cy - 5 * f], fill=255, width=t + 2)
    elif n == 4:
        d.rectangle([cx - 5.2 * f, cy - 5.2 * f, cx + 5.2 * f, cy + 5.2 * f], outline=255, width=t)
    elif n in names:
        radius = 6.5 * f if n in (11, 12) else 3 * f
        d.rounded_rectangle([0, 1 * f, (w - 2) * f, 15 * f], radius=radius, fill=235)
        font = sign.font(int((9.6 if len(names[n]) == 2 else 8.4) * f))
        box = d.textbbox((0, 0), names[n], font=font, anchor='ls')
        d.text(((w - 2) * f / 2 - (box[0] + box[2]) / 2, 8 * f - (box[1] + box[3]) / 2), names[n], font=font, fill=0, anchor='ls')
    elif n == 16:
        for a, b in (((-2, -7), (2, 7)), ((-7, -2), (7, 2))):
            d.rounded_rectangle([cx + a[0] * f, cy + a[1] * f, cx + b[0] * f, cy + b[1] * f], radius=f, fill=230)
    else:
        d.ellipse([cx - 7 * f, cy - 7 * f, cx + 7 * f, cy + 7 * f], outline=235, width=int(1.3 * f))
        font = sign.font(10 * f)
        c = 'L' if n == 17 else 'R'
        box = d.textbbox((0, 0), c, font=font, anchor='ls')
        d.text((cx - (box[0] + box[2]) / 2, cy - (box[1] + box[3]) / 2), c, font=font, fill=235, anchor='ls')
    small = im.resize((w, rows), Image.BOX)
    return small, w + 1


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else None

    def font(package, name):                        # (read at once: the next one fetched takes this one's place)
        data = open(menu_faces.font_file(folder, package, name), 'rb').read()
        return lambda size: ImageFont.truetype(io.BytesIO(data), size)
    barlow = font('barlow-semi-condensed', 'BarlowSemiCondensed_600SemiBold.ttf')
    oswald, plus = font('oswald', 'Oswald_500Medium.ttf'), font('m-plus-1p', 'MPLUS1p_500Medium.ttf')
    sign.font = barlow
    text, head, kana = barlow(16 * FINE), oswald(int(14.5 * FINE)), plus(15 * FINE)
    pages = [Image.new('L', (256, 256), 0) for _ in range(3)]
    pen = {'page': 0, 'x': 0, 'y': 0}

    def place(im, rows):
        while True:
            if pen['x'] + im.width + 1 > 256:
                pen['x'], pen['y'] = 0, pen['y'] + rows + 1
            if pen['y'] + rows > (239 if pen['page'] == 0 else 256):        # (the first page's last corner is the palette's)
                pen.update(page=pen['page'] + 1, x=0, y=0)
                if pen['page'] > 2:
                    raise SystemExit('too many letters')
                continue
            break
        pages[pen['page']].paste(im, (pen['x'], pen['y']))
        at = pen['page'], pen['x'], pen['y']
        pen['x'] += im.width + 1
        return at
    faces = []
    big, big_kana = oswald(26 * FINE), plus(25 * FINE)
    for name, letters, rows in (('text', None, TEXT_ROWS), ('head', HEAD, HEAD_ROWS), ('big', BIG, BIG_ROWS)):
        table = []
        if name == 'text':
            for n in (1, 2, 3, 4, 5, 6, 7, 8, 11, 12, 14, 15, 16, 17, 18):
                im, step = sign(n)
                table.append((n, *place(im, rows), im.width, step))
            for c in LATIN:
                im, step = glyph(text, c, rows, 13)
                table.append((ord(c), *place(im, rows), im.width, step))
            for c in japanese():
                im, step = glyph(kana, c, rows, 13.6)
                table.append((ord(c), *place(im, rows), im.width, step))
        elif name == 'big':
            pen['x'], pen['y'] = 0, pen['y'] + HEAD_ROWS + 1
            for face, chars, base in ((big, letters[0], 30.5), (big_kana, letters[1], 28.4)):
                for c in chars:
                    im, step = glyph(face, c, rows, base)
                    table.append((ord(c), *place(im, rows), im.width, step))
        else:
            pen['x'], pen['y'] = 0, pen['y'] + TEXT_ROWS + 1
            for c in letters:
                im, step = glyph(head, c, rows, 16)
                table.append((ord(c), *place(im, rows), im.width, step + (0 if c in '.,:!' else 0)))
        faces.append((name, sorted(table)))
    out = ['/*', ' * logic/editor_letters.c - the letters of the Mission Builder\'s editor, drawn by',
           ' * tools/editor_letters.py (which says from what; docs/FONTS.md has the licence).', ' * Not to be edited by hand.', ' */',
           '#include "logic/editor_kit.h"', '']
    for name, table in faces:
        out.append('static const EditorLetter k_%s[%d] = {' % (name, len(table)))
        line = '   '
        for t in table:
            item = ' { 0x%04X, %d, %d, %d, %d, %d },' % t
            if len(line) + len(item) > 180:
                out.append(line)
                line = '   '
            line += item
        out += [line, '};']
    out.append('const EditorFace k_editor_faces[EDITOR_FACES] = {')
    out.append('    [EF_TEXT] = { %d, %d, 4, %d, k_text },' % (TEXT_ROWS, TEXT_MIDDLE, len(faces[0][1])))
    out.append('    [EF_HEAD] = { %d, %d, 4, %d, k_head },' % (HEAD_ROWS, HEAD_MIDDLE, len(faces[1][1])))
    out.append('    [EF_BIG] = { %d, %d, 8, %d, k_big },' % (BIG_ROWS, BIG_MIDDLE, len(faces[2][1])))
    out.append('};')
    out.append('const u8 k_editor_letters[3][32768] __attribute__((aligned(16))) = {')
    for im in pages:
        px = im.tobytes()
        nib = [min(15, round(15 * (v / 255) ** 0.85)) for v in px]
        data = [nib[i] | nib[i + 1] << 4 for i in range(0, 65536, 2)]
        out.append('    {')
        for r in range(256):
            row = data[128 * r:128 * r + 128]
            while row and not row[-1]:
                row.pop()
            if row:
                out.append('        [%d] = %s,' % (128 * r, ','.join(map(str, row))))
        out.append('    },')
    out += ['};', '']
    open(OUT, 'w', encoding='utf-8').write('\n'.join(out))
    print('%d + %d + %d letters, page %d row %d' % (*(len(f[1]) for f in faces), pen['page'], pen['y']))
    if os.environ.get('LETTERS_PNG'):
        w = Image.new('L', (768, 256))
        w.paste(pages[2], (512, 0))
        w.paste(pages[0], (0, 0))
        w.paste(pages[1], (256, 0))
        w.save(os.environ['LETTERS_PNG'])


if __name__ == '__main__':
    main()
