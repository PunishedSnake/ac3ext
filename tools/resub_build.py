#!/usr/bin/env python3
"""Build the Re-Sublimation game folder from your own Ace Combat 3 files.

    python3 tools/resub_build.py DISC1 DISC2 -o OUTDIR
        [--patches DIR_OR_FILE ...]   translation patches (.xdelta), any layout
        [--appendisc DISC]            the AppenDisc of "Direct Audio" (cue sheet, folder of its tracks, or one .bin)
        [--ac2 DISC]                  the American Ace Combat 2 (.cue or .bin): its aircraft to fly and to fight
        [--music OST]                 the 2024 remastered soundtrack (folder or zip; FLAC, MP3, WAV ...)
        [--elf build/native/ac3native.elf]
        [--name KEY=NAME ...]         menu name for a patch set (KEY as printed)
        [--image OUT_BASE]            also a bootable disc image: OUT_BASE.iso
        [--textures DIR]              replacement textures: <hash>.png, 1, 2 or 4 times the original

DISC1/DISC2: your Japanese discs (.bin or .cue, single-track MODE2/2352), in
either order. v1.1 is what the game code is; a v1.0 pair is converted when a
matching conversion patch is among the patches (the Load Word Team package
ships them).

What it does:
  1. joins the two discs into one image (DISC1.BIN, no disc swap) and writes
     the Japanese executable (ACE3.BIN): the base game, language 0;
  2. finds the translation patches: every .xdelta under --patches is tried
     on both discs (each window's checksum is checked, so a patch only applies to the
     disc it was made for); patches for disc 1 and disc 2 that belong
     together (same name apart from the disc number) form one language,
     named by what the patch says (its target file name, or the description
     Delta Patcher stores: LWT's Italian patch keeps the English one's file
     names); a patch whose output is Japanese v1.1 itself (the packages'
     v1.0 / Asian-edition conversions) is not a language;
  3. for each language: patches both discs, joins them like the base, and
     stores the result as LANG/<ID>.DLT, a sector delta against DISC1.BIN
     (only the sectors the translation changed, a few MB), plus the
     translated executable LANG/<ID>.EXE, and lists it in LANG/LANGS.TXT;
     the game then offers a language menu at boot;
     with --appendisc: its film about the X-49 joins the game's movies
     (options, EXTRA, Movie Player), in each language a patch for that disc
     is found for, and its pictures go beside that player's list
     (tools/ac3lib/appendisc.py);
  4. with --music: finds the remastered tracks in the game's music and
     writes MUSIC/ (tools/music/match_remaster.py);
  5. repacks the disc's 4-bit XA audio as SPU ADPCM in place (lossless:
     the same samples; the SPU2 plays it with two voices, no decoding or
     resampling on the EE; tools/ac3lib/xa_spu.py);
  6. writes the memory card Browser title and icons (icon.sys; list, copy
     and delete icons of the game's MiG-33, RESUB*.ICN, and of its X-49,
     RAVEN*.ICN, from the joined disc);
     writes the Movie Player's pictures (THUMBS.BIN) and
     the texture pack TEXPACK.BIN: every distinct image of the game,
     recognised by content at run time, with --textures' replacements
     (tools/ac3lib/texpack.py; tools/assets/texpack.py dump writes the
     originals as <hash>.png to start from);
     writes the Mission Builder's TILES.BIN: every map's tiles in a form
     that can be mixed (tools/ac3lib/tileset.py, docs/MAP_FORMAT.md), and
     UNITS.BIN: each kind of aircraft, ship, vehicle and building the game
     has, for itself (tools/ac3lib/unitset.py), with --ac2 also the
     aircraft of Ace Combat 2 (tools/ac3lib/ac2.py), and PLANES.BIN, the
     same for the player in the Mission Simulator (tools/ac3lib/planes.py);
     with --elf, copies the game (ac3native.elf) into the folder;
  7. with --image (needs --elf): a bootable PS2 DVD image of the folder,
     OUT_BASE.iso (tools/ac3lib/iso.py): burn it to a DVD-R, install it for
     OPL on the internal HDD (hdl_dump, HDL Batch Installer), put it in DVD/
     for OPL on USB / SMB, or boot it in PCSX2. The game data is too
     large for a CD.

Everything in OUTDIR is made from your files: keep it for your own use and
never share it (the patch authors ask the same). Your inputs are only read.
Needs only Python 3 (patches are applied by ac3lib/vcdiff.py; the music
step also wants numpy and ffmpeg, which ac3resub.py provides); temporary
space of about 3 GB in OUTDIR.
"""
import argparse
import hashlib
import mmap
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ac3lib.disc import Disc, SECTOR, resolve_bin  # noqa: E402
from ac3lib.merge import disc_number, merge_discs  # noqa: E402
from ac3lib import vcdiff  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))

