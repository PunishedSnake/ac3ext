/*
 * kcd.c - translated from upstream AC3-decomp engine/sim/game/kcd.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_KCD (0x800BCBA8u)
#define K_STRM (0x800BCBACu)
#define K_FLAG (0x800BCBB0u)
#define K_RING_STATE (0x800BCBB4u)

#define K_INDEX_BUF (0x800BCBB8u)
#define K_REQ (0x800BCBBCu)

#define K_MOVIE_WAIT (0x800BCE80u)

#define K_SECTOR_READER (0x80029A44u)
#define K_MOVIE_READER (0x80029D70u)
#define K_SYNC_CB (0x8002A200u)

#define K_STEP_READ (0x80029E74u)
#define K_STEP_STREAM (0x80029FE4u)
#define K_POLL_STREAM (0x8002A498u)

#define K_REQUEST_DONE (0x8002BDB0u)

/* 8002995C */
u32 kcd_entry(u32 id)
{
    
    const u32 kcd = mem_r32(K_KCD);
    return mem_r32(kcd + ((id & 0x800u) ? 0x1Cu : 0x18u)) + 8u * (id & 0x7FFu);
}

/* 8002999C */
void kcd_cd_mix(u32 on)
{
    
    GUEST_FRAME(f, 0x40);
    const u32 attr = FRAME_AT(f, 0x10);
    mem_w32(attr, 0x200);
    mem_w32(attr + 24, on ? 0 : 1);
    psx_spu_set_common_attr(attr);
}

/* 800299D8 */
void kcd_cd_volume(s32 level, u32 stereo)
{
    
    GUEST_FRAME(f, 0x20);
    if (level >= 0x97) level = 0x96;
    else if (level < 0) level = 0;
    const u32 v = FRAME_AT(f, 0x10);
    if (stereo) {
        level >>= 1;
        for (u32 k = 0; k < 4; ++k) mem_w8(v + k, ((u32)(level)));
    } else {
        mem_w8(v + 2, ((u32)(level)));
        mem_w8(v, ((u32)(level)));
        mem_w8(v + 3, 0);
        mem_w8(v + 1, 0);
    }
    psx_cd_mix(v);
}

void kcd_keep_result(u32 res)
{
    const u32 kcd = mem_r32(K_KCD);
    mem_w32(kcd + 0x28, mem_r32(res));
    mem_w32(kcd + 0x2C, mem_r32(res + 4));
}

void kcd_read_fail(u32 err)
{
    const u32 st = mem_r32(K_STRM);
    const u32 fl = mem_r32(st);
    const u32 last = mem_r32(st + 0x24);
    mem_w32(st + 0x20, 0xFF);
    mem_w32(st + 0x34, err);
    mem_w32(st, (fl | 0x20u) & ~0x10u);
    if (last) {
        mem_w32(st + 0x10, last + 1);
        mem_w32(st + 0x24, 0);
    }
}

u32 kcd_call(u32 fn, u32 a0, u32 a1)
{ return call_guest(fn, a0, a1); }

void kcd_sector_reader(u32 intr, u32 res)
{
    
    GUEST_FRAME(f, 0x30);
    u32 err = 0;
    kcd_keep_result(res);
    u32 n = 0x200;
    if ((intr & 0xFFu) != 1) {
        err = 2;
    } else {
        const u32 st = mem_r32(K_STRM);
        const u32 fl = mem_r32(st) | 0x1000000u;
        mem_w32(st, fl);
        if (fl & 0x10u) mem_w32(st, fl & ~0x10u);
        const u32 head = FRAME_AT(f, 0x10);
        psx_cd_get_sector(head, 3);
        const u32 pos = ((u32)(psx_cd_pos_to_int(head)));
        const u32 s2 = mem_r32(K_STRM);
        const u32 last = mem_r32(s2 + 0x24);
        if (!last) {
            if (pos != mem_r32(s2 + 0x10)) err = 3;
        } else if (pos != last + 1) {
            err = 4;
        }
        const u32 s3 = mem_r32(K_STRM);
        const s32 rem = mem_r32s(s3 + 0x14);
        mem_w32(s3 + 0x24, pos);
        if (rem < 0x200) n = ((u32)(rem));
        psx_cd_get_sector(mem_r32(s3 + 0x18), n);
        const u32 s4 = mem_r32(K_STRM);
        mem_w32(s4 + 0x18, mem_r32(s4 + 0x18) + 4 * n);
        const s32 left = mem_r32s(s4 + 0x14) - ((s32)(n));
        mem_w32(s4 + 0x14, ((u32)(left)));
        if (left <= 0) {
            psx_cd_ready_callback(0);
            psx_cd_control_f(9, 0);
        }
    }
    if (err) {
        kcd_read_fail(err);
        psx_cd_ready_callback(0);
        psx_cd_control_f(9, 0);
    }
}

/* 80029BD8 */
void kcd_stream_reader(void)
{
    
    GUEST_FRAME(f, 0x28);
    u32 chan = 0x100;
    const u32 st = mem_r32(K_STRM);
    const u32 fl = mem_r32(st) | 0x1000000u;
    mem_w32(st, fl);
    if (fl & 0x10u) mem_w32(st, fl & ~0x10u);
    const u32 head = FRAME_AT(f, 0x10);
    psx_cd_get_sector(head, 3);
    if (!(mem_r8(head + 6) & 8u)) return;
    const u32 pos = ((u32)(psx_cd_pos_to_int(head)));
    const u32 s2 = mem_r32(K_STRM);
    if (mem_r32(s2) & 0x1000u) chan = mem_r8(head + 5);
    const s32 rem = mem_r32s(s2 + 0x2C) - ((s32)(pos));
    mem_w32(s2 + 0x14, ((u32)(rem)));
    mem_w32(s2 + 0x24, pos);
    const u32 now = mem_r32(mem_r32(mem_r32(K_KCD) + 0x20));
    mem_w32(s2 + 0x44, now);
    mem_w32(s2 + 0x3C, now + 2 + ((u32)(6 * rem / 15)));
    if (chan == 0 && (mem_r32(s2) & 0x4000u)) {
        psx_cd_get_sector(mem_r32(K_FLAG), 0x81);
    } else {
        const u32 nf = ~mem_r32(mem_r32(K_STRM));
        if ((nf & 0x400u) && ((nf & 0x2000u) || chan == mem_r8(mem_r32(K_STRM) + 0x1D))) kcd_ring_put();
    }
    if (mem_r32s(mem_r32(K_STRM) + 0x14) <= 0) {
        kcd_cd_mix(1);
        psx_cd_ready_callback(0);
        psx_cd_control_f(9, 0);
    }
}

