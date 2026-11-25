# Japanese Rev 1 startup

Both raw MODE2/2352 images passed the checks in `aot/ac3_jp.json`. The catalogue records SHA-256 over each exact byte span and uses exclusive end addresses. Its overlay entries cover the profiled code extents inside ACE.BPB. Its resident and loader entries cover whole disc files including their headers. Both discs were read and compared for every entry.

## From the resident entry to game initialization

* The ACE3.BIN header selects 0x8002572c. The entry clears words from 0x800bce40 through 0x800cbfe4 inclusive. It reads the second word of the adjacent table at 0x800257dc (0x00200000) and sets SP and FP to 0x80200000. The runtime's initial loader stack therefore applies only before resident startup replaces it.
* GP becomes 0x800bcb74. The word at 0x800b473c is 0x8000. At 0x800257b8 the resident calls the three-instruction A0:39 InitHeap wrapper. The JAL delay slot advances the heap address by four. The arguments are 0x800cbfec and 0x0012c018. The size calculation uses the unadjusted physical BSS end.
* The next JAL enters 0x800261a8. Its first call enters 0x80025724, an immediate return. Its second enters 0x80025f68. That initializer calls 0x800257e8, whose opening instructions assign three pointers relative to GP and pass 320 and 240 to a setup routine. The initializer then sets bit 0 of the word at state + 0x120 before the call to 0x80025b00. The store is in the JAL delay slot. The state pointer is reloaded after the preceding call.
* The game entry continues beyond these calls. If it returns to resident startup, the next instruction is BREAK 1. The later game-entry body and the retail disc loader's own boot sequence still need reconstruction.

## Verification

The four C functions in startup.c are semantic reconstructions from little-endian MIPS disassembly. Descriptive names are editorial. Address-based names indicate unresolved identities. Call prototypes record known call-site arguments, and the C model omits transient scratch-register state. These functions have not been rebuilt to matching PS1 instructions or substituted into the PS2 port.

To reproduce input verification from the repository root, run `python3 tools/ac3tool.py verify-profile aot/ac3_jp.json disc1.bin disc2.bin`. To inspect an individual function, extract ACE3.BIN with `tools/ac3tool.py extract` and hash the catalogue's file offset and byte count. The four words immediately following the resident startup's BREAK are data.

A host-side differential check also executed the original resident entry words in a small MIPS instruction model with branch delay slots, alongside compiled startup.c. Both sides stubbed BIOS A0:39 and the game entry. With incoming RA set to 0, 0x80011234 and 0x801fffe0, the complete 2 MiB memory image, SP/FP/GP/RA and heap arguments agreed at the final break. This checks the resident entry with returning stubs. The game initialization routine has only been reviewed against its disassembly.
