"""The AppenDisc (SLPM-80453, with the soundtrack "Direct Audio") for the joined image.

Its data track is a small player: a film of nearly nine minutes about the X-49
that is nowhere else (NIGHT.STR), the soundtrack's songs, and a Movie Player
that asks for the game's own discs and has a title and a picture for each of
their movies. The game gets the film as one more stream, and the pictures
(movie_pictures.py).

The film is an ordinary PlayStation movie, 320 x 240 at 15 pictures a second.
The game's own have another 32 bytes ahead of each part of a picture (gmv.c
reads: the part, how many there are, the pictures still to come, width and
height) and their sound on channel 0. So those are rewritten; the pictures
themselves and the sound stay as they are. It lies behind the second disc's
streams, as number 487 of ACE.SPH (movie_page.c plays it when it is there).

A translation of it is a patch for the whole disc, all sixteen tracks in one
file, and draws its lines into the pictures: so each language has a film of its
own, in LANG/<ID>.DLT like the rest of its changes.
"""
import glob
import os
import re
import struct

from .disc import Disc, SECTOR
from .movie_pictures import HIGH, WIDE

FILM = 487                      # the stream's number, the first the game does not have
MAGIC = 0x80010160


def track_files(path):
    """The disc's track files in their order: from a cue sheet, a folder, or one file."""
    if os.path.isdir(path):
        cues = sorted(glob.glob(os.path.join(path, '*.cue')))
        found = track_files(cues[0]) if cues else []
        if found:
            return found
        bins = glob.glob(os.path.join(path, '**', '*.bin'), recursive=True)
        return sorted(bins, key=lambda p: [int(n) for n in re.findall(r'\d+', os.path.basename(p))])
    if path.lower().endswith('.cue'):
        here = os.path.dirname(os.path.abspath(path))
        names = re.findall(r'^\s*FILE\s+"([^"]+)"', open(path, encoding='utf-8', errors='replace').read(), re.M)
        return [os.path.join(here, n) for n in names if os.path.exists(os.path.join(here, n))]
    return [path]


def is_appendisc(path):
    try:
        disc = Disc(path)
        return 'NIGHT.STR' in disc.files and 'SLPM_804.53' in disc.files
    except Exception:
        return False


def join(path, out):
    """All tracks as one file, which is what the patches are for; False: this is another disc."""
    files = track_files(path)
    if not files or not is_appendisc(files[0]):
        return False
    with open(out, 'wb') as o:
        for name in files:
            with open(name, 'rb') as f:
                for piece in iter(lambda: f.read(1 << 22), b''):
                    o.write(piece)
    return True


def film(path, template):
    """The film's sectors as the game has its movies; template: the 32 bytes
    ahead of a part of one of those."""
    disc = Disc(path)
    first, size = disc.extent('NIGHT.STR')
    count = size // 2048
    disc.f.seek(first * SECTOR)
    data = bytearray(disc.f.read(count * SECTOR))
    count = len(data) // SECTOR
    pictures = 0
    for k in range(count):
        at = k * SECTOR
        if not data[at + 18] & 4 and struct.unpack_from('<I', data, at + 24)[0] == MAGIC:
            pictures = max(pictures, struct.unpack_from('<I', data, at + 32)[0])
    keep = 0
    for k in range(count):
        at = k * SECTOR
        sound = data[at + 18] & 4
        if not sound and struct.unpack_from('<I', data, at + 24)[0] != MAGIC:
            continue                                # (padding at the end)
        keep = k + 1
        data[at + 17] = data[at + 21] = 0           # the channel, twice in the subheader
        if sound:
            continue
        part, parts, number, _, width, height = struct.unpack_from('<HHIIHH', data, at + 28)
        data[at + 24:at + 56] = struct.pack('<BBHHHHH', 1, part, parts, 1, pictures - number, width, height) + template[12:32]
    return bytes(data[:keep * SECTOR])


def movie_template(disc, base_lba):
    """The bytes ahead of the first part of the first movie on the joined disc."""
    for k in range(16):
        s = disc.raw(base_lba + k)
        if not s[18] & 4:
            return s[24:56]
    raise ValueError('no movie at the start of ACE.SPB')


def pictures(path):
    """Its Movie Player's fourteen pictures, 56 x 84 texels of sixteen bits each."""
    disc = Disc(path)
    data, out, at = disc.read('TLF/MOVSM.TLF'), [], 0
    while at < len(data) - 20:
        if struct.unpack_from('<II', data, at) != (0x10, 9):
            at += 4
            continue
        colours, image = at + 8, at + 8 + struct.unpack_from('<I', data, at + 8)[0]
        size, _, _, w, h = struct.unpack_from('<IHHHH', data, image)
        if (2 * w, h) == (WIDE, HIGH):
            palette = struct.unpack_from('<256H', data, colours + 12)
            texels = data[image + 12:image + 12 + WIDE * HIGH]
            out.append(struct.pack(f'<{WIDE * HIGH}H', *((palette[t] & 0x7FFF) or 1 for t in texels)))
        at = image + size
    return out
