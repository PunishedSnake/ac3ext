# no$psx trace points for the LWT selector

Use the [debug build of no$psx](https://problemkaputt.de/psx.htm) and the verified JP Rev 1 or LWT v1.1 disc. Addresses below are resident virtual addresses after ACE3.BIN loads. These are instruction breakpoints and expected observations from the disc bytes. A live gameplay trace is still pending.

| PC | Check in the CPU debugger |
| --- | --- |
| 80055A3C | Script command 37h. Record A0 (selector) and the byte at 800BF65C. Single-step through the call and its delay slot. JP lands at 8005697C; LWT lands at 80025178. |
| 80055A50 | Control case, command 38h. Both images call 8005697C with the inline selector loaded at 80055A4C. |
| 800251BC | LWT override taken. Record S1 before and after this instruction (sets S1 to 4), the state byte, script pointer S1 from the caller if captured before entry, disc and current scene. |
| 800251CC | S2 holds the selected pointer-table slot address. Read the 32-bit pointer there, then the low 11 bits of its first halfword. |
| 800251E4 | Compare S0 and V0, both masked IDs. Equality branches over the reset and queue calls. |
| 80025218 | Return via RA. V0 holds the effective selector, including FFh on the sentinel path. |

To identify state 1Eh, set a byte-write watchpoint at 800BF65C after the resident has loaded. Record the writer PC, the old and new values, the scene and the caller when the new value is 1Eh. Pair this with a command-37h hit in the same scene. A value observed in one scene establishes an occurrence; identifying the field across missions requires observing other writes and consumers. Replaying the same script command on JP gives a control for the LWT-only branch.

## Headless pspsps CPU trace

[selector_probe.rs](selector_probe.rs) executes the two dispatch JAL sites and their delay slots, the selected target and all three resident helpers. Each original or LWT ACE3.BIN passed 3,072 cases (two call sites, three state values, 256 input selectors and two masked-ID comparisons). Every case checks the actual return PC, selected target, V0, helper entry sequence and queue tail. A mismatch on a non-sentinel input appended a type-3 record with the selected table pointer. The matching-ID and sentinel paths left the queue tail at zero.

The probe starts at the JAL with A0 prepared and supplies synthetic queue state and distinct table pointers. It does not boot a disc or observe a game scene. For reproduction, copy the probe to psx-core/examples/selector_probe.rs in [pspsps revision 0adb56c](https://github.com/ioncodes/pspsps/tree/0adb56c6f74fd24cba4f93de1ead4ab75f1b7d92), then run:

```sh
cargo +nightly run -p psx-core --release --example selector_probe -- /path/to/JP/ACE3.BIN /path/to/LWT/ACE3.BIN
```

The tested build used rustc 1.100.0 with RUSTC_BOOTSTRAP=psx_core. Its host memory limit required one local adjustment in psx-core/src/mmu.rs: use Box<[u8]> for Mmu.memory and initialize it with vec![0xFF; 0x200000].into_boxed_slice(). The probe uses only canonical addresses in those first 2 MiB. This change leaves CPU instructions and the guest executable bytes intact.
