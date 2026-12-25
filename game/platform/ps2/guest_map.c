/*
 * platform/ps2/guest_map.c - the game's addresses, mapped by the EE's TLB.
 *
 * The game's data lies where the original program had it: 2 MB at 80000000h
 * and a scratchpad at 1F800000h, addresses that belong to the kernel on a
 * PS2. The RAM image is at 1 MB of the EE's memory (ac3.ld) and the
 * scratchpad is the EE's own. Two entries of the TLB show both a second time,
 * at the game's address plus MEM_MAP_OFFSET, so that core/mem.h reaches them
 * with one addition and no test. The kernel uses entries 0 to 38 of 48.
 *
 * What is neither RAM nor scratchpad has no page there: the access raises an
 * exception. stray() then does what mem_read_other and mem_write_other do
 * (RAM's mirrors, unaligned addresses; nothing reads as 0) and the program
 * goes on. The first time for each instruction it is noted, and
 * guest_map_report logs it. (PCSX2's recompiler raises no such exception: it
 * logs a TLB miss and reads 0. Its interpreter does.)
 *
 * Both views are the same memory and the same cache lines (the cache goes by
 * the physical address behind 4 KB). DMA, the IOP and the kernel want the
 * first: mem_ptr() and g_ram give that one.
 */
#include "core/mem.h"

#include <ee_debug.h>
#include <kernel.h>
#include <string.h>

void rt_log(const char *fmt, ...);
extern u8 g_ram[];

#ifndef MEM_STRAYS

#define TLB_FIRST_FREE 39
#define TLB_PAGE_1MB   0x001FE000u
#define TLB_CACHED     0x1Fu                    /* cached, writable, valid, for every process */
#define TLB_SCRATCHPAD 0x80000007u              /* the scratchpad, whatever the page's size */

static void tlb_set(u32 entry, u32 mask, u32 to, u32 even, u32 odd)
{
    /* (PutTLBEntry knows a few ranges only and refuses these) */
    DI();
    ee_kmode_enter();
    u32 process;
    __asm__ volatile("mfc0 %0, $10\n\t"
                     "mtc0 %1, $0\n\tmtc0 %2, $5\n\tmtc0 %3, $10\n\tmtc0 %4, $2\n\tmtc0 %5, $3\n\tsync.p\n\t"
                     "tlbwi\n\tsync.p\n\tmtc0 %0, $10\n\tsync.p"
                     : "=&r"(process) : "r"(entry), "r"(mask), "r"(to), "r"(even), "r"(odd));
    ee_kmode_exit();
    EI();
}

static struct { u32 at, addr, count; } s_places[64];
static u32 s_nplaces, s_reported, s_strays;

static void note(u32 at, u32 addr)
{
    ++s_strays;
    for (u32 i = 0; i < s_nplaces; ++i) if (s_places[i].at == at) { ++s_places[i].count; return; }
    if (s_nplaces < 64) { s_places[s_nplaces].at = at; s_places[s_nplaces].addr = addr; s_places[s_nplaces++].count = 1; }
}

/* where a branch goes whose delay slot holds the access; its registers are as it read them */
static u32 branch_target(const u32 (*r)[4], u32 at)
{
    const u32 op = *(const u32 *)at;
    const s32 rs = (s32)r[op >> 21 & 31][0], rt = (s32)r[op >> 16 & 31][0];
    const u32 there = at + 4 + (u32)((s32)(s16)op * 4), next = at + 8;
    switch (op >> 26) {
    case 0x00: return (u32)rs;                                          /* jr, jalr */
    case 0x01: return ((op >> 16 & 1) ? rs >= 0 : rs < 0) ? there : next;   /* bltz, bgez and their kin */
    case 0x02: case 0x03: return ((at + 4) & 0xF0000000u) | (op & 0x03FFFFFFu) << 2;
    case 0x04: case 0x14: return rs == rt ? there : next;               /* (whole registers: a compare of words) */
    case 0x05: case 0x15: return rs != rt ? there : next;
    case 0x06: case 0x16: return rs <= 0 ? there : next;
    case 0x07: case 0x17: return rs > 0 ? there : next;
    case 0x11: { u32 c; __asm__ volatile("cfc1 %0, $31" : "=r"(c)); return (c >> 23 & 1) == (op >> 16 & 1) ? there : next; }
    }
    return next;
}

static void fpu_set(u32 r, u32 v)
{
#define F(n) case n: __asm__ volatile("mtc1 %0, $f" #n : : "r"(v)); break;
    switch (r) { F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9) F(10) F(11) F(12) F(13) F(14) F(15)
                 F(16) F(17) F(18) F(19) F(20) F(21) F(22) F(23) F(24) F(25) F(26) F(27) F(28) F(29) F(30) F(31) }
