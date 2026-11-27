/*
 * ports/o2_a/engine_pages.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/engine_pages.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DDCu)
#define K_MENU (0x80112DC4u)
#define K_TEXT (0x80112E00u)

#define K_HELD (296)
#define K_PRESSED (300)
#define K_REPEAT (304)

#define K_QUAD_CURSOR (0x5DC0)
#define K_POSITION (0xA8E4)
#define K_WIDTH (0xA900)
#define K_FIRST_GLYPH (0xA902)

#define K_VARIABLE_WIDTH (0xA903)
#define K_WIDTHS (0xA904)
#define K_SPACE (0xA90A)

#define K_SMALL (7)

#define K_ROWS_SHOWN (9)

#define K_BLACK (0x000000u)
#define K_GREY (0xB0B0B0u)
#define K_ORANGE (0xF08818u)
#define K_DIM (0x603008u)

#define K_BORDER_X (2)
#define K_BORDER_Y (4)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 scene(void)
{ return mem_r32(G_SCENE); }

void o2x_rect(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    if (w <= 0 || h <= 0) return;
    const u32 d = dialog(), packet = mem_r32(d + 8), ot = mem_r32(mem_r32(K_MENU) + 8);
    mem_w8(packet + 3, 3);
    mem_w32(packet + 4, ((rgb >> 16) & 0xFFu) | (rgb & 0xFF00u) | ((rgb & 0xFFu) << 16) | 0x60000000u);
    mem_w16(packet + 8, ((u32)(x)));
    mem_w16(packet + 10, ((u32)(y)));
    mem_w16(packet + 12, ((u32)(w)));
    mem_w16(packet + 14, ((u32)(h)));
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0x00FFFFFFu));
    mem_w32(d + 8, packet + 16);
}

void o2x_box(s32 x, s32 y, s32 w, s32 h, u32 border, u32 fill)
{
    const s32 fx = x + K_BORDER_X, fy = y + K_BORDER_Y, fw = w - 2 * K_BORDER_X, fh = h - 2 * K_BORDER_Y;
    o2x_rect(fx + 1, fy, fw - 2, fh, fill);
    o2x_rect(fx, fy + 2, fw, fh - 4, fill);
    o2x_rect(x + 2, y, w - 4, h, border);
    o2x_rect(x, y + 4, w, h - 8, border);
}

s32 o2x_text_width(const char* s, u32 font)
{
    o2_text_font(font);
    const u32 t = mem_r32(K_TEXT);
    const bool variable = mem_r8(t + K_VARIABLE_WIDTH) != 0;
    s32 w = 0;
    for (; *s; ++s) {
        if (*s == ' ') {
            w += variable ? mem_r8(t + K_SPACE) : mem_r8(t + K_WIDTH) + 1;
            continue;
        }
        const u32 glyph = (((u8)(*s)) - mem_r8(t + K_FIRST_GLYPH)) & 255u;
        w += variable ? mem_r8(mem_r32(t + K_WIDTHS) + glyph) : mem_r8(t + K_WIDTH) + 1;
    }
    return w;
}

void o2x_text(s32 x, s32 y, const char* s, u32 rgb, u32 font, s32 scale)
{
    o2_text_font(font);
    o2_text_semi(-1);
    o2_text_rgb(((rgb >> 16) & 0xFFu) / 2 + 0x40, ((rgb >> 8) & 0xFFu) / 2 + 0x40, (rgb & 0xFFu) / 2 + 0x40);
    o2_text_at(((u32)(x)) & 0xFFFFu, ((u32)(y)) & 0xFFFFu);
    const u32 t = mem_r32(K_TEXT);
    const u32 end = t + 12000u * (mem_r32(scene() + 4) & 1u) + 12000u;
    const bool variable = mem_r8(t + K_VARIABLE_WIDTH) != 0;
    for (; *s; ++s) {
        const u32 from = mem_r16(t + K_POSITION);
        if (*s == ' ') {
            mem_w16(t + K_POSITION, from + ((u32)(scale)) * (variable ? mem_r8(t + K_SPACE) : mem_r8(t + K_WIDTH) + 1u));
            continue;
        }
        const u32 quad = mem_r32(t + K_QUAD_CURSOR);
        if (quad + 40 > end) break;
        o2_text_glyph(((u8)(*s)));
        if (scale > 1) {
            const s32 x0 = mem_r16s(quad + 8), y0 = mem_r16s(quad + 10);
            const s32 x1 = x0 + scale * (mem_r16s(quad + 16) - x0 + 1) - 1, y1 = y0 + scale * (mem_r16s(quad + 26) - y0 + 1) - 1;
            mem_w16(quad + 16, ((u32)(x1)));
            mem_w16(quad + 32, ((u32)(x1)));
            mem_w16(quad + 26, ((u32)(y1)));
            mem_w16(quad + 34, ((u32)(y1)));
            mem_w16(t + K_POSITION, from + ((u32)(scale)) * (mem_r16(t + K_POSITION) - from));
        }
    }
}

void o2x_options_buttons(void)
{
    const u32 choice = mem_r8(dialog() + 4);
    struct Button {
        s32 y;
        const char* label;
        u32 id;
    };
    static const Button kButtons[] = {{218, "GRAPHICS", 6}, {303, "ENHANCE", 7}};
    for (size_t _i1 = 0; _i1 < AC3_COUNT(kButtons); ++_i1) { const Button *b = &(kButtons)[_i1]; 
        const bool on = choice == b->id;
        const s32 x = 233, w = 78, h = 72;
        o2x_text(x + (w - o2x_text_width(b->label, K_SMALL)) / 2, b->y + (h - 10) / 2, b->label, on ? K_ORANGE : 0xFFFFFFu, K_SMALL, 1);
        o2x_box(x, b->y, w, h, on ? K_ORANGE : K_GREY, K_BLACK);
     }
    o2x_rect(231, 213, 82, 168, K_BLACK);
    o2x_rect(229, 211, 86, 172, 0xE0E0E0u);
}

void o2x_page_tick(void)
{
    const u32 d = dialog(), page = mem_r8(d) - g_kEnginePage;
    const SettingInfo* rows[16];
    u32 n = 0;
    for (u32 i = 0; i < kSettingCount && n < 16; ++i)
        if (kSettings[i].page == page) rows[n++] = &kSettings[i];
    if (mem_r8(d + 1) == 0) {
        g_o2x_cursor = 0;
        g_o2x_scroll = 0;
        mem_w8(d + 1, 1);
    }
    if (!n || !NULL) return;
    Settings& s = *NULL;
    if (g_o2x_cursor >= n) g_o2x_cursor = 0;

    const u32 repeat = mem_r32(scene() + K_REPEAT), pressed = mem_r32(scene() + K_PRESSED);
    const u32 held = mem_r32(scene() + K_HELD);
    if (repeat & 2) {
        g_o2x_cursor = (g_o2x_cursor + 1) % n;
        sound_play(0x3D);
    }
    if (repeat & 1) {
        g_o2x_cursor = (g_o2x_cursor + n - 1) % n;
        sound_play(0x3D);
    }
    const SettingInfo& row = *rows[g_o2x_cursor];
    u32& value = s.*row.field;
    const bool forward = (repeat & 8) || ((pressed & 0x10) && !(held & 0x2F));
    if (forward || (repeat & 4)) {
        const u32 before = value;
        if (row.count == 2) value ^= 1u;
        else if (forward && value + 1 < row.count) ++value;
        else if (!forward && value > 0) --value;
        if (value != before) {
            s.changed = true;
            sound_play(0x2E);
        }
    }
    if ((pressed & 0x20) && !(held & 0x5F)) {
        o2_entry_enter(0, 1);
        mem_w8(d, 0);
        mem_w8(d + 1, 0);
        sound_play(0x3B);
        mem_w32(scene() + K_PRESSED, 0);
        return;
    }

    const s32 left = 14, top = 214, width = 298, height = 166;
    o2x_text(left + 12, top + 6, page == 0 ? "GRAPHICS" : "ENHANCEMENTS", K_ORANGE, K_SMALL, 2);
    o2x_text(left + width - 12 - o2x_text_width("X  BACK", K_SMALL), top + 11, "X  BACK", 0x909090u, K_SMALL, 1);
    const u32 shown = AC3_MIN(n, K_ROWS_SHOWN);
    if (g_o2x_cursor < g_o2x_scroll) g_o2x_scroll = g_o2x_cursor;
    if (g_o2x_cursor >= g_o2x_scroll + shown) g_o2x_scroll = g_o2x_cursor + 1 - shown;
    if (g_o2x_scroll + shown > n) g_o2x_scroll = n - shown;
    const bool scrolls = n > shown;
    const s32 first = shown > 6 ? 37 : 40;
    const s32 step = shown > 6 ? AC3_CLAMP((height - first - 16) / ((s32)(shown - 1)), 14, 18) : 20;
    const s32 right = left + width - (scrolls ? 22 : 16);
    for (u32 k = 0; k < shown; ++k) {
        const u32 i = g_o2x_scroll + k;
        const s32 y = top + first + step * ((s32)(k));
        const bool on = i == g_o2x_cursor;
        o2x_text(left + 14, y, rows[i]->name, on ? K_ORANGE : 0xFFFFFFu, K_SMALL, 1);
        const char* v = rows[i]->labels[s.*rows[i]->field];
        o2x_text(right - o2x_text_width(v, K_SMALL), y, v, on ? K_ORANGE : 0xC8C8C8u, K_SMALL, 1);
        if (on) o2x_rect(left + 6, y - (step - 10) / 2, width - (scrolls ? 20 : 12), step, K_DIM);
    }
    if (scrolls) {
        const s32 y0 = top + first - (step - 10) / 2, track = step * ((s32)(shown));
        const s32 thumb = track * ((s32)(shown)) / ((s32)(n));
        const s32 at = (track - thumb) * ((s32)(g_o2x_scroll)) / ((s32)(n - shown));
        o2x_rect(left + width - 11, y0 + at, 3, thumb, K_ORANGE);
        o2x_rect(left + width - 11, y0, 3, track, K_DIM);
    }
    o2x_rect(left + 6, top + 30, width - 12, 2, K_ORANGE);
    o2x_box(left, top, width, height, K_GREY, K_BLACK);
}
