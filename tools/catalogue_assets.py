"""Inventory AC3 ISO files and top-level pack entries without exporting payloads."""
import argparse
import csv
import hashlib
from pathlib import Path

from ac3lib.disc import Disc, SECTOR
from ac3lib.packs import bph_entries, sph_entries


def raw_hash(disc, lba, count):
    disc.f.seek(lba * SECTOR)
    digest = hashlib.sha256()
    while count:
        take = min(count, 512)
        data = disc.f.read(take * SECTOR)
        if len(data) != take * SECTOR:
            raise ValueError("short raw-sector read")
        digest.update(data)
        count -= take
    return digest.hexdigest()


def inventory(disc):
    for name, (lba, size) in sorted(disc.files.items()):
        yield "iso/" + name, "disc", "sector", lba, "ISO bytes", size, "", ""
    pack = disc.read("ACE.BPB")
    for item in bph_entries(disc.read("ACE.BPH")):
        start, size = item["offset"], item["size"]
        if start + size > len(pack):
            raise ValueError("BPB entry outside pack")
        digest = hashlib.sha256(pack[start:start+size]).hexdigest()
        yield f'bpb/{item["index"]}', "iso/ACE.BPB", "byte", start, "bytes", size, item["flags"], digest
    index = sph_entries(disc.read("ACE.SPH"))
    lba, size = disc.extent("ACE.SPB")
    for item in index["entries"]:
        if item["here"]:
            start, count = item["offset"], item["sectors"]
            if (start + count) * 2048 > size:
                raise ValueError("SPH entry outside stream pack")
            digest = raw_hash(disc, lba + start, count)
            yield f'stream/{item["index"]}', "iso/ACE.SPB", "sector", start, "sectors", count, f'{item["type"]}/{item["field"]}', digest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("variant", choices=("jp", "lwt"))
    parser.add_argument("output", type=Path)
    parser.add_argument("discs", nargs=2)
    args = parser.parse_args()
    import json
    profile = "ac3_jp.json" if args.variant == "jp" else "ac3_lwt_en.json"
    profiles = Path(__file__).resolve().parents[1] / "aot"
    known = json.loads((profiles / profile).read_text())["disc_set"]
    rows = []
    for number, path in enumerate(args.discs, 1):
        disc = Disc(path)
        try:
            if disc.sha256() != known[number-1]["disc_hashes"]["sha256"]:
                raise ValueError(f"unexpected {args.variant} disc {number}")
            rows.extend((number, *item) for item in inventory(disc))
        finally:
            disc.f.close()
    with args.output.open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow("disc id parent offset_unit offset length_unit length flags_or_type_field sha256".split())
        writer.writerows(rows)


if __name__ == "__main__":
    main()
