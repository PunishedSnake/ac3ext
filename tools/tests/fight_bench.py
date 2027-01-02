#!/usr/bin/env python3
"""What the enemy's aircraft do to the player, counted: the game's own code
flies on from RAM images of missions against a pilot in the tool, minutes of
flight in a second.

    fight_bench.py RAM.BIN... [--levels 0123] [--pilot fight] [--seconds 180]
                   [--seeds 3] [--set enemies=0] [--missions] [--revision REV]

A line for each level (EASY, NORMAL, HARD, VERY HARD), the mean of all flights:

  hunters   enemy aircraft that have the player as their target, at a time
  near      of the time, one is within 1,600 m
  nose on   and flies at him within 30 degrees; behind: from behind
  shots     guided weapons fired at him by aircraft, a minute
  damage    in percent of a whole aircraft, a minute (he flies on)
  his       missiles; fooled: that lost their target to flares; kills
  flares    salvos the enemy threw in a flight
  circling  of the time one is after him and within 1,600 m, it has turned
            three quarters of a circle or more one way in the last ten seconds
  evading   of the same time, it is busy getting away from him;
            out: flying off to come back; moves: evasive manoeuvres an aircraft
            begins a minute; rolls: whole turns about its axis a minute

--missions has a line for each image too, and --set key=value any setting
(--set enemies=0: the original's enemies). The pilot (flight_compare/fight.c)
is none of the good: compare two builds or two settings, do not read more into
a figure. The images (RAM_<field>.BIN of golden_frames.py, taken in flight)
are game data and stay out of the repository."""
import argparse
import os
import shutil
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import flight_compare as fc

LEVELS = ["EASY", "NORMAL", "HARD", "VERY HARD"]


def line(title, runs):
    total = [sum(column) for column in zip(*runs)]
    ticks, hunters, near, nose, behind, shots, harm, _, his, fooled, kills, down, away, out, past, moves, roll, thrown, rounds, close = total
    minutes = ticks / 1800
    n = len(runs)
    print(f"{title:22} {hunters / ticks:7.1f} {100 * near / ticks:5.0f}% {100 * nose / ticks:7.0f}% {100 * behind / ticks:6.0f}% {shots / minutes:6.1f} "
          f"{harm / minutes:6.0f}% {his / n:5.1f} {fooled / n:6.1f} {kills / n:5.1f}"
          f" {thrown / n:6.1f} | {100 * rounds / max(close, 1):5.0f}% {100 * away / max(close, 1):4.0f}% {100 * out / max(close, 1):4.0f}% {moves * 1800 / max(close, 1):5.1f} {roll * 1800 / max(close, 1):5.0f}" + (f"   ({down} into the ground)" if down else ""))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("images", nargs="+", type=Path)
    p.add_argument("--levels", default="0123")
    p.add_argument("--pilot", choices=("circle", "fight", "evade", "sites"), default="fight")
    p.add_argument("--seconds", type=int, default=180)
    p.add_argument("--seeds", type=int, default=3)
    p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE")
    p.add_argument("--missions", action="store_true")
    p.add_argument("--revision")
    a = p.parse_args()
    cc = os.environ.get("CC", "gcc").split()
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        tree = tmp / "game"
        tree.mkdir()
        if a.revision:
            archive = subprocess.run(["git", "archive", a.revision, "game", "runtime"], cwd=fc.ROOT, check=True, stdout=subprocess.PIPE).stdout
            subprocess.run(["tar", "-x", "-C", str(tree)], input=archive, check=True)
        else:
            for part in ("game", "runtime"):
                shutil.copytree(fc.ROOT / part, tree / part)
        fc.build(tree, tmp / "game.so", cc, [])
        tool = tmp / "fight"
        subprocess.run(cc + ["-std=gnu11", "-O2", "-g", "-w", "-rdynamic"] + fc.INCLUDES +
                       [str(fc.HERE / "fight.c"), str(fc.HERE / "host.c"), "-ldl", "-lm", "-o", str(tool)], cwd=fc.ROOT, check=True)
        images = [str(i.resolve()) for i in a.images]

        def fly(job):
            level, seed = job
            done = subprocess.run([str(tool), str(tmp / "game.so"), str(level), a.pilot, str(seed), str(30 * a.seconds), " ".join(a.set)] + images,
                                  cwd=tmp, stdout=subprocess.PIPE, text=True)
            rows = []
            for text in done.stdout.splitlines():
                if text.startswith("RUN "):
                    rows.append([int(x) for x in text.split()[1:]])
                else:
                    print(text)
            return rows

        jobs = [(int(level), seed) for level in a.levels for seed in range(1, a.seeds + 1)]
        with ThreadPoolExecutor(os.cpu_count()) as pool:
            rows = [row for part in pool.map(fly, jobs) for row in part if row[2]]
        print(f"{'':22} hunters  near nose on behind  shots damage   his fooled kills flares | circling evading out moves rolls")
        for level in map(int, a.levels):
            mine = [r for r in rows if r[1] == level]
            if a.missions:
                for mission in sorted({r[0] for r in mine}):
                    line(f"  mission {mission}, {LEVELS[level]}", [r[2:] for r in mine if r[0] == mission])
            if mine:
                line(LEVELS[level], [r[2:] for r in mine])


if __name__ == "__main__":
    main()
