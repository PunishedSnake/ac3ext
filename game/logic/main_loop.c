/*
 * main_loop.c - translated from upstream AC3-decomp engine/sim/game/main_loop.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISP_GLOBALS (0x800BCE48u)

#define K_DISP_BUFFERS (0x800BCE58u)

#define K_PAD_BASE (0x800BCB84u)

#define K_RUMBLE (0x800BCBA4u)

#define K_OVERLAY_LIST (0x800BCB98u)

#define K_GROUP_TABLE (0x800B0134u)

#define K_PAD_ID_TABLES (0x800B01C4u)

#define K_ACT_TABLES (0x800B01D4u)

#define K_RUMBLE_PATTERN (0x800B0340u)

#define K_PAD_ACT (0x800C04DCu)

static s32 s16v(u32 v)
{ return ((s32)(((s16)(v)))); }

/* 800265F0 */
s32 pad_id_cmp(u32 a, u32 b)
{
    
    for (;;) {
        const u32 x = mem_r16(a);
        const s32 d = s16v(x) - s16v(mem_r16(b));
        if (d) return d;
        a += 2;
        if (!x) return 0;
        b += 2;
    }
}

/* 80026628 */
u32 pad_id_lookup(u32 table)
{
    
    u32 e = K_PAD_ID_TABLES;
    for (u32 k = 0; k < 2; ++k, e += 8)
        if (!pad_id_cmp(table, mem_r32(e + 4))) return mem_r32(e);
    return 0xFFFFFFFEu;
}

/* 80026694 */
u32 pad_mode_code(u32 id)
{
    
    switch (id) {
    case 1: return 3;
    case 2: return 2;
    case 3: return 5;
    case 4: return 1;
    case 5: return 4;
    case 6: return 7;
    case 7: return 6;
    default: return 0xFFFFFFFFu;
    }
}

/* 80026700 */
u32 pad_act_byte(u32 id, u32 which)
{
    
    const u32 base = mem_r32(K_PAD_BASE);
    const u32 n = mem_r32(base + (K_PAD_ACT - 0x800C0418u));
    if (((s32)(n)) <= 0) return 0;
    u32 e = mem_r32(base + (K_PAD_ACT - 0x800C0418u) + 4);
    for (u32 k = 0;; e += 3) {
        ++k;
        if (mem_r8(e) == id) return mem_r8(e + which);
        if (((s32)(k)) >= ((s32)(n))) return 0;
    }
}

/* 800267F0 */
u32 pad_act_bit(u32 info)
{
    
    GUEST_FRAME(f, 32);
    u32 e = K_ACT_TABLES;
    for (u32 k = 0; k < 3; ++k, e += 4)
        if (!bytes3_differ(info, e + 1)) return mem_r8(e);
    return 0;
}

