# Native memory card save bring-up

The native game writes one Browser directory per physical port, `mc0:/BISLPS-02020AC3X/` or `mc1:/BISLPS-02020AC3X/`. Each holds the AC3 guest card as a 128 KiB payload. This preserves the game's account layout. Two alternating banks retain the previous verified generation. Each bank starts with three little-endian words: magic 0x31583341, generation and FNV-1a over the little-endian generation and the payload. Peak file data is 330,804 bytes including Browser assets; allow additional card directory and allocation overhead.

The Browser title is ACE COMBAT 3 / ELECTROSPHERE. The default icon for view, copy and delete is the 469-triangle MiG-33 Fulcrum SS in a climbing pose. The mesh and atlas come from the supplied AC3 model export credited to Krishty (2017). Run `python tools/import_card_icon.py MiG-33.wrl MiG-33.bmp candidate.icn` with Pillow installed and copy the result to `game/assets/card/upeo.icn`. The older `tools/make_card_icon.mjs` generates the placeholder and will overwrite the imported model if run.

![Decoded Browser model](mig33-preview.png)

### Night Raven completion icon

One active pilot on the card must hold a nonzero best rank for each internal mission ID 34, 39, 18, 53 and 48. Difficulties may differ. This mirrors the persisted portion of [o2_campaign_milestones](https://github.com/sal063/AC3-decomp/blob/31f7019b7a9ce3a1ad31339be7431b6a6e199449/engine/sim/game/ports/o2_c/mission_results.cpp). The live routine also credits the current mission before its rank is stored. The card reader validates the AC3 header and each occupied pilot checksum before reading the four packed rank tables. The six selectable record slots do not count endings.

After a verified bank write or a successful load, the Browser backend reconciles the model at `upeo.icn`. One model is stored on the card at a time. A failed icon write is retried separately from the campaign data. Removing the last qualifying pilot restores the MiG. Generate the second asset with `python tools/import_card_icon.py X-49.wrl X-49.bmp raven.icn`. The supplied export credits Krishty (2017).

![Decoded Night Raven icon](night-raven-preview.png)

## Integration and acceptance

- Build from the repo root (the assembler embeds both assets). Link libmc, load mcman/mcserv after SIO2 initialization, and call card_store_tick once per field from the standalone native PS2 main. Add both assets as dependencies of the card_store object in that target.
- A formatted PS2 card should be inserted before starting the game. The backend never formats a physical card. On a newly initialized directory it can import a correctly sized legacy MEMCARD1.MCR or MEMCARD2.MCR from the game folder. Keep legacy images for rollback.
- The guest card layer currently confirms guest writes before the deferred physical flush and can present a volatile card when media is absent. Wire persistence status into the save UI before release. Restart after a detected card change; hot-swap is outside this first version.
- Test first save, account reload after cold boot, both ports, legacy import and Browser copy/delete on disposable cards. Check full-card, removal during each bank write, bad checksums and recovery after power loss. Confirm the Browser title, icon framing, lighting and orientation in PCSX2 BIOS and on a console.
- Scope: native game backend. The playable static-recompilation target still uses its own storage path.

Format references: [ICN layout](https://www.psdevwiki.com/ps2/ICN_Files), [icon.sys layout](https://reverseengineering.wiki/index.php/Format:PS2_icon.sys), [ps2sdk libmc](https://github.com/ps2dev/ps2sdk/blob/master/ee/rpc/memorycard/include/libmc.h).
