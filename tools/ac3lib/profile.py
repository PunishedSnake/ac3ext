"""Build and verify psxrecomp 'AOT methods v1' overlay profiles for Ace Combat 3."""
import hashlib
import struct

from . import modules
from .disc import Disc


def module_table_check(ace3, recs):
    vals = {}
    for r in recs:
        for j in range(4):
            a = r['addr'] + 4 * j
            vals[hex(a)] = hex(modules.exe_word(ace3, a))
    return dict(method='words', file='ACE3.BIN', file_offset=hex(modules.EXE_HEADER),
                base=hex(modules.RESIDENT_BASE), values=vals,
                reason='Module table {export table, id, start, end}: every overlay loads at '
                       f'{modules.OVERLAY_SLOT:#X}')


def make(discs, game_id='SLPS-02020'):
    """discs: list of (label, path). All discs must hold identical executable images."""
    invs, disc_set = [], []
    for label, path in discs:
        d = Disc(path)
        invs.append(modules.inventory(d))
        disc_set.append(dict(name=label, disc_hashes=dict(sha256=d.sha256())))
    ref = invs[0]
    for inv in invs[1:]:
        if inv['ace3'] != ref['ace3'] or inv['overlays'] != ref['overlays']:
            raise ValueError('discs in one profile must share identical executable images')
    jt = modules.ULZ_JUMP_TABLE
    images = [dict(name='RESIDENT', method='psx_exe', files=['ACE3.BIN'],
                   entries=[hex(x) for x in ref['ulz_entries']],
                   excluded_ranges=[
                       dict(start=hex(jt), end=hex(jt + 12), sha256=ref['ulz_table_sha256'],
                            reason='Ulz decoder jump table (data inside code); its 3 targets are listed in entries'),
                       dict(start=hex(ref['resident_code_end']), end=hex(ref['resident_end']),
                            sha256=ref['resident_data_sha256'],
                            reason='ACE3.BIN data tail after the last function (the Ulz decoder); '
                                   'holds the module table and other data')])]
    for o in sorted(ref['overlays'], key=lambda o: o['id']):
        images.append(dict(
            name=f"OVERLAY_{o['id']}", method='fixed_address_extents', allow_missing=True,
            entries=[hex(x) for x in sorted(set(o['exports']) | set(o['pointer_entries']))],
            dispatch_entries=[hex(x) for x in o['dispatch_entries']],
            extents=[dict(file='ACE.BPB', file_offset=hex(o['bpb_offset']), base=hex(modules.OVERLAY_SLOT),
                          address=hex(o['address']), size=hex(o['size']), load_addr=hex(o['address']),
                          sha256=o['sha256'])],
            note=f"ACE.BPB entry {o['id']} (raw image {o['image_size']:#x} bytes, sha256 {o['image_sha256']})"))
    return {
        'schema': 'psxrecomp AOT methods v1',
        'game_id': game_id,
        'disc_set': disc_set,
        'file_aliases': {'LOADER.EXE': ['SLPS_020.20', 'SLPS_020.21']},
        'generic_exclude_files': [dict(files=['LOADER.EXE'],
                                       reason='Boot EXE (SYSTEM.CNF BOOT); compiled by the main static recompile')],
        'cross_image_call_roots': True,
        'strict_bounds': True,
        'checks': [module_table_check(ref['ace3'], ref['module_table'])],
        'images': images,
        'expected_records': len(images),
        'static_output': 'generated/overlays_static.c',
    }


def verify(profile, paths):
    """Independent check of a profile against disc images. Returns a list of (path, message, ok)."""
    results = []
    known = {d['disc_hashes']['sha256'] for d in profile['disc_set']}
    for path in paths:
        d = Disc(path)
        results.append((path, 'disc hash listed', d.sha256() in known))
        ace3, bpb = d.read('ACE3.BIN'), d.read('ACE.BPB')
        for c in profile['checks']:
            bad = [a for a, v in c['values'].items()
                   if struct.unpack_from('<I', ace3, int(c['file_offset'], 16) + int(a, 16)
                                         - int(c['base'], 16))[0] != int(v, 16)]
            results.append((path, f"words check ({len(c['values'])} words)", not bad))
        for im in profile['images']:
            for r in im.get('excluded_ranges', []):
                s, e = int(r['start'], 16), int(r['end'], 16)
                body = ace3[s - modules.RESIDENT_BASE + modules.EXE_HEADER:e - modules.RESIDENT_BASE + modules.EXE_HEADER]
                results.append((path, f"{im['name']} excluded range hash", hashlib.sha256(body).hexdigest() == r['sha256']))
            for e in im.get('extents', []):
                off = int(e['file_offset'], 16) + int(e['address'], 16) - int(e['base'], 16)
                body = bpb[off:off + int(e['size'], 16)]
                lo, hi = int(e['address'], 16), int(e['address'], 16) + int(e['size'], 16)
                results.append((path, f"{im['name']} extent hash", hashlib.sha256(body).hexdigest() == e['sha256']))
                results.append((path, f"{im['name']} entries inside extent",
                                all(lo <= int(x, 16) < hi for x in im.get('entries', []))))
    return results