void kcd_movie_reader(u32 intr, u32 res)
{
    
    GUEST_FRAME(f, 0x18);
    kcd_keep_result(res);
    if ((intr & 0xFFu) != 1) {
        mem_w32(mem_r32(K_STRM) + 0x34, 5);
        return;
    }
    if (mem_r32(mem_r32(K_KCD) + 0x24) && psx_dec_dct_out_sync(1)) {
        mem_w32(K_MOVIE_WAIT, 1);
        return;
    }
    kcd_stream_reader();
}

/* 80029DFC */
void kcd_seek(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STRM);
    const u32 start = mem_r32(st + 0x10);
    const u32 fl = mem_r32(st);
    mem_w32(K_MOVIE_WAIT, 0);
    mem_w32(st + 0x20, 0);
    mem_w32(st, (fl | 0x80000000u) & 0xFCFFEFEFu);
    const u32 loc = FRAME_AT(f, 0x10);
    psx_cd_int_to_pos(((s32)(start)), loc);
    psx_cd_sync_callback(K_SYNC_CB);
    const u32 kcd = mem_r32(K_KCD);
    mem_w32(kcd + 0x28, 0);
    mem_w32(kcd + 0x2C, 0);
    mem_w32(mem_r32(K_FLAG), 0);
    psx_cd_control_f(2, loc);
}

void kcd_sync_cb(u32 intr, u32 res)
{
    
    GUEST_FRAME(f, 0x18);
    kcd_keep_result(res);
    intr &= 0xFFu;
    if (intr == 5) {
        if (mem_r32(mem_r32(K_STRM)) & 0x80u) return;
        const u32 st = mem_r32(K_STRM);
        mem_w32(st + 0x20, 0xFF);
        mem_w32(st + 0x34, 1);
        const u32 fl = mem_r32(st);
        const u32 last = mem_r32(st + 0x24);
        mem_w32(st, (fl | 0x20u) & ~0x10u);
        if (last) {
            mem_w32(st + 0x10, last + 1);
            mem_w32(st + 0x24, 0);
        }
    } else if (intr != 2) {
        return;
    }
    const u32 step = mem_r32(mem_r32(K_STRM) + 0x0C);
    if (step) kcd_call(step, res, res);
}

void kcd_stream_end(u32 result, bool clear_poll)
{
    psx_cd_sync_callback(0);
    const u32 st = mem_r32(K_STRM);
    if (clear_poll) {
        mem_w32(st + 0x04, 0);
        mem_w32(mem_r32(K_FLAG), 0);
    }
    const u32 done = mem_r32(st + 0x08);
    if (done) kcd_call(done, result, 0);
}

void kcd_step_fail(bool clear_poll)
{
    const u32 st = mem_r32(K_STRM);
    const u32 fl = mem_r32(st);
    if (fl & 0x20u) {
        mem_w32(st, fl & ~0x20u);
        kcd_seek();
        return;
    }
    mem_w32(st, fl | 0x80u);
    kcd_stream_end(0xFFFFFFFEu, clear_poll);
}

void kcd_step_read(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STRM);
    const s32 step = mem_r32s(st + 0x20);
    if (step == 1) {
        mem_w32(st + 0x24, 0);
        psx_cd_ready_callback(K_SECTOR_READER);
        mem_w32(mem_r32(K_STRM) + 0x20, 2);
        psx_cd_control_f(6, 0);
    } else if (step == 0) {
        const u32 mode = FRAME_AT(f, 0x10);
        mem_w8(mode, 0xA0);
        mem_w32(st + 0x20, 1);
        psx_cd_control_f(0xE, mode);
    } else if (step == 2) {
        mem_w32(st + 0x30, 300);
        mem_w32(st + 0x20, 3);
        mem_w32(st, mem_r32(st) | 0x10u);
    } else if (step == 3) {
        if (mem_r32s(st + 0x14) > 0) return;
        mem_w32(st, mem_r32(st) & 0x7EFFFFFFu);
        kcd_stream_end(0, false);
    } else {
        kcd_step_fail(false);
    }
}

void kcd_step_stream(void)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r32(K_STRM);
    const s32 step = mem_r32s(st + 0x20);
    switch (step) {
    case 0x20:
        mem_w32(st + 0x24, 0);
        psx_cd_ready_callback(K_MOVIE_READER);
        mem_w32(mem_r32(K_STRM) + 0x20, 0x30);
        psx_cd_control_f(0x1B, 0);
        return;
    case 0:
        mem_w32(st + 0x20, 0x10);
        psx_cd_control_f(0xD, st + 0x1C);
        return;
    case 0x10: {
        const u32 mode = FRAME_AT(f, 0x10);
        mem_w8(mode, 0xE8);
        mem_w32(st + 0x20, 0x20);
        mem_w32(st, mem_r32(st) | 0x1000u);
        psx_cd_control_f(0xE, mode);
        return;
    }
    case 0x30: {
        kcd_cd_mix(0);
        const u32 s2 = mem_r32(K_STRM);
        mem_w32(s2 + 0x30, 300);
        mem_w32(s2 + 0x20, 0x40);
        mem_w32(s2, (mem_r32(s2) & 0xBFFFFFFFu) | 0x10u);
        return;
    }
    case 0x40: {
        if (mem_r32s(st + 0x14) <= 0) {
            mem_w32(st, mem_r32(st) & 0x7EFFFFFFu);
            kcd_stream_end(0, true);
            return;
        }
        const u32 fl = mem_r32(st);
        if (!(fl & 0x40000000u)) return;
        if (fl & 0x2000000u) {
            mem_w32(st, fl & 0xFCFFFFFFu);
            mem_w32(st + 0x20, 0x30);
            psx_cd_control_f(0x1B, 0);
        } else {
            mem_w32(st, fl | 0x2000000u);
        }
        return;
    }
    default:
        kcd_step_fail(true);
        return;
    }
}

