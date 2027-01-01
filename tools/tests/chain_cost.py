#!/usr/bin/env python3
"""The whole rendering chain on one clock: the EE, the DMA controller and VIF1, VU1, the GS.

    chain_cost.py RAM.BIN VRAM.BIN [RAM.BIN VRAM.BIN ...] [--pictures 12] [--warm 200]
                  [--set KEY=VALUE ...] [--labels] [--seen] [--plan N] [--fence] [--no-ee]

Neither PCSX2 nor a count of primitives says which part of the machine a
picture waits for. This flies a flight on from the dumps as flight_cost.py
does, writes down every DMA chain it sends, with its data, and
 - takes the EE's time up to each chain from valgrind, with flight_cost.py's
   costs (one cycle an instruction, --miss cycles a cache miss);
 - runs the chains through host_gs/chain_cost.c: a VIF1 that unpacks, a VU1
   that executes the real microprograms with their stalls, and the GS of
   harness/gs_cost.c, fed by both paths;
 - lets the two halves run as the game lets them: the EE goes on while a chain
   is on its way, and waits when all the packet buffers are in use.

It prints what each unit has to do in a tick of 33.4 ms (two pictures with
FRAME RATE 60), who waits for whom, how long a tick would take with nothing but
work in it, and how the same pictures do on a television's clock, where a
finished one waits for the blank. Also what PCSX2 hides: words of VU1's memory
written over while PATH1 or a running program still needs them.

--labels: VU1's time by the labels of its programs. --seen: how much of its work
on the world ends in a pixel that is seen. Two plans can be tried: --plan N draws
the kept world once in each of N bands of the screen and gives every kick to the
GS N times (EDGE SMOOTHING with nothing transformed twice; N = its samples);
--fence puts back the wait for VU1 and the GS that stood before every flip.

The limits: see chain_cost.c and gs_cost.py. Everything left out (the bus
shared by the EE and the DMA, page breaks, CLUT loads) makes a PS2 slower,
not faster. The dumps are game data and stay out of the repository. Needs
gcc, valgrind, PS2DEV and PS2SDK.
"""
import argparse
import math
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import flight_cost as fc

CLOCK = 294912.0                        # EE cycles a millisecond
TICK = 33.37                            # two fields
BUFFERS = 5                             # gs_core.c, PKTS
PLACES = {"tris": 0, "far": "VU_FAR_PROG", "mesh": "VU_MESH_PROG", "land": "VU_LAND_PROG", "clip": "VU_CLIP_PROG"}


def assemble(source, to):
    """A VU1 program's instructions, in the file to.bin"""
    tools, obj, blob = Path(os.environ.get("PS2DEV", "")), to.with_suffix(".o"), to.with_suffix(".bin")
    to.parent.mkdir(exist_ok=True)
    subprocess.run([str(tools / "dvp/bin/dvp-as"), "-o", str(obj), str(source)], check=True)
    subprocess.run([str(tools / "ee/bin/mips64r5900el-ps2-elf-objcopy"), "-O", "binary", "-j", ".vutext", str(obj), str(blob)], check=True)
    return blob