/* 8002685C */
u32 pad_setup(u32 rec)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 port = mem_r8(rec);
    u32 result = 0;
    const u32 state = psx_pad_get_state(port);
    const u32 cur_id = psx_pad_info_mode(port, 1, 0);
    const u32 ex_id = psx_pad_info_mode(port, 2, 0);
    mem_w8(rec + 2, state);
    const u32 pad = mem_r32(rec + 4);
    if (!state) {
        mem_w8(pad, 0);
        mem_w8(pad + 1, 0);
        mem_w16(pad + 10, 0);
        mem_w8(rec + 1, 0);
        return 0;
    }
    const u32 phase = mem_r8(rec + 1);
    if (phase == 1) {
        if (state != 6) return 0;
        for (u32 k = 8; k <= 13; ++k) mem_w8(rec + k, 0xFF);
        const u32 acts = psx_pad_info_act(port, 0xFFFFFFFFu, 0) & 0xFFu;
        u32 found = 0;
        const u32 info = FRAME_AT(f, 0x20);
        for (u32 k = 0; k < acts && k < 6; ++k) {
            mem_w8(info, psx_pad_info_act(port, k, 1));
            mem_w8(info + 1, psx_pad_info_act(port, k, 2));
            mem_w8(info + 2, psx_pad_info_act(port, k, 3));
            const u32 bit = pad_act_bit(info);
            if (bit) mem_w8(rec + 8 + (found++ & 0xFFu), k);
            mem_w8(pad + 1, mem_r8(pad + 1) | (bit & 0xFFu));
        }
        libpad_set_act_align(port, rec + 8);
        mem_w8(rec + 1, 2);
        return 0;
    }
    if (phase >= 2) {
        if (phase != 2) {
            mem_w8(rec + 1, 0);
            return 0;
        }
        if (state != 6) return 0;
        u32 n = 0;
        for (u32 k = 0; k < 6; ++k)
            if ((mem_r8(pad + 1) >> k) & 1u) ++n;
        libpad_set_act(port, pad + 2, n);
        mem_w16(pad + 10, ex_id);
        return cur_id;
    }
    if (state != 2) {
        if (state == 6) {
            const u32 ids = FRAME_AT(f, 0x10);
            const u32 count = psx_pad_info_mode(port, 4, 0xFFFFFFFFu);
            for (u32 k = 0; k < 8; ++k) mem_w16(ids + 2 * k, 0);
            for (u32 k = 0; ((s32)(k)) < ((s32)(count)) && k < 7; ++k)
                mem_w16(ids + 2 * k, psx_pad_info_mode(port, 4, k));
            const u32 id = pad_id_lookup(ids);
            const u32 mode = pad_act_byte(id, 1);
            const u32 lock = pad_act_byte(id, 2);
            mem_w8(pad, id & 0xFFu);
            libpad_set_main_mode(port, mode, lock);
            mem_w8(pad + 1, 0);
            mem_w8(rec + 1, 1);
        }
        return result;
    }
    mem_w8(pad, pad_mode_code(cur_id) & 0xFFu);
    mem_w8(pad + 1, mem_r8(mem_r32(K_PAD_BASE) + (0x800C04E4u - 0x800C0418u)) & 1u);
    libpad_set_act(port, pad + 2, 2);
    mem_w16(pad + 10, ex_id);
    return cur_id;
}

/* 80026BA4 */
void pad_parse(u32 buf, u32 rec)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 pad = mem_r32(rec + 4);
    u32 head = mem_r16(buf);
    const u32 had = mem_r8(pad + 12);
    mem_w8(pad + 13, 0);
    bool setup_status = false;
    if (had || (head & 0xFFu) != 0) {
        if (mem_r8(rec + 14)) {
            if (pad_setup(rec)) mem_w8(rec + 14, 0);
            else setup_status = true;
        }
    } else {
        if (!pad_setup(rec)) {
            head = 0;
            setup_status = true;
        }
    }
    if (setup_status) mem_w8(pad + 13, 2);
    void clear_axes(bool with24) {
        if (with24) mem_w16(pad + 24, 0);
        mem_w16(pad + 22, 0);
        mem_w16(pad + 20, 0);
        mem_w16(pad + 18, 0);
    }
    if ((head & 0xFFu) != 0) {
        mem_w8(pad + 13, mem_r8(pad + 12) ? 8 : 1);
        mem_w8(rec + 1, 0);
        for (u32 k = 0; k < 8; ++k) mem_w8(pad + k, 0);
        mem_w16(pad + 8, 0);
        mem_w16(pad + 10, 0);
        mem_w8(pad + 12, 0);
        mem_w16(pad + 16, 0);
        mem_w16(pad + 14, 0);
        clear_axes(true);
        return;
    }
    u32 type = head >> 8;
    if (mem_r8(pad + 12) && mem_r16(pad + 10)) {
        psx_pad_get_state(mem_r8(rec));
        if (psx_pad_info_mode(mem_r8(rec), 2, 0) != mem_r16(pad + 10)) {
            type = 0;
            mem_w8(pad + 13, 4);
            mem_w8(rec + 1, 1);
            mem_w8(rec + 14, 1);
        }
    }
    mem_w8(pad + 12, type & 0xFFu);
    const u32 held = ~mem_r16(buf + 2) & 0xFFFFu;
    const u32 before = ~mem_r16(pad + 14) & 0xFFFFu;
    mem_w16(pad + 14, held);
    mem_w16(pad + 16, held & before);
    const u32 w0 = mem_r16(buf + 4), w1 = mem_r16(buf + 6);
    switch (type & 0xFFFFu) {
    case 0x23: case 0x53: case 0x73:
        mem_w16(pad + 18, w0 >> 8);
        mem_w16(pad + 20, w0 & 0xFFu);
        mem_w16(pad + 22, w1 >> 8);
        mem_w16(pad + 24, w1 & 0xFFu);
        return;
    case 0x12: {
        const s32 dx = ((s8)(w0 >> 8)), dy = ((s8)(w0 & 0xFFu));
        mem_w16(pad + 18, ((u32)(dx)));
        mem_w16(pad + 20, ((u32)(dy)));
        mem_w16(pad + 22, mem_r16(pad + 22) + ((u32)(dx)));
        mem_w16(pad + 24, mem_r16(pad + 24) + ((u32)(dy)));
        return;
    }
    case 0x63:
        mem_w16(pad + 24, 0);
        mem_w16(pad + 22, 0);
        mem_w16(pad + 18, w0);
        mem_w16(pad + 20, w1);
        return;
    case 0xE3:
        mem_w16(pad + 24, 0);
        mem_w16(pad + 22, w0 - mem_r16(pad + 18));
        mem_w16(pad + 18, w0);
        mem_w16(pad + 20, w1);
        return;
    default:
        clear_axes(true);
        return;
    }
}