u32 kcd_poll_stream(u32 sync)
{
    
    GUEST_FRAME(f, 0x18);
    u32 clock(void) { return mem_r32(mem_r32(mem_r32(K_KCD) + 0x20)); }
    const u32 st = mem_r32(K_STRM);
    const u32 fl = mem_r32(st);
    if (fl & 0x1000000u) {
        if (!(fl & 0x40000000u))
            mem_w32(st + 0x28, mem_r32(st + 0x24) + ((u32)(((s32)(5 * (clock() - mem_r32(st + 0x44)))) >> 1)));
        const u32 s2 = mem_r32(K_STRM);
        if (mem_r32(s2) & 0x10u) mem_w32(s2, mem_r32(s2) & ~0x10u);
        const u32 s3 = mem_r32(K_STRM);
        const bool due = mem_r32s(s3 + 0x14) <= 0 || !(((s32)(clock())) < mem_r32s(s3 + 0x3C));
        if (due && sync == 2 && !(mem_r32(s3) & 0x40000000u)) {
            kcd_cd_mix(1);
            mem_w32(mem_r32(K_STRM) + 0x14, 0);
            psx_cd_ready_callback(0);
            psx_cd_control_f(9, 0);
            return 1;
        }
        const u32 s4 = mem_r32(K_STRM);
        u32 f4 = mem_r32(s4);
        if ((f4 & 0x40u) && sync == 2) {
            f4 &= ~0x40u;
            mem_w32(s4, f4);
            if (!(f4 & 0x40000000u)) mem_w32(s4, f4 | 0x40000000u);
            psx_cd_control_f(9, 0);
            return 1;
        }
        const u32 s5 = mem_r32(K_STRM);
        if (!(mem_r32(s5) & 0x40000000u)) {
            const s32 done = ((s32)(6 * (mem_r32s(s5 + 0x24) - mem_r32s(s5 + 0x10)))) / 15;
            mem_w32(s5 + 0x40, ((u32)(done)) + clock() - mem_r32(s5 + 0x44));
        }
        return 0;
    }
    bool end = false;
    if (((s32)(fl)) < 0) {
        const u32 nf = ~fl;
        if (nf & 0x40000000u) end = !(((s32)(clock())) < mem_r32s(st + 0x3C));
        if ((nf & 0x40000010u) == 0x40000010u) {
            const s32 t = mem_r32s(st + 0x30) - 1;
            mem_w32(st + 0x30, ((u32)(t)));
            if (!(mem_r8(mem_r32(K_KCD) + 0x28) & 2u) || t <= 0) end = true;
        }
    }
    if (!end) return 0;
    kcd_cd_mix(1);
    mem_w32(mem_r32(K_STRM) + 0x14, 0);
    psx_cd_ready_callback(0);
    const u32 s6 = mem_r32(K_STRM);
    mem_w32(s6, mem_r32(s6) & 0x7FFFFFFFu);
    psx_cd_sync_callback(0);
    const u32 s7 = mem_r32(K_STRM);
    mem_w32(s7 + 0x04, 0);
    mem_w32(mem_r32(K_FLAG), 0);
    const u32 done = mem_r32(s7 + 0x08);
    if (done) kcd_call(done, 0xFFFFFFFFu, 0);
    if (!psx_cd_control(9, 0, mem_r32(K_KCD) + 0x28)) psx_cd_reset(0);
    return 1;
}

/* 8002A2C0 */
void kcd_frame(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 kcd = mem_r32(K_KCD);
    switch (mem_r32(kcd)) {
    case 0: {
        if (mem_r8(kcd + 0x28) & 0x10u) {
            mem_w32(kcd + 0x0C, 4);
            kcd_lid_opened();
            return;
        }
        const u32 sync = psx_cd_sync(1, kcd + 0x28);
        const u32 poll = mem_r32(mem_r32(K_STRM) + 0x04);
        u32 busy = 0;
        if (poll) busy = kcd_call(poll, sync, 0);
        const u32 st = mem_r32(K_STRM);
        if (!(mem_r32(st) & 0x10u) || busy) return;
        const s32 t = mem_r32s(st + 0x30);
        mem_w32(st + 0x30, ((u32)(t - 1)));
        if (t > 0) return;
        mem_w32(st + 0x20, 0xFF);
        mem_w32(st, (mem_r32(st) | 0x20u) & ~0x10u);
        psx_cd_control_f(9, 0);
        return;
    }
    case 2:
        if (kcd_spin_up(kcd + 0x28) == 1) {
            mem_w32(mem_r32(K_KCD), 3);
            mem_w32(mem_r32(K_KCD) + 4, 0);
        }
        return;
    case 3: {
        const s32 r = kcd_spin_ready(kcd + 0x28);
        if (r < 0) {
            mem_w32(mem_r32(K_KCD), 2);
            mem_w32(mem_r32(K_KCD) + 4, 0);
        } else if (r == 1) {
            mem_w32(mem_r32(K_KCD), 4);
            mem_w32(mem_r32(K_KCD) + 4, 0);
        }
        return;
    }
    case 4: {
        if (mem_r8(mem_r32(K_KCD) + 0x28) & 0x10u) {
            kcd_lid_opened();
            return;
        }
        const s32 r = kcd_read_index();
        if (r == 1) {
            mem_w32(mem_r32(K_KCD), 0);
            mem_w32(mem_r32(K_KCD) + 4, 0);
        } else if (r < 0) {
            mem_w32(mem_r32(K_KCD), 2);
            mem_w32(mem_r32(K_KCD) + 4, 0);
        }
        return;
    }
    default: return;
    }
}

