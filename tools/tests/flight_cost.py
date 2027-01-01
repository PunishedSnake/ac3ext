#!/usr/bin/env python3
"""What a tick of the flight costs a console's EE, by function, caches included.
With FRAME RATE 60, the default, a tick (33.4 ms) is two pictures and the
game's step; --set frame_rate=0 for one.

    flight_cost.py RAM.BIN VRAM.BIN [--revision REV] [--pictures 40] [--top 45]

PCSX2 has neither the EE's caches nor the wait for main memory, so a profile
taken there shows half of the bill at most. This builds the whole flight for
the host (the game's code, the GPU front end, the GS backend with host_gs's
stand-ins for the hardware), flies on from a dump and lets valgrind count
instructions and the misses of caches of the EE's size and shape: 16 KB for
code, 8 KB for data, 2 ways, 64 bytes a line. --revision builds a git
revision instead of the working tree; compare the two first lines.

The figures are an estimate, for ranking and for before and after:

- instructions are x86-64's, not the EE's, at one cycle each; a miss costs
  --miss cycles (40, about what a line from main memory takes);
- VU0's vertex work is counted as float code (game/platform/points.c), VU1 and the GS
  not at all; sound, the disc and the kernel are not in it;
- the scratchpad counts as memory, though it never misses;
- a way of the EE's caches in use by DMA or by the uncached segments behaves
  as on no PC. Only a PS2 decides.

The dumps (RAM_<field>.BIN, VRAM_<field>.BIN of golden_frames.py) are game
data and stay out of the repository. Needs gcc and valgrind on x86-64 Linux
and the PS2SDK's gs_*.h ($PS2SDK)."""
import argparse
import os
import random
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HOST = Path(__file__).resolve().parent / "host_gs"
CLOCK = 294912.0        # cycles a millisecond
# (no vectors: the EE's compiler makes none)
FLAGS = ["-std=gnu11", "-O2", "-fno-tree-vectorize", "-g", "-w", "-fno-pie", "-fno-strict-aliasing", "-ffunction-sections", "-fdata-sections",
         "-DAC3_NATIVE_PS2", "-DAC3_NO_LOG", "-DAC3_FIXED_RAM", "-DHOST_FLIGHT"]
# what the owner plays with (docs/HANDOFF.md)
SETTINGS = dict(widescreen=1, hires=1, subpixel=1, zbuffer=1, perspective=1, dither=1, filter=1, terrain_fade=1, view_distance=1, fixes=0,
                pressure=1, autolevel=1, controls=0, high_g=1, model_detail=1, texcache=0, terrain_variety=2, terrain_draw=1, mipmaps=1,
                ground_detail=1, far_detail=1, precision=1, native_batch=31, render_batch=127, smooth_sky=1, enemies=0)


def tree(revision, to):
    if revision:
        archive = subprocess.run(["git", "archive", revision, "game", "runtime"], cwd=ROOT, check=True, stdout=subprocess.PIPE).stdout
        subprocess.run(["tar", "-x", "-C", str(to)], input=archive, check=True)
    else:
        for part in ("game", "runtime"):
            shutil.copytree(ROOT / part, to / part)
    # (the renderer's stages in the game's code were once the EE's alone)
    for name in ("far_mesh.c", "far_terrain.c"):
        path = to / "game/logic/ports/exe_a" / name
        was = '#if defined(_EE) && defined(AC3_NATIVE_PS2)\n#include "ac3/emotion_pool.h"'
        if path.is_file() and was in path.read_text():
            path.write_text(path.read_text().replace(was, '#if 1\n#include "ac3/emotion_pool.h"', 1))
    # a revision that still had the PS1's coprocessor: what VU0 does for its
    # vertices as it was kept beside it (now game/platform/points.c has it)
    path = to / "game/platform/gte/gte_native.c"
    if not path.is_file():
        return
    stand_in = subprocess.run(["git", "show", f"{revision}:tools/tests/host_gs/vu0.c"], cwd=ROOT, check=True, stdout=subprocess.PIPE, text=True).stdout
    text = path.read_text()
    start = text.index("#else\nvoid gte_rtpt_group_fast(")
    path.write_text(text[:start] + stand_in + text[text.index("#endif", start):])


