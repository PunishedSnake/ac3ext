# M1 bring-up log

Milestone M1 gate: **reaches the title screen** (loader + ACE3.BIN running natively, GS drawing frames).

## Boot model

- The PS1 BIOS and the loader EXE (`SLPS_020.2x`) are **not** run. The runtime loads `ACE3.BIN`
  (PS-X EXE, text 0x80010000+0xAD000, entry 0x8002572C) and enters it with sp = 0x801FFF00
  (`SYSTEM.CNF` STACK).
- BIOS calls (jumps to 0xA0 / 0xB0 / 0xC0, function number in t1) are served by HLE in
  `runtime/src/cpu.c`. Open question: does the loader set up anything ACE3.BIN relies on?
- Dispatch: continuation-passing. Each native function sets `cpu->pc` and returns; the loop in
  `main.c` calls `psx_overlay_dispatch()`, which runs a function only if the guest code bytes
  in RAM match its CRC (`dispatch_gate.c`, cached by per-page write generations).

## 2026-11-24: first run (host harness)

- EE link: `build/ac3ext.elf`, 10.25 MB text + 2.6 MB bss. No warnings in runtime code.
- Host harness, JP ACE3.BIN: startup runs (BSS clear, InitHeap, main), about 30M dispatches/s.
- Fix needed: `CPUState` memory callbacks (`read_word`, …) must be wired before entry.

Boot trace up to the first wait:

| Event | Detail |
|---|---|
| BIOS A0:39 | InitHeap (from crt0) |
| I/O 1F801070/74 | interrupt status / mask cleared |
| I/O 1F8010F0 | DMA control (DPCR) = 0x33333333 |
| BIOS B0:19 | HookEntryInt |
| I/O 1F801114 | timer 1 mode = 0x100 |
| BIOS B0:5B, C0:0A | ChangeClearPad / ChangeClearRCnt |
| BIOS A0:72, B0:35 | CD / pad setup calls |
| I/O 1F801800 = 1 | CD-ROM index register |
| I/O 1F801020 | COM delay = 0x1325 |
| I/O R 1F801814 | GPU status |
| loop @ 0x800A4180 | libcd wait: polls `VSync(-1)` (0x800A2098) for a deadline, prints "CD timeout: " after 0x3C0000 polls |

## 2026-11-24: test targets

- Both PCSX2 (headless, `tools/run_pcsx2.sh`) and real hardware.
- `runtime/src/storage.c` finds the game-file folder: command-line folder, then `host:` (PCSX2
  HostFs, `HOST_BOOT=1`), then `mass:/AC3EXT/` (USB; IOP modules still to load).
- Logs mirror to the EE SIO port (`SIO_LOG=1`) for PCSX2's EE console and a hardware SIO cable.

## 2026-11-24: first PCSX2 run

- PCSX2 2.8.0 headless, BIOS 1.70J (Japan, 2003-02-06), ELF booted from `host:` with fast boot.
- `game files: host:` → ACE3.BIN loaded and entered 0.9 s after start; the boot trace matches the
  host harness exactly, ending in the same libcd wait loop at 0x800A4180.
