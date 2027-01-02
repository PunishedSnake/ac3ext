#include "logic/flight_assist.h"
#include "logic/flares.h"
/*
 * main_loop.c - translated from upstream AC3-decomp engine/sim/game/main_loop.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/seat.h"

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
        psx_pad_set_act(port, pad + 2, n);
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
            mem_w8(pad, id & 0xFFu);
            mem_w8(pad + 1, 0);
            mem_w8(rec + 1, 1);
        }
        return result;
    }
    mem_w8(pad, pad_mode_code(cur_id) & 0xFFu);
    mem_w8(pad + 1, mem_r8(mem_r32(K_PAD_BASE) + (0x800C04E4u - 0x800C0418u)) & 1u);
    psx_pad_set_act(port, pad + 2, 2);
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

/* the state pad_poll keeps of a pad: 0 to 3 at the first port, 4 to 7 at the second */
u32 pad_state(u32 k) { return mem_r32(mem_r32(K_PAD_BASE) + 0x44u + 16u * k + 4u); }

/* 80026E84 */
void pad_poll(void)
{
    
    GUEST_FRAME(f, 0x28);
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
            mem_w16(axes, ((u32)(div((d + dead) * 8192, -2 * (lo - mid + dead)))));
        }
    }
}

/* Re-Sublimation: STICK RESPONSE. A radial dead zone (10%, full at 95%)
 * instead of the game's per-axis one, then a response curve on the
 * distance from the centre: linear, smooth (exponent 1.6) or precise (2.4,
 * fine control near the centre, as in AC6-AC7's settings). */
s32 stick_response(int k, s32 in)
{
    static const float k_exp[4] = { 1.0f, 1.0f, 1.6f, 2.4f };
    static s32 table[4][65];
    static bool built;
    if (!built) {
        for (int c = 0; c < 4; c++)
            for (int i = 0; i <= 64; i++) table[c][i] = (s32)lroundf(powf((float)i / 64.0f, k_exp[c]) * 4096.0f);
        built = true;
    }
    if (k < 0 || k > 3) k = 1;
    if (in <= 0) return 0;
    if (in >= 4096) return 4096;
    const s32 i = in >> 6, f = in & 63;   /* (linear between 64 points) */
    return table[k][i] + ((table[k][i + 1] - table[k][i]) * f >> 6);
}

static void stick_curve(s32 raw_a, s32 raw_b, int k, bool square, s32 *a, s32 *b)
{
    const float x = AC3_CLAMP(((float)raw_a - 128.0f) / 127.0f, -1.0f, 1.0f);
    const float y = AC3_CLAMP(((float)raw_b - 128.0f) / 127.0f, -1.0f, 1.0f);
    const float r = sqrtf(x * x + y * y);
    *a = *b = 0;
    if (r <= 0.10f) return;
    const float len = AC3_MIN(1.0f, (r - 0.10f) / (0.95f - 0.10f));
    const float out = k ? (float)stick_response(k, (s32)(len * 4096.0f)) / 4096.0f : len;
    const float dx = x / r, dy = y / r, edge = square ? AC3_MAX(fabsf(dx), fabsf(dy)) : 1.0f;
    *a = AC3_CLAMP((s32)lroundf(dx / edge * out * 4096.0f), -4096, 4095);
    *b = AC3_CLAMP((s32)lroundf(dy / edge * out * 4096.0f), -4096, 4095);
}

/* A thumb that pulls never pulls quite straight. The original's mixing
 * weighs the smaller axis twice (flight_mix), which hides that; a disc gives
 * the sine of the angle and rolled the aircraft with every pull. So what
 * leans less than LEAN (a fifth of the larger axis: 11 degrees) off an axis
 * counts as straight, and from there the smaller axis comes in gently up to
 * the diagonal, where it is equal. How far the stick is out does not change. */
static void stick_straight(s32 *a, s32 *b)
{
    const float LEAN = 0.2f, x = (float)*a, y = (float)*b, ax = fabsf(x), ay = fabsf(y);
    const float most = AC3_MAX(ax, ay), least = AC3_MIN(ax, ay);
    if (most <= 0.0f || ax == ay) return;
    const float past = (least / most - LEAN) / (1.0f - LEAN), lean = past > 0.0f ? past * sqrtf(past) : 0.0f;
    const float one = sqrtf((x * x + y * y) / (1.0f + lean * lean)), other = one * lean;
    *a = AC3_CLAMP((s32)lroundf(copysignf(ax > ay ? one : other, x)), -4096, 4095);
    *b = AC3_CLAMP((s32)lroundf(copysignf(ax > ay ? other : one, y)), -4096, 4095);
}