def build(src, out):
    sdk = Path(os.environ.get("PS2SDK", ""))
    shim = out / "shim"
    (shim / "ac3").mkdir(parents=True)
    for name in ("gs_gp.h", "gs_psm.h", "gs_privileged.h"):
        found = [p for p in (sdk / "common/include" / name, sdk / "ee/include" / name) if p.is_file()]
        if not found:
            sys.exit(f"{name} not found: set PS2SDK")
        (shim / name).write_text(found[0].read_text())
    (shim / "ac3/bit_scan.h").write_text(re.sub(r"\b_EE\b", "_EE_ASM", (src / "game/include/ac3/bit_scan.h").read_text()))   # (its plain C)
    game = ["-Igame", "-Igame/include", "-Iruntime/include"]
    ps2 = [*game, "-Igame/platform/ps2"]
    gpu = ["-D_EE", "-DAC3_GS", "-DAC3_GS_HIRES", "-include", str(HOST / "shim/hostpre.h"), f"-I{shim}", f"-I{HOST}/shim", *ps2, "-Iruntime/src"]
    jobs = [(p.relative_to(src), game) for p in sorted((src / "game").rglob("*.c"))
            if not any(d in ("ps2", "gte") for d in p.relative_to(src).parts[:-1])]
    jobs += [(Path("game/platform/ps2/gpu.c"), ps2), (Path("game/platform/ps2/settings_store.c"), [*ps2, f"-I{HOST}/shim"]),
             (Path("runtime/src/gpu.c"), gpu),
             (HOST / "flight.c", ps2), (HOST / "stubs.c", ["-I.", *ps2]),
             (HOST / "flight_renderer.c", ["-I.", *gpu])]
    if (src / "game/platform/ps2/emotion_pool.c").is_file():      # (its memory where DMA tags reach: stubs.c)
        jobs.append((Path("game/platform/ps2/emotion_pool.c"), ["-Dmemalign=host_low", "-Dfree=host_low_free", *ps2]))
    if (src / "runtime/src/gpu_raster.c").is_file():      # (until 24 December 2026: the PS1's GPU in C)
        jobs.append((Path("runtime/src/gpu_raster.c"), gpu))

    def one(job):
        path, flags = job
        obj = out / ("_".join(path.parts[-5:]).replace("/", "") + ".o")
        subprocess.run(["gcc", *FLAGS, *flags, "-c", str(path), "-o", str(obj)], cwd=src, check=True)
        return str(obj)

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        objects = list(pool.map(one, jobs))
    return link(objects, out / "flight")


def link(objects, exe):
    subprocess.run(["gcc", "-no-pie", "-Wl,--gc-sections", *[f for f in FLAGS if f.startswith("-fsanitize")], "-o", str(exe), *objects, "-lm"], check=True)
    return exe


def other_orders(out, count):
    """The same program linked in other orders. Where code and tables lie in the caches
    moves a figure by up to a millisecond: an average over some says what the code is worth."""
    objects, made = sorted(str(p) for p in out.glob("*.o")), []
    for seed in range(1, count):
        random.Random(seed).shuffle(objects)
        made.append(link(objects, out / f"flight{seed}"))
    return made


def table(graph, pictures, miss, top):
    text = subprocess.run(["callgrind_annotate", "--threshold=100", "--auto=no", "--show=Ir,I1mr,D1mr,D1mw", str(graph)],
                          check=True, capture_output=True, text=True).stdout
    number = r"\s*([\d,]+|\.)(?:\s*\([^)]*\))?"
    rows, total = {}, None
    for line in text.splitlines():
        m = re.match(number * 4 + r"\s+(\S.*)$", line)
        if not m:
            continue
        v = [0 if x == "." else int(x.replace(",", "")) / pictures for x in m.groups()[:4]]
        if "PROGRAM TOTALS" in m[5]:
            total = v
            continue
        name = re.sub(r"\s*\[.*\]$", "", m[5]).split(":")[-1]
        name = re.sub(r"'\d+$|\.(constprop|part|isra)\.\d+", "", name)
        if name == "(below main)" or name.startswith(("__libc_start", "0x")):
            continue
        row = rows.setdefault(name, [0] * 4)
        for i in range(4):
            row[i] += v[i]
    ms = lambda v: (v[0] + miss * sum(v[1:])) / CLOCK
    if top < 0:
        return ms(total)
    print(f"a tick: {ms(total):.2f} ms: {total[0] / 1e3:.0f}k instructions {total[0] / CLOCK:.2f} ms, "
          f"misses {miss * sum(total[1:]) / CLOCK:.2f} ms (code {total[1]:.0f}, reads {total[2]:.0f}, writes {total[3]:.0f})")
    if top:
        print("     ms   k instr     code   reads  writes  function")
    for name, v in sorted(rows.items(), key=lambda r: -ms(r[1]))[:top]:
        print(f"{ms(v):7.3f} {v[0] / 1e3:9.1f} {v[1]:8.0f} {v[2]:7.0f} {v[3]:7.0f}  {name}")