# Japanese v1.1 (SLPS-02020 / SLPS-02021): the discs the game code is.
V11_MD5 = {1: '30f7dce98b6901290cb26c9baf27268f', 2: '50760963ae8a26ea0188b165f05b33a1'}
# The same discs checked 64 MB at a time (MD5, first 8 bytes), so a piece that
# reads wrong can be read again on its own (see check_v11).
CHUNK = 64 << 20
V11_SIZE = {1: 716287488, 2: 723813888}
V11_CHUNKS = {
    1: ['9de27392c1ec9217', 'ff38f17f57eab5a7', '71e30e0e2555da2a', '0dd4582632ff49a0', '4b0af00bd578e294', '8dee7d479541a763',
        'c4035000c7d5e869', '9d41ece9d9cc7820', '3f91e2cfe41b33a7', 'b4391850cefab6f0', '11669f96098e69c7'],
    2: ['cb8cc2ecb27f262b', '4622f16d48fbcbbe', '052bd8b46f706d60', '54f46082684b1b8f', 'abf0cd6355e88178', '29a3b88556cd3f46',
        'eb34b74e81173aa1', '974273e5f75d0bb8', '4d2899d183464ce4', '141e779aeed1add2', 'fad0dc387f1593ef'],
}
# Reads that came back wrong and right on a second try, this run (see misread).
MISREADS = []

# Names for patch sets the tool recognises (by the patch's key, see key_of).
KNOWN = [
    (re.compile(r'lwt.*', re.I), 'LWT', 'Load Word Team'),
    (re.compile(r'.*nemo.*', re.I), 'NEMO', 'Project NEMO'),
]
# Language of an LWT patch: from its target file name (AC3ES1-ENG.BIN, ...),
# or, for patches made with Delta Patcher (no file names: a description,
# "Patch ver 4.00 (ITA) per ..."), from the description. LWT's Italian
# patch keeps the English one's file names (lwt-ac3es-disc1-v40.xdelta).
LWT_LANG = {'ENG': 'ENGLISH', 'SPA': 'ESPANOL', 'ESP': 'ESPANOL', 'ITA': 'ITALIANO',
            'FRA': 'FRANCAIS', 'FRE': 'FRANCAIS', 'GER': 'DEUTSCH', 'DEU': 'DEUTSCH',
            'POR': 'PORTUGUES', 'BRA': 'PORTUGUES'}
LANG_WORDS = [(re.compile(r'\bital(ian[oa]?|ia)\b', re.I), 'ITA'), (re.compile(r'\b(spanish|espa[nñ]ol)\b', re.I), 'SPA'),
              (re.compile(r'\b(french|fran[cç]ais)\b', re.I), 'FRA'), (re.compile(r'\b(german|deutsch)\b', re.I), 'GER'),
              (re.compile(r'\b(portuguese|portugu[eê]s)\b', re.I), 'POR'), (re.compile(r'\benglish\b', re.I), 'ENG')]


def patch_language(target, desc):
    """Three-letter language of a translation patch from what it stores
    (target file name, Delta Patcher description); None if it does not say."""
    m = re.search(r'-([A-Z]{3})\.BIN', target.upper())
    if m:
        return m.group(1)
    m = re.search(r'\((ENG|ITA|SPA|ESP|FRA|FRE|GER|DEU|POR|BRA)\)', desc.upper())
    if m:
        return m.group(1)
    for rx, code in LANG_WORDS:
        if rx.search(desc):
            return code
    return None