/* STICK HANDLING: a pilot with MODERN's buttons may keep the original's stick,
 * from the packet to the mixer: each axis on its own with the pilot's
 * calibration, a deflection that builds up (pitch over 8 ticks, roll over 32)
 * and the mixing that weighs the smaller axis twice. */
bool stick_flies_modern(void) { return g_setting[SET_CONTROLS] && g_setting[SET_STICK_HANDLING]; }

/* Modern flight uses a disc. ORIGINAL retains linear travel here and
 * the pilot's calibration for the menu and camera. */
void stick_modern(s32 raw_a, s32 raw_b, s32 *a, s32 *b)
{
    stick_curve(raw_a, raw_b, g_setting[SET_STICK], false, a, b);
    stick_straight(a, b);
}

int g_radar_zoom, g_highg_request;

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

/* A new pilot's record says EASY. MODERN flies as NORMAL whatever it says. */
bool easy_controls(void) { return (mem_r32(mem_r32(G_SCENE) + 288) & 4u) && !g_setting[SET_CONTROLS]; }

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
            if (g_setting[SET_STICK] && type == 0x73) ;   /* (the response curve is already in: stick_curve) */
            else if (fl & 1u) v = axis_curve(v, false);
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
        if (type == 0x73 && g_setting[SET_STICK]) {
            for (u32 k = 0; k < 4; k += 2) {
                s32 a = 0, b = 0;
                stick_curve(s16v(mem_r16(axes + 2 * k)), s16v(mem_r16(axes + 2 * k + 2)), g_setting[SET_STICK], true, &a, &b);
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
    if (g_setting[SET_CONTROLS] && type == 0x73) buttons = flares_buttons(buttons);
    for (u32 i = 0; i < 32; ++i) {
        const s32 mask = s16v(mem_r16(table + 2 * i));
        if (mask && (((s32)(buttons)) & mask)) bits |= 1u << i;
    }
    /* Re-Sublimation: the MODERN control type (the game's own Controller
     * page picks it), an analog DualShock 2 laid out as the later games are.
     * Checked against their manuals and Ace Combat 8's guide:
     *
     *                  AC04, 5, Zero (PS2)   AC7, 8 (PS4, PS5)     here
     *   throttle/brake  R1 / L1               R2 / L2               R2 / L2, by pressure
     *   yaw             R2 / L2               R1 / L1               R1 / L1, by pressure
     *   level off       both yaws (5, Zero)   L1 + R1               L1 + R1
     *   High-G turn     -                     L2 + R2 and pull      L2 + R2 and pull (flight.c)
     *   gun, missile    cross, circle         cross, circle         cross, circle
     *   missile camera  circle held           circle held           circle held (missile_cam.c)
     *   next target     triangle              triangle              triangle
     *   look at it      triangle held         triangle held         triangle held
     *   radar and map   square, harder: map   touch pad             square, harder: map
     *   change view     R3                    R3                    R3
     *   look around     right stick           right stick           right stick
     *   wingmen         D-pad (5, Zero)       -                     D-pad (wingmen.c); alone: look around
     *   other weapon    Select                square                Select (special_weapons.c), nothing else is on it
     *   flares          -                     L3 + R3               L3 + R3 (flares.c)
     *   look back       -                     -                     L3 held
     *
     * The buttons the menus know (the first eleven) stay the game's table's;
     * a pilot's own table and its record are not touched. */
    g_radar_zoom = 0;
    const bool modern = g_setting[SET_CONTROLS] && type == 0x73;
    g_highg_request = 0;                /* (EASY and NORMAL are the game's own: nothing new lies on their buttons) */
    if (modern) {
        enum { L3 = 0x2, R3 = 0x4, UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80, L2 = 0x100, R2 = 0x200, L1 = 0x400, R1 = 0x800, TRIANGLE = 0x1000, CIRCLE = 0x2000, CROSS = 0x4000, SQ = 0x8000 };   /* (PS1 button bits) */
        enum { GUN = 1 << 11, FIRE = 1 << 12, VIEW = 1 << 14, MAP = 1 << 15, BACK = 1 << 20, TARGET = 1 << 21, RUDDER_L = 1 << 29, RUDDER_R = 1 << 30 };
        bits &= 0x7FFu;
        if (buttons & UP) bits |= 1u << 16;
        if (buttons & DOWN) bits |= 1u << 17;
        if (buttons & LEFT) bits |= 1u << 18;
        if (buttons & RIGHT) bits |= 1u << 19;
        if (buttons & CROSS) bits |= GUN;
        if (buttons & CIRCLE) bits |= FIRE;
        if (buttons & TRIANGLE) bits |= TARGET;
        if (buttons & R3) bits |= VIEW;            /* (the view, at once) */
        static u8 s_back[2];                        /* (the view jumps there: not for a touch) */
        s_back[g_seat] = buttons & L3 ? AC3_MIN(s_back[g_seat] + 1, 9) : 0;
        if (s_back[g_seat] > 2) bits |= BACK;
        u32 pr(u32 b) { return (buttons & b) ? platform_button_pressure(b) : 0u; }
        const s32 l1 = (s32)pr(L1), r1 = (s32)pr(R1), l2 = (s32)pr(L2), r2 = (s32)pr(R2), sq = (s32)pr(SQ);
        /* pad_parse stores RY, RX, LY, LX. Keep the menu bits and camera
         * from the original mapping. Apply pitch inversion once below. */
        mem_w32(in + 24, mem_r32(in + 24) | 12u);
        if (stick_flies_modern()) {
            s32 pitch, bank;
            stick_modern(mem_r16(pad + 22), mem_r16(pad + 24), &pitch, &bank);
            mem_w32(in + 24, mem_r32(in + 24) | 3u);
            mem_w32(in + 28, (u32)pitch);
            mem_w32(in + 32, (u32)bank);
        }
        mem_w32(in + 40, (u32)((r2 - l2) * 4096 / 255));
        mem_w32(in + 36, (u32)((r1 - l1) * 4096 / 255));
        if (l1) bits |= RUDDER_L;
        if (r1) bits |= RUDDER_R;
        if (sq >= 200) bits |= MAP;
        else if (sq) g_radar_zoom = 1;
        g_highg_request = throttle_pedals((unsigned)r2, (unsigned)l2);
    }
    if (modern) special_button(special_aboard() && (buttons & 0x1u));      /* (SELECT) */
    if (modern && wing_buttons(buttons)) bits &= ~0xF0000u;
    const u32 opts = mem_r32(table + 88) | (modern ? 0x10u : 0u);       /* (a tap and a hold told apart: target) */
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
    if ((opts & 8u) && !modern) {       /* (Select: the view, held: autopilot; Modern has R3 and L1 + R1) */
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
    /* Both yaw buttons feed the same held action as Select. */
    bits = rudder_autopilot(bits, modern && g_setting[SET_AUTOLEVEL]);
    /* Re-Sublimation: PRESSURE THROTTLE. With no analog throttle axis mapped,
     * the accelerate and brake buttons (logical bits 27, 28, whatever they
     * are mapped to) become an analog throttle from how hard they are
     * pressed (DualShock 2 pressure buttons). For EASY and NORMAL, and off
     * until asked for: MODERN's throttle is one already. */
    if (g_setting[SET_PRESSURE] && (bits & 0x18000000u) && !(mem_r32(in + 24) & 8u)) {
        u32 press[2] = { 0, 0 };
        for (u32 j = 0; j < 2; ++j) {
            const u32 mask = (u32)(u16)mem_r16(table + 2 * (27 + j));
            for (u32 b = 0; b < 16; ++b)
                if ((mask & buttons & (1u << b)) && platform_button_pressure(1u << b) > press[j])
                    press[j] = platform_button_pressure(1u << b);
        }
        mem_w32(in + 24, mem_r32(in + 24) | 8u);
        mem_w32(in + 40, (u32)(((s32)press[0] - (s32)press[1]) * 4096 / 255));
    }
    if (bits & 0x80000000u) g_highg_request = 0;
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
    rumble_more(in + 52);
    if (g_highg_on && mem_r8(in + 52) < (u32)(g_highg_strain >> 4))   /* (High-G: the big motor follows the strain) */
        mem_w8(in + 52, (u32)AC3_MIN(255, g_highg_strain >> 4));
    if (g_setting[SET_RUMBLE] < 2) {                                    /* VIBRATION: off or half */
        const u32 sh = g_setting[SET_RUMBLE] ? 1u : 8u;
        mem_w8(in + 52, mem_r8(in + 52) >> sh);
        mem_w8(in + 53, mem_r8(in + 53) >> sh);
    }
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