#undef F
}
static u32 fpu_get(u32 r)
{
    u32 v = 0;
#define F(n) case n: __asm__ volatile("mfc1 %0, $f" #n : "=r"(v)); break;
    switch (r) { F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9) F(10) F(11) F(12) F(13) F(14) F(15)
                 F(16) F(17) F(18) F(19) F(20) F(21) F(22) F(23) F(24) F(25) F(26) F(27) F(28) F(29) F(30) F(31) }
#undef F
    return v;
}

static int stray(EE_RegFrame *f)
{
    u32 (*const r)[4] = (u32 (*)[4])(void *)f;          /* (the frame begins with the 32 registers) */
    const u32 slot = f->cause >> 31, at = f->epc + 4 * slot, op = *(const u32 *)at, k = op >> 26;
    const u32 host = r[op >> 21 & 31][0] + (u32)(s32)(s16)op, addr = host - MEM_MAP_OFFSET, rt = op >> 16 & 31;
    const u32 size = (k & 3) == 3 || k == 0x31 || k == 0x39 ? 4 : (k & 3) ? 2 : 1;
    const int load = (k >= 0x20 && k <= 0x27 && (k & 3) != 2) || k == 0x31;
    const int store = k == 0x28 || k == 0x29 || k == 0x2B || k == 0x39;
    /* (nothing else of the program goes near the map: such a fault is a bug) */
    if (!(load || store) || (f->epc & 3)) { for (;;) ; }
    const u32 next = slot ? branch_target((const u32 (*)[4])r, f->epc) : f->epc + 4;   /* (before the load: it may write what the branch read) */
    note(at, addr);
    if (load) {
        const u32 v = mem_read_other(addr, size);
        if (k == 0x31) fpu_set(rt, v);
        else if (rt) {
            const s32 x = k == 0x20 ? (s8)v : k == 0x21 ? (s16)v : (s32)v;
            r[rt][0] = (u32)x;
            r[rt][1] = k == 0x27 ? 0 : (u32)(x >> 31);
        }
    } else mem_write_other(addr, k == 0x39 ? fpu_get(rt) : r[rt][0], size);
    f->epc = next;
    f->cause &= 0x7FFFFFFFu;
    return 0;
}

/* The extra part (core/mem.h): size bytes at `at`, a multiple of 1 MB in
 * both, or none. */
void guest_map_extra(u8 *at, u32 size)
{
    const u32 page = (u32)at >> 12 << 6, global = 1u;
    g_mem_extra = size ? at : NULL;
    g_mem_extra_size = size;
    tlb_set(TLB_FIRST_FREE + 2, TLB_PAGE_1MB, MEM_EXTRA_BASE + MEM_MAP_OFFSET, size ? page | TLB_CACHED : global,
            size > 0x100000u ? (page + (0x100000u >> 12 << 6)) | TLB_CACHED : global);
}

void guest_map_init(void)
{
    const u32 low = (u32)g_ram >> 12 << 6, high = ((u32)g_ram + 0x100000u) >> 12 << 6;
    tlb_set(TLB_FIRST_FREE, TLB_PAGE_1MB, 0x80000000u + MEM_MAP_OFFSET, low | TLB_CACHED, high | TLB_CACHED);
    tlb_set(TLB_FIRST_FREE + 1, 0, MEM_SCRATCH_BASE + MEM_MAP_OFFSET, TLB_SCRATCHPAD, 7u);
    guest_map_extra(NULL, 0);
    if (ee_dbg_install(1) == 0)
        for (int cause = 1; cause <= 5; ++cause) ee_dbg_set_level1_handler(cause, stray);
}

void guest_map_report(void)
{
    for (; s_reported < s_nplaces; ++s_reported)
        rt_log("memory: the code at %08X uses game address %08X (%u strays so far)\n",
               (unsigned)s_places[s_reported].at, (unsigned)s_places[s_reported].addr, (unsigned)s_strays);
}

#else  /* MEM_STRAYS=1: every access tested, and who strays (core/mem.c) */

static struct { void *from; u32 addr, size; } s_places[256];
void mem_stray(u32 addr, u32 size, void *from)
{
    for (int i = 0; i < 256; ++i) {
        if (s_places[i].from == from) return;
        if (s_places[i].from) continue;
        s_places[i].from = from; s_places[i].addr = addr; s_places[i].size = size;
        rt_log("memory: stray %s of %u at %08X, from %08X\n", size & 0x80 ? "write" : "read", (unsigned)(size & 0x7F), (unsigned)addr, (unsigned)from);
        return;
    }
}
void guest_map_init(void) {}
void guest_map_extra(u8 *at, u32 size) { g_mem_extra = size ? at : NULL; g_mem_extra_size = size; }
void guest_map_report(void) {}

#endif
