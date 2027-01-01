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
LEGACY = "texcache terrain_variety mipmaps far_detail".split()


def settings(scene, distance, batch=None, native=None, *, mips=None, sky=0, pool=None, stages=None, policy=None, recovery=None, mission=None, cache=None, layers=None, require_mip_room=False, require_post_reuse=False):
    cfg = dict(line.split("=", 1) for line in (HERE/"user.cfg").read_text().splitlines()
               if "=" in line and not line.startswith("#"))
    cfg.update(language="0", language_menu="0", view_distance=str(int(distance == "extended")))
    if batch is not None:
        cfg.update(render_batch=str(batch), smooth_sky="0", texcache="0", mipmaps="1",
                   terrain_variety="2", far_detail="1",
                   ground_detail="0" if scene == "legacy" else "1")
    if policy is not None:
        cfg["renderer_policy"] = str(policy)
    if stages is not None:
        cfg["renderer_stages"] = str(stages)
    if pool is not None:
        cfg["emotion_pool"] = str(pool)
    if layers is not None:
        cfg["layer_rules"] = str(layers)
    if cache is not None:
        cfg["texcache"] = str(cache)
    if mission is not None:
        cfg["research_mission"] = str(mission + 1)
    if native is not None:
        cfg["native_batch"] = str(native)
    if recovery is not None:
        cfg["render_recovery"] = str(recovery)
    if mips is not None:
        cfg["mipmaps"] = str(mips)
    if batch is not None:
        cfg["smooth_sky"] = str(sky)
    if require_mip_room or require_post_reuse:
        post = "1" if require_post_reuse else "0"
        cfg.update(hires="1", edge_smoothing="1", bloom=post, light_shafts=post, motion_blur="0",
                   ground_detail="1", mipmaps="1")
    if scene == "legacy":
        cfg.update({k: "0" for k in LEGACY}, view_distance="0")
    return [arg for k, v in cfg.items() for arg in ("--set", k+"="+v)]