def lines(graph, pictures, miss, files, top):
    """The source lines that cost the most of the files named, calls left out."""
    names, cost, file, skip = {}, {}, None, False
    for row in open(graph):
        if row[:3] in ("fl=", "fi=", "fe="):
            m = re.match(r"\((\d+)\)(?: (.*))?", row[3:].strip())
            if m[2]:
                names[m[1]] = m[2]
            file = names[m[1]]
            at = 0 if row[1] == "l" else at
        elif row[:4] in ("cfi=", "cfl="):
            m = re.match(r"\((\d+)\)(?: (.*))?", row[4:].strip())
            if m[2]:
                names[m[1]] = m[2]
        elif row.startswith("calls="):
            skip = True
        elif row[0].isdigit() or row[0] in "+-*":
            w = row.split()
            at = at if w[0] == "*" else at + int(w[0]) if w[0][0] in "+-" else int(w[0])
            if not skip and any(f in file for f in files):
                v = [int(x) for x in w[1:]] + [0] * 9
                c = cost.setdefault((file.split("/")[-1], at), [0] * 4)
                for i, x in enumerate((v[0], v[3], v[4], v[5])):      # Ir I1mr D1mr D1mw of Ir Dr Dw I1mr D1mr D1mw ..
                    c[i] += x
            skip = False
    text = {p.name: p.read_text(errors="replace").split("\n") for f in files for p in ROOT.rglob(f"*{f}*") if p.suffix in (".c", ".h")}
    for (f, n), v in sorted(cost.items(), key=lambda r: -(r[1][0] + miss * sum(r[1][1:])))[:top]:
        row = text.get(f, [])
        print(f"{(v[0] + miss * sum(v[1:])) / pictures / CLOCK:7.3f} {v[0] / pictures / 1e3:8.1f} {v[1] / pictures:6.0f} {v[2] / pictures:6.0f} {v[3] / pictures:6.0f}  {f}:{n}: {row[n - 1].strip()[:110] if n <= len(row) else ''}")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dumps", type=Path, nargs="+", metavar="RAM.BIN VRAM.BIN", help="one or more pairs")
    p.add_argument("--revision")
    p.add_argument("--pictures", type=int, default=40)
    p.add_argument("--warm", type=int, default=200, help="pictures flown before the count (the caches and pages of a flight fill; default 200)")
    p.add_argument("--miss", type=float, default=40)
    p.add_argument("--top", type=int, default=45)
    p.add_argument("--orders", type=int, default=1, help="link the program in this many orders and give the average, without the functions")
    p.add_argument("--lines", action="append", default=[], metavar="FILE", help="also the source lines of this file that cost the most")
    p.add_argument("--flags", default="", help='extra compiler flags, to try them: --flags="-Os"')
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG)")
    p.add_argument("--strays", action="store_true", help="no costs: which lines read or write guest addresses that are neither RAM nor scratchpad")
    a = p.parse_args()
    FLAGS += a.flags.split()
    if a.strays:
        FLAGS = [f for f in FLAGS if f != "-DAC3_FIXED_RAM"] + ["-DMEM_STRAYS"]
    if len(a.dumps) % 2:
        p.error("pairs of a RAM and a VRAM dump")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        (tmp / "src").mkdir()
        (tmp / "out").mkdir()
        tree(a.revision, tmp / "src")
        exe = build(tmp / "src", tmp / "out")
        others = other_orders(tmp / "out", a.orders)
        settings = {**SETTINGS, **dict(s.split("=", 1) for s in a.set)}
        (tmp / "cfg").write_text("".join(f"{k}={v}\n" for k, v in settings.items()))
        for ram, vram in zip(a.dumps[::2], a.dumps[1::2]):
            print(f"== {ram}")
            if a.strays:
                run = subprocess.run(["setarch", "-R", str(exe), str(ram.resolve()), str(vram.resolve()), str(a.warm), str(a.pictures)],
                                     env=dict(os.environ, CFG=str(tmp / "cfg")), stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
                for row in run.stdout.splitlines():
                    m = re.match(r"stray (0x[0-9a-f]+) (.*)", row)
                    if m:
                        at = subprocess.run(["addr2line", "-fie", str(exe), hex(int(m[1], 16) - 1)], capture_output=True, text=True).stdout.split("\n")
                        chain = [f"{at[i]} {at[i + 1].split('/')[-1]}" for i in range(0, len(at) - 1, 2) if not at[i].startswith("mem_")]
                        print(f"  {m[2]}: {' < '.join(chain[:3])}")
                if run.returncode:
                    print(f"  the flight stopped: {run.returncode}")
                continue
            def fly(program):
                graph = tmp / f"graph_{program.name}"
                run = ["valgrind", "--tool=callgrind", "--cache-sim=yes", "--I1=16384,2,64", "--D1=8192,2,64", "--LL=262144,8,64",
                       f"--callgrind-out-file={graph}", str(program), str(ram.resolve()), str(vram.resolve()), str(a.warm), str(a.pictures)]
                # (fixed addresses: the program maps the PS2's register areas itself)
                done = subprocess.run(["setarch", "-R", *run], env=dict(os.environ, CFG=str(tmp / "cfg")), stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
                if done.returncode:
                    sys.exit(f"the flight stopped: {done.returncode}")
                return graph, done.stdout
            if a.orders > 1:
                with ThreadPoolExecutor(os.cpu_count()) as pool:
                    each = [table(graph, a.pictures, a.miss, -1) for graph, _ in pool.map(fly, [exe, *others])]
                print(f"a tick: {sum(each) / len(each):.2f} ms on average of {len(each)} orders, {min(each):.2f} to {max(each):.2f}", flush=True)
                continue
            graph, said = fly(exe)
            print(said, end="")
            table(graph, a.pictures, a.miss, a.top)
            if a.lines:
                lines(graph, a.pictures, a.miss, a.lines, a.top)
