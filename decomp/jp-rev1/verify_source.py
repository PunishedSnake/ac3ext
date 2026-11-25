"""Check the high-level catalogue against a Japanese Rev 1 raw disc image."""
import argparse
import csv
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[1] / "tools"))
from ac3lib.disc import Disc
from ac3lib.packs import bpb_entry


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("disc")
    args = parser.parse_args()
    disc = Disc(args.disc)
    catalogue = json.loads((ROOT / "catalog.json").read_text())
    hashes = {item["disc_hashes"]["sha256"] for item in catalogue["discs"]}
    if disc.sha256() not in hashes:
        raise ValueError("disc hash does not match JP Rev 1")

    profile = json.loads((ROOT.parents[1] / "aot/ac3_jp.json").read_text())
    bph, bpb = disc.read("ACE.BPH"), disc.read("ACE.BPB")
    for index in sorted((ROOT / "source").glob("*/functions.tsv")):
        name = index.parent.name
        if name.startswith("overlay_"):
            module = int(name.split("_")[1])
            base = int(profile["images"][module]["extents"][0]["base"], 16)
            image = bpb_entry(bph, bpb, module)
        else:
            exe = disc.read(disc.boot_exe() if name == "loader" else "ACE3.BIN")
            base, size = struct.unpack_from("<II", exe, 0x18)
            image = exe[0x800 : 0x800 + size]

        listings = {}
        seen = set()
        with index.open() as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                entry = row["entry"]
                if entry in seen:
                    raise ValueError(f"{name}: duplicate entry {entry}")
                seen.add(entry)
                digest = hashlib.sha256()
                for span in row["byte_ranges_end_exclusive"].split(","):
                    lo, hi = (int(x, 16) for x in span.split("-"))
                    if not base <= lo < hi <= base + len(image):
                        raise ValueError(f"{name}: invalid range {span}")
                    digest.update(image[lo - base : hi - base])
                if digest.hexdigest() != row["sha256_of_ranges"]:
                    raise ValueError(f"{name}: byte mismatch at {entry}")
                file = row["file"]
                if file not in listings:
                    listings[file] = (index.parent / file).read_text().splitlines()
                if listings[file][int(row["line"]) - 1] != f"/* {entry} */":
                    raise ValueError(f"{name}: source location mismatch at {entry}")
        print(f"{name}: {len(seen)} entries verified")


if __name__ == "__main__":
    main()