/* 80026E84 */
void pad_poll(void)
{
    
    GUEST_FRAME(f, 0x28);
    if (!psx_pad_chk_vsync()) return;
    const u32 base = mem_r32(K_PAD_BASE);
    u32 rec(u32 k) { return mem_r32(K_PAD_BASE) + 0x44u + 16u * k; }
    u32 k = 0;
    const u32 h0 = mem_r16(base);
    if ((h0 & 0xFFu) == 0 && (h0 >> 8) == 0x80u) {
        for (u32 i = 0; i < 4; ++i) pad_parse(base + 2 + 8 * i, rec(i));
        k = 4;
    } else {
        pad_parse(base, rec(0));
        for (u32 i = 1; i < 4; ++i) {
            mem_w16(base + 8 * i, 0xFFFF);
            pad_parse(base + 8 * i, rec(i));
        }
        k = 4;
    }
    const u32 b1 = mem_r32(K_PAD_BASE) + 0x22u;
    const u32 h1 = mem_r16(b1);
    if ((h1 & 0xFFu) == 0 && (h1 >> 8) == 0x80u) {
        for (u32 i = k, p = mem_r32(K_PAD_BASE) + 0x24u; i < 8; ++i, p += 8) pad_parse(p, rec(i));
        return;
    }
    pad_parse(b1, rec(k));
    for (u32 i = k + 1, p = b1 + 8; i < 8; ++i, p += 8) {
        mem_w16(p, 0xFFFF);
        pad_parse(p, rec(i));
    }
}

/* 8002895C */
void axes_calibrate(u32 axes, u32 cal)
{
    s32 div(s32 a, s32 b) { return b ? a / b : (a >= 0 ? -1 : 1); }
    for (u32 k = 0; k < 4; ++k, axes += 2, cal += 4) {
        const s32 lo = mem_r8(cal), mid = mem_r8(cal + 1), hi = mem_r8(cal + 2), dead = mem_r8(cal + 3);
        if (s16v(mem_r16(axes)) < lo) mem_w16(axes, ((u32)(lo)));
        if (hi < s16v(mem_r16(axes))) mem_w16(axes, ((u32)(hi)));
        const s32 d = s16v(mem_r16(axes) - ((u32)(mid)));
        if (dead < d) {
            mem_w16(axes, ((u32)(div((d - dead) << 13, 2 * (hi - mid - dead)) - 1)));
        } else if (d >= -dead) {
            mem_w16(axes, 0);
        } else {
            mem_w16(axes, ((u32)(div((d + dead) << 13, -2 * (lo - mid + dead)))));
        }
    }
}

void stick_modern(s32 raw_a, s32 raw_b, s32* a, s32* b)
{
    const float kDead = 0.10f, kFull = 0.95f;
    const float x = AC3_CLAMP((((float)(raw_a)) - 128.0f) / 127.0f, -1.0f, 1.0f);
    const float y = AC3_CLAMP((((float)(raw_b)) - 128.0f) / 127.0f, -1.0f, 1.0f);
    const float r = sqrt(x * x + y * y);
    (*a) = (*b) = 0;
    if (r <= kDead) return;
    const float len = AC3_MIN(1.0f, (r - kDead) / (kFull - kDead));
    const float dx = x / r, dy = y / r, edge = AC3_MAX(fabs(dx), fabs(dy));
    s32 out(float v) { return AC3_CLAMP(((s32)(lround(v * 4096.0f))), -4096, 4095); }
    (*a) = out(dx / edge * len);
    (*b) = out(dy / edge * len);
}