DELTA_MAGIC = b'AC3DLT2\0'
LITERAL = 0x80000000
LANG_ORDER = ['ENG_NEMO', 'ENG_LWT', 'ITA_LWT']   # after the Japanese original (language 0)


def die(msg):
    print(f'error: {msg}', file=sys.stderr)
    sys.exit(1)


def misread(what):
    """A read that gave different bytes from the same unchanged file: the file
    is fine, the computer returned wrong data (most often unstable memory, e.g.
    an XMP / EXPO profile, or a failing drive or USB link)."""
    MISREADS.append(what)
    print(f'  warning: {what} read wrong and right on a second try: this computer returned wrong data '
          '(see the note at the end)')


def _chunk_md5(f, i):
    f.seek(i * CHUNK)
    return hashlib.md5(f.read(CHUNK)).hexdigest()[:16]


def check_v11(path, n, quiet=False):
    """True if path is the Japanese v1.1 image of disc n. Checked 64 MB at a
    time; a piece that does not match is read again (three more times): if it
    matches then, the image is v1.1 and the first read was wrong. A piece that
    never matches is a real difference, reported unless quiet."""
    if os.path.getsize(path) != V11_SIZE[n]:
        return False
    ref = V11_CHUNKS[n]
    with open(path, 'rb') as f:
        bad = [i for i in range(len(ref)) if _chunk_md5(f, i) != ref[i]]
        if not bad:
            return True
        if len(bad) > 2:    # (another edition or a changed image: no point reading it again)
            return False
        still = []
        for i in bad:
            if any(_chunk_md5(f, i) == ref[i] for _ in range(3)):
                misread(f'disc {n}, bytes {i * CHUNK:,} to {min((i + 1) * CHUNK, V11_SIZE[n]):,},')
            else:
                still.append(i)
    if still and not quiet:
        print(f'  {len(still)} piece(s) of 64 MB differ from v1.1 on every read (from byte ' +
              ', '.join(f'{i * CHUNK:,}' for i in still) + '): if this file was not changed, '
              'this computer is reading it wrong (run the build again to see if it moves)')
    return not still


def md5_of(path, progress=None):
    h = hashlib.md5()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 22), b''):
            h.update(chunk)
    return h.hexdigest()


def xdelta_apply(patch, source, out):
    """True if the patch was made for this source (and out was written).
    ac3lib.vcdiff reads xdelta3 patches itself; the xdelta3 program is only
    used for the rare kind it does not read (DJW / FGK compression)."""
    vcdiff.last_error = ''
    try:
        return vcdiff.apply(patch, source, out)
    except vcdiff.PatchError as e:
        if not shutil.which('xdelta3'):
            die(f'{os.path.basename(patch)}: {e}')
    r = subprocess.run(['xdelta3', '-d', '-f', '-s', source, patch, out], capture_output=True)
    if r.returncode != 0:
        if os.path.exists(out):
            os.remove(out)
        return False
    return True


def _other_disc(err, windows):
    """A patch for another disc (or edition) fails at once: on its first
    window's checksum, or the source is too short. A checksum failure later
    on means the patch fit until then: the data read wrong."""
    return 'too short' in err or ('checksum mismatch' in err and windows == 0)


