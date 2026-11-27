# Native memory card save bring-up

The native game writes one Browser directory per physical port, `mc0:/BISLPS-02020AC3X/` or `mc1:/BISLPS-02020AC3X/`. Each holds the AC3 guest card as a 128 KiB payload. This preserves the game's account layout. Two alternating banks retain the previous verified generation. Each bank starts with three little-endian words: magic 0x31583341, generation and FNV-1a over the little-endian generation and the payload. Peak file data is 304,308 bytes including Browser assets; allow additional card directory and allocation overhead.

The Browser title is ACE COMBAT 3 / ELECTROSPHERE. View, copy and delete all select the same original low-poly UPEO MiG-33 Fulcrum SS. Its paired engines, swept wings, raised canopy and twin tails are modeled as geometry; the pose puts the nose above and to the side of the wing roots. Run `node tools/make_card_icon.mjs` from the root to regenerate the two shipped files.

## Integration and acceptance

- Build from the repo root (the assembler embeds both assets). Link libmc, load mcman/mcserv after SIO2 initialization, and call card_store_tick once per field from the standalone native PS2 main. Add both assets as dependencies of the card_store object in that target.
- A formatted PS2 card should be inserted before starting the game. The backend never formats a physical card. On a newly initialized directory it can import a correctly sized legacy MEMCARD1.MCR or MEMCARD2.MCR from the game folder. Keep legacy images for rollback.
- The guest card layer currently confirms guest writes before the deferred physical flush and can present a volatile card when media is absent. Wire persistence status into the save UI before release. Restart after a detected card change; hot-swap is outside this first version.
- Test first save, account reload after cold boot, both ports, legacy import and Browser copy/delete on disposable cards. Check full-card, removal during each bank write, bad checksums and recovery after power loss. Confirm the Browser title, icon framing, lighting and orientation in PCSX2 BIOS and on a console.
- Scope: native game backend. The playable static-recompilation target still uses its own storage path.

Format references: [ICN layout](https://www.psdevwiki.com/ps2/ICN_Files), [icon.sys layout](https://reverseengineering.wiki/index.php/Format:PS2_icon.sys), [ps2sdk libmc](https://github.com/ps2dev/ps2sdk/blob/master/ee/rpc/memorycard/include/libmc.h).
