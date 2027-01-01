"""Run prebuilt TEST_SCRIPT ELFs in separate temporary copies of the game."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
GOLD = HERE.parent / "golden_frames.py"
SCENES = {"turn": 7300, "dive": 7100, "fire": 7900, "legacy": 6860}
DEFAULT_SCENES = tuple(SCENES)
SCENES.update(start=6800, river=6700, mesa=6500, city=6300, gorge=6500)
LEGACY = "terrain_variety mipmaps far_detail".split()
# Settings that were switches of the renderer until 1 January 2027. A build
# from before then needs them at what is now built in.
RETIRED = dict(texcache=1, emotion_pool=15, renderer_stages=8191, renderer_policy=255, layer_rules=15, native_batch=31, render_batch=127, render_recovery=0)


def settings(scene, distance, *extra, mission=None):
    cfg = dict(line.split("=", 1) for line in (HERE/"user.cfg").read_text().splitlines()
               if "=" in line and not line.startswith("#"))
    cfg.update({k: str(v) for k, v in RETIRED.items()}, language="0", language_menu="0", view_distance=str(int(distance == "extended")))
    if mission is not None:
        cfg["research_mission"] = str(mission + 1)
    if scene == "legacy":
        cfg.update({k: "0" for k in LEGACY}, view_distance="0")
    for pairs in extra:
        cfg.update(pair.split("=", 1) for pair in pairs)
    return [arg for k, v in cfg.items() for arg in ("--set", k+"="+v)]


def validate(out, field, *, mission=None):
    log = (out/"pcsx2.log").read_text(errors="replace")
    if (out/"AC3LOG.TXT").exists():
        log += "\n" + (out/"AC3LOG.TXT").read_text(errors="replace")
    if mission is not None:
        loaded = re.findall(r"renderer mission id (-?\d+)", log)
        if not loaded or any(int(msn) != mission for msn in loaded):
            raise ValueError(f"unconfirmed mission {mission} in {out}")
    for name, row in (("tile victims", r"tile victims: .* bad [1-9]"), ("emotion pool", r"emotion pool: live [^\n]*?bad [1-9]"),
                      ("post reuse", r"post reuse/busy \d+/[1-9]"), ("draw lists", r"layers: heads peak [^\n]*?(?:lost|fallback|full lists) [1-9]"),
                      ("draw loss", r"(?:draw list cumulative pictures |layer order: |near cumulative )[^\n]*?(?:lost|excess tiles) [1-9]"),
                      ("mip memo", r"terrain mip memo checked \d+ bad [1-9]"), ("compact pages", r"adaptive: [^\n]* bad [1-9]"),
                      ("terrain caches", r"(?:near|terrain detail) cumulative .*? bad [1-9]"),
                      ("mip levels", r"mip (?:reuse )?check: [^\n]*(?:\blevel(?: \d+)? differs\b|\b[1-9]\d* stale\b)")):
        if re.search(row, log):
            raise ValueError(f"{name}: a check failed in {out}")
    if re.search(r"FATAL|gs check:|\b[1-9]\d* differ\b", log):
        raise ValueError(f"runtime check failed in {out}")
    for name, size in (("RAM", 2097152), ("VRAM", 1048576)):
        if (out/f"{name}_{field}.BIN").stat().st_size != size:
            raise ValueError(f"short {name} dump in {out}")
    targets = sorted(out.glob(f"TARGET_{field}_*.BIN"))
    if not targets:
        raise ValueError(f"missing targets in {out}")
    for file in targets:
        if file.stat().st_size < 8:
            raise ValueError(f"short target header {file}")
        with file.open("rb") as f:
            magic,w,h = struct.unpack("<4sHH", f.read(8))
        if magic != b"AC3T" or not w*h or file.stat().st_size != 16+2*w*h:
            raise ValueError(f"invalid target {file}")
    return [f.name for f in targets]


def run_pair(args):
    game = Path(os.environ["AC3_GAME"]).resolve(strict=True)
    emulator = Path(os.environ["AC3_PCSX2"]).resolve(strict=True)
    if not os.access(emulator/"AppRun" if emulator.is_dir() else emulator, os.X_OK):
        raise ValueError("PCSX2 executable missing")
    if not os.environ.get("DISPLAY") and not shutil.which("Xvfb"):
        raise ValueError("install Xvfb or provide DISPLAY")
    if not (game/"DISC1.BIN").is_file() or not (game/"ACE3.BIN").is_file():
        raise ValueError("AC3_GAME must point to a prepared game folder")
    root = args.out.resolve()
    if root == game or game in root.parents:
        raise ValueError("output must be outside AC3_GAME")
    root.mkdir(parents=True, exist_ok=False)
    bad = []
    for scene in args.scene or DEFAULT_SCENES:
        fields = args.fields or [SCENES[scene]]
        script = HERE/"scripts"/("TESTPAD_" + ("thr2" if scene=="legacy" else scene) + ".txt")
        targets = []
        for label, elf, own in (("base", args.base, args.set_base), ("candidate", args.candidate, args.set_candidate)):
            overrides = settings(scene, args.distance, args.set, own, mission=args.mission_id)
            out = root/scene/label
            out.mkdir(parents=True)
            with tempfile.TemporaryDirectory(dir=root) as tmp:
                work = Path(tmp)/"game"
                shutil.copytree(game, work)
                subprocess.run([sys.executable,GOLD,"run","--game",work,"--pcsx2",emulator,
                                "--script",script,"--fields",",".join(map(str, fields)),"--elf",elf.resolve(),
                                "--out",out,"--timeout",str(args.timeout),*overrides], check=True)
            (out/"elf.sha256").write_text(hashlib.sha256(elf.read_bytes()).hexdigest()+"\n")
            (out/"overrides.txt").write_text("\n".join(overrides[1::2])+"\n")
            targets.append([name for field in fields for name in validate(out, field, mission=args.mission_id)])
        result = subprocess.run([sys.executable,GOLD,"compare",root/scene/"base",root/scene/"candidate",
                                 "--tolerance","0","--threshold","0"])
        # Pictures-only still requires identical target sets and full mask planes.
        files = [f"VRAM_{field}.BIN" for field in fields] + targets[0]
        if not args.pictures:
            files.extend(f"RAM_{field}.BIN" for field in fields)
        if (result.returncode and not args.pictures) or targets[0]!=targets[1] or any(
                (root/scene/"base"/f).read_bytes() != (root/scene/"candidate"/f).read_bytes()
                for f in files):
            bad.append(scene)
    if bad:
        raise ValueError("review differences in "+", ".join(bad))


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("base","candidate","out"):
        p.add_argument(name, type=Path)
    p.add_argument("--scene", action="append", choices=SCENES)
    p.add_argument("--fields", type=lambda s: [int(f) for f in s.split(",")],
                   help="override one scene with up to 64 increasing field labels, comma separated")
    p.add_argument("--mission-id", type=int, help="internal renderer mission id from AC3LOG, both scripted builds must confirm the load")
    p.add_argument("--distance", choices=("extended","normal"), default="extended",
                   help="enhanced scenes only: VIEW DISTANCE")
    p.add_argument("--pictures", action="store_true",
                   help="targets and VRAM only: RAM differs where one side writes packets and the other records")
    for name, what in (("--set", "both sides"), ("--set-base", "the first"), ("--set-candidate", "the second")):
        p.add_argument(name, action="append", default=[], metavar="KEY=VALUE", help="a setting (AC3EXT.CFG) for " + what)
    p.add_argument("--timeout", type=int, default=600)
    try:
        args = p.parse_args()
        if args.mission_id is not None and not 0 <= args.mission_id < 60:
            p.error("mission id must be in 0..59")
        if args.fields and (len(args.scene or []) != 1 or len(args.fields)>64 or
                            args.fields != sorted(set(args.fields)) or args.fields[0]<0):
            p.error("--fields requires one scene and 1..64 increasing nonnegative fields")
        run_pair(args)
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as e:
        sys.exit(str(e))
