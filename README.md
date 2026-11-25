# AC3ext

An enhanced native PlayStation 2 port of **Ace Combat 3: Electrosphere** (Japan, 1999), built by
statically recompiling the PS1 game code to C and running it on a PS2-native runtime.

Goals: one merged disc, original 30 FPS locked, 640×448 at 480p, perspective-correct rendering,
and a choice of translation at boot (Japanese, Load Word Team English, Project NEMO English).
See [docs/GOALS.md](docs/GOALS.md).

**Host bring-up.** The Japanese Rev 1 build reached difficulty selection, aircraft selection and an in-flight HUD under scripted input. The test stopped at five million dispatches. The [boot report](decomp/validation/host-boot.md) records the build, controller sequence and framebuffer hashes.

## Working on the decompilation

Start with the [contributor handoff](decomp/README.md) for function listings, proposed names, translation differences, tests and open questions. This research branch includes decompiler listings and archived recompiler output. Reproducing the tests requires your own Japanese Rev 1 discs (SLPS-02020 and SLPS-02021) and the corresponding translation patches for English builds.

## Layout

| Path | What |
|---|---|
| `tools/ac3tool.py` | Disc inspection, Ulz decoding, BPB unpacking, recompiler profile make/verify |
| `aot/` | psxrecomp overlay profiles (hashes and addresses only) for JP and LWT-English |
| `runtime/` | PS2 runtime: guest memory, dispatch gate, CPU services, GTE, I/O |
| `Makefile` | EE build: runtime + generated code → `build/ac3ext.elf` |
| `docs/` | Goals, technical notes, build steps, bring-up log |
| `third_party/psxrecomp` | Recompiler (submodule, PolyForm Noncommercial) |

## Quick start

See [docs/BUILDING.md](docs/BUILDING.md).
