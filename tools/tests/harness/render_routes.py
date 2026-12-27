"""Export each complete PS2 renderer heartbeat to CSV. No game files needed."""
import argparse
import csv
from pathlib import Path
import re
import sys

FIELD = re.compile(r"field (\d+), phase ([0-9a-fA-F]{8})")
NATIVE = re.compile(r"native VU1/EE polygons (\d+)/(\d+) strip quads (\d+) payload words saved (\d+) "
                    r"palette moves (\d+) page memo hit/miss (\d+)/(\d+)")
CUMULATIVE = (
    ("render cumulative outside filled/lost ", " image load/store/move/clear/lost ",
     "outside_filled outside_lost image_load image_store image_move image_clear uploads_lost"),
)
COST = re.compile(r"flight (view\+draw|active submit|OT) n=(\d+) p50/95/99 floor ms "
                  r"\(32\+\) (\d+)/(\d+)/(\d+) peak us (\d+)")
COLUMNS = ("field phase vu ee strip_quads words_saved palette_moves memo_hits memo_misses "
           "build_p95_ms active_p95_ms ot_p95_ms").split()
for _, _, names in CUMULATIVE:
    COLUMNS.extend(names.split())


REQUIRED = set(COLUMNS[12:])
OPTIONAL = (
    ("terrain rescue cumulative near/detail/busy/patch bypass ", "", "rescue_near rescue_detail rescue_busy bypass"),
)
for _, _, names in OPTIONAL:
    COLUMNS.extend(names.split())


# Separate from the D-K schema. Older canyon logs predate the upload and
# draw-list counters. Never manufacture zeroes for those measurements.
LAND = (
    (r"land last tick (\d+) camera (-?\d+) (-?\d+) (-?\d+) forward Q12 (-?\d+) (-?\d+) (-?\d+)",
     "tick x y z dx dy dz"),
    (r"land patches (\d+) quads (\d+) back faces left out (\d+) budget cells (\d+) fallbacks (\d+) passes redone (\d+); far land (\d+) us a frame \((\d+) frames\)",
     "patches quads culled budget fallbacks restarts far_us calls"),
    (r"terrain mips asked (\d+), built new/page or palette changed/evicted (\d+)/(\d+)/(\d+).*drawn without levels (\d+)",
     "asks new changed evicted no_levels"),
    (r"land cumulative patches \d+ coarse fallbacks \d+ capacity exits (\d+)", "capacity_total"),
    (r"land banks: view baked in ticks (\d+); cumulative limit cuts (\d+) cells past it (\d+) tiles out of view (\d+) unseen faces (\d+) cells without faces (\d+)",
     "bake_ticks cuts_total limited_total outside_total unseen_total no_faces_total"),
    (r"near cumulative .*?tiles lost (\d+)", "tiles_lost_total"),
    (r"draw list cumulative .*? lost (\d+) raw links .*?records lost (\d+)", "items_lost_total records_lost_total"),
)
LAND_COLUMNS = ["mission", "field", "phase", *(key for _, keys in LAND for key in keys.split())]


def terrain_windows(lines):
    """Last camera and window totals, bounded by one complete heartbeat."""
    mission = row = None
    for line in lines:
        if "==== AC3ext boot ====" in line:
            mission = row = None
        match = re.search(r"renderer mission id (-?\d+)", line)
        if match:
            mission = int(match[1])
            row = None
        field = FIELD.search(line)
        if field:
            row = dict(mission=mission, field=int(field[1]), phase=field[2])
        if row is None:
            continue
        for pattern, keys in LAND:
            match = re.search(pattern, line)
            if match:
                row.update(zip(keys.split(), map(int, match.groups())))
        if "pack reads/seeks " in line:
            if row.get("calls") and "tick" in row:
                yield row
            row = None


def windows(lines):
    last = None
    row = None
    for line in lines:
        if "==== AC3ext boot ====" in line:
            last = row = None
            continue
        match = FIELD.search(line)
        if match:
            field = int(match[1])
            row = dict(field=field, phase=match[2])
            totals = {}
            continue
        if row is None:
            continue
        match = NATIVE.search(line)
        if match:
            row.update(zip(COLUMNS[2:9], map(int, match.groups())))
            if row["words_saved"] != 10 * row["strip_quads"] or row["strip_quads"] > row["vu"]:
                raise ValueError(f"inconsistent strip counts at field {field}")
        match = COST.search(line)
        if match:
            key = {"view+draw":"build", "active submit":"active", "OT":"ot"}[match[1]]
            row[key + "_p95_ms"] = int(match[4])
        for prefix, separator, names in (*CUMULATIVE, *OPTIONAL):
            if prefix in line:
                data = line.split(prefix, 1)[1].strip()
                if separator:
                    data = data.replace(separator, "/")
                values = data.split("/")
                if len(values) != len(names.split()):
                    raise ValueError(f"short counter record at field {field}")
                totals.update(zip(names.split(), map(int, values)))
        if "pack reads/seeks " in line:
            if "vu" not in row or not REQUIRED.issubset(totals):
                last = row = None
                continue
            # A partial log may start mid-flight. Leave unknown deltas blank.
            if field in (0, 600) and last is None:
                row.update(totals)
            elif last and field == last[0] + 600:
                row.update({k: (v - last[1][k]) & 0xffffffff for k, v in totals.items() if k in last[1]})
            last = (field, totals)
            yield row
            row = None


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--terrain", action="store_true", help="camera, banks, fallbacks and mip activity per window")
    args = parser.parse_args()
    with args.log.open(errors="replace") as stream:
        rows = list(terrain_windows(stream) if args.terrain else windows(stream))
    if not rows:
        sys.exit("No matching complete renderer heartbeat in log")
    out = csv.DictWriter(sys.stdout, LAND_COLUMNS if args.terrain else COLUMNS)
    out.writeheader()
    out.writerows(rows)