s32 axis_curve(s32 a, bool second)
{
    
    const s32 half = s16v(((u32)(a))) / 2;
    const s32 s = rsin((second ? -half : half) & 0xFFF);
    s32 v = s16v(((u32)(a + 7 * s / 24)));
    if (v < -4096) v = -4096;
    if (v >= 4096) v = 4095;
    return v;
}

/* 80029734 */
void rumble_update(u32 out)
{
    
    u32 big = 0, small = 0;
    u32 e = mem_r32(K_RUMBLE);
    for (u32 k = 0; k < 6; ++k, e += 4) {
        u32 n = mem_r8(e);
        if (!n) continue;
        const u32 type = mem_r8(e + 1), v = mem_r8(e + 2);
        s32 decay = -1;
        bool dec_only = false;
        switch (type) {
        case 0x14: {
            if (big < v) big = v;
            if (small < (v >> 1)) small = v >> 1;
            decay = 4;
            break;
        }
        case 5:
            if (small < v) small = v;
            break;
        case 1: case 2: case 3: case 9:
            if ((type & 1) && big < v) big = v;
            if (type & 2) {
                if (small < v) small = v;
                decay = 2;
            }
            break;
        case 0x10:
            if (small < v) small = v;
            decay = 3;
            break;
        case 0xA1:
            if (big < v) big = v;
            if (small < v) small = v;
            break;
        case 0x1E:
            if (big < (v >> 1)) big = v >> 1;
            if (small < v) small = v;
            decay = 5;
            break;
        case 0xA0:
            if (small < v) small = v;
            break;
        case 0xB4:
            if (big < v) big = v;
            if (small < v) small = v;
            if (n < 6) decay = 4;
            break;
        case 0xFA:
            if (big < v) big = v;
            if (small < v) small = v;
            if (n < 0x39) decay = 5;
            break;
        case 0: case 4:
            break;
        default:
            dec_only = true;
            break;
        }
        (void)dec_only;
        if (decay >= 0) mem_w8(e + 2, (v - (v >> decay)) & 0xFFu);
        --n;
        mem_w8(e, n & 0xFFu);
        if (!n) mem_w8(e + 1, 0);
    }
    if (big >= 0x100) big = 0xFF;
    if (small >= 0x100) small = 0xFF;
    mem_w8(out, big);
    mem_w8(out + 1, small);
}

