# Building AC3ext

All builds run locally. Nothing here downloads game data.

## Requirements

- Your own *Ace Combat 3: Electrosphere* JP Rev 1 dumps, single-track MODE2/2352 BIN/CUE:
  - Disc 1 SLPS-02020: MD5 `30f7dce98b6901290cb26c9baf27268f`
  - Disc 2 SLPS-02021: MD5 `50760963ae8a26ea0188b165f05b33a1`
- Optional: translation patches (Load Word Team v1.1 `lwt-ac3es-disc{1,2}-v1.1-160e1555.xdelta`,
  Project NEMO v0.9b3), applied with `xdelta3 -d -s original.bin patch.xdelta patched.bin`
- Python 3.11+, CMake ≥ 3.20, Ninja, GCC/Clang (to build the recompiler)
- ps2dev toolchain (`PS2DEV`, `PS2SDK` exported; EE GCC 15.2 tested)

## 1. Recompiler

```sh
git submodule update --init third_party/psxrecomp
cmake -S third_party/psxrecomp/recompiler -B third_party/psxrecomp/recompiler/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build third_party/psxrecomp/recompiler/build
```

## 2. Recompiler project for your discs

```sh
mkdir -p work/proj/disc work/proj/aot work/proj/seeds
cp "Disc 1.bin" work/proj/disc/d1.bin        # JP original, or LWT-patched for English
# write work/proj/disc/d1.cue: FILE "d1.bin" BINARY / TRACK 01 MODE2/2352 / INDEX 01 00:00:00
python3 tools/ac3tool.py extract work/proj/disc/d1.bin SLPS_020.20 work/proj/disc/SLPS_020.20
cp aot/ac3_jp.json work/proj/aot/overlays.json   # or aot/ac3_lwt_en.json
cp docs/game.toml.example work/proj/game.toml
ln -s ../../third_party/psxrecomp work/proj/psxrecomp
touch work/proj/seeds/ghidra_funcs.txt
```

Check the profile against your discs (independent of psxrecomp):

```sh
python3 tools/ac3tool.py verify-profile aot/ac3_jp.json "Disc 1.bin" "Disc 2.bin"
```

## 3. Generate C

```sh
cd work/proj
python3 psxrecomp/tools/aot_overlay_pipeline.py static --profile aot/overlays.json \
  --game-toml game.toml --recompiler psxrecomp/recompiler/build/psxrecomp-game --work-dir work
```

Expected: `Verified 5 images / 5 recipes`, `all_pairs_valid: true`, output in `work/proj/generated/`.
Keep `generated/` private: it is derived from your disc.

## 4. Build the PS2 ELF

```sh
make GEN_DIR=work/proj/generated -j$(nproc)
```

Result: `build/ac3ext.elf` (≈10.2 MB `.text`, ≈2.6 MB `.bss`). The big generated unit takes a
couple of minutes at `-O2`.

## 5. Game files (one disc, no swap)

AC3ext reads the game from a single image named `DISC1.BIN` in the game folder, next to the files
extracted from it (`ACE3.BIN`, `ACE.BPB`, `ACE.BPH`). The two discs differ only in the stream pack
(movies, XA music, voices), so merge them once and the game never asks for disc 2:

```sh
python3 tools/ac3tool.py merge-discs "Disc 1.bin" "Disc 2.bin" gamefiles/DISC1.BIN
# ACE.SPH: 168 streams moved in from disc 2, 0 not on either disc
```

This works the same for the English-patched pair (patch each disc first, then merge the patched
images). The result is disc 1 plus disc 2's `ACE.SPB` appended raw, with `ACE.SPH` re-pointed; every
moved stream is byte-identical to disc 2. It is ~1.3 GB, for your own use only — like the patched
images, never share it. The patched sectors keep their old EDC/ECC, so it is not meant for burning.

## Test targets

Both PCSX2 and real hardware are targets. Every change is checked in PCSX2 first; hardware-sensitive
changes also go to a real console before they count as done.

### PCSX2 (headless)

PCSX2 2.8.0 (Linux AppImage) runs under Xvfb. You supply your own BIOS dump.

```sh
python3 tools/ac3tool.py extract "Disc 1.bin" ACE3.BIN gamefiles/ACE3.BIN   # plus ACE.BPB/BPH/SPB/SPH
tools/run_pcsx2.sh --bios /path/to/your-bios.bin --files gamefiles --seconds 30 \
                   --pcsx2 /path/to/pcsx2/squashfs-root/AppRun
```

The script writes a portable PCSX2 config with `[EmuCore] HostFs = true` (game files are read from
`host:`), EE/IOP console logging on, the software GS renderer, and `[SPU2/Output] Backend = Null`
(otherwise a modal audio error dialog stalls headless runs). Log: `build/pcsx2/pcsx2.log`.

### Real hardware

Put the game folder on a FAT32 (or exFAT) USB drive as `mass:/AC3EXT/` — `ACE3.BIN`, `ACE.BPB`,
`ACE.BPH` and the merged `DISC1.BIN` (step 5) — and launch `ac3ext.elf` from your loader (wLaunchELF,
OPL's ELF launcher, FMCB, ...). At start AC3ext resets the IOP, and when `host:` has no game files
it loads the USB stack embedded in the ELF (`iomanX`, `fileXio`, `bdm`, `bdmfs_fatfs`, `usbd`,
`usbmass_bd`) and waits up to 5 s for the drive. The memory card image (`MEMCARD1.MCR`) is created
in the same folder. The console's USB is 1.1 (about 1 MB/s), which is enough for the game's 2x
CD streaming.

Build switches: `make HOST_BOOT=0` for a hardware-only build (no `host:` probe), `SIO_LOG=1` (default)
mirrors logs to the EE serial port, `TRACE=1` adds dispatch-loop PC samples.

## Host harness (development)

The same runtime and generated sources build with the host GCC, which gives a fast loop for
boot bring-up (`-DAC3_TRACE` prints a PC sample every 2^20 dispatches):

```sh
G=work/proj/generated; R=third_party/psxrecomp
gcc -O1 -DAC3_TRACE -DPSX_NO_DEBUG_TOOLS -Iruntime/include -I$R/runtime/include -I$R/recompiler/build -I$G \
    runtime/src/*.c $G/overlays_static*.c -o build/ac3ext_host
python3 tools/ac3tool.py extract "Disc 1.bin" ACE3.BIN build/ACE3.BIN
./build/ac3ext_host gamefolder/        # folder with ACE3.BIN etc.; AC3_MAX_DISPATCH=N to stop after N
```
