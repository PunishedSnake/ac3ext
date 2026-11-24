"""Read files from a raw MODE2/2352 PS1 disc image (single data track, .bin or .cue)."""
import hashlib
import os
import re
import struct

SECTOR = 2352


def resolve_bin(path):
    """Accept a .bin or a .cue (first FILE line); return the .bin path."""
    if path.lower().endswith('.cue'):
        with open(path, encoding='utf-8', errors='replace') as f:
            m = re.search(r'FILE\s+"([^"]+)"', f.read())
        if not m:
            raise ValueError(f'{path}: no FILE line')
        return os.path.join(os.path.dirname(os.path.abspath(path)), m.group(1))
    return path


class Disc:
    def __init__(self, path):
        self.path = resolve_bin(path)
        self.f = open(self.path, 'rb')
        size = os.path.getsize(self.path)
        if size % SECTOR:
            raise ValueError(f'{self.path}: not a 2352-byte-sector image')
        self.sectors = size // SECTOR
        pvd = self.user(16)
        if pvd[1:6] != b'CD001':
            raise ValueError(f'{self.path}: no ISO9660 volume descriptor')
        self.volume = pvd[40:72].decode('ascii', 'replace').strip()
        root = pvd[156:190]
        self.files = {}
        self._walk(struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0], '')

    def raw(self, lba):
        self.f.seek(lba * SECTOR)
        return self.f.read(SECTOR)

    def user(self, lba):
        """Mode 2 Form 1 user data (2048 bytes)."""
        return self.raw(lba)[24:24 + 2048]

    def _walk(self, lba, size, prefix):
        data = b''.join(self.user(lba + i) for i in range((size + 2047) // 2048))
        pos = 0
        while pos < len(data):
            ln = data[pos]
            if ln == 0:
                pos = (pos // 2048 + 1) * 2048
                continue
            rec = data[pos:pos + ln]
            pos += ln
            ext = struct.unpack('<I', rec[2:6])[0]
            dsz = struct.unpack('<I', rec[10:14])[0]
            name = rec[33:33 + rec[32]]
            if name in (b'\x00', b'\x01'):
                continue
            name = name.decode('ascii', 'replace').split(';')[0]
            full = f'{prefix}/{name}' if prefix else name
            if rec[25] & 2:
                self._walk(ext, dsz, full)
            else:
                self.files[full.upper()] = (ext, dsz)

    def extent(self, name):
        return self.files[name.upper()]

    def read(self, name):
        lba, size = self.extent(name)
        n = (size + 2047) // 2048
        return b''.join(self.user(lba + i) for i in range(n))[:size]

    def sha256(self):
        h = hashlib.sha256()
        with open(self.path, 'rb') as f:
            for chunk in iter(lambda: f.read(1 << 20), b''):
                h.update(chunk)
        return h.hexdigest()

    def boot_exe(self):
        cnf = self.read('SYSTEM.CNF').decode('ascii', 'replace')
        m = re.search(r'BOOT\s*=\s*cdrom:\\?([^;\s]+)', cnf)
        return m.group(1).upper() if m else None