def which_disc(patch, d1, d2, out):
    """(disc number or 0, whether it converts to v1.1) for a patch. A patch
    for the other disc fails on its first window's checksum. Any other
    failure (a checksum that fails further in, a file held by another
    program) is reported and tried again, up to three times: one translation
    of three or four was turned down at random on Windows, a different one
    each run, by data that read wrong."""
    for attempt in (1, 2, 3):
        why, other = [], []
        for n, src in ((1, d1), (2, d2)):
            windows = 0
            try:
                ok = xdelta_apply(patch, src, out)
                windows = vcdiff.last_window
            except OSError as e:          # (a file held by another program, out of space, ...)
                ok, vcdiff.last_error = False, f'{type(e).__name__}: {e}'
            if ok:
                if attempt > 1 and any('checksum mismatch' in w for w in why_before):
                    misread(f'patch {os.path.basename(patch)}')
                conv = check_v11(out, n, quiet=True)   # (a v1.0 / Asian edition -> v1.1 patch: it applies to v1.1 too)
                os.remove(out)
                return n, conv
            err = vcdiff.last_error or 'xdelta3 failed'
            why.append(f'disc {n}: {err}')
            other.append(_other_disc(err, windows))
        if all(other):
            return 0, False
        why_before = why
        print(f'patch {os.path.basename(patch)}: did not apply ({"; ".join(why)})' +
              (', trying again' if attempt < 3 else ''))
    return 0, False


def xdelta_apply_twice(patch, source, out):
    """xdelta_apply, up to three times (see which_disc): the patch was
    already found to fit this disc, so a failure is a read gone wrong."""
    for attempt in (1, 2, 3):
        try:
            if xdelta_apply(patch, source, out):
                if attempt > 1:
                    misread(f'patch {os.path.basename(patch)}')
                return True
        except OSError as e:
            vcdiff.last_error = f'{type(e).__name__}: {e}'
        if attempt < 3:
            print(f'  {os.path.basename(patch)} did not apply ({vcdiff.last_error}), trying again')
    return False


def xdelta_target_name(patch):
    return vcdiff.target_name(patch)


def key_of(patch):
    """Patch set key: the file name with the disc number taken out, and the
    language the patch says it is in (two translations can share a name)."""
    stem = os.path.splitext(os.path.basename(patch))[0]
    key = re.sub(r'(disc|cd)\s*[12]', r'\1#', stem, flags=re.I)
    lang = patch_language(xdelta_target_name(patch), vcdiff.description(patch))
    return f'{key} [{lang}]' if lang else key


def find_patches(paths):
    found = []
    for p in paths:
        if os.path.isfile(p):
            found.append(p)
        for root, _, files in os.walk(p):
            found += [os.path.join(root, f) for f in sorted(files) if f.lower().endswith('.xdelta')]
    return found


def language_id_and_name(key, patch, names):
    if key in names:
        name = names[key]
        return re.sub(r'[^A-Z0-9]', '', name.upper())[:8] or 'LANG', name.upper()
    for rx, tag, team in KNOWN:
        if rx.match(key):
            code = patch_language(xdelta_target_name(patch), vcdiff.description(patch))
            if code:
                lang = LWT_LANG.get(code, code)
            elif tag == 'LWT' or re.search(r'english', key, re.I):
                lang = 'ENGLISH'                            # (LWT's first patches named nothing else)
            else:
                lang = 'TRANSLATION'
            return f'{lang[:3]}_{tag}', f'{lang} ({team.upper()})'
    return re.sub(r'[^A-Z0-9]', '', key.upper())[:8] or 'LANG', key.upper()[:36]


# ---- sector delta ------------------------------------------------------------

# Sectors are matched from the subheader on: the sync is the same everywhere,
# and the header only holds the sector's own address (BCD minute, second,
# frame), which changes wherever a translation moved data; Mode 2 EDC/ECC do
# not cover it. A run keeps the difference between the two addresses (in
# frames), and the game rewrites the header with it, so the rebuilt disc is
# the translated one byte for byte.
BODY = 16


def bcd(v):
    return (v >> 4) * 10 + (v & 15)


def msf_frames(mm, i):
    o = i * SECTOR + 12
    return (bcd(mm[o]) * 60 + bcd(mm[o + 1])) * 75 + bcd(mm[o + 2])