/* 80028C24 */
void input_map(u32 pad, u32 in, u32 cfg)
{
    
    GUEST_FRAME(f, 0x40);
    u32 table = cfg;
    u32 buttons = mem_r16(pad + 14);
    mem_w32(in + 24, 0);
    mem_w16(in + 54, 0);
    const u32 type = mem_r8(pad + 12);
    u32 bits = 0;
    const u32 axes = FRAME_AT(f, 0x10);
    void map_axes(u32 tbl) {
        for (u32 k = 0; k < 6; ++k) {
            const u32 idx = mem_r8(tbl + 82 + k);
            const u32 slot = in + 28 + 4 * k;
            if (idx == 255) {
                mem_w32(slot, 0);
                continue;
            }
            s32 v = s16v(mem_r16(axes + 2 * idx));
            mem_w32(in + 24, mem_r32(in + 24) | (1u << k));
            const u32 fl = mem_r16(tbl + 80);
            if (fl & 1u) v = axis_curve(v, false);
            else if (fl & 2u) v = axis_curve(v, true);
            mem_w32(slot, ((u32)(v)));
        }
    }
    void load_axes(void) {
        for (u32 k = 0; k < 4; ++k) mem_w16(axes + 2 * k, mem_r16(pad + 18 + 2 * k));
    }
    void clear_all(u32 kind) {
        mem_w32(in + 4, kind);
        for (size_t _i1 = 0; _i1 < 10; ++_i1) { const u32 o = ((const u32[]){16u, 12u, 8u, 24u, 36u, 32u, 28u, 48u, 44u, 40u})[_i1]; mem_w32(in + o, 0); }
        mem_w8(in + 56, 0);
        mem_w8(in + 59, 0);
        mem_w8(in + 58, 0);
        mem_w8(in + 57, 0);
    }
    if (type == 0x41 || type == 0x43) {
        mem_w32(in + 4, 1);
    } else if (type == 0x23) {
        mem_w32(in + 4, 16);
        table = cfg + 368;
        load_axes();
        axes_calibrate(axes, cfg + 432);
        map_axes(table);
        const s32 a0 = s16v(mem_r16(axes)), a2 = s16v(mem_r16(axes + 4)), a3 = s16v(mem_r16(axes + 6));
        if (a0 >= 1537) buttons |= 0x4000u;
        if (a3 >= 1537) buttons |= 0x8000u;
        if (a2 >= 1537) buttons |= 0x400u;
        if (buttons & 0x400u) buttons |= 0x100u;
        if (buttons & 0x800u) buttons |= 0x200u;
    } else if (type == 0x53 || type == 0x73) {
        u32 kind = 8;
        if (type == 0x73) {
            kind = 4;
            if (mem_r16(pad + 10) == 7) table = cfg + 184;
            else {
                table = cfg + 92;
                kind = 2;
            }
        } else {
            table = cfg + 276;
        }
        mem_w32(in + 4, kind);
        load_axes();
        if (type == 0x73 && option(&Settings::analog_sticks)) {
            for (u32 k = 0; k < 4; k += 2) {
                s32 a = 0, b = 0;
                stick_modern(s16v(mem_r16(axes + 2 * k)), s16v(mem_r16(axes + 2 * k + 2)), &(a), &(b));
                mem_w16(axes + 2 * k, ((u32)(a)));
                mem_w16(axes + 2 * k + 2, ((u32)(b)));
            }
        } else {
            axes_calibrate(axes, table + 64);
        }
        map_axes(table);
        const s32 x = s16v(mem_r16(axes + (type == 0x53 ? 0 : 4)));
        const s32 y = s16v(mem_r16(axes + (type == 0x53 ? 2 : 6)));
        const s32 t = type == 0x53 ? 1536 : 3754;
        if (x < -t) bits = 1;
        if (x > t) bits |= 2;
        if (y < -t) bits |= 4;
        if (t < y) bits |= 8;
    } else if (type == 0) {
        buttons = 0;
        clear_all(0);
    } else {
        buttons = 0;
        clear_all(32);
    }
    const u32 status = mem_r8(pad + 13);
    if (status & 1u) mem_w16(in + 54, mem_r16(in + 54) | 2u);
    else if (status & 2u) mem_w16(in + 54, mem_r16(in + 54) | 8u);
    else if (status & 8u) mem_w16(in + 54, mem_r16(in + 54) | 1u);
    for (u32 i = 0; i < 32; ++i) {
        const s32 mask = s16v(mem_r16(table + 2 * i));
        if (mask && (((s32)(buttons)) & mask)) bits |= 1u << i;
    }
    const u32 opts = mem_r32(table + 88);
    if (opts & 0x10u) {
        if (bits & 0x200000u) {
            const u32 c = mem_r8(in + 57);
            bits &= ~0x200000u;
            if (c >= 7) bits |= 0x2000u;
            else {
                mem_w8(in + 57, c + 1);
                if (((c + 1) & 0xFFu) >= 7) bits |= 0x2000u;
            }
        } else {
            if (mem_r8(in + 57) - 1u < 6u) bits |= 0x200000u;
            mem_w8(in + 57, 0);
        }
    }
    if (opts & 8u) {
        if (bits & 0x4000u) {
            const u32 c = mem_r8(in + 58);
            bits &= ~0x4000u;
            if (c >= 10) bits |= 0x80000000u;
            else {
                mem_w8(in + 58, c + 1);
                if (((c + 1) & 0xFFu) >= 10) bits |= 0x80000000u;
            }
        } else {
            if (mem_r8(in + 58) - 1u < 9u) bits |= 0x4000u;
            mem_w8(in + 58, 0);
        }
    }
    const u32 prev = mem_r32(in + 8);
    const u32 dir = bits & 0xFu;
    mem_w32(in + 8, bits);
    const u32 pressed = ~prev & bits;
    mem_w32(in + 12, pressed);
    mem_w32(in + 16, pressed);
    mem_w32(in + 20, prev & ~bits);
    if (dir && dir == (prev & 0xFu)) mem_w8(in + 56, mem_r8(in + 56) + 1);
    else mem_w8(in + 56, 0);
    const u32 rep = mem_r8(in + 56);
    if (rep >= 0x17 && !(rep & 3u)) mem_w32(in + 16, mem_r32(in + 16) | dir);
    const u32 fl = mem_r16(table + 80);
    if (fl & 4u) mem_w32(in + 28, 0u - mem_r32(in + 28));
    if (fl & 8u) mem_w32(in + 40, 0u - mem_r32(in + 40));
    if (fl & 0x10u) mem_w32(in + 44, 0u - mem_r32(in + 44));
    rumble_update(in + 52);
    if ((mem_r32(in) & 1u) && !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        u32 big = mem_r8(in + 52), small = mem_r8(in + 53);
        const u32 caps = mem_r8(pad + 1);
        if (!(caps & 1u)) small = (small + big) >> 1;
        if (!(caps & 2u)) big = (big + small) >> 1;
        u32 out = pad + 2;
        const u32 pulse =
            (mem_r32s(K_RUMBLE_PATTERN + ((big >> 2) & 0x3Cu)) >> (mem_r32(mem_r32(G_SCENE) + 36) & 31u)) & 1u;
        if (!mem_r16(pad + 10) && mem_r8(pad + 12)) {
            mem_w8(pad + 2, 64);
            out = pad + 3;
        }
        if (caps & 1u) mem_w8(out++, pulse);
        if (caps & 2u) mem_w8(out, small);
    } else {
        for (u32 k = 2; k <= 7; ++k) mem_w8(pad + k, 0);
    }
}

