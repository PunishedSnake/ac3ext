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