- `tools/run_pcsx2.sh` fixes: PCSX2 appends `PCSX2/` to `-datapath`; `-portable` overrides `-datapath`.
- Logs: on the EE with `SIO_LOG=1`, SIO only (stdout duplicated every line in PCSX2's EE console).

Dispatch cost (host gprof, 20M dispatches of the wait loop): content gate 6 ns → 3 ns per dispatch
after adding a global "watched code page written" generation (`g_code_gen_any`) as a fast path.
PCSX2: ≈428k → ≈490k dispatches/s. Next big win: direct native-to-native calls that bypass the
dispatcher (later optimisation pass; measure on hardware first).

## 2026-11-24: interrupts, guest time, CD-ROM, SIO0, GPU front end

Devices added (`runtime/src/`): `irq.c` (I_STAT/I_MASK, exception delivery), `timers.c`, `dma.c`
(ch2 GPU, ch3 CD-ROM, ch6 OTC), `cdrom.c`, `sio0.c` + `input.c` (digital pad), `gpu.c` (GPUSTAT,
GP0/GP1 parsing, VRAM transfers, DMA2 linked lists), `io.c` routes the register windows.

- **Exceptions** run synchronously at block edges: save context, SysEnqIntRP chains, then
  `longjmp(HookEntryInt hook, 1)` into libetc's handler, which ends in ReturnFromException.
- **Critical sections**: the kernel edits IEp/IM2 and returns with `rfe`, so the net effect on the
  current SR is on 0x401 (getting this wrong left interrupts off for good).
- **Guest time**: 8 cycles per block edge; VBlank every 564,480 cycles; root counters and CD timing
  on guest time; real-time pacing at each VBlank (`AC3_NO_PACING=1` on the host). libetc and libcd
  time out after fixed poll counts, which wall-clock time broke. Runs are now deterministic:
  harness and PCSX2 match frame for frame.
- **CD-ROM**: register-level model reading `DISC1.BIN` (raw image in the game folder). IE starts at
  0x1F (the BIOS CD init leaves it so). The game reads the PVD, directories and its pack files.
- **BIOS HLE**: Enter/ExitCriticalSection, HookEntryInt/ResetEntryInt/ReturnFromException,
  SysEnqIntRP/SysDeqIntRP, events (Open/Close/Enable/Disable/Test/Wait/DeliverEvent; WaitEvent
  blocks while time keeps running), FileWrite(1) / putchar / puts (the game's debug `printf`),
  ChangeClearPad / ChangeClearRCnt.
- **Profile**: the Ulz decoder jump table (0x800AFD30) is data inside code; its three targets are
  now `entries` of the resident image and the table an excluded range.

Result (harness and PCSX2): CD init, ResetGraph, display on at frame 127, 24 VRAM uploads (fonts,
aircraft textures, Japanese text), first GTE command, then the intro FMV tries to start: MDEC (DMA0)
is missing. Execution continues into the front-end overlay without drawing.

Host debug switches: `AC3_CD_LOG=1`, `AC3_WATCH=addr`, `AC3_VRAM_DUMP=N` (PPM every N frames),
`AC3_PAD_SCRIPT=frame:buttons,...`.

## 2026-11-24: title screen in PCSX2 (M1 gate in emulation)

- `display.c`: each guest VBlank uploads the PS1 display area to the GS (PSMCT16 = PS1 15-bit
  pixels bit for bit; 24-bit FMV mode as PSMCT24) and draws one sprite. `gsKit_sync_flip` waits
  for the real VSync, which paces the PS2 build (one guest VBlank per PS2 VBlank).
- `input.c`: DualShock 2 via libpad (rom0:SIO2MAN/PADMAN); same button bit layout as the PS1 pad.
  Scripted input from `PADSCRIPT.TXT` in the game folder (both targets) or `AC3_PAD_SCRIPT` (host).
- `gpu_raster.c`: rewritten without per-pixel division or 64-bit arithmetic (32-bit incremental
  edges, single-precision attribute planes); output is pixel-identical to the reference.
- **PCSX2 (BIOS 1.70J) shows the title screen** ("Press START button"), screenshot via Xvfb + xwd.

Performance (PCSX2 EE timing, title screen, per 60 frames; `prof.c` prints this):

| Step | game | raster | notes |
|---|---|---|---|
| first run | 3.8 s | 18.3 s | 64-bit divide per pixel; 64-bit µs maths on every block edge |
| tick fast path + new rasteriser | 1.9 s | 6.6 s | |
| idle-loop skipping (stack stores allowed) | 1.2 s | 6.6 s | ~250 skips/frame |

Structural finding: one guest block edge costs ≈1 µs on the EE (≈14 EE instructions per PS1
instruction: memory-resident register file, out-of-line loads/stores, a call per block edge).
Planned fixes, in order: batched block edges (inline counter, slow path every N edges), inline RAM
fast path for guest loads/stores, GS-native primitive rendering, code-size tuning, smaller
dispatcher.

## Milestone: menus and story on the host harness

- `gte.c`: full GTE from the psx-spx description: all 22 commands, FLAG register, saturation
  rules, the UNR reciprocal table for perspective division, register read/write quirks. Attract
  mode demos render real 3D flight on the first try.
- `sio0.c`: the controller is now a DualShock (SCPH-1200). AC3 links the newer libpad, which
  probes with 43h (config mode), 45h/46h/47h/4Ch (model info) and 4Dh (rumble map); with a plain
  digital pad `PadGetState` stayed "disconnected" and the title ignored Start. The game switches
  the pad into analog mode (ID 73h); sticks report centre until the PS2 driver feeds them.
- `/ACK` is delivered lazily (on the next I_STAT read) instead of inside the TX write: libpad
  clears I_STAT bit 7 after sending, so an instant ACK was wiped and every exchange timed out.
- BIOS HLE: `_card_info` reports "no card" (EvSpTIMOUT on the HwCARD/SwCARD events, delivered at
  the next Test/WaitEvent), `InitCard/StartCard/StopCard`, `_bu_init`, `GetB0Table/GetC0Table`
  (kernel RAM addresses: libapi patches land harmlessly), `GPU_cw`.
- Profiles: overlay functions reached only through pointers were missing from the static
  recompile (crash at 0x800CD7C0, the first function of module 2, which follows its jump tables).
  `ac3lib/modules.py` now seeds `entries` from address constants (literal words and lui/addiu,
  lui/ori pairs) that land on a function boundary, with a strict R3000 decode of the first words
  to reject strings and data. Switch jump tables (runs where some target is no boundary) are
  excluded: their case labels belong to the owning function. Branches that leave their
  function span (GCC cross-jumping into another function's tail) become `dispatch_entries`.
- Host harness: `AC3_PAD_TAP="first,period,buttons[,hold]"` for long scripted runs.

Reached on the host harness: title → New Account → name entry ("Nemo") → sound/screen setup →
memory card check (none) → Data Swallow desktop → news and story conversations → first mission
briefing.

## 2026-11-25: playable in PCSX2

End-to-end in PCSX2 2.8 (one merged disc image, scripted pad): title, account
creation + memory card save, Electrosphere news screens (24-bit), FMV, briefing,
sortie and mission 1 in flight with HUD, radar, missiles and audio (SPU voices,
reverb, XA music).

- Renderer: GS-native (at the time with PS1 VRAM mirrored in GS memory; removed 2026-11-28, see `runtime/src/gs_backend.c`). The EE copy is brought up
  to date from the GS (tile readback) only where something reads it: 24-bit
  display, GS-rendered CLUT texture pages, VRAM->CPU transfers.
- Audio: software SPU (ADPCM with a decoded-block cache, ADSR, pitch modulation,
  noise, reverb, 4-point Gaussian interpolation with the hardware table) + XA through audsrv at 44.1 kHz; chunks stretch slightly when the
  game falls behind real time instead of clicking.
- Memory card: a raw 128 KB `MEMCARD1.MCR` in the game folder.
- Disc 2: `ac3tool.py merge-discs` folds its streams into one image.

PCSX2 timing (EE profile counters, 60 vblanks; full speed = 1001 ms):

| scene                          | ms / 60 vblanks |
|--------------------------------|-----------------|
| title, menus, story screens    | ~1000 (paced)   |
| mission 1 flight (heavy views) | ~1000 (paced): busy ~740, ~260 ms idle in the vsync wait |
| news grid (24 MDEC thumbnails) | ~1300           |

Flight cost per 60 vblanks (EE counters): game code + GP0 list ~490 ms, GTE ~100,
GS packet building ~80, SPU ~75. `make PROF_DETAIL=1` adds per-GTE-op, per-GP0-command
and per-MDEC-stage cycle counts to the log; `make PROF_PC=1` samples guest PCs.

## Next

1. Real-hardware run from USB (`mass:/AC3EXT/`): boot, audio, saves, timing.
2. Remaining speed: MDEC on the news grid (IDCT ~1600 and colour ~12k EE cycles per
   block / macroblock), guest code generation.
3. Enhancements: language select, widescreen, ...