/* 80025BC8 */
void display_env_update(void)
{
    
    const u32 d = mem_r32(K_DISP_GLOBALS);
    u32 fl = mem_r32(d);
    if (!fl) return;
    const u32 bufs = mem_r32(K_DISP_BUFFERS);
    if (fl & 0x40u) {
        const u32 mode = mem_r32(d + 4);
        mem_w32(d, fl & ~0x40u);
        if (mode == 0) {
            mem_w32(bufs + 4, 0x800BD1E4u);
            mem_w32(bufs + 4120, 0x800BD1F8u);
        } else if (mode == 1) {
            mem_w32(bufs + 4, 0x800BD20Cu);
            mem_w32(bufs + 4120, 0x800BD20Cu);
        }
        fl = mem_r32(d);
    }
    if (fl & 1u) {
        const u32 mode = mem_r32(d + 4);
        mem_w32(d, (fl & ~1u) | 0x40u);
        if (mode == 0) {
            mem_w32(bufs, 0x800BD0D0u);
            mem_w32(bufs + 4116, 0x800BD12Cu);
        } else if (mode == 1) {
            mem_w32(bufs, 0x800BD188u);
            mem_w32(bufs + 4116, 0x800BD188u);
        }
    }
    fl = mem_r32(d);
    if (fl & 0x10u) {
        mem_w32(d, fl & ~0x10u);
        mem_w32(bufs + 4, d + 24);
        mem_w32(bufs + 4120, d + 24);
        mem_w32(d, mem_r32(d) | 1u);
        fl = mem_r32(d);
    }
    if (fl & 0x20u) {
        mem_w32(d, fl & ~0x20u);
        mem_w32(bufs, d + 44);
        mem_w32(bufs + 4116, d + 44);
        mem_w32(d, mem_r32(d) | 1u);
    }
    if (mem_r32(d) & 2u) {
        mem_w32(d, mem_r32(d) & ~2u);
        for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 a = ((const u32[]){0x800BD1ECu, 0x800BD200u, 0x800BD214u})[_i2]; 
            mem_w16(a, mem_r16(d + 8));
            mem_w16(a + 2, mem_r16(d + 12));
         }
    }
    fl = mem_r32(d);
    if (fl & 4u) {
        mem_w32(d, fl & ~4u);
        mem_w8(0x800BD1A0u, 0);
        mem_w8(0x800BD144u, 0);
        mem_w8(0x800BD0E8u, 0);
        fl = mem_r32(d);
    }
    if (fl & 8u) {
        mem_w32(d, fl & ~8u);
        const u32 r = mem_r8(d + 16), gg = mem_r8(d + 17), b = mem_r8(d + 18);
        for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 a = ((const u32[]){0x800BD0E8u, 0x800BD144u, 0x800BD1A0u})[_i3]; 
            mem_w8(a, 1);
            mem_w8(a + 1, r);
            mem_w8(a + 2, gg);
            mem_w8(a + 3, b);
         }
    }
}

/* 80026050 */
void buffers_flip(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sc = mem_r32(G_SCENE);
    const u32 idx = mem_r32(sc + 4) ^ 1u;
    mem_w32(sc + 4, idx);
    const u32 b = mem_r32(K_DISP_BUFFERS) + 4116u * idx;
    mem_w32(sc + 8, b + 12);
    mem_w32(sc + 12, b + 8);
    mem_w32(sc + 16, b + 16);
    mem_w32(sc + 20, b + 20);
    clear_otag_r(b + 8, 3);
}

