/*
 * ports/exe_b/hud_panels.c - the HUD's sign in the corner with its bar
 * (radio messages), the speaker's picture, and the messages in the middle.
 * 800414A4..80041ADC, 8004C824..8004CA28 of the original.
 */
#include "logic/hud_draw.h"

#define K_HOLD (0x800BCFD4u)
#define K_PANEL (0x800C7170u)
#define K_MESSAGES (0x800BCFECu)
#define K_PROMPT (0x800BCFD8u)

/* 80041794, 800414D8 */
void radio_hold_draw(s32 slide)
{
    const u32 lines = hud_rgb_at(HUD_COLOR), signs = hud_rgb_at(HUD_COLOR + 3), run = gr_pos();
    const u32 width = slide >= 15 ? (u32)(slide - 14) : 0;
    if (mem_r8(K_HOLD)) {
        hud_page(0x616);
        hud_box(0, (u32)(329 - slide), 17, width + 5, 34);
        hud_page(0x636);
        hud_box(lines, (u32)(334 - slide), 51, width, 3);
        hud_box(lines, (u32)(334 - slide), 14, width, 3);
        hud_sprite(signs, (u32)(320 - slide), 14, 0xCC, 0x10, 0xE, 0x28, HUD_CLUT);
    }
    hud_sprite(signs, (u32)(271 - slide), 14, slide ? 120u : 0xAAu, 0, 0x31, 0xF, HUD_CLUT);
    hud_put(run);
}

/* 80041ADC: the picture opens and closes, two lines run down it */
void subtitle_panel_draw(void)
{
    if (!mem_r8(K_PANEL + 2)) return;
    const s32 w = mem_r8(K_PANEL + 6), h = mem_r8(K_PANEL + 7), face = mem_r8(K_PANEL + 3);
    const s32 x = mem_r16(K_PANEL + 8) + (43 - w) / 2, y = mem_r16(K_PANEL + 10) + (41 - h) / 2;
    const s32 inner_w = AC3_MAX(w - 11, 1), inner_h = AC3_MAX(h - 5, 1), body_w = AC3_MAX(inner_w - 2, 1), body_h = AC3_MAX(inner_h - 3, 1);
    const u32 clock = mem_r32(mem_r32(G_WORLD) + 12), run = gr_pos();
    hud_page(0x616);
    hud_box(0, (u32)(x + 7), (u32)(y + 4), (u32)body_w, (u32)body_h);
    hud_page(0x616);
    hud_box(0, (u32)(x + 7), (u32)(y + 3 + wrap_div((s32)(5u * clock - (g_smooth_half ? 2u : 0u)), body_h).hi), (u32)body_w, 1);
    hud_box(0, (u32)(x + 7), (u32)(y + 3 + wrap_div((s32)(4u * clock - (g_smooth_half ? 2u : 0u)), body_h).hi), (u32)body_w, 1);
    const u32 u = 32u * ((u32)face & 7u), v = 36u * ((u32)face >> 3) + 0x80u;
    hud_at(hud_image(0x838383, ((u32)face << 6) + 12822u, 0x25, hud_uv(u, v), hud_uv(u + 31u, v), hud_uv(u, v + 35u), hud_uv(u + 31u, v + 35u)),
           (u32)(x + 6), (u32)(y + 3), (u32)(inner_w + x + 5), (u32)(inner_h + y + 2));
    hud_at(hud_image(hud_rgb_at(HUD_COLOR + 3), HUD_CLUT, 0x36, hud_uv(0x50, 0x57), hud_uv(0x7B, 0x57), hud_uv(0x50, 0x80), hud_uv(0x7B, 0x80)),
           (u32)x, (u32)y, (u32)(x + w), (u32)(y + h));
    hud_put(run);
}

/* 8004CA28, 8004C86C: the messages in the middle ("destroyed" and the like):
 * each appears (state 2), stays (1) and shrinks away (3). Built while the
 * game is paused too, but not shown. */
void messages_update(void)
{
    const u32 ms = mem_r32(K_MESSAGES), clut = mem_r16(ms + 280) + 32600u;
    const bool run = !(mem_r32(mem_r32(G_SCENE)) & 0x20000000u);
    GsRec sign[32], sized[32];
    u32 signs = 0, sizes = 0, active = 0;
    for (s32 i = 0; i < mem_r32s(ms + 272); ++i) {
        const u32 e = ms + 8 + 8 * (u32)i, state = mem_r8(e), glyph = 0x800B1914u + 4 * mem_r8(e + 1);
        if (!state) continue;
        const u32 u = mem_r8(glyph), v = mem_r8(glyph + 1), w = mem_r8(glyph + 2), h = mem_r8(glyph + 3);
        const u32 at = gr_pos();
        void quad(u32 rgb, u32 x, u32 y, u32 qw, u32 qh) {
            hud_at(hud_image(rgb, clut, 86, hud_uv(u, v), hud_uv(u + w, v), hud_uv(u, v + h), hud_uv(u + w, v + h)), x, y, x + qw, y + qh);
            if (sizes < AC3_COUNT(sized)) sized[sizes++] = *gr_at(at);
        }
        void next(bool done, u32 then) {
            if (!done) return;
            mem_w8(e, then);
            mem_w16(e + 2, 0);
        }
        if (state == 1) {
            hud_sprite(0x808080, mem_r16(e + 4), mem_r16(e + 6), u, v, w, h, clut);
            if (signs < AC3_COUNT(sign)) sign[signs++] = *gr_at(at);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            next(mem_r16s(e + 2) >= mem_r32s(ms + 276), 3);
        } else if (state == 2) {
            const u32 level = 32u * mem_r16(e + 2);
            quad(hud_rgb(level, level, level), mem_r16(e + 4), mem_r16(e + 6), w, h);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            next(mem_r16s(e + 2) >= 8, 1);
        } else if (state == 3) {
            const u32 shift = mem_r16(e + 2) & 31u;
            const s32 qw = (s32)w >> shift, qh = (s32)h >> shift;
            quad(0x808080, (u32)(mem_r16s(e + 4) + (((s32)w - qw) >> 1)), (u32)(mem_r16s(e + 6) + (((s32)h - qh) >> 1)), (u32)qw, (u32)qh);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            next(!qw && !qh, 0);
        }
        gr_drop(at);
        if (mem_r8(e)) ++active;
    }
    if (!active) {
        mem_w32(ms + 272, 0);
        mem_w32(ms + 284, 255);
    }
    if (!run || g_missile_cam || photo_is_open()) return;          /* (their pictures have no HUD) */
    const u32 from = gr_pos();
    hud_page(0x656);
    while (signs) *gr_add() = sign[--signs];
    while (sizes) *gr_add() = sized[--sizes];
    hud_put(from);
}

/* 8004C858 */
u32 message_shown(void) { return mem_r32(mem_r32(K_MESSAGES) + 284); }

/* 800428F8 */
u32 prompt_blink(void) { return alert_blink(K_PROMPT); }