/* 8002B428 */
void kcd_lid_opened(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r32(mem_r32(K_KCD))) return;
    kcd_stop(1);
    mem_w32(mem_r32(K_KCD), 2);
    mem_w32(mem_r32(K_KCD) + 4, 0);
}

/* 8002B094 */
s32 kcd_spin_up(u32 res)
{
    
    GUEST_FRAME(f, 0x20);
    if (mem_r8(res) & 0x10u) return 1;
    const u32 sync = psx_cd_sync(1, res);
    if (sync != 2) return 0;
    const u32 kcd = mem_r32(K_KCD);
    const s32 sub = mem_r32s(kcd + 4);
    if (sub == 1) {
        if (psx_cd_control(8, 0, res)) mem_w32(mem_r32(K_KCD) + 4, 2);
        return 0;
    }
    if (sub >= 2) {
        if (sub == 2) psx_cd_control_b(1, 0, res);
        return 0;
    }
    if (sub == 0) {
        mem_w8(0x800BCE70u, 0);
        if (psx_cd_control_b(0xE, 0x800BCE70u, res)) mem_w32(mem_r32(K_KCD) + 4, 1);
    }
    return 0;
}

/* 8002B194 */
s32 kcd_spin_ready(u32 res)
{
    
    GUEST_FRAME(f, 0x18);
    if (((mem_r8(res) & 1u) && (mem_r8(res + 1) & 0x40u)) || ((mem_r8(res) & 4u) && (mem_r8(res + 1) & 4u))) {
        mem_w32(mem_r32(K_KCD) + 0x0C, 5);
        return -1;
    }
    if (mem_r8(res) & 0x10u) {
        const u32 kcd = mem_r32(K_KCD);
        mem_w32(kcd + 4, 0);
        mem_w32(kcd + 0x0C, 4);
    }
    if (psx_cd_sync(1, res) != 2) return 0;
    const u32 kcd = mem_r32(K_KCD);
    u32 clock(void) { return mem_r32(mem_r32(mem_r32(K_KCD) + 0x20)); }
    switch (mem_r32(kcd + 4)) {
    case 0:
        if (!(mem_r8(res) & 0x10u)) {
            mem_w32(kcd + 4, 1);
            mem_w32(kcd + 0x0C, 0);
            mem_w32(kcd + 8, clock());
        }
        psx_cd_control_b(1, 0, res);
        return 0;
    case 1:
        if (!(((s32)(mem_r32(kcd + 8) + 0xB4)) < ((s32)(clock())))) {
            if (mem_r8(res) & 2u) mem_w32(kcd + 4, 2);
            psx_cd_control_b(1, 0, res);
            return 0;
        }
        mem_w32(kcd + 0x0C, 4);
        return -2;
    case 2:
        if (psx_cd_control_b(0x13, 0, res)) mem_w32(mem_r32(K_KCD) + 4, 3);
        return 0;
    case 3:
        mem_w8(0x800BCE74u, 0);
        mem_w8(0x800BCE75u, 2);
        mem_w8(0x800BCE76u, 0);
        mem_w8(0x800BCE77u, 0);
        if (psx_cd_control(2, 0x800BCE74u, res)) mem_w32(mem_r32(K_KCD) + 4, 4);
        return 0;
    case 4:
        if (psx_cd_control(0x15, 0, res)) mem_w32(mem_r32(K_KCD) + 4, 5);
        return 0;
    case 5:
        if (psx_cd_control(1, 0, res)) mem_w32(mem_r32(K_KCD) + 4, 6);
        return 0;
    case 6:
        mem_w8(0x800BCE71u, 0x80);
        if (psx_cd_control(0xE, 0x800BCE71u, res)) {
            mem_w32(mem_r32(K_KCD) + 4, 7);
            mem_w32(mem_r32(K_KCD) + 8, clock());
        }
        return 0;
    case 7:
        if (((s32)(mem_r32(kcd + 8) + 3)) < ((s32)(clock()))) return 1;
        return 0;
    default:
        return 0;
    }
}

/* 8002ACD4 */
s32 kcd_find_files(u32 names, s32 n, u32 pos, u32 size)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 file = FRAME_AT(f, 0x10);
    for (s32 k = 0; k < n; ++k) {
        if (!psx_cd_search_file(file, mem_r32(names))) return -1;
        names += 4;
        mem_w32(pos, mem_r32(file));
        mem_w32(size, mem_r32(file + 4));
        pos += 4;
        size += 4;
    }
    return 1;
}

/* 8002AD90 */
void kcd_read_blocking(u32 n, u32 pos, u32 dst)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 res = mem_r32(K_KCD) + 0x28;
    while (!psx_cd_control_b(2, pos, res)) {
    }
    while (!psx_cd_read(n, dst, 0x80)) {
    }
    psx_cd_read_sync(0, FRAME_AT(f, 0x10));
}

