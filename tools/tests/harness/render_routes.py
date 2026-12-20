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
    ("render cumulative direct/buffered/borrowed words ", " software polygon/rect/line ",
     "direct buffered borrowed_words sw_polygon sw_rect sw_line"),
    ("geometry cumulative slow ops/model groups/light vertices/reused/terrain origins ", "",
     "dynamic_ops model_groups light_vertices reused origins"),
    ("geometry cumulative vectors/depths/cued vertices/general constants/vector arithmetic ", "",
     "vectors depths cued general arithmetic"),
)
KINDS = ("buffered cumulative control/poly/line/rect/copy/upload/read/state ", "",
         "buf_control buf_poly buf_line buf_rect buf_copy buf_upload buf_read buf_state")
COST = re.compile(r"flight (view\+draw|active submit|OT) n=(\d+) p50/95/99 floor ms "
                  r"\(32\+\) (\d+)/(\d+)/(\d+) peak us (\d+)")
COLUMNS = ("field phase vu ee strip_quads words_saved palette_moves memo_hits memo_misses "
           "build_p95_ms active_p95_ms ot_p95_ms").split()
for _, _, names in CUMULATIVE:
    COLUMNS.extend(names.split())


REQUIRED = set(COLUMNS[12:])
OPTIONAL = (
    KINDS,
    ("inline cumulative uploads/single/stream ", "", "inline_upload inline_single inline_stream"),
    ("image cumulative load/store/move/clear/busy ", "", "image_load image_store image_move image_clear image_busy"),
    ("terrain rescue cumulative near/detail/busy/patch bypass ", "", "rescue_near rescue_detail rescue_busy bypass"),
)
for _, _, names in OPTIONAL:
    COLUMNS.extend(names.split())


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
            if "buf_control" in totals:
                classified = sum(totals[k] for k in KINDS[2].split()) & 0xffffffff
                if classified != totals["buffered"]:
                    raise ValueError(f"inconsistent buffered counts at field {field}")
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
    args = parser.parse_args()
    with args.log.open(errors="replace") as stream:
        rows = list(windows(stream))
    if not rows:
        sys.exit("No complete D-K renderer heartbeat in log")
    out = csv.DictWriter(sys.stdout, COLUMNS)
    out.writeheader()
    out.writerows(rows)
