"""A made-up GS dump: what it costs, and whether two dumps draw the same."""
from pathlib import Path
import shutil
import struct
import tempfile
import unittest

import gs_cost


def tag(nloop, regs, flag=0, prim=None):
    lo = nloop | 1 << 15 | flag << 58 | (len(regs) & 15) << 60
    if prim is not None:
        lo |= 1 << 46 | prim << 47
    return struct.pack("<QQ", lo, sum(r << 4 * i for i, r in enumerate(regs)))


def ad(reg, value):
    return struct.pack("<QQ", value, reg)


def triangle(x, colour, z=7):
    """a PACKED triangle: RGBAQ, then XYZ2, three times"""
    rows = b""
    for dx, dy in ((0, 0), (16, 0), (0, 16)):
        rows += struct.pack("<IIII", colour, colour, colour, 128)
        rows += struct.pack("<IIII", (x + dx) * 16, dy * 16, z, 0)
    return tag(3, [1, 5], prim=3) + rows


def dump(path, *fields):
    """each field: the packets it sends"""
    data = struct.pack("<IIII", 0xFFFFFFFF, 8, 0, 0) + bytes(8192)
    for packets in ([], *fields):
        for p in packets:
            data += struct.pack("<BBI", 0, 3, len(p)) + p
        data += struct.pack("<BB", 1, 0)
    path.write_bytes(data)


@unittest.skipUnless(shutil.which("gcc"), "no gcc")
class Dump(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.at = Path(tmp.name)
        self.setup = tag(2, [14]) + ad(0x40, 639 << 16 | 479 << 48) + ad(0x4C, 10 << 16)

    def same(self, a, b):
        dump(self.at/"a.gs", a)
        dump(self.at/"b.gs", b)
        return [same for _, same in gs_cost.same_prims(self.at/"a.gs", self.at/"b.gs")]

    def test_cost(self):
        dump(self.at/"a.gs", [self.setup, triangle(0, 90)], [triangle(0, 90), triangle(40, 90), triangle(80, 90)])
        r = gs_cost.cost(self.at/"a.gs")
        self.assertEqual((r["fields"], r["tris"], r["pixels"]), (2, 2, 2 * 136))

    def test_order(self):
        one, two = triangle(0, 90), triangle(40, 20)
        self.assertEqual(self.same([self.setup, one, two], [self.setup, two, one]), [True])
        self.assertEqual(self.same([self.setup, one, two], [self.setup, one]), [False])
        self.assertEqual(self.same([self.setup, one, two], [self.setup, two, two]), [False])
        for other in (triangle(0, 91), triangle(1, 90), triangle(0, 90, 8)):
            self.assertEqual(self.same([self.setup, one, two], [self.setup, two, other]), [False])
        state = tag(1, [14]) + ad(0x47, 0x30000)
        self.assertEqual(self.same([self.setup, one, two], [self.setup, two, state, one]), [False])


if __name__ == "__main__":
    unittest.main()
