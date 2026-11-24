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

## Next

0. USB IOP module loading for hardware boots.
1. Interrupt controller (I_STAT/I_MASK) + exception entry through the HLE BIOS
   (HookEntryInt, event handlers), driven by a VBlank tick.
2. CD-ROM controller model (0x1F801800-3): commands, responses, IRQ, data reads served from
   the disc image / extracted files.
3. GPU status register reporting ready (GPUSTAT), then GP0/GP1 command capture.
4. BIOS HLE for each function the trace reaches.
