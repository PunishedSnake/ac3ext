#!/usr/bin/env python3
"""Draw the letters of the port's menu pages (game/logic/menu_faces.c).

    python3 tools/menu_faces.py [FONT_DIR]

The boxes with sentences in the game's menus are pictures, and each
translation drew its own. The port's pages need words those pictures do not
have, so there is a typeface like each of theirs, from fonts under the SIL Open
Font License (docs/FONTS.md):

    SAY_LWT     Open Sans ExtraBold              Load Word Team, English and Italian
    SAY_NEMO    Barlow Semi Condensed SemiBold   Project NEMO
    SAY_JP      M PLUS 1p Medium                 the Japanese original
    RING        Oswald Bold                      the words in the menus' circles
    HEAD        Open Sans ExtraBold              the hangar: numbers beside MODEL-ID, the wingmen's cards
    LABEL       Oswald Bold                      KEY CONFIG's words, for art without them
    CLASS       Barlow Semi Condensed SemiBold   MODEL DISPLAY's words for what nobody flies

The menus are 320 texels wide and 480 lines high, so a letter is drawn half as
wide as it is. A letter begins where its stems fall on whole texels best, and
takes a whole number of them.

FONT_DIR has the .ttf files. Without it they come from npm (@expo-google-fonts)
into tools/fonts/ (not kept in the repository). Needs Pillow.
"""
import glob
import os
import re
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
WORDS = os.path.join(ROOT, 'game/logic/menu_words.c')
OUT = os.path.join(ROOT, 'game/logic/menu_faces.c')
FINE = 16                       # samples a line
WIDE = 256                      # texels in a row of the page
LATIN = ''.join(map(chr, range(33, 127))) + 'àèéìòùÀÈÉÌÒÙ'
CAPITALS = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/:_.'
# name, package, file, capitals' height in lines (or None: the em), rows, the line their middle is on, width, space, letters
CLASSES = 'BOOSTER TRANSPORT BOMBER HELICOPTER TILTROTOR TANKER AIRLINER SPACEPLANE'.split()
FACES = [
    ('SAY_LWT', 'open-sans', 'OpenSans_800ExtraBold.ttf', 13.0, 20, 8.5, 0.95, 3, LATIN),
    ('SAY_NEMO', 'barlow-semi-condensed', 'BarlowSemiCondensed_600SemiBold.ttf', 17.0, 23, 9.0, 1.0, 3, LATIN),
    ('SAY_JP', 'm-plus-1p', 'MPLUS1p_500Medium.ttf', None, 20, 10.0, 1.0, 4, None),
    ('RING', 'oswald', 'Oswald_700Bold.ttf', 12.6, 13, 6.5, 1.2, 2, 'BDEFGHILMNORSTU'),
    ('HEAD', 'open-sans', 'OpenSans_800ExtraBold.ttf', 9.3, 10, 5.0, 1.4, 2, CAPITALS),
    ('LABEL', 'oswald', 'Oswald_700Bold.ttf', 14.6, 17, 8.5, 1.04, 2, CAPITALS),
    ('CLASS', 'barlow-semi-condensed', 'BarlowSemiCondensed_600SemiBold.ttf', 11.6, 15, 6.0, 1.3, 2, None),
]
DARKER = 0.8                    # the game's letters have few greys, and those dark
EM = 19.6                       # lines, of a Japanese letter


def font_file(folder, package, name):
    here = folder or os.path.join(HERE, 'fonts')
    found = glob.glob(os.path.join(here, '**', name), recursive=True)
    if not found and not folder:
        os.makedirs(here, exist_ok=True)
        subprocess.run(['npm', 'install', '--silent', '--no-save', '--prefix', here, '@expo-google-fonts/' + package], check=True)
        found = glob.glob(os.path.join(here, '**', name), recursive=True)
    if not found:
        raise SystemExit(f'{name} not found')
    return found[0]


def japanese():
    """the letters menu_words.c needs, and those a composed line needs"""
    rows = re.findall(r'\{ "[^"]*", "[^"]*", "([^"]*)", "[^"]*" \}', open(WORDS, encoding='utf-8').read())
    return ''.join(sorted(set(''.join(rows) + '：0123456789XIP:.') - {' '}))


def classes():
    """the letters of the words of CLASSES, in English and Italian"""
    rows = re.findall(r'\{ "([^"]*)", "([^"]*)", "[^"]*", "([^"]*)" \}', open(WORDS, encoding='utf-8').read())
    words = [r for r in rows if r[0] in CLASSES]
    assert len(words) == len(CLASSES)
    return ''.join(sorted(set(''.join(a + b for _, a, b in words)) - {' '}))