/* 8002AE0C */
s32 kcd_read_index(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 bph = mem_r32(K_INDEX_BUF), sph = bph + 0x2000;
    mem_w32(0x800BCE78u, bph);
    mem_w32(0x800BCE7Cu, sph);
    psx_cd_sync_callback(0);
    psx_cd_data_callback(0);
    psx_cd_ready_callback(0);
    const s32 r = kcd_find_files(0x800B0380u, 4, 0x800C1368u, 0x800C1378u);
    if (r <= 0) {
        mem_w32(mem_r32(K_KCD) + 0x0C, 5);
        return r;
    }
    kcd_read_blocking(4, 0x800C1368u, mem_r32(0x800BCE78u));
    kcd_read_blocking(4, 0x800C136Cu, mem_r32(0x800BCE7Cu));
    const u32 b = mem_r32(0x800BCE78u), s = mem_r32(0x800BCE7Cu);
    if (mem_r32(b) != 0x45334341u || mem_r32(s) != 0x45334341u) {
        mem_w32(mem_r32(K_KCD) + 0x0C, 5);
        return 1;
    }
    const u32 kcd = mem_r32(K_KCD);
    mem_w32(kcd + 0x10, ((u32)(psx_cd_pos_to_int(0x800C1370u))));
    mem_w32(kcd + 0x14, ((u32)(psx_cd_pos_to_int(0x800C1374u))));
    mem_w32(kcd + 0x18, b + 20);
    mem_w32(kcd + 0x1C, s + 20);
    for (s32 k = 0; k < mem_r32s(b + 16); ++k) mem_w32(b + 24 + 8 * k, mem_r32(b + 24 + 8 * k) + mem_r32(kcd + 0x10));
    for (s32 k = 0; k < mem_r32s(s + 16); ++k) mem_w32(s + 24 + 8 * k, mem_r32(s + 24 + 8 * k) + mem_r32(kcd + 0x14));
    mem_w32(kcd + 0x0C, 0);
    if (mem_r32(s + 4)) mem_w32(kcd + 0x0C, mem_r32(s + 4));
    /* AC3ext: disc 1 with disc 2's streams joined in (tools/ac3lib/merge.py)
     * has every stream flagged "on this disc". Such a disc is the game's own
     * disc 3, the one that holds both (each disc check takes 3 as the right
     * disc), so the disc-2 missions and their movies no longer ask for a
     * swap. A plain disc 1 or 2 has streams of the other disc missing. */
    if (mem_r32(s + 4) == 1 && mem_r32s(s + 16) > 0) {
        s32 here = 0, other = 0;
        for (s32 k = 0; k < mem_r32s(s + 16); ++k) {
            const u32 flags = mem_r32(s + 20 + 8 * k);
            if (flags & 0x40000000u) { ++other; if (flags & 0x80000000u) ++here; }
        }
        if (other && here == other) mem_w32(kcd + 0x0C, 3);
    }
    if (mem_r32(b + 8) != 0x427) mem_w32(kcd + 0x0C, 5);
    if (mem_r32(s + 8) != 0x19990427u) mem_w32(kcd + 0x0C, 5);
    return 1;
}

/* 8002ABE0 */
s32 kcd_pause(u32 on)
{
    
    const u32 st = mem_r32(K_STRM);
    const u32 fl = mem_r32(st);
    const s32 was = ((s32)((fl >> 30) & 1u));
    if (!(fl & 0x80000000u)) return -1;
    if (on) {
        if (fl & 0x40000000u) return was;
    } else if (!(fl & 0x40000000u)) {
        return was;
    }
    mem_w32(st, fl | 0x40u);
    return was;
}

/* 8002AC3C */
u32 kcd_stop(u32 how)
{
    
    GUEST_FRAME(f, 0x18);
    psx_cd_ready_callback(0);
    psx_cd_sync_callback(0);
    const u32 st = mem_r32(K_STRM);
    mem_w32(st, 0);
    mem_w32(st + 0x04, 0);
    mem_w32(st + 0x20, 0);
    mem_w32(mem_r32(K_FLAG), 0);
    kcd_cd_mix(1);
    if (psx_cd_sync(1, mem_r32(K_KCD) + 0x28) != 2) return 0;
    u32 com = 9;
    if (how) com = how == 1 ? 7 : 8;
    return psx_cd_control(com, 0, mem_r32(K_KCD) + 0x28) ? 1u : 0u;
}

/* 8002B610 */
void kcd_ring_init(u32 base, s32 size, u32 form2)
{
    
    const s32 unit = form2 ? 0x918 : 0x800;
    const s32 slots = size / unit;
    const u32 r = mem_r32(K_RING_STATE);
    mem_w32(r, 8);
    mem_w32(r + 0x10, base);
    mem_w32(r + 0x08, form2);
    mem_w32(r + 0x18, 0);
    mem_w32(r + 0x28, 0);
    mem_w32(r + 0x34, 0);
    mem_w32(r + 0x38, 0);
    mem_w32(r + 0x0C, ((u32)(slots)));
    mem_w32(r + 0x14, base + ((u32)(8 * slots)) * 4);
    mem_w32(r + 0x1C, base);
    mem_w32(r + 0x04, ((u32)((unit - 32) >> 2)));
    mem_w32(r + 0x20, mem_r32(r + 0x14));
    mem_w32(r + 0x24, 0xFFFFFFFFu);
    mem_w32(r + 0x2C, mem_r32(r + 0x1C));
    mem_w32(r + 0x30, mem_r32(r + 0x20));
    mem_w32(r + 0x3C, mem_r32(r + 0x1C));
    mem_w32(r + 0x40, mem_r32(r + 0x20));
}

/* 8002B6D0 */
void kcd_ring_clear(void)
{
    
    const u32 r = mem_r32(K_RING_STATE);
    u32 p = mem_r32(r + 0x10);
    const u32 stride = mem_r32(r) * 4;
    for (s32 k = 0; k < mem_r32s(mem_r32(K_RING_STATE) + 0x0C); ++k, p += stride) mem_w8(p, 0);
}

