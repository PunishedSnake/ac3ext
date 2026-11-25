"""Compare one JP/LWT disc pair to the committed per-image and instruction inventories."""

import argparse
import csv
import hashlib
import struct
from pathlib import Path

from ac3lib.disc import Disc
from ac3lib.packs import bpb_entry

ROOT = Path(__file__).resolve().parents[1]


def table(path):
    with path.open() as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def images(disc):
    for name, filename in (("loader", disc.boot_exe()), ("resident", "ACE3.BIN")):
        data = disc.read(filename)
        yield name, struct.unpack_from("<I", data, 24)[0] - 2048, data
    header, pack = disc.read("ACE.BPH"), disc.read("ACE.BPB")
    for i in range(1, 5):
        yield f"overlay_{i}", 0x800CBFE8, bpb_entry(header, pack, i)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("number", choices=["1", "2"])
    parser.add_argument("jp")
    parser.add_argument("lwt")
    args = parser.parse_args()
    hashes = {
        (r["variant"], r["component"]): r["sha256"]
        for r in table(ROOT / "lwt-en-v1.1/hashes.tsv")
        if r["disc"] == args.number
    }
    discs = [Disc(args.jp), Disc(args.lwt)]
    variants = ["JP-Rev1", "LWT-v1.1"]
    for d, variant in zip(discs, variants):
        assert d.sha256() == hashes[variant, "disc"]
    changes = set()
    for (name, base, jp), (other, otherbase, lwt) in zip(
        *map(images, discs), strict=True
    ):
        assert (name, base, len(jp)) == (other, otherbase, len(lwt))
        for data, variant in zip([jp, lwt], variants):
            assert hashlib.sha256(data).hexdigest() == hashes[variant, name]
        for row in table(ROOT / "jp-rev1/source" / name / "functions.tsv"):
            for span in row["byte_ranges_end_exclusive"].split(","):
                lo, hi = [int(x, 16) - base for x in span.split("-")]
                for offset in range(lo, hi, 4):
                    a, b = jp[offset : offset + 4], lwt[offset : offset + 4]
                    if a != b:
                        changes.add(
                            (name, row["entry"], hex(base + offset), a.hex(), b.hex())
                        )
    expected = {
        tuple(r.values()) for r in table(ROOT / "lwt-en-v1.1/changed-words.tsv")
    }
    assert changes == expected, changes ^ expected
    print(f"Disc {args.number}: six image pairs and {len(changes)} changed words match")


if __name__ == "__main__":
    main()
