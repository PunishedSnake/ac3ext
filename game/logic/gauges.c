/*
 * gauges.c - the cockpit's instruments: speed, altitude, clock, damage,
 * weapons, throttle, the frame around them. 80058..8005E of the original.
 *
 * st, what they show (ports/exe_c/gauges.c fills it, loading.c for the
 * loading screen's demonstration): +0 which ones (a bit each), +4 altitude,
 * +8 speed, +12 damage, +16 missiles, +20 pylons, +24 empty pylons, +28 the
 * lines' colour, +32 the signs', +36 the digits' mode, +38 a clock that runs
 * down, +40 its time.
 */
#include "logic/hud_draw.h"

#define K_DIGIT_KINDS (0x800B1074u)
#define K_GAUGE_FLASH (0x800C6D6Fu)

/* 8003B7B0 */
void hud_digit(s32 n, u32 x, u32 y, u32 kind, u32 mode)
{
    static const u32 colour[4] = { 0x008300u, 0x000083u, 0x008383u, 0x838383u };
    const u32 rgb = mode < 4 ? colour[mode] : 0;
    if (n == 10) { hud_sprite(rgb, x, y + 3, 0, 0, 4, 3, HUD_CLUT); return; }
    if (n == 11) { hud_sprite(rgb, x, y + 2, 0x2C, 10, 6, 2, HUD_CLUT); return; }
    if (n == -1) { hud_sprite(rgb, x, y, 0x28, 6, 4, 6, HUD_CLUT); return; }
    const u32 t = K_DIGIT_KINDS + 8u * (kind < 2 ? kind : 2u), w = mem_r32(t + 4);
    hud_sprite(rgb, x, y, mem_r8(t) + (u32)n * w, mem_r8(t + 1), w, mem_r8(t + 3), HUD_CLUT);
}

/* v's last digits, at most max, the first of them at x and each 10 pixels
 * further left (drawn from the left) */
static void number(s32 v, u32 x, u32 y, int max, u32 mode)
{
    s32 digit[5];
    int n = 0;
    do { digit[n++] = v % 10; v /= 10; } while (v && n < max);
    while (n-- > 0) hud_digit(digit[n], x - 10u * (u32)n, y, 1, mode);
}

/* 8005DEFC, 8005E018: the frame's top, the aircraft's name plate */
static void gauge_frame(u32 lines, u32 signs)
{
    lines = hud_dim(lines, 1); signs = hud_dim(signs, 1);
    hud_line(lines, dr_pt(0, 0x2D), dr_pt(4, 0x2D));
    hud_line(lines, dr_pt(0x55, 0xE), dr_pt(0x140, 0xE));
    hud_sprite(signs, 5, 0xC, 0, 0x37, 0x50, 0x49, HUD_CLUT);
    hud_sprite(signs, 9, 0xC, 0x18, 0x2D, 0xC, 0xA, HUD_CLUT);
}

/* 8005DCA8, 8005DE40 */
static void gauge_corner(u32 lines, u32 signs)
{
    lines = hud_dim(lines, 1);
    hud_sprite(signs, 0xE6, 0xA4, 0xDA, 0x11, 0x26, 0x27, 0x7F18);
    hud_sprite(signs, 0xDF, 0xDB, 0x2A, 0x2F, 8, 8, 0x7F18);
    hud_line(lines, dr_pt(0, 0xE2), dr_pt(0xDE, 0xE2));
    hud_line(lines, dr_pt(0xE6, 0xDA), dr_pt(0xE6, 0xCB));
    hud_line(lines, dr_pt(0x10C, 0xA4), dr_pt(0x140, 0xA4));
}

/* 8005D844, 8005D998: missiles left, and the pylons they hang on */
static void gauge_weapons(u32 st, u32 signs, u32 mode)
{
    const s32 n = mem_r32s(st + 16), pylons = AC3_MIN(mem_r32s(st + 20), 6), empty = mem_r32s(st + 24), spent = mem_r32s(st + 20) - n;
    hud_digit(n % 10, 0xFB, 0xC8, 1, mode);
    if (n >= 10) hud_digit((n / 10) % 10, 0xF3, 0xC8, 1, mode);
    if (n >= 100) hud_digit(1, 0xED, 0xC8, 1, mode);
    for (s32 i = pylons - 1; i >= 0; --i)
        hud_sprite(i < empty || i < spent ? hud_dim(signs, 2) : signs, i < 4 ? 0xF2 + 5 * i : 0xFC + 5 * (i - 4), i < 4 ? 0xB6 : 0xAD,
                   0x38, 0x30, 5, 7, HUD_CLUT);
    hud_sprite(signs, 0xEE, 0xBE, 0x9E, 0x21, 0x19, 0x14, HUD_CLUT);
}

/* 8005D344, 8005D468: the damage in percent, and the aircraft from above,
 * green to red */
static void gauge_damage(u32 st, u32 signs, u32 mode)
{
    const s32 raw = mem_r32s(st + 12), v = raw > 0x1000 ? 0x1000 : raw < 0 ? 0 : raw;
    const s32 left = (v * 100) >> 12, lost = 100 - left;
    const bool flash = mem_r8(K_GAUGE_FLASH) != 0, ring = (mem_r32(st) & 0x20u) != 0;
    const s32 k = (131 * left) / 100;
    u32 red = (u32)(0x83 - k) & 255u;
    if (left < 20 && (mem_r32(st + 40) & 1u)) red >>= 2;
    const u32 state = hud_rgb(red, (u32)k, 0);
    s32 c = 15 - (v >> 8);
    if (c < 0) c = 0;
    hud_digit(lost % 10, 0xFC, 0xDB, 1, mode);
    if (lost >= 10) hud_digit((lost / 10) % 10, 0xF4, 0xDB, 1, mode);
    if (lost >= 100) hud_digit(1, 0xEE, 0xDB, 1, mode);
    if (ring) hud_sprite(flash ? signs : state, 0x107, 0xAC, 0xD8, 0xD0, 0x28, 0x28, 0x7F5B);
    hud_sprite(signs, 0xEE, 0xD2, 0xDC, 0, 0x24, 0x11, HUD_CLUT);
    hud_sprite(flash && ring ? signs : state, 0x112, 0xB6, 0xD8, 0xA0, 0x25, 0x30, (u32)((c & 3) + ((c & 0xC) << 4) + 0x7E18));
}

