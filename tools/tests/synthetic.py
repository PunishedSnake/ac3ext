"""Synthetic source and target for data/synthetic.xdelta (random bytes, no
game data). The patch was made with xdelta3 3.0.11:
    xdelta3 -e -S lzma -W 1048576 -s source target data/synthetic.xdelta
(LZMA secondary compression and four windows, like the fan translations)."""
import random

TARGET_MD5 = "b4e38b40f239fcda7233f0e50922fbf9"


def _bytes(seed, n):
    r = random.Random(seed)
    return bytes(r.getrandbits(8) for _ in range(n))


def source():
    return _bytes(1, 3 << 20)


def target():
    t = bytearray(source())
    r = random.Random(2)
    for _ in range(400):                       # scattered edits
        p = r.randrange(len(t) - 64)
        t[p:p + r.randrange(1, 64)] = _bytes(r.randrange(1 << 30), r.randrange(1, 64))
    t[1000:1000] = b'AC3' * 5000               # an insertion: copies of earlier output
    t += b'\0' * 70000                         # a run
    return bytes(t)