/* 8002B760 */
void kcd_ring_put(void)
{
    
    GUEST_FRAME(f, 0x20);
    u32 r = mem_r32(K_RING_STATE);
    u32 e = mem_r32(r + 0x2C);
    const u32 b = mem_r8(e);
    if (b == 2 || b == 4) return;
    psx_cd_get_sector(e, mem_r32(r));
    if (mem_r8(e) != 1) {
        mem_w8(e, 0);
        return;
    }
    r = mem_r32(K_RING_STATE);
    if (mem_r32(r + 0x24) != mem_r16(e + 6)) {
        if (mem_r8(e + 1)) return;
        u32 slot = mem_r32(r + 0x1C);
        mem_w32(r + 0x2C, slot);
        mem_w32(r + 0x30, mem_r32(r + 0x20));
        if (mem_r32s(r + 0x0C) < mem_r32s(r + 0x18) + ((s32)(mem_r8(e + 2)))) {
            mem_w8(e, 4);
            const u32 r2 = mem_r32(K_RING_STATE);
            mem_w32(r2 + 0x1C, mem_r32(r2 + 0x10));
            const u32 data = mem_r32(r2 + 0x14);
            slot = mem_r32(r2 + 0x1C);
            mem_w32(r2 + 0x18, 0);
            mem_w32(r2 + 0x2C, slot);
            mem_w32(r2 + 0x20, data);
            mem_w32(r2 + 0x30, data);
            if (mem_r8(slot) == 2) return;
        }
        const u32 r3 = mem_r32(K_RING_STATE);
        mem_w32(r3 + 0x24, mem_r16(e + 6));
        if (e != slot) {
            u32 from = e, to = slot;
            e = mem_r32(r3 + 0x1C);
            for (s32 k = 0; k < mem_r32s(mem_r32(K_RING_STATE)); ++k, from += 4, to += 4) mem_w32(to, mem_r32(from));
        }
    } else if (mem_r32(r + 0x28) + 1 != mem_r8(e + 1)) {
        return;
    }
    r = mem_r32(K_RING_STATE);
    const u32 words = mem_r32(r + 0x04), stride = mem_r32(r);
    mem_w32(r + 0x28, mem_r8(e + 1));
    psx_cd_get_sector(mem_r32(r + 0x30), words);
    r = mem_r32(K_RING_STATE);
    if (mem_r32(r + 0x28) + 1 == mem_r8(e + 2)) {
        u32 slot = mem_r32(r + 0x1C), data = mem_r32(r + 0x20);
        u32 k = 0;
        do {
            mem_w8(slot, 2);
            slot += stride * 4;
            ++k;
            data += words * 4;
        } while (k < mem_r8(e + 2));
        r = mem_r32(K_RING_STATE);
        mem_w32(r + 0x34, mem_r32(r + 0x34) + 1);
        const s32 used = mem_r32s(r + 0x18) + ((s32)(mem_r8(e + 2)));
        mem_w32(r + 0x18, ((u32)(used)));
        if (used < mem_r32s(r + 0x0C)) {
            mem_w32(r + 0x1C, slot);
            mem_w32(r + 0x20, data);
        } else {
            mem_w32(r + 0x18, 0);
            mem_w32(r + 0x1C, mem_r32(r + 0x10));
            mem_w32(r + 0x20, mem_r32(r + 0x14));
        }
        r = mem_r32(K_RING_STATE);
        mem_w32(r + 0x2C, mem_r32(r + 0x1C));
        mem_w32(r + 0x30, mem_r32(r + 0x20));
    } else {
        mem_w32(r + 0x2C, mem_r32(r + 0x2C) + stride * 4);
        mem_w32(r + 0x30, mem_r32(r + 0x30) + words * 4);
    }
}

/* 8002A79C */
s32 kcd_request_start(u32 entry, u32 dst, u32 ring_size, u32 done, u32 flags)
{
    
    GUEST_FRAME(f, 0x30);
    if (mem_r32(mem_r32(K_KCD))) return -1;
    const u32 sync = psx_cd_sync(1, mem_r32(K_KCD) + 0x28);
    if (sync != 2) return 0;
    if (!(mem_r32(entry) & 0x80000000u)) {
        mem_w32(mem_r32(K_FLAG), 0);
        kcd_call(done, 0xFFFFFFFDu, 0);
        return 1;
    }
    const u32 kcd = mem_r32(K_KCD), st = mem_r32(K_STRM);
    mem_w32(kcd + 0x24, 0);
    mem_w32(st, 0);
    mem_w32(st + 0x40, 0);
    mem_w32(st + 0x34, 0);
    mem_w32(st + 0x08, done);
    mem_w32(st + 0x10, mem_r32(entry + 4));
    const u32 kind = (mem_r32(entry) >> 27) & 3u;
    const u32 now = mem_r32(mem_r32(kcd + 0x20));
    u32 size_of(void) { return (mem_r32(entry) & 0x7FFFFu) << ((mem_r32(entry) >> 24) & 7u); }
    void deadline(u32 s, s32 n) { mem_w32(s + 0x3C, now + 2 + ((u32)(6 * n / 15))); }
    if (kind == 0) {
        mem_w32(st + 0x0C, K_STEP_READ);
        mem_w32(st + 0x04, 0);
        mem_w32(st + 0x18, dst);
        const s32 n = ((s32)(mem_r32(entry) & 0x7FFFFu));
        mem_w32(st + 0x14, ((u32)(n)));
        s32 v = n - 1;
        if (v < 0) v = n + 0x1FE;
        mem_w32(st + 0x2C, mem_r32(st + 0x10) + ((u32)(v >> 9)));
        kcd_seek();
        return 1;
    }
    if (kind == 2) {
        kcd_cd_mix(1);
        if (flags & 0x1000u) mem_w32(mem_r32(K_STRM), mem_r32(mem_r32(K_STRM)) | 0x4000u);
        const u32 s = mem_r32(K_STRM);
        mem_w32(s + 0x0C, K_STEP_STREAM);
        mem_w32(s + 0x04, K_POLL_STREAM);
        mem_w8(s + 0x1C, 1);
        mem_w32(s, mem_r32(s) | 0x400u);
        mem_w8(mem_r32(K_STRM) + 0x1D, (mem_r32(entry) >> 19) & 0x1Fu);
        const u32 s2 = mem_r32(K_STRM);
        const u32 n = size_of();
        mem_w32(s2 + 0x14, n);
        mem_w32(s2 + 0x3C, now + 2);
        mem_w32(s2 + 0x2C, mem_r32(s2 + 0x10) + n - 1);
        deadline(s2, ((s32)(n)));
        kcd_seek();
        return 1;
    }
    if (kind == 3) {
        kcd_cd_mix(1);
        if (flags & 0x1000u) mem_w32(mem_r32(K_STRM), mem_r32(mem_r32(K_STRM)) | 0x4000u);
        else if (flags & 0x4000u) mem_w32(mem_r32(K_STRM), mem_r32(mem_r32(K_STRM)) | 0x8000u);
    }
    if (kind == 1 || kind == 3) {
        if (flags & 0x800u) mem_w32(mem_r32(K_KCD) + 0x24, 1);
        const u32 s = mem_r32(K_STRM);
        mem_w32(s + 0x0C, K_STEP_STREAM);
        mem_w32(s + 0x04, K_POLL_STREAM);
        if (kind == 1) mem_w32(s + 0x18, dst);
        mem_w8(s + 0x1C, 1);
        if (kind == 3) mem_w32(s + 0x18, dst);
        mem_w32(s, mem_r32(s) | 0x2000u);
        mem_w8(mem_r32(K_STRM) + 0x1D, (mem_r32(entry) >> 19) & 0x1Fu);
        const u32 s2 = mem_r32(K_STRM);
        const u32 n = size_of();
        mem_w32(s2 + 0x14, n);
        mem_w32(s2 + 0x2C, mem_r32(s2 + 0x10) + n - 1);
        kcd_ring_init(dst, ((s32)(ring_size)), (flags & 0x2000u) ? 1 : 0);
        kcd_ring_clear();
        const u32 s3 = mem_r32(K_STRM);
        mem_w32(s3 + 0x3C, now + 2);
        deadline(s3, mem_r32s(s3 + 0x14));
        kcd_seek();
        return 1;
    }
    return -1;
}