def write_delta(base_path, lang_path, out_path):
    """LANG/<ID>.DLT: lang_path as runs of DISC1.BIN sectors and literal sectors
    (format in game/platform/ps2/disc.c). Returns (runs, literal sectors)."""
    fb, fl = open(base_path, 'rb'), open(lang_path, 'rb')
    base = mmap.mmap(fb.fileno(), 0, access=mmap.ACCESS_READ)
    lang = mmap.mmap(fl.fileno(), 0, access=mmap.ACCESS_READ)
    nb, nl = len(base) // SECTOR, len(lang) // SECTOR
    print(f'  indexing {nb} base sectors ...')
    index = {}
    for i in range(nb):
        h = hashlib.blake2b(base[i * SECTOR + BODY:(i + 1) * SECTOR], digest_size=8).digest()
        index.setdefault(h, i)

    def same(b, l):
        return base[b * SECTOR + BODY:(b + 1) * SECTOR] == lang[l * SECTOR + BODY:(l + 1) * SECTOR]

    runs, literals = [], []
    for i in range(nl):
        if runs and not (runs[-1][2] & LITERAL):        # continue a base run where the next sector follows
            lba, count, src, dmsf = runs[-1]
            if src + count < nb and same(src + count, i) and msf_frames(lang, i) - msf_frames(base, src + count) == dmsf:
                runs[-1][1] += 1
                continue
        sec = lang[i * SECTOR + BODY:(i + 1) * SECTOR]
        b = index.get(hashlib.blake2b(sec, digest_size=8).digest())
        if b is not None and same(b, i):
            runs.append([i, 1, b, msf_frames(lang, i) - msf_frames(base, b)])
        elif runs and runs[-1][2] & LITERAL:
            runs[-1][1] += 1
            literals.append(i)
        else:
            runs.append([i, 1, LITERAL | len(literals), 0])
            literals.append(i)
        if i % 50000 == 0:
            print(f'\r  comparing: {i * 100 // nl:3d}%', end='', flush=True)
    print('\r  comparing: 100%')
    with open(out_path + '.tmp', 'wb') as f:
        f.write(DELTA_MAGIC + struct.pack('<4I', nl, len(runs), len(literals), 0))
        for r in runs:
            f.write(struct.pack('<3Ii', *r))
        for i in literals:
            f.write(lang[i * SECTOR:(i + 1) * SECTOR])
    os.replace(out_path + '.tmp', out_path)
    return len(runs), len(literals)


