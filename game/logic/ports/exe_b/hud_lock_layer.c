/*
 * ports/exe_b/hud_lock_layer.c - the marks around what is in sight: boxes,
 * hexagons and crosses, distance, type and pilot, the seeker's cross on its
 * way to the target. 8003EFE0..80040E70 of the original.
 */
#include "logic/ports/exe_b/hud_layer.h"
#include "logic/aces.h"
#include "logic/own_mission.h"
#include "logic/flares.h"
#include "logic/seat.h"

typedef struct { HudLayer l; u32 signs, digits; GsRec sign[160], digit[16]; } LockLayer;
static LockLayer s_lock;

/* a sign from the table entry at e, its corner at (x, y) */
static void lock_sign(u32 e, s32 x, s32 y, u32 rgb)
{
    if (!mem_r8(e + 2) || s_lock.signs == AC3_COUNT(s_lock.sign)) return;
    const u32 at = gr_pos();
    hud_sprite(rgb, (u32)x, (u32)y, mem_r8(e), mem_r8(e + 1), mem_r8(e + 2), mem_r8(e + 3), 0x7F9B);
    s_lock.sign[s_lock.signs++] = *gr_at(at);
    gr_drop(at);
}
/* 80040740, 8004084C, 80040900 */
static void lock_status(u32 kind, s32 x, s32 y)
{
    static const u32 colour[4] = { 0, 0x000083, 0x008383, 0x832300 };
    const u32 e = 0x800B10CCu + 4 * kind;
    lock_sign(e, x - mem_r8(e + 2) - 2, y, colour[kind]);
}
/* The signs of the types are words in the HUD's page, a texel between two
 * letters. An aircraft the game does not know has none: its name is put together
 * from the letters of the others. There is no J and no Z. */
static const struct { char c; u8 u, v, w; } k_letter[] = {
    { '.', 173, 36, 1 }, { '/', 155, 96, 3 }, { '0', 151, 102, 4 }, { '1', 141, 84, 3 }, { '2', 226, 78, 4 }, { '3', 186, 96, 3 }, { '4', 213, 78, 4 }, { '5', 145, 96, 4 },
    { '6', 145, 84, 4 }, { '7', 193, 102, 4 }, { '8', 203, 84, 4 }, { '9', 171, 84, 4 }, { 'A', 252, 102, 4 }, { 'B', 236, 72, 4 }, { 'C', 236, 78, 3 }, { 'D', 224, 24, 4 },
    { 'E', 136, 102, 3 }, { 'F', 136, 84, 3 }, { 'G', 146, 60, 4 }, { 'H', 141, 72, 4 }, { 'I', 141, 90, 3 }, { 'K', 232, 60, 4 }, { 'L', 232, 42, 3 }, { 'M', 159, 96, 5 },
    { 'N', 252, 48, 4 }, { 'O', 215, 12, 4 }, { 'P', 172, 48, 4 }, { 'Q', 250, 72, 4 }, { 'R', 204, 102, 4 }, { 'S', 150, 96, 4 }, { 'T', 165, 96, 3 }, { 'U', 160, 108, 4 },
    { 'V', 216, 90, 4 }, { 'W', 220, 12, 5 }, { 'X', 150, 84, 5 }, { 'Y', 219, 24, 4 },
};
static void lock_word(const char *word, s32 right, s32 y)
{
    for (const char *c = word + strlen(word); c-- != word;) {
        for (u32 k = 0; k < AC3_COUNT(k_letter); ++k) {
            if (k_letter[k].c != *c) continue;
            right -= k_letter[k].w;
            if (s_lock.signs < AC3_COUNT(s_lock.sign)) {
                const u32 at = gr_pos();
                hud_sprite(0x008300, (u32)right, (u32)y, k_letter[k].u, k_letter[k].v, k_letter[k].w, 6, 0x7F9B);
                s_lock.sign[s_lock.signs++] = *gr_at(at);
                gr_drop(at);
            }
            break;
        }
        --right;
    }
}
static s32 word_wide(const char *word)
{
    s32 wide = 0;
    for (; *word; ++word) for (u32 k = 0; k < AC3_COUNT(k_letter); ++k) if (k_letter[k].c == *word) wide += k_letter[k].w + 1;
    return wide;
}
static void lock_type(u32 index, u32 kind, s32 x, s32 y)
{
    if (g_seat && seat_has(index)) {    /* (in the second player's half Nemo is where he himself is else) */
        const u32 e = 0x800B10DCu + 4u * mem_r16(slot(index) + 72);
        const char *const his = nemo_sign();
        if (his) lock_word(his, x - 2, y); else lock_sign(e, x - mem_r8(e + 2) - 2, y, 0x008300);
        return;
    }
    const char *const unit = own_unit_sign(index), *const own = unit ? unit : wing_sign(index);
    if (own) { lock_word(own, x - 2, y); return; }
    const u32 e = 0x800B10DCu + 4 * kind;
    lock_sign(e, x - mem_r8(e + 2) - 2, y, 0x008300);
}
static void lock_pilot(u32 index, u32 kind, s32 x, s32 y)
{
    const char *const his = seat_name(index), *const name = his ? his : ace_name(index);
    if (name) lock_word(name, x + 2 + word_wide(name), y);
    else if (kind != 255) lock_sign(0x800B1234u + 4 * kind, x + 2, y, 0x008300);
}