def programs(tmp):
    """The VU1 programs assembled: [(file, place, {address: label})]"""
    bin_dir, made = Path(os.environ.get("PS2DEV", "")) / "dvp/bin", []
    text = (fc.ROOT / "runtime/src/gs/gs_vu1.c").read_text()
    for name, place in PLACES.items():
        blob = assemble(fc.ROOT / f"runtime/src/vu/vu1_{name}.vsm", tmp / f"vu1_{name}")
        names = subprocess.run([str(bin_dir / "dvp-nm"), str(blob.with_suffix(".o"))], check=True, capture_output=True, text=True).stdout
        at = place if isinstance(place, int) else int(re.search(rf"#define {place}\s+(\d+)", text)[1])
        made.append((blob, at, {at + int(a, 16) // 8: n for a, n in re.findall(r"^(\w+) [tT] ([a-z]\w*)$", names, re.M)}))
    return made


def figures(row):
    """'name key value key value ..' as a dictionary"""
    w = row.split()
    return {k: float(v) for k, v in zip(w[0::2], w[1::2])}


def ee_times(graph, miss):
    """What the EE did between two notes, in ms: callgrind's parts, in order"""
    parts = sorted(graph.parent.glob(graph.name + ".*"), key=lambda p: int(p.name.rsplit(".", 1)[1]))
    out = []
    for p in parts:
        text = p.read_text()
        events = re.search(r"^events: (.*)$", text, re.M)[1].split()
        total = re.search(r"^(?:totals|summary): (.*)$", text, re.M)[1].split()
        v = dict(zip(events, map(int, total)))
        out.append((v.get("Ir", 0) + miss * (v.get("I1mr", 0) + v.get("D1mr", 0) + v.get("D1mw", 0))) / CLOCK)
        p.unlink()
    return out


FIELD = 16.683


def together(ticks, fence=False, clock=False, repeat=1):
    """Ticks one after another: [[(ee ms up to it, chain ms, kind), ..., (ee ms, None, moment)], ...] ->
    {"tick", "ee_wait", "vif_idle": ms a tick; "pictures", "behind": with a television's clock}.
    Moments: "P" a picture is to be shown, "A" the lists of another begin. The EE waits for the packet
    buffer it writes next, and at either moment until the last picture but one is drawn: its flip has
    its turn in the queue, and its lists are written over (gs_display.c, gsb_acquire_picture).
    fence: until 1 January 2027 it waited at P for the last one too, VU1, GS and all. With the clock a
    picture is shown at the first blank after it is done, the next one's chains wait for that, and the
    EE starts none before its field."""
    now = free = wait = idle = hold = 0.0
    ends, until, newest, done, shown = [], [0.0] * BUFFERS, None, [0.0, 0.0], [0, 0]
    for tick in ticks * repeat:
        for ee, chain, kind in tick:
            fresh = chain is not None and kind & 255 < BUFFERS and (newest is None or kind & 255 == (newest + 1) % BUFFERS)
            blocked = until[kind & 255] if fresh else 0.0
            if fresh:
                newest = kind & 255
            now += ee
            if kind in ("P", "A"):
                done[-1] = max(done[-1], free)
                blocked = done[-1] if fence and kind == "P" else done[-2]
                if clock and kind == "P" and not fence:
                    blocked = max(blocked, shown[-1] * FIELD)
            if blocked > now:
                wait += blocked - now
                now = blocked
            if kind == "P":
                if clock:
                    now = max(now, (len(done) - 2) * FIELD)
                    shown.append(max(math.ceil(max(done[-1], now if fence else 0.0) / FIELD - 1e-9), shown[-1] + 1))
                    hold = shown[-1] * FIELD
                done.append(0.0)
            if chain is None:
                continue
            start = max(now, free, hold)
            idle += max(0.0, start - free)
            free = start + chain
            if kind & 255 < BUFFERS:
                until[kind & 255] = free
        ends.append(now)
    half, n, pictures = len(ends) // 2, len(ends), len(done) - 2     # (the first ones fill the pipe)
    return {"tick": (ends[-1] - ends[half - 1]) / (n - half) if half else ends[-1] / n, "ee_wait": wait / n, "vif_idle": idle / n,
            "pictures": pictures, "behind": max(0.0, now / FIELD - pictures)}


def planned(ticks, chains):
    """a flight's ticks with the chains of a plan: the kept world's time is in the first short packet after it"""
    rest, out, newest = iter(chains), [], None
    for tick in ticks:
        out.append([])
        for ee, chain, kind in tick:
            buffer = 255 if chain is None else kind & 255
            fresh = chain is not None and buffer < BUFFERS and (newest is None or buffer == (newest + 1) % BUFFERS)
            if fresh:
                newest = buffer
            gone = buffer < BUFFERS and (kind >> 8 or not fresh)
            out[-1].append((ee, chain if chain is None else 0.0 if gone else next(rest)["ms"], kind))
    return out


def bar(ms, width=40):
    n = round(ms / TICK * width)
    return "#" * min(n, width) + "." * (width - min(n, width)) + ("!" if n > width else "")


def measure(exe, model, vu, ram, vram, tmp, a, settings):
    cfg, chain, graph = tmp / "cfg", tmp / "chain", tmp / "graph"
    cfg.write_text("".join(f"{k}={v}\n" for k, v in settings.items()))
    env = dict(os.environ, CFG=str(cfg), CHAIN_TO=str(chain))
    run = ["setarch", "-R", str(exe), str(ram.resolve()), str(vram.resolve()), str(a.warm), str(a.pictures)]
    done = subprocess.run(run, env=env, stdout=subprocess.PIPE, text=True)
    if done.returncode:
        sys.exit(f"the flight stopped: {done.returncode}\n{done.stdout[-300:]}")
    said = done.stdout.strip().splitlines()[-1]
    def run_model(*options):
        return subprocess.run([str(model), str(chain), *[f"{p}={at}" for p, at, _ in vu], *options], env=dict(os.environ, PLACES="1"), check=True, capture_output=True, text=True).stdout
    out = run_model()
    plan = run_model(f"--bands={a.plan}", f"--samples={a.plan}").splitlines() if a.plan else []
    seen = [row for row in run_model("--seen").splitlines() if row.startswith("seen ")] if a.seen else []
    chain.unlink()
    chains, places, rest = [], {}, {"programs": {}, "gs": {}, "risk": []}
    for row in out.splitlines():
        if row.startswith(("chain ", "moment ")):
            chains.append(figures(row))
        elif row.startswith("place "):
            places[int(row.split()[1])] = float(row.split()[2])
        elif row.startswith("program "):
            _, name, tail = row.split(" ", 2)
            rest["programs"][name.removesuffix(".bin")] = figures(tail)
        elif row.startswith("gs "):
            m = re.match(r"gs (.+?) (ms .*)$", row)
            rest["gs"][m[1]] = figures(m[2])
        elif row.startswith("risk ") and ": 0 words" not in row:
            rest["risk"].append(row[5:])
        elif row.startswith("bands"):
            rest["bands"] = figures(row[6:])
        elif row.startswith("ticks "):
            rest["sum"] = figures(row)
    if seen:
        rest["seen"] = figures(seen[0][5:])
    if plan:
        rest["plan"] = figures([row for row in plan if row.startswith("ticks ")][0])
    if not a.no_ee:
        run = ["setarch", "-R", "valgrind", "--tool=callgrind", "--cache-sim=yes", "--I1=16384,2,64", "--D1=8192,2,64", "--LL=262144,8,64", f"--callgrind-out-file={graph}", *run[2:]]
        env["CHAIN_MARKS"] = "1"                                                    # (writing the chains down would be counted, and spoil the cache)
        del env["CHAIN_TO"]
        subprocess.run(run, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
        parts = ee_times(graph, a.miss)
        ticks, i = [], 0
        for n in range(1, a.pictures + 1):
            i += 1                                                                  # (the part before the tick's note belongs to the tick before)
            mine = [c for c in chains if c.get("chain", c.get("moment")) == n]
            ticks.append([(parts[i + k], c["ms"], int(c["kind"])) if "ms" in c else (parts[i + k], None, "P" if c["what"] else "A") for k, c in enumerate(mine)])
            i += len(mine)
            ticks[-1].append((parts[i] if i < len(parts) else 0.0, None, ""))
        rest["ee"] = sum(e for t in ticks for e, _, _ in t) / len(ticks)
        rest["ticks"] = ticks
        rest["free"], rest["clock"] = together(ticks, a.fence), together(ticks, a.fence, True, 3)
        if plan:
            rest["plan_clock"] = together(planned(ticks, [figures(row) for row in plan if row.startswith("chain ")]), a.fence, True, 3)
    return said, rest, places


def show(name, said, r, places, vu, labels):
    s = r["sum"]
    print(f"== {name}\n{said}")
    rows = []
    if "ee" in r:
        rows.append(("EE", r["ee"], "the game's step and the building of both pictures"))
    rows += [("chain", s["wall"], "VIF1's list from its start to the GS's last pixel"), ("  DMA", s["dma"], f"{s['qwords']:.0f} quadwords, {s['tags']:.0f} tags"),
             ("  VIF1", s["vif"], "unpacking"), ("  VU1", s["vu"], f"{s['calls']:.0f} calls, {s['kicks']:.0f} kicks"), ("  GS", s["gs"], "a lower bound")]
    for what, ms, why in rows:
        print(f"  {what:7s} {ms:6.2f} ms {bar(ms)} {why}")
    print(f"  VIF1 waits {s['vif_wait_vu']:.2f} ms for VU1, {s['vif_wait_gs']:.2f} for the GS; VU1 stands still for {s['vu_idle']:.2f}")
    if "ee" in r:
        f, c = r["free"], r["clock"]
        print(f"  a tick without a pause: {f['tick']:.2f} ms; the EE waits {f['ee_wait']:.2f}, VIF1 has nothing for {f['vif_idle']:.2f}")
        print(f"  on a television's clock: {c['behind']:.1f} pictures behind after {c['pictures']}")
    print("  VU1: " + "; ".join(f"{n[4:]} {p['busy']:.2f} ms, {p['runs']:.0f} runs ({p['kick']:.2f} waiting to kick, {p['hazard'] + p['divide']:.2f} in stalls)" for n, p in r["programs"].items()))
    print("  GS: " + "; ".join(f"{n} {g['ms']:.2f} ms, {g['pixels'] / 1e6:.2f}M pixels, {g['tris'] + g['sprites']:.0f} primitives" for n, g in r["gs"].items()))
    if "seen" in r:
        v = r["seen"]
        print(f"  VU1 on one pass of the world: {v['all']:.2f} ms, {v['seen']:.2f} of it for runs with a pixel that is seen, {v['hidden']:.2f} for hidden ones, {v['nothing']:.2f} for runs that draw nothing")
    if "plan" in r:
        v = r["plan"]
        print(f"  planned: chain {v['wall']:.2f} ms, VU1 {v['vu']:.2f}, GS {v['gs']:.2f}" + (f"; {r['plan_clock']['behind']:.1f} pictures behind after {r['plan_clock']['pictures']}" if "plan_clock" in r else ""))
    for row in r["risk"]:
        print(f"  A PS2 WOULD DIFFER: {row}")
    b = r["bands"]
    print(f"  VU1's programs without their waits {b['0']:.2f} ms; each repeated in the bands of the screen it reaches: " + ", ".join(f"{k} bands {b[k]:.2f}" for k in ("2", "3", "4", "8")))
    if labels:
        by = {}
        for blob, at, names in vu:
            size = blob.stat().st_size // 8
            label = blob.stem[4:]
            for pc in range(at, at + size):
                if pc in names and not names[pc].startswith("vu1_"):
                    label = f"{blob.stem[4:]}:{names[pc]}"
                by[label] = by.get(label, 0.0) + places.get(pc, 0.0)
        print("  VU1 by label: " + ", ".join(f"{k} {v:.2f}" for k, v in sorted(by.items(), key=lambda x: -x[1])[:16]))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN")
    p.add_argument("--pictures", type=int, default=12, help="ticks measured")
    p.add_argument("--warm", type=int, default=200)
    p.add_argument("--miss", type=float, default=40)
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG)")
    p.add_argument("--labels", action="store_true", help="VU1's time by label")
    p.add_argument("--seen", action="store_true", help="how much of VU1's work on the world is seen")
    p.add_argument("--plan", type=int, default=0, metavar="N", help="try N bands with every kick given N times")
    p.add_argument("--fence", action="store_true", help="the EE waits for VU1 and the GS before every flip, as it did until 1 January 2027")
    p.add_argument("--no-ee", action="store_true", help="without valgrind: seconds, not minutes")
    a = p.parse_args()
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        (tmp / "src").mkdir()
        (tmp / "out").mkdir()
        fc.tree(None, tmp / "src")
        exe = fc.build(tmp / "src", tmp / "out")
        model = tmp / "chain_cost"
        subprocess.run(["gcc", "-O2", "-o", str(model), str(fc.HOST / "chain_cost.c"), "-lm"], cwd=fc.ROOT, check=True)
        vu = programs(tmp)
        settings = {**fc.SETTINGS, **dict(s.split("=", 1) for s in a.set)}
        for ram, vram in zip(a.dumps[::2], a.dumps[1::2]):
            said, r, places = measure(exe, model, vu, ram, vram, tmp, a, settings)
            show(f"{ram.parent.parent.name} {ram.stem}", said, r, places, vu, a.labels)


if __name__ == "__main__":
    main()