def draw(font, letter, size, face):
    """a letter's rows, each a list of 0..15, and how far the next one is"""
    _, _, _, capitals, rows, middle, width, _, _ = face
    scale = FINE * 2 / width
    advance = font.getlength(letter) / scale
    box = font.getbbox(letter, anchor='ls')
    if capitals:
        base = middle + capitals / 2
    else:                       # (an em's middle is 0.38 of it above the base line)
        base = middle + EM * 0.38
    left = box[0] / scale
    cells = int((box[2] - box[0]) / scale + 1.999) + 1
    best = None
    for shift in range(0, 8 if capitals else 1):
        at = 0.125 * shift
        im = Image.new('L', (int(cells * scale) + 1, rows * FINE), 0)
        ImageDraw.Draw(im).text(((at - left) * scale, base * FINE), letter, font=font, fill=255, anchor='ls')
        im = im.resize((cells, rows), Image.BOX)
        px = list(im.tobytes())
        sharp = sum(v * v for v in px)
        if best is None or sharp > best[0] * 1.02:
            best = (sharp, px, at)
    px = best[1]
    grid = [[round(15 * (px[y * cells + x] / 255) ** DARKER) for x in range(cells)] for y in range(rows)]
    while cells > 1 and not any(row[cells - 1] for row in grid):
        cells -= 1
        grid = [row[:cells] for row in grid]
    solid = cells               # (a faint last column may lie under the next letter's first)
    while capitals and solid > 1 and max(row[solid - 1] for row in grid) < 7:
        solid -= 1
    return grid, max(solid, round(best[2] + advance - 0.15))


def sheet(folder, face):
    name, package, file, capitals, rows, middle, width, space, letters = face
    path = font_file(folder, package, file)
    if capitals:
        box = ImageFont.truetype(path, 1000).getbbox('H', anchor='ls')
        size = capitals * FINE * 1000 / -box[1]
    else:
        size = EM * FINE
    font = ImageFont.truetype(path, size)
    letters = letters or (classes() if name == 'CLASS' else japanese())
    x, line, table, lines = 0, 0, [], [[[0] * WIDE for _ in range(rows)]]
    for letter in sorted(letters):
        grid, advance = draw(font, letter, size, face)
        wide = len(grid[0])
        if x + wide + 1 > WIDE:
            x, line = 0, line + 1
            lines.append([[0] * WIDE for _ in range(rows)])
        for y in range(rows):
            lines[line][y][x:x + wide] = grid[y]
        table.append((ord(letter), x, line, wide, advance))
        x += wide + 1
    return name, rows, middle, space, table, [row for part in lines for row in part]


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else None
    faces = [sheet(folder, face) for face in FACES]
    with open(OUT, 'w', encoding='utf-8') as f:
        f.write('''/*
 * logic/menu_faces.c - letters for the port's menu pages, drawn by
 * tools/menu_faces.py (which says from what; docs/FONTS.md has the licence).
 * Not to be edited by hand.
 */
#include "logic/menu_faces.h"

''')
        for name, rows, middle, space, table, lines in faces:
            if name == 'SAY_JP':        # (menu_kit.c puts each in a place 12 wide)
                assert max(t[3] for t in table) <= 12 and rows == 20
            low = name.lower()
            f.write(f'static const FaceLetter k_{low}_letters[{len(table)}] = {{\n')
            for k in range(0, len(table), 8):
                f.write('    ' + ' '.join('{ 0x%04X, %d, %d, %d, %d },' % t for t in table[k:k + 8]) + '\n')
            f.write('};\n')
            f.write(f'static const u8 k_{low}_rows[{len(lines)}][128] = {{\n')
            for row in lines:       # (a string: two texels a byte, the left one low, as the texture memory has them)
                data = [row[x] | row[x + 1] << 4 for x in range(0, WIDE, 2)]
                while data and not data[-1]:
                    data.pop()
                f.write('    { ' + (','.join(map(str, data)) or '0') + ' },\n')
            f.write('};\n')
        f.write('const MenuFace k_faces[FACES] = {\n')
        for name, rows, middle, space, table, lines in faces:
            low = name.lower()
            f.write(f'    [FACE_{name}] = {{ {rows}, {int(middle)}, {space}, {len(lines)}, {len(table)}, k_{low}_letters, k_{low}_rows }},\n')
        f.write('};\n')
    for name, rows, middle, space, table, lines in faces:
        print(f'{name}: {len(table)} letters, {len(lines)} rows of {rows}')


if __name__ == '__main__':
    main()