/* what a mark is drawn around */
typedef struct { s32 x, y, r; u32 relation; } Around;
static bool around(u32 index, Around *a)
{
    const u32 blip = mem_r32(K_BLIPS + 4 * index);
    if (!blip) return false;
    *a = (Around){ mem_r16s(blip + 8), mem_r16s(blip + 10), mem_r16s(blip + 6), mem_r32(K_RELATIONS + 4 * index) };
    return a->relation != 0;
}
static u32 pt(s32 x, s32 y) { return dr_pt((u32)x, (u32)y); }

/* 8003FA80 */
static void lock_box(const Around *a, u32 rgb)
{
    HudLayer *const l = &s_lock.l;
    const s32 left = a->x - a->r, right = a->x + a->r, top = a->y - a->r, bottom = a->y + a->r;
    if (mem_r32(a->relation) & 0x100u) {
        layer_stroke(l, rgb, pt(left, bottom), pt(left, top), pt(right, top));
        layer_stroke(l, rgb, pt(right, top), pt(right, bottom), pt(left, bottom));
        return;
    }
    const s32 n = a->r >> 2;
    layer_stroke(l, rgb, pt(left + n, top), pt(left, top), pt(left, top + n));
    layer_stroke(l, rgb, pt(right - n, top), pt(right, top), pt(right, top + n));
    layer_stroke(l, rgb, pt(left + n, bottom), pt(left, bottom), pt(left, bottom - n));
    layer_stroke(l, rgb, pt(right - n, bottom), pt(right, bottom), pt(right, bottom - n));
}

/* 8003FD48 */
static void lock_hexagon(const Around *a, u32 rgb)
{
    HudLayer *const l = &s_lock.l;
    const s32 x = a->x, left = x - a->r, right = x + a->r, top = a->y - a->r, bottom = a->y + a->r;
    const s32 upper = a->y - (a->r >> 1), lower = a->y + (a->r >> 1);
    if (mem_r32(a->relation) & 0x100u) {
        layer_stroke(l, rgb, pt(left, upper), pt(x, top), pt(right, upper));
        layer_stroke(l, rgb, pt(left, upper), pt(left, lower), pt(x, bottom));
        layer_stroke(l, rgb, pt(right, upper), pt(right, lower), pt(x, bottom));
        return;
    }
    const s32 quarter = a->r >> 2, eighth = a->r >> 3, slope = (9 * eighth) >> 2;
    layer_stroke(l, rgb, pt(x - quarter, top + eighth), pt(x, top), pt(x + quarter, top + eighth));
    layer_stroke(l, rgb, pt(left, upper + slope), pt(left, upper), pt(left + quarter, upper - eighth));
    layer_stroke(l, rgb, pt(left, lower - slope), pt(left, lower), pt(left + quarter, lower + eighth));
    layer_stroke(l, rgb, pt(x - quarter, bottom - eighth), pt(x, bottom), pt(x + quarter, bottom - eighth));
    layer_stroke(l, rgb, pt(right, upper + slope), pt(right, upper), pt(right - quarter, upper - eighth));
    layer_stroke(l, rgb, pt(right, lower - slope), pt(right, lower), pt(right - quarter, lower + eighth));
}