def check_delta(base_path, lang_path, delta_path):
    """Rebuilds the translated image from the delta and compares (as the game reads it)."""
    with open(delta_path, 'rb') as f:
        d = f.read()
    nl, nr, _, _ = struct.unpack_from('<4I', d, 8)
    lit = 24 + 16 * nr
    with open(base_path, 'rb') as b, open(lang_path, 'rb') as l:
        for k in range(nr):
            lba, count, src, dmsf = struct.unpack_from('<3Ii', d, 24 + 16 * k)
            if src & LITERAL:
                o = lit + (src & ~LITERAL) * SECTOR
                got = bytearray(d[o:o + count * SECTOR])
            else:
                b.seek(src * SECTOR)
                got = bytearray(b.read(count * SECTOR))
                for j in range(count):                  # the header rewrite the game does
                    t = msf_frames(got, j) + dmsf
                    o = j * SECTOR + 12
                    got[o:o + 3] = bytes(((v // 10) << 4 | v % 10) for v in (t // 4500, t // 75 % 60, t % 75))
            l.seek(lba * SECTOR)
            if bytes(got) != l.read(count * SECTOR):
                return False
    return True


# ---- steps -------------------------------------------------------------------

def open_pair(a, b):
    discs = {}
    for p in (a, b):
        d = Disc(p)
        discs.setdefault(disc_number(d), []).append(resolve_bin(p))
    if sorted(discs) != [1, 2] or len(discs[1]) != 1:
        die('need disc 1 and disc 2 of Ace Combat 3')
    return discs[1][0], discs[2][0]


def to_v11(disc, n, patches, tmp):
    """The v1.1 image of disc n: as given, or converted with a patch."""
    print(f'disc {n}: {disc}')
    if check_v11(disc, n):
        print('  Japanese v1.1')
        return disc
    for p in patches:
        out = os.path.join(tmp, f'conv{n}.bin')
        try:
            applied = xdelta_apply(p, disc, out)
        except OSError as e:          # (a file held by another program: the next patch, or the error below)
            print(f'  {os.path.basename(p)}: {type(e).__name__}: {e}')
            continue
        if applied and check_v11(out, n, quiet=True):
            print(f'  converted to v1.1 with {os.path.basename(p)}')
            return out
    die(f'disc {n} is not Japanese v1.1 and no conversion patch for it was found')


FILM_PATCHES = []               # the patches that were for the AppenDisc


def films_of(path, joined, patches, d1, tmp, names):
    """The AppenDisc's film as the game takes it: {'' for the original, language: file}."""
    from ac3lib import appendisc
    from ac3lib.xa_spu import repack_image
    if not appendisc.join(path, joined):
        die(f'{path} is not the AppenDisc (SLPM-80453)')
    first = Disc(d1)
    template = appendisc.movie_template(first, first.extent('ACE.SPB')[0])
    films = {}

    def take(lid, disc):
        out = os.path.join(tmp, f'film{len(films)}.bin')
        with open(out, 'wb') as f:
            f.write(appendisc.film(disc, template))
        repack_image(out, log=lambda m: None)
        films[lid] = out

    take('', joined)
    print('AppenDisc: the film about the X-49')
    patched = os.path.join(tmp, 'appendisc-patched.bin')
    for p in patches:
        if not re.search(r'appen', os.path.basename(p), re.I):
            continue
        if not xdelta_apply(p, joined, patched):
            print(f'patch {os.path.basename(p)}: does not fit this AppenDisc ({vcdiff.last_error}), skipped')
            continue
        FILM_PATCHES.append(p)
        lid, name = language_id_and_name(key_of(p), p, names)
        if appendisc.is_appendisc(patched) and lid not in films:
            take(lid, patched)
            print(f'AppenDisc: the film in {name}')
        os.remove(patched)
    return films


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('disc_a')
    ap.add_argument('disc_b')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--patches', nargs='*', default=[])
    ap.add_argument('--appendisc', help='the AppenDisc: its .cue, the folder with its tracks, or all of it in one .bin')
    ap.add_argument('--ac2', help='the American Ace Combat 2 (SLUS-00404), .cue or .bin: its aircraft join the Mission Simulator and the Mission Builder')
    ap.add_argument('--music')
    ap.add_argument('--elf')
    ap.add_argument('--name', action='append', default=[], help='KEY=NAME for a patch set')
    ap.add_argument('--image', help='OUT_BASE: also write OUT_BASE.iso, a bootable disc image')
    ap.add_argument('--textures', help='folder of replacement textures, <hash>.png (tools/assets/texpack.py dump)')
    a = ap.parse_args()
    if a.image and not a.elf:
        die('--image needs --elf (the game goes on the disc)')
    if a.ac2:                                   # (said now, not after half an hour)
        from ac3lib import ac2
        try:
            ac2.Archive(a.ac2)
        except (OSError, ValueError, KeyError) as e:
            die(f'{a.ac2}: {e}')
    names = dict(n.split('=', 1) for n in a.name)
    os.makedirs(os.path.join(a.out, 'LANG'), exist_ok=True)
    tmp = tempfile.mkdtemp(prefix='resub-', dir=a.out)
    no_music = False
    try:
        patches = find_patches(a.patches)
        d1, d2 = open_pair(a.disc_a, a.disc_b)
        d1, d2 = to_v11(d1, 1, patches, tmp), to_v11(d2, 2, patches, tmp)

        # 0. the AppenDisc's film, in each language there is a patch for
        films = {}
        appen = os.path.join(tmp, 'appendisc.bin')
        if a.appendisc:
            films = films_of(a.appendisc, appen, patches, d1, tmp, names)
        room = max((os.path.getsize(f) // SECTOR for f in films.values()), default=0)

        def film_for(lid):
            """a language's film: the same team's, one in the same language, or the original"""
            if not films:
                return None
            best = films.get(lid) or next((f for k, f in films.items() if k and k[:3] == lid[:3]), films[''])
            with open(best, 'rb') as f:
                return f.read(), room

        # 1. the base game
        base = os.path.join(a.out, 'DISC1.BIN')
        print('joining the discs ...')
        merge_discs(d1, d2, base + '.tmp', log=lambda m: print('  ' + m), film=film_for(''))
        os.replace(base + '.tmp', base)
        with open(os.path.join(a.out, 'ACE3.BIN'), 'wb') as f:
            f.write(Disc(d1).read('ACE3.BIN'))
        print('wrote DISC1.BIN and ACE3.BIN (Japanese)')

        # 2. patch sets: which disc each patch is for
        sets = {}
        for p in patches:
            if p in FILM_PATCHES:
                continue
            n, conv = which_disc(p, d1, d2, os.path.join(tmp, 'probe.bin'))
            if conv:
                print(f'patch {os.path.basename(p)}: a conversion to v1.1, not a translation: skipped')
            elif n:
                k = key_of(p)
                sets.setdefault(k, {})[n] = p
                print(f'patch {os.path.basename(p)}: disc {n} of set "{k}"')
            else:
                print(f'patch {os.path.basename(p)}: not for these discs, skipped')

        # 3. languages
        listed = []
        for k, s in sets.items():
            if sorted(s) != [1, 2]:
                print(f'set "{k}": needs a patch for each disc, skipped')
                continue
            lid, name = language_id_and_name(k, s[1], names)
            while lid in (l for l, _ in listed):
                lid += 'X'
            print(f'language {name} ({lid}):')
            p1, p2, merged = (os.path.join(tmp, x) for x in ('p1.bin', 'p2.bin', 'merged.bin'))
            if not (xdelta_apply_twice(s[1], d1, p1) and xdelta_apply_twice(s[2], d2, p2)):
                print(f'  patching failed ({vcdiff.last_error}), skipped')
                continue
            merge_discs(p1, p2, merged, log=lambda m: print('  ' + m), orig=d1, film=film_for(lid))
            with open(os.path.join(a.out, 'LANG', lid + '.EXE'), 'wb') as f:
                f.write(Disc(p1).read('ACE3.BIN'))
            os.remove(p1)
            os.remove(p2)
            dlt = os.path.join(a.out, 'LANG', lid + '.DLT')
            nr, nlit = write_delta(base, merged, dlt)
            if not check_delta(base, merged, dlt):
                # (the delta is made and checked from the same files: a second
                # check that passes means the first one read wrong)
                if not any(check_delta(base, merged, dlt) for _ in range(2)):
                    die(f'{dlt}: the delta does not rebuild the translated disc (checked three times)')
                misread(f'the check of LANG/{lid}.DLT')
            os.remove(merged)
            if nlit == 0:   # e.g. a conversion patch: the same game as the base
                print('  identical to the Japanese game: not a translation, skipped')
                os.remove(dlt)
                os.remove(os.path.join(a.out, 'LANG', lid + '.EXE'))
                continue
            print(f'  LANG/{lid}.DLT: {nr} runs, {nlit} changed sectors ({os.path.getsize(dlt) / 1e6:.1f} MB)')
            listed.append((lid, name))
        # A fixed order (the language setting is an index into this list,
        # and the patches' order in the folders differs from run to run):
        # the known translations first, the rest by name.
        listed.sort(key=lambda l: (LANG_ORDER.index(l[0]) if l[0] in LANG_ORDER else len(LANG_ORDER), l[1]))
        with open(os.path.join(a.out, 'LANG', 'LANGS.TXT'), 'w') as f:
            f.write('# Languages besides the Japanese original (tools/resub_build.py): ID|NAME\n')
            for lid, name in listed:
                f.write(f'{lid}|{name}\n')
        print(f'{len(listed) + 1} languages: JAPANESE' + ''.join(f', {n}' for _, n in listed))

        # 4. music
        if a.music:
            r = subprocess.run([sys.executable, os.path.join(HERE, 'music', 'match_remaster.py'), base, a.music, '-o', a.out])
            no_music = r.returncode != 0
            if no_music:        # (the game is whole without it: no reason to lose the rest)
                shutil.rmtree(os.path.join(a.out, 'MUSIC'), ignore_errors=True)
                print('the soundtrack step failed (the lines above say why): going on without the remastered music')
        # 5. XA audio as SPU ADPCM, for the SPU2's voices (after the music
        # step, which reads the disc's XA as it is)
        from ac3lib.xa_spu import repack_image
        print('repacking the XA audio for SPU2 ...')
        repack_image(base, log=lambda m: print(m, end='', flush=True))
        # 6. memory card Browser title and icons for the save directory
        from ac3lib.card_icon import write_assets
        game = Disc(base)
        write_assets(a.out, game.read('ACE.BPH'), game.read('ACE.BPB'), log=print)
        print('wrote icon.sys, RESUB*.ICN (MiG-33) and RAVEN*.ICN (X-49): memory card Browser icons')
        # the Movie Player's pictures
        from ac3lib import appendisc, movie_pictures
        movie_pictures.write(game, os.path.join(a.out, 'THUMBS.BIN'), appendisc.pictures(appen) if films else None)
        # the texture pack (docs/ASSETS.md, stage 1)
        from ac3lib import texpack
        found = texpack.collect_packs(game.read('ACE.BPH'), game.read('ACE.BPB'), log=print)
        texpack.build(found, os.path.join(a.out, 'TEXPACK.BIN'), a.textures, log=print)
        # the Mission Builder's tiles (docs/MAP_FORMAT.md)
        from ac3lib import tileset
        print("the maps' tiles, for the Mission Builder ...")
        with open(os.path.join(a.out, 'ACE3.BIN'), 'rb') as f:
            exe = f.read()
        sets, pages, size = tileset.build(game.read('ACE.BPH'), game.read('ACE.BPB'), exe, os.path.join(a.out, 'TILES.BIN'))
        print(f'wrote TILES.BIN: {sets} tile sets, {pages} pages, {size / 1e6:.1f} MB')
        # its units (docs/MAP_FORMAT.md, "UNITS.BIN")
        from ac3lib import unitset
        units, size = unitset.build(game.read('ACE.BPH'), game.read('ACE.BPB'), exe, os.path.join(a.out, 'UNITS.BIN'), log=print)
        print(f'wrote UNITS.BIN: {units} aircraft, ships, vehicles and buildings, {size / 1e6:.1f} MB')
        if a.ac2:
            ac2.add_to_file(os.path.join(a.out, 'UNITS.BIN'), a.ac2, log=print)
            from ac3lib import planes
            planes.build(a.ac2, exe, os.path.join(a.out, 'PLANES.BIN'), log=print)
        # the game
        if a.elf:
            shutil.copyfile(a.elf, os.path.join(a.out, 'ac3ext.elf'))
            print('copied ac3ext.elf')
        # 7. the disc image
        if a.image:
            from ac3lib.iso import write_disc_image
            shutil.rmtree(tmp, ignore_errors=True)   # (not on the disc)
            print('writing the disc image ...')
            last = [-1]

            def progress(p):
                if p // 5 != last[0]:
                    last[0] = p // 5
                    print(f'image: {p}%', flush=True)
            write_disc_image(a.out, a.image, a.elf, log=print, progress=progress)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print(f'\ndone: {a.out} is ready (USB: copy it as mass:/AC3EXT/).')
    if no_music:
        print('without the remastered music: its step failed, see above. Send that part of the log along.')
    if MISREADS:
        print(f'\nwarning: {len(MISREADS)} read(s) came back wrong during this build and right when read again '
              f'({"; ".join(MISREADS)}). Your files are fine; this computer returned wrong data. The checks '
              'caught these, but other reads may have gone wrong unseen: build again before using this copy, '
              'and test the memory (Windows Memory Diagnostic or MemTest86; try without an XMP / EXPO '
              'profile) and the drive.')
    if a.image:
        print(f'disc image: {a.image}.iso (DVD-R, OPL: HDD via hdl_dump or USB/SMB in DVD/, PCSX2)')


if __name__ == '__main__':
    main()