u32 kcd_request_done(u32 result)
{
    
    const u32 q = mem_r32(K_REQ);
    mem_w32(q + 0x168, 1);
    mem_w32(q + 0x16C, result);
    return 1;
}

u32 kcd_cmd_wait(u32 rec)
{
    const u32 q = mem_r32(K_REQ);
    if (!mem_r32(q + 0x168)) return 0;
    if (mem_r32(q + 0x16C) != 0xFFFFFFFEu) {
        mem_w32(q + 0x174, 0xFFFFFFFFu);
        return 1;
    }
    mem_w8(rec + 1, 0);
    return 0;
}

/* 8002BDC4 */
u32 kcd_cmd_none(u32 )
{
    
    return 1;
}

/* 8002BDCC */
u32 kcd_cmd_stop(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(mem_r32(K_REQ) + 0x174, 0xFFFFFFFFu);
    const u32 r = kcd_stop(mem_r32(rec + 4));
    if (r) mem_w32(mem_r32(K_REQ) + 0x178, 0);
    return r;
}

/* 8002BE14 */
u32 kcd_cmd_stream(u32 rec)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 st = mem_r8(rec + 1);
    if (st == 1) return kcd_cmd_wait(rec);
    if (st) return 0;
    const u32 q = mem_r32(K_REQ);
    mem_w32(q + 0x174, ((u32)(mem_r16s(rec + 2))));
    mem_w32(q + 0x168, 0);
    const u32 e = kcd_entry(((u32)(mem_r16s(rec + 2))));
    mem_w32(FRAME_AT(f, 0x10), 0);
    if (kcd_request_start(e, mem_r32(rec + 4), 0, K_REQUEST_DONE, 0) == 1) mem_w8(rec + 1, 1);
    return 0;
}

/* 8002C1D4 */
u32 kcd_cmd_video(u32 rec)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 st = mem_r8(rec + 1);
    if (st == 1) return kcd_cmd_wait(rec);
    if (st) return 0;
    const u32 q = mem_r32(K_REQ);
    mem_w32(q + 0x164, 0xFF);
    kcd_cd_volume(0xFF, mem_r32(q + 0x160));
    u32 flags = mem_r32(rec + 12);
    if (!(mem_r16(rec + 2) & 0x1000u)) flags &= 0xFFFFEFFFu;
    const u32 q2 = mem_r32(K_REQ);
    mem_w32(q2 + 0x168, 0);
    mem_w32(q2 + 0x174, ((u32)(mem_r16s(rec + 2))));
    const u32 e = kcd_entry(((u32)(mem_r16s(rec + 2))));
    mem_w32(FRAME_AT(f, 0x10), flags);
    if (kcd_request_start(e, mem_r32(rec + 4), mem_r32(rec + 8), K_REQUEST_DONE, flags) == 1) mem_w8(rec + 1, 1);
    return 0;
}

/* 8002C41C */
u32 kcd_cmd_pause(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    kcd_pause(mem_r32(rec + 4));
    mem_w32(mem_r32(K_REQ) + 0x178, mem_r32(rec + 4));
    return 1;
}

u32 kcd_command(u32 rec)
{
    switch (mem_r8(rec)) {
    case 0: return kcd_cmd_none(rec);
    case 1: return kcd_cmd_stop(rec);
    case 2: return kcd_cmd_stream(rec);
    case 3: return kcd_cmd_voice(rec);
    case 4: return kcd_cmd_video(rec);
    case 5: return kcd_cmd_fade_stop(rec);
    case 6: return kcd_cmd_pause(rec);
    default:
        unported(0x800B0390u + 4 * mem_r8(rec), "a KCd command past the table");
        return 0;
    }
}