/* 800401AC */
static void lock_cross(const Around *a, u32 rgb)
{
    HudLayer *const l = &s_lock.l;
    const s32 left = a->x - a->r, right = a->x + a->r, top = a->y - a->r, bottom = a->y + a->r, n = a->r >> 2, c = a->r >> 3;
    layer_line(l, rgb, pt(left, top), pt(left + n, top + n));
    layer_line(l, rgb, pt(right, top), pt(right - n, top + n));
    layer_line(l, rgb, pt(left, bottom), pt(left + n, bottom - n));
    layer_line(l, rgb, pt(right, bottom), pt(right - n, bottom - n));
    if (!(mem_r32(a->relation) & 0x20u)) return;
    layer_line(l, rgb, pt(left - c, top + c), pt(left + c, top - c));
    layer_line(l, rgb, pt(right - c, top - c), pt(right + c, top + c));
    layer_line(l, rgb, pt(left - c, bottom - c), pt(left + c, bottom + c));
    layer_line(l, rgb, pt(right - c, bottom + c), pt(right + c, bottom - c));
    layer_line(l, rgb, pt(a->x, a->y), pt(a->x, a->y));
}

/* 80040530: where the target is heading, an open arrow under its box */
static void lock_heading(u32 index, const Around *a)
{
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40), angle = (mem_r16(slot(index) + 26) - mem_r16(view + 22)) & 0x3FFFu;
    const s32 sine = mem_r16s(G_SIN_COS + 2 * angle), cosine = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000)), half = a->r >> 1;
    const s32 dx = (cosine - sine) * half >> 14, dy = (sine + cosine) * half >> 14;
    u32 turned(s32 x, s32 y) { return pt(a->x + ((cosine * x - sine * y) >> 14) + dx, a->y + ((sine * x + cosine * y) >> 14) + dy); }
    const u32 tip = turned(0, a->r - 4);
    layer_line(&s_lock.l, 0x00FF00, tip, turned(4, a->r + 4));
    layer_line(&s_lock.l, 0x00FF00, tip, turned(-4, a->r + 4));
}

/* 8003F520 */
static void lock_targets(u32 rgb)
{
    for (u32 index = 0; index < 64; ++index) {
        const u32 flags = mem_r32(G_SLOT_FLAGS + 4 * index), blip = (flags & 0x1000u) ? mem_r32(K_BLIPS + 4 * index) : 0;
        const u32 state = blip ? mem_r8(blip) : 0;
        if (!state) continue;
        if (state == 1) rgb = 0x00FF00;
        else if (state == 2) rgb = (mem_r32(0x800C6D60u) & 2u) ? 0x40FF40u : 0;
        else if (state == 3) rgb = 0x0000FF;
        const s32 r = mem_r16(blip + 6), x = mem_r16(blip + 8), y = mem_r16(blip + 10);
        const bool flat = (flags & 0x40000u) && mem_r8(blip + 5) != 1;
        const s32 left = (s16)(x - r), right = (s16)(x + r), above = (s16)(flat ? y - 4 : y - r - 4), below = (s16)(flat ? y - 4 : y + r);
        const u32 type = mem_r8(blip + 3), status = mem_r8(blip + 5), outline = mem_r8(blip + 2) & 15u;
        Around a;
        if (state != 1) {
            if (!around(index, &a)) continue;
            if (flags & 0x400u) lock_heading(index, &a);
            s32 distance = mem_r32s(a.relation + 4) >> 2, digit[4];
            for (u32 i = 4; i-- > 1; distance /= 10) digit[i] = distance % 10;
            digit[0] = distance;
            for (u32 i = 0; i < 4 && s_lock.digits < AC3_COUNT(s_lock.digit); ++i) {
                const u32 at = gr_pos();
                hud_digit(digit[i], (u32)(right + 2 + 5 * (s32)i), (u32)below, 2, 0);
                s_lock.digit[s_lock.digits++] = *gr_at(at);
                gr_drop(at);
            }
            lock_type(index, type, left, above);
        }
        lock_pilot(index, mem_r8(blip + 4), right, above);
        if (status == 3) {
            rgb = 0xFF4000;
            lock_type(index, type, left, above);
        }
        if (status >= 1 && status <= 3) lock_status(status, left, below);
        if ((flags & 0x40000u) && state == 1) {
            lock_type(index, type, left, above);
            continue;
        }
        if (!around(index, &a)) continue;
        if ((mem_r32(mem_r32(G_MISSION)) & 4u) || outline == 3) lock_cross(&a, rgb);
        else if (outline == 1) lock_box(&a, rgb);
        else if (outline == 2) lock_hexagon(&a, rgb);
    }
}