/* 800278A8 */
u32 overlay_packets(u32 ot, u32 p)
{
    
    const u32 list = mem_r32(K_OVERLAY_LIST);
    const s32 n = mem_r32s(list);
    u32 src = list + 4;
    for (s32 k = 0; k < n; ++k, src += 8, p += 20) {
        mem_w32(p + 4, 0x64808080u);
        mem_w32(p + 8, mem_r32(src));
        mem_w32(p + 16, 0x00060006u);
        mem_w32(p + 12, mem_r32(src + 4));
        mem_w32(p, mem_r32(ot) | 0x04000000u);
        mem_w32(ot, p & 0x00FFFFFFu);
    }
    mem_w8(p + 3, 1);
    mem_w32(p + 4, 0xE1000015u);
    mem_w32(0x800BCE68u, 0x00100010u);
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    mem_w32(list, 0);
    return p + 8;
}

void build_dr_env(u32 env)
{
    s32 clampx(s32 v) { return v < 0 ? 0 : (v > 1023 ? 1023 : v); }
    s32 clampy(s32 v) { return v < 0 ? 0 : (v > 511 ? 511 : v); }
    u32 area(u32 cmd, s32 x, s32 y) {
        return (cmd << 24) | ((((u32)(clampy(y))) & 0x3FFu) << 10) | (((u32)(clampx(x))) & 0x3FFu);
    }
    const u32 p = env + 28;
    const s32 cx = s16v(mem_r16(env)), cy = s16v(mem_r16(env + 2)), cw = s16v(mem_r16(env + 4)), ch = s16v(mem_r16(env + 6));
    const s32 ox = s16v(mem_r16(env + 8)), oy = s16v(mem_r16(env + 10));
    mem_w32(p + 4, area(0xE3u, cx, cy));
    mem_w32(p + 8, area(0xE4u, s16v(((u32)(cx + cw - 1))), s16v(((u32)(cy + ch - 1)))));
    mem_w32(p + 12, (0xE5u << 24) | ((((u32)(oy)) & 0x7FFu) << 11) | (((u32)(ox)) & 0x7FFu));
    const u32 tpage = mem_r16(env + 20), dtd = mem_r8(env + 22), dfe = mem_r8(env + 23);
    mem_w32(p + 16, (0xE1u << 24) | (dtd ? 0x200u : 0u) | (dfe ? 0x400u : 0u) | (tpage & 0x9FFu));
    u32 tw = 0;
    {
        const u32 t = env + 12;
        const u32 xlo = mem_r8(t), ylo = mem_r8(t + 2);
        const s32 w = s16v(mem_r16(t + 4)), h = s16v(mem_r16(t + 6));
        tw = (0xE2u << 24) | ((ylo >> 3) << 15) | ((xlo >> 3) << 10) | (((u32)((-h) << 2)) & 0x3E0u) |
             ((((u32)(-w)) & 0xFFu) >> 3);
    }
    mem_w32(p + 20, tw);
    mem_w32(p + 24, 0xE6000000u);
    u32 len = 6;
    if (mem_r8(env + 24)) {
        const s32 w = cw < 0 ? 0 : (cw > 1023 ? 1023 : cw);
        const s32 h = ch < 0 ? 0 : (ch > 511 ? 511 : ch);
        const u32 rgb = mem_r8(env + 25) | (mem_r8(env + 26) << 8) | (mem_r8(env + 27) << 16);
        const u32 wh = (((u32)(((u16)(h)))) << 16) | ((u16)(w));
        if ((cx & 0x3F) || (w & 0x3F)) {
            const u16 tx = ((u16)(cx - ox)), ty = ((u16)(cy - oy));
            mem_w32(p + 28, 0x60000000u | rgb);
            mem_w32(p + 32, (((u32)(ty)) << 16) | tx);
        } else {
            mem_w32(p + 28, 0x02000000u | rgb);
            mem_w32(p + 32, (((u32)(((u16)(cy)))) << 16) | ((u16)(cx)));
        }
        mem_w32(p + 36, wh);
        len = 9;
    }
    mem_w8(p + 3, len);
}