def validate(out, field, batch=None, native=None, *, mips=None, sky=0, pool=None, stages=None, policy=None, recovery=None, mission=None, cache=None, layers=None, require_compact=False, require_trails=False, require_mip_room=False, require_post_reuse=False):
    log = (out/"pcsx2.log").read_text(errors="replace")
    if (out/"AC3LOG.TXT").exists():
        log += "\n" + (out/"AC3LOG.TXT").read_text(errors="replace")
    if policy is not None:
        applied = re.findall(r"settings: renderer_policy (\d+)\b", log)
        if not applied or any(mask != str(policy) for mask in applied):
            raise ValueError(f"unconfirmed renderer_policy {policy} in {out}")
        if re.search(r"tile victims: .* bad [1-9]", log):
            raise ValueError(f"victim verification failed in {out}")
    if stages is not None:
        applied = re.findall(r"settings: renderer_stages (\d+)\b", log)
        if not applied or any(mask != str(stages) for mask in applied):
            raise ValueError(f"unconfirmed renderer_stages {stages} in {out}")
        rows = re.findall(r"render stages: sampled (\d+) bounds hits/scans (\d+)/(\d+) near (\d+) "
                          r"priority (\d+) post reuse/busy (\d+)/(\d+)\b", log)
        if ((stages and not rows) or len(rows) != log.count("render stages:") or
                any(int(r[6]) or (int(r[5]) and not stages & 32) for r in rows)):
            raise ValueError(f"incomplete stage counters or unsafe post reuse in {out}")
        for bit, label in ((8, "terrain edge: hits"), (16, "land probe: views"), (64, "cloud samples: puffs"),
                           (128, "emotion clock: waits"), (256, "terrain pair: pairs"), (512, "horizon: views"),
                           (1024, "pool census: peaks work/mip/land/disc"), (2048, "trace sample: frame"), (4096, "tile shadow: loans")):
            if stages & bit and not re.search(rf"{label} \d+\b", log):
                raise ValueError(f"missing {label} counters in {out}")
        if require_post_reuse and stages & 32 and not any(int(r[5]) for r in rows):
            raise ValueError(f"no post reuse in {out}")
    if pool is not None:
        applied = re.findall(r"settings: emotion_pool (\d+)\b", log)
        if not applied or any(mask != str(pool) for mask in applied):
            raise ValueError(f"unconfirmed emotion_pool {pool} in {out}")
        if pool & 1:
            rows = re.findall(r"emotion pool: live [^\n]*?opens (\d+) [^\n]*?bad (\d+)\b", log)
            if (not rows or len(rows) != log.count("emotion pool: live ") or
                    not any(int(n) for n, _ in rows) or any(int(bad) for _, bad in rows)):
                raise ValueError(f"missing or invalid Emotion Pool counters in {out}")
        if pool & 2:
            rows = re.findall(r"emotion cache: asks (\d+) [^\n]*?forced (\d+)\b", log)
            if (not rows or len(rows) != log.count("emotion cache: asks ") or
                    not any(int(n) for n, _ in rows) or any(int(forced) for _, forced in rows)):
                raise ValueError(f"missing cost policy activity or forced eviction in {out}")
        if pool & 12:
            observed = re.findall(r"emotion terrain: pictures (\d+) paused \d+ untracked \d+ peak us \d+\b", log)
            if not observed or (mips == 1 and not any(map(int, observed))):
                raise ValueError(f"missing terrain observations in {out}")
        if pool & 4 and not re.search(r"emotion levels: [^\n]*?broad batches \d+\b", log):
            raise ValueError(f"missing terrain level counters in {out}")
        if pool & 8 and any(not re.search(rf"emotion forecast: lead {h} useful \d+ unused \d+ missed \d+\b", log)
                            for h in (3, 6, 15)):
            raise ValueError(f"incomplete terrain forecast counters in {out}")
    if layers is not None:
        applied = re.findall(r"settings: layer_rules[ \t]+(\S+)", log)
        if not applied or any(mask != str(layers) for mask in applied):
            raise ValueError(f"unconfirmed layer_rules {layers} in {out}")
        # A mask alone doesn't prove we reached flight. Require its heartbeat.
        counts = re.findall(r"layers: heads peak \d+ resizes \d+ tick runs peak \d+ held \d+ "
                            r"lost (\d+) native lost (\d+) local fallback (\d+) model peak \d+ full lists (\d+)\b", log)
        if not counts or len(counts) != log.count("layers: heads peak"):
            raise ValueError(f"missing or partial flight layer counters in {out}")
        if any(int(n) for row in counts for n in row) or re.search(
                r"(?:draw list cumulative pictures |layer order: |near cumulative )[^\n]*?(?:lost|excess tiles) [1-9]", log):
            raise ValueError(f"draw loss or layer fallback in {out}")
    if require_trails:
        rows = re.findall(r"trail lines: tested (\d+) fallback (\d+) legacy (\d+)\b", log)
        if layers is None or not rows or len(rows) != log.count("trail lines:") or len(rows) != len(counts):
            raise ValueError(f"missing or partial trail counters in {out}")
        active = 2 if layers & 16 else 0
        if not any(int(r[active]) for r in rows) or any(int(r[1]) or int(r[2-active]) for r in rows):
            raise ValueError(f"missing, mixed or fallback trail path in {out}")
    if batch is not None:
        applied = re.findall(r"settings: render_batch (\d+) smooth_sky (\d+)", log)
        if not applied or any(pair != (str(batch), str(sky)) for pair in applied):
            raise ValueError(f"unconfirmed batch {batch} in {out}")
    if mission is not None:
        loaded = re.findall(r"renderer mission id (-?\d+)", log)
        if not loaded or any(int(msn) != mission for msn in loaded):
            raise ValueError(f"unconfirmed mission {mission} in {out}")
    if native is not None:
        applied = re.findall(r"settings: native_batch (\d+)", log)
        if not applied or any(mask != str(native) for mask in applied):
            raise ValueError(f"unconfirmed native_batch {native} in {out}")
    memo = re.findall(r"terrain mip memo checked (\d+) bad (\d+)\b", log)
    if any(int(bad) for _, bad in memo) or len(memo) != log.count("terrain mip memo checked"):
        raise ValueError(f"mip memo verification failed in {out}")
    if require_mip_room or require_post_reuse:
        if native is None or not (native & 1):
            raise ValueError(f"mip lanes required in {out}")
        expected = ("512x128", "21") if native & 128 else ("256x64", "24")
        if require_post_reuse:
            effects = re.findall(r"settings: bloom (\d+) shafts (\d+) motion (\d+)\b", log)
            if stages is None or not effects or any(e != ("1", "1", "0") for e in effects):
                raise ValueError(f"unconfirmed post settings in {out}")
            expected = ("256x64", "24") if stages & 32 else ("512x128", "21")
        layouts = re.findall(r"gs: staging (\d+x\d+), texture slots (21|24)\b", log)
        if not layouts or any(row != expected for row in layouts) or not any(int(n) for n, _ in memo):
            raise ValueError(f"inactive or wrong mip layout in {out}")
    if mips is not None or cache is not None:
        applied = re.findall(r"settings: texcache (\d+) mipmaps (\d+)", log)
        expected = (str(1 if cache == 2 else cache or 0), str(1 if mips is None else mips))
        if not applied or any(pair != expected for pair in applied):
            raise ValueError(f"unconfirmed texcache/mipmaps {expected} in {out}")
    if cache in (1, 2):
        rows = re.findall(r"adaptive: evictions \d+ candidates \d+ loads (\d+) bytes \d+ hits (\d+) "
                          r"escapes \d+ busy \d+ changed \d+ checked (\d+) bad (\d+)\b", log)
        if not rows or len(rows) != log.count("adaptive: evictions"):
            raise ValueError(f"missing or partial Hybrid counters in {out}")
        if any(int(bad) or int(loads) + int(hits) != int(checked) for loads, hits, checked, bad in rows):
            raise ValueError(f"Hybrid source check failed in {out}")
        if require_compact and not (any(int(r[0]) for r in rows) and any(int(r[1]) for r in rows)):
            raise ValueError(f"no confirmed compact uploads and reuse in {out}")
    if recovery is not None:
        applied = re.findall(r"settings: render_recovery (\d+)", log)
        if not applied or any(value != str(recovery) for value in applied):
            raise ValueError(f"unconfirmed recovery mask {recovery} in {out}")
    if re.search(r"(?:(?:near|terrain detail) cumulative .*?|VU remap checked [0-9]+) bad [1-9]", log):
        raise ValueError(f"terrain cache or remap mismatch in {out}")
    if re.search(r"mip (?:reuse )?check: [^\n]*(?:\blevel(?: \d+)? differs\b|\b[1-9]\d* stale\b)", log):
        raise ValueError(f"mip generation or reuse mismatch in {out}")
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
        overridden = args.policy or args.stages or args.pool or args.layers or args.native or args.mips or args.sky or args.cache or args.recovery or args.mission_id is not None
        masks = args.batch or ((127, 127) if overridden else (None, None))
        for label, elf, mask in (("base",args.base,masks[0]), ("candidate",args.candidate,masks[1])):
            side = int(label == "candidate")
            native = (args.native or (None, None))[side]
            extra = dict(pool=(args.pool or (None, None))[side],
                         policy=(args.policy or (None, None))[side],
                         stages=(args.stages or (None, None))[side], require_post_reuse=args.require_post_reuse,
                         require_mip_room=args.require_mip_room, layers=(args.layers or (None, None))[side],
                         mission=args.mission_id, mips=(args.mips or (None, None))[side],
                         cache=(args.cache or (None, None))[side],
                         sky=(args.sky or (0, 0))[side],
                         recovery=(args.recovery or (None, None))[side])
            if scene == "legacy" and (args.mips or args.cache):
                extra.update(mips=0, cache=0)
            overrides = settings(scene, args.distance, mask, native, **extra)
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
            targets.append([name for field in fields for name in validate(out, field, mask, native, require_compact=args.require_compact,
                                                                       require_trails=args.require_trails, **extra)])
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
    p.add_argument("--layers", type=int, nargs=2, choices=range(32), metavar=("BASE", "CANDIDATE"),
                   help="compare layer_rules masks (0..31, add 16 for legacy trail lines), requiring flight counters and no dropped draws")
    p.add_argument("--native", type=int, nargs=2, metavar=("BASE", "CANDIDATE"),
                   help="compare native_batch masks (0..16777215, docs/RENDER_CONTRACT.md), default render_batch 127")
    p.add_argument("--batch", type=int, nargs=2, metavar=("BASE", "CANDIDATE"),
                   help="compare two render_batch masks (0..127) with Pages and smooth sky off")
    for name in ("mips", "sky", "cache"):
        p.add_argument("--" + name, type=int, nargs=2, choices=(0, 1, 2) if name == "cache" else (0, 1),
                       metavar=("BASE", "CANDIDATE"), help="override each side. Cache 0 selects Pages, 1 Hybrid (old 2 aliases 1). Legacy always uses Pages without levels")
    p.add_argument("--require-trails", action="store_true",
                   help="require distant aircraft lines in the selected depth mode with no fallback")
    p.add_argument("--require-mip-room", action="store_true",
                   help="force smoothed 480-line staging and require verified mip hits on both layouts")
    p.add_argument("--require-compact", action="store_true",
                   help="require both compact uploads and hits in Hybrid runs")
    p.add_argument("--policy", type=int, nargs=2, choices=range(256), metavar=("BASE", "CANDIDATE"),
                   help="renderer_policy boot masks, one per side")
    p.add_argument("--stages", type=int, nargs=2, choices=range(8192), metavar=("BASE", "CANDIDATE"),
                   help="renderer_stages boot masks, one per side")
    p.add_argument("--require-post-reuse", action="store_true",
                   help="force bloom and shafts, check both staging layouts and actual use of W after resolve")
    p.add_argument("--pool", type=int, nargs=2, choices=range(16), metavar=("BASE", "CANDIDATE"),
                   help="Emotion Pool boot masks. Add 1 for owners, 2 for eviction, 4 for mip observations, 8 for forecasts")
    p.add_argument("--recovery", type=int, nargs=2, metavar=("BASE", "CANDIDATE"))
    p.add_argument("--timeout", type=int, default=600)
    try:
        args = p.parse_args()
        if args.stages and any(mask & 24 and not ((args.pool or (0, 0))[side] & 1)
                               for side, mask in enumerate(args.stages)):
            p.error("stages W and X need --pool with ownership enabled on the same side")
        if args.require_post_reuse:
            if (not args.stages or (args.stages[0] ^ args.stages[1]) != 32 or args.require_mip_room
                    or not args.scene or "legacy" in args.scene or 0 in (args.mips or ())
                    or (args.native and (args.native[0] != args.native[1] or (args.native[0] & 129) != 1))):
                p.error("--require-post-reuse needs enhanced --scene, --stages differing by 32 and current mip lanes on both sides")
            args.native = args.native or [31, 31]
            args.mips = [1, 1]
        if args.require_mip_room:
            if (not args.native or (args.native[0] ^ args.native[1]) != 128 or not (args.native[0] & 1)
                    or not args.scene or "legacy" in args.scene or 0 in (args.mips or ())):
                p.error("--require-mip-room needs an enhanced --scene, mipmaps and --native masks differing only by 128 with bit 1 set")
            args.mips = [1, 1]
        if args.require_trails and args.layers is None:
            p.error("--require-trails needs --layers")
        if args.require_compact and (not any(args.cache or ()) or args.scene == ["legacy"]):
            p.error("--require-compact needs a non-legacy scene and Hybrid in --cache")
        if args.mission_id is not None and not 0 <= args.mission_id < 60:
            p.error("mission id must be in 0..59")
        if args.native and any(mask < 0 or mask > 16777215 for mask in args.native):
            p.error("each native mask must be in 0..16777215")
        if args.batch and any(mask < 0 or mask > 127 for mask in args.batch):
            p.error("each batch mask must be in 0..127")
        if args.recovery and any(mask < 0 or mask > 127 for mask in args.recovery):
            p.error("each recovery mask must be in 0..127")
        if args.fields and (len(args.scene or []) != 1 or len(args.fields)>64 or
                            args.fields != sorted(set(args.fields)) or args.fields[0]<0):
            p.error("--fields requires one scene and 1..64 increasing nonnegative fields")
        for key in ("batch", "recovery", "native"):
            pair = getattr(args, key)
            retired = (8|8192|16384|32768|131072|524288|2097152) if key == "native" else 64
            if pair and pair[0]!=pair[1] and not ((pair[0]^pair[1]) & ~retired):
                p.error(f"--{key} changes only unused bits")
        run_pair(args)
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as e:
        sys.exit(str(e))