/* 80040E70: the seeker, on its way to the target and on it: a diamond in
 * the air, a cross on the ground */
static void lock_seeker(void)
{
    const u32 k = 0x800BCEC8u;
    if (!mem_r8(k)) return;
    HudLayer *const l = &s_lock.l;
    const s32 r = mem_r16s(k + 2), x = mem_r16s(k + 4), y = mem_r16s(k + 6);
    if (mem_r8(k + 1) < 32) {
        const s32 e = r + (r >> 3);
        layer_stroke(l, 0x0000FF, pt(x, y - e), pt(x + e, y), pt(x, y + e));
        layer_stroke(l, 0x0000FF, pt(x, y - e), pt(x - e, y), pt(x, y + e));
        return;
    }
    const s32 i = r >> 2;
    const s32 line[8][4] = { { 0, -r, 0, -i }, { 0, r, 0, i }, { -r, 0, -i, 0 }, { r, 0, i, 0 }, { -i, -r, i, -r }, { -i, r, i, r }, { -r, -i, -r, i }, { r, -i, r, i } };
    for (u32 n = 0; n < 8; ++n) layer_line(l, 0x0000FF, pt(x + line[n][0], y + line[n][1]), pt(x + line[n][2], y + line[n][3]));
}

/* 8003EFE0, 8003F054. rgb: a mark whose blip has no known state */
static void lock_draw(u32 rgb)
{
    s_lock.l.lines = s_lock.l.strokes = s_lock.signs = s_lock.digits = 0;
    lock_targets(rgb);
    lock_seeker();
    const u32 run = gr_pos();
    hud_page(0x636);
    while (s_lock.digits) *gr_add() = s_lock.digit[--s_lock.digits];
    while (s_lock.signs) *gr_add() = s_lock.sign[--s_lock.signs];
    layer_draw_strokes(&s_lock.l);
    layer_draw_lines(&s_lock.l);
    hud_put(run);
}

/* 8003A0B4 */
u32 hud_draw(u32 hud, u32 inheritedColor)
{
    GUEST_FRAME(frame, 24);
    hud_colors(hud);
    if (photo_is_open()) return 0;
    if (g_missile_cam) {        /* the picture is a missile's, without a HUD, as the series has it; what counts on in it counts on */
        g_hud_hidden = true;
        hud_warnings(hud); radar_update(hud);
        g_hud_hidden = false;
        return 0;
    }
    hud_name_tag(); hud_warnings(hud); radar_update(hud);
    lock_draw(inheritedColor); hud_markers(hud); gauges_args(hud);
    flares_count_draw(special_draw()); wing_draw(); own_task_draw(); aces_draw();
    const u32 landing = mem_r32(mem_r32(G_WORLD) + 4) & 0x800u;
    if (landing) return landing_guidance(hud);
    return landing;
}