/* 800260C0 */
void frame_present(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 sc = mem_r32(G_SCENE);
    const u32 b = mem_r32(K_DISP_BUFFERS) + 4116u * mem_r32(sc + 4);
    psx_put_disp_env(mem_r32(b + 4));
    const u32 env = mem_r32(b);
    build_dr_env(env);
    mem_w32(env + 28, mem_r32(env + 28) | 0x00FFFFFFu);
    psx_put_draw_env(env);
    if (!(mem_r32(sc) & 4u)) psx_draw_otag(b + 16);
    const u32 nf = ~mem_r32(sc);
    if (nf & 0x20000000u) {
        if (nf & 0x2000000u) mem_w32(sc + 40, mem_r32(sc + 40) + 1);
        else mem_w32(sc, mem_r32(sc) & ~0x2000000u);
    }
    mem_w32(sc + 36, mem_r32(sc + 36) + 1);
}

void flow_phase_return(u32 r)
{
    if (!r) return;
    const u32 sc = mem_r32(G_SCENE);
    if (r & 0x20000000u) {
        mem_w32(sc + 44, r & 0xFFu);
        mem_w32(sc + 48, 0);
    } else if (r & 0x8000000u) {
        mem_w32(sc + 48, 0);
        mem_w32(sc + 44, mem_r32(sc + 44) + 1);
    } else if (r & 0x10000000u) {
        mem_w32(sc + 48, r & 0xFFu);
    } else if (r & 0x4000000u) {
        mem_w32(sc + 48, mem_r32(sc + 48) + 1);
    }
    if (r & 0x28000000u) {
        const u32 grp = K_GROUP_TABLE + 16u * mem_r32(sc + 44);
        mem_w32(sc + 52, mem_r32(grp + 4));
        mem_w32(sc + 60, mem_r32(grp + 8));
        mem_w32(sc + 64, mem_r32(grp + 12));
        if (mem_r32s(sc + 52) < 0) mem_w32(sc + 56, 0xFFFFFFFFu);
    }
    if (r & 0x40000000u) {
        mem_heap_reset(mem_r32(sc + 64));
        mem_w32(sc, mem_r32(sc) | 8u);
    }
}

/* 800273FC */
void mem_heap_reset(u32 base)
{
    
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc + 24, base);
    mem_w32(sc + 28, base);
}

u32 scene_phase_fn(void)
{
    const u32 sc = mem_r32(G_SCENE);
    if (mem_r32(sc + 52) != mem_r32(sc + 56)) return scene_loader_fn();
    const u32 phases = mem_r32(K_GROUP_TABLE + 16u * mem_r32(sc + 44));
    return mem_r32(phases + 4u * mem_r32(sc + 48));
}

u32 up_main_loop(u32 result)
{
    if (is_loader(g_ac3.phase_fn) && (result & 0x2000000u)) {
        const u32 sc = mem_r32(G_SCENE);
        mem_w32(sc + 48, 0);
        mem_w32(sc + 56, mem_r32(sc + 52));
    }
    flow_phase_return(result);
    g_ac3.sp += 0x18;
    kcd_pump();
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc + 20, overlay_packets(mem_r32(sc + 12), mem_r32(sc + 20)));
    mem_w32(mem_r32(G_SCENE) + 72, psx_get_rcnt(0xF2000001u));
    mem_w32(mem_r32(G_SCENE) + 76, psx_get_rcnt(0xF2000001u));
    psx_vsync(mem_r32s(mem_r32(K_DISP_GLOBALS) + 20));
    mem_w32(mem_r32(G_SCENE) + 32, psx_vsync(-1));
    frame_present();
    const u32 s2 = mem_r32(G_SCENE);
    if (mem_r32(s2) & 8u) mem_w32(s2, mem_r32(s2) & ~8u);
    u32 fl = mem_r32(s2);
    if (fl & 0x10000000u) {
        mem_w32(s2, fl & 0xD3FFFFFFu);
    } else {
        if (fl & 0x4000000u) mem_w32(s2, (fl & 0xFBFFFFFFu) | 0x20000000u);
        fl = mem_r32(s2);
        if (fl & 0x8000000u) mem_w32(s2, fl & 0xF7FFFFFFu & 0xDFFFFFFFu);
    }
    return frame_start();
}

u32 frame_start(void)
{
    display_env_update();
    buffers_flip();
    pad_poll();
    const u32 s3 = mem_r32(G_SCENE);
    input_map(s3 + 80, s3 + 288, s3 + 348);
    sound_driver();
    g_ac3.sp -= 0x18;
    return scene_phase_fn();
}