/* 8005CEDC, 8005D000: the clock; one that runs down is red, its last minute
 * in seconds and hundredths */
static void gauge_clock(u32 st, u32 signs)
{
    const bool limit = mem_r16s(st + 38) == 1;
    const s32 t = mem_r32s(st + 40);
    const s32 hi = limit && t < 1800 ? t / 30 : t / 1800, lo = limit && t < 1800 ? 100 * (t - 30 * hi) / 30 : t / 30 - 60 * hi;
    const u32 mode = limit || (signs & 255u) ? 1u : 0u, rgb = limit ? 0x83u : signs;
    const bool dark = limit ? ((u32)t & 4u) != 0 : (((s32)((u32)t << 1)) / 15) & 1;
    hud_sprite(rgb, 0xC, 0xCE, 0x44, 0x19, 0x3C, 0xE, HUD_CLUT);
    hud_sprite(dark ? 0 : rgb, 0xE, 0xD2, 0x32, 0x31, 5, 6, HUD_CLUT);
    hud_digit(hi / 10, 0x18, 0xD3, 1, mode);
    hud_digit(hi % 10, 0x22, 0xD3, 1, mode);
    hud_digit(10, 0x2C, 0xD3, 1, mode);
    hud_digit(lo / 10, 0x31, 0xD3, 1, mode);
    hud_digit(lo % 10, 0x3B, 0xD3, 1, mode);
}

/* 8005C990, 8005CB48: the altitude in feet, its last wheel turning in a
 * window of its own */
static void gauge_altitude(u32 st, u32 signs, u32 mode)
{
    s32 v = ((s32)(0u - ((u32)(mem_r32s(st + 4) >> 12)) * 2u)) / 3, wheel = (v / 10) % 10;
    v = v > 99999 ? 99999 : v < -9999 ? -9999 : v;
    if (wheel < 0) wheel += 10;
    hud_sprite(signs, 0xEF, 0x60, 0x82, 0xF, 0x36, 0x10, HUD_CLUT);
    hud_sprite(signs, 0x125, 0x60, 0xB8, 0xF, 0x13, 0x29, HUD_CLUT);
    hud_area(0x12E, 0x60, 6, 0x28);
    for (s32 i = 0; i < 5; ++i) hud_sprite(signs, 0x12E, (u32)(wheel + 0x56 + 10 * i), 0x24, 0x2D, 6, 0xA, HUD_CLUT);
    hud_area(0, 0, 0x140, 0xF0);
    number(v < 0 ? -v : v, 0x11B, 0x66, 5, mode);
    if (v < 0) hud_digit(11, 0xF3, 0x67, 0, mode);
}

/* 8005C5B0, 8005C680: the speed and its needle, two sectors of a disc */
static void gauge_speed(u32 st, u32 lines, u32 signs, u32 mode)
{
    const u32 angle = (mem_r32(st + 8) << 2) & 0x3FFFu;
    u32 rim[2][3];
    for (u32 i = 0; i < 3; ++i) {
        const u32 a = (angle + 0x600u * i - 0x600u) & 0x3FFFu;
        const s32 s = mem_r16s(G_SIN_COS + 2 * a), c = mem_r16s(G_SIN_COS + 2 * (a + 0x1000));
        const s32 x = (s * 37) >> 16, y = (-c * 37) >> 16;
        rim[0][i] = dr_pt((u32)(20 + x), (u32)(0x89 + y));
        rim[1][i] = dr_pt((u32)(20 - x), (u32)(0x89 - y));
    }
    for (u32 k = 0; k < 2; ++k) hud_quad(lines, rim[k][0], rim[k][1], dr_pt(20, 0x89), rim[k][2]);
    hud_sprite(signs, 0xA, 0x80, 0, 0x19, 0x44, 0x14, HUD_CLUT);
    number(((s32)(((u32)(mem_r32s(st + 8))) * 28u)) >> 12, 0x40, 0x89, 4, mode);
}

/* 8005E178: the instruments st asks for, at the table entry ot. packet: the
 * frame's packet cursor, where there is no list to draw (logic/draw.h) */
u32 gauges_draw(u32 st, u32 ot, u32 packet)
{
    const u32 which = mem_r32(st), lines = hud_rgb_at(st + 28), signs = hud_rgb_at(st + 32), mode = (u32)mem_r16s(st + 36);
    const u32 run = gr_pos();
    hud_page(0x236);
    if (which & 0x80u) gauge_frame(lines, signs);
    if (which & 0x40u) gauge_corner(lines, signs);
    if (which & 8u) gauge_weapons(st, signs, mode);
    if (which & 0x10u) gauge_damage(st, signs, mode);
    if (which & 4u) gauge_clock(st, signs);
    if (which & 2u) gauge_altitude(st, signs, mode);
    if (which & 1u) gauge_speed(st, lines, signs, mode);
    return dr_link(ot, run, packet);
}