/* 8002BEE4 */
u32 kcd_cmd_voice(u32 rec)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 q = mem_r32(K_REQ);
    if (mem_r32(q + 0x178)) return 0;
    const u32 st = mem_r8(rec + 1);
    const u32 p = mem_r32(rec + 4);
    if (st == 1) {
        if (kcd_stream_flags() & 0x1000000u) {
            const s32 d = mem_r32s(mem_r32(G_SCENE) + 32) - mem_r32s(mem_r32(K_REQ) + 0x170);
            const s32 div = mem_r16s(p + 4);
            s32 lvl = div ? (255 * d) / div : (255 * d) >> 7;
            if (lvl < 0) lvl = 0;
            if (lvl >= 256) {
                lvl = 0xFF;
                mem_w8(rec + 1, 2);
            }
            const u32 q2 = mem_r32(K_REQ);
            mem_w32(q2 + 0x164, ((u32)(lvl)));
            kcd_cd_volume(lvl, mem_r32(q2 + 0x160));
        } else {
            mem_w32(mem_r32(K_REQ) + 0x170, mem_r32(mem_r32(G_SCENE) + 32));
        }
        if (mem_r32(mem_r32(K_REQ) + 0x168)) mem_w8(rec + 1, 2);
        return 0;
    }
    if (st == 2) {
        const u32 q2 = mem_r32(K_REQ);
        if (!mem_r32(q2 + 0x168)) return 0;
        if (mem_r32(q2 + 0x16C) == 0xFFFFFFFEu) {
            mem_w8(rec + 1, 0);
        } else if (!mem_r32(p + 8)) {
            mem_w32(q2 + 0x174, 0xFFFFFFFFu);
            return 1;
        } else {
            mem_w8(rec + 1, 0);
            mem_w32(rec + 4, mem_r32(p + 8));
        }
        return 0;
    }
    if (st) return 0;
    mem_w32(q + 0x164, mem_r16s(p + 2) ? 0u : 0xFFu);
    const u32 q2 = mem_r32(K_REQ);
    kcd_cd_volume(mem_r32s(q2 + 0x164), mem_r32(q2 + 0x160));
    u32 id = ((u32)(mem_r16s(p)));
    if (!mem_r32(rec + 8)) id &= 0xFFFFEFFFu;
    mem_w32(mem_r32(K_REQ) + 0x174, id);
    const u32 e = kcd_entry(id);
    const u32 loc = FRAME_AT(f, 0x18);
    const u32 w0 = mem_r32(e);
    mem_w32(loc, w0);
    mem_w32(loc + 4, mem_r32(e + 4) + ((u32)(mem_r16s(p + 6))));
    const u32 skip = ((u32)(mem_r16s(p + 6) >> (mem_r8(e + 3) & 7u)));
    mem_w32(loc, (w0 & 0xFFF80000u) | (((w0 & 0x7FFFFu) - skip) & 0x7FFFFu));
    mem_w32(mem_r32(K_REQ) + 0x168, 0);
    const u32 flags = (id & 0x1000u) ? 0x1000u : 0u;
    mem_w32(FRAME_AT(f, 0x10), flags);
    if (kcd_request_start(loc, 0, 0, K_REQUEST_DONE, flags) != 1) return 0;
    if (mem_r16s(p + 2)) {
        mem_w8(rec + 1, 1);
        mem_w32(mem_r32(K_REQ) + 0x170, mem_r32(mem_r32(G_SCENE) + 32));
        return 0;
    }
    mem_w8(rec + 1, 2);
    return 0;
}

/* 8002C2E4 */
u32 kcd_cmd_fade_stop(u32 rec)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r32(mem_r32(K_REQ) + 0x178)) return 0;
    const u32 st = mem_r8(rec + 1);
    if (st == 2) {
        const u32 r = kcd_stop(0);
        if (r) mem_w32(mem_r32(K_REQ) + 0x178, 0);
        return r;
    }
    if (st > 2) return 0;
    if (st == 0) {
        mem_w32(mem_r32(K_REQ) + 0x170, mem_r32(mem_r32(G_SCENE) + 32));
        mem_w8(rec + 1, 1);
    }
    const s32 d = mem_r32s(mem_r32(G_SCENE) + 32) - mem_r32s(mem_r32(K_REQ) + 0x170);
    s32 v = 0x1000 - (((s32)(((u32)(d)) << 12)) >> 6);
    if (v >= 0x1001) v = 0x1000;
    if (v < 0) v = 0;
    s32 lvl = (mem_r32s(mem_r32(K_REQ) + 0x164) * v) >> 12;
    if (lvl < 5) {
        mem_w8(rec + 1, 2);
        lvl = 0;
        mem_w32(mem_r32(K_REQ) + 0x164, 0);
    }
    kcd_cd_volume(lvl, mem_r32(mem_r32(K_REQ) + 0x160));
    return 0;
}

/* 8002B588 */
u32 kcd_stream_flags(void)
{
    
    return mem_r32(mem_r32(K_STRM));
}

/* 8002C45C */
u32 kcd_run(u32 rec)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 r = kcd_command(rec);
    if (!r) return 0;
    const u32 cb = mem_r32(rec + 16);
    if (cb) kcd_call(cb, mem_r32(mem_r32(K_REQ) + 0x16C), 0);
    return r;
}

/* 8002C4DC */
void kcd_pump(void)
{
    
    GUEST_FRAME(f, 0x18);
    kcd_frame();
    const u32 q = mem_r32(K_REQ);
    if (mem_r32(q + 0x148)) {
        if (kcd_run(q + 0x14C)) mem_w32(mem_r32(K_REQ) + 0x148, 0);
        return;
    }
    const s32 taken = mem_r32s(q);
    if (taken >= mem_r32s(q + 4)) return;
    if (kcd_run(q + 8 + 20 * (((u32)(taken)) & 0xFu))) mem_w32(mem_r32(K_REQ), mem_r32(mem_r32(K_REQ)) + 1);
}

/* 8009B6AC */
u32 call_guest(u32 fn, u32 a0, u32 a1)
{
    switch (fn) {
    case K_SECTOR_READER: kcd_sector_reader(a0, a1); return 0;
    case K_MOVIE_READER: kcd_movie_reader(a0, a1); return 0;
    case K_SYNC_CB: kcd_sync_cb(a0, a1); return 0;
    case K_STEP_READ: kcd_step_read(); return 0;
    case K_STEP_STREAM: kcd_step_stream(); return 0;
    case K_POLL_STREAM: return kcd_poll_stream(a0);
    case K_REQUEST_DONE: return kcd_request_done(a0);
    case 0x8009B6ACu:
        
        mem_w32(0x800BD0C8u, 0);
        return 0;
    case 0x800357B4u:
        
        mem_w32(mem_r32(0x800BCBE0u) + 8, 0);
        return mem_r32(0x800BCBE0u);
    case 0x8009B904u:
        
        mem_w32(mem_r32(0x800BCE60u) + 0x44, 0);
        return 0;
    case 0x80057170u: gmv_strip_done(); return 0;
    case 0x80056C9Cu: return gmv_stream_ended();
    case 0x80057CC4u: return gmv_subtitles_loaded();
    case 0x80056A44u: return radio_stream_ended();
    default: return call_by_address(fn, "a function called through a pointer", a0, a1, 0, 0);
    }
}
