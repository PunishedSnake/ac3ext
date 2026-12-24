/*
 * logic/menu_kit.c - what the port's own menu pages are drawn with.
 *
 * All of it is the game's: its system font (the title loads a sheet of six
 * fonts and uses little of it; the letters of KEY CONFIG and its like are
 * from the last one), and the corners, the arrows and the colours of the
 * options dialog's buttons. The letters are copied while the title has them in
 * memory, the corners from the options' pack, and both lie in a texture page
 * that the options, the simulator and its mission list have no use for
 * (640, 256; the campaign's archive and briefings put their pictures there
 * and load them again themselves). A row of marks among them tells whether
 * they are still there.
 *
 * What is drawn first lies on top, as everywhere in these menus.
 */
#include "logic/menu_kit.h"

#define K_MENU 0x80112DC4u
enum { M_OPTIONS_PACK = 160 };
enum {
    PAGE_X = 640, PAGE_Y = 256, WORDS = 64,                     /* the page: 256 texels of four bits a row */
    SMALL_AT = 0, SMALL_ROWS = 31, LARGE_AT = 31, LARGE_ROWS = 38, CORNERS_AT = 69, CORNER_ROWS = 19, MARK_ROW = 88, RAMP_ROW = 89, ROWS = 90,
    SHEET_X = 704, SHEET_Y = 256, SHEET_W = 64, SHEET_H = 256, SMALL_FROM = 192, LARGE_FROM = 42
};
static u16 s_sheet[ROWS][WORDS] __attribute__((aligned(4)));
static u8 s_wide[2][65];                /* each letter's own width; from '!' to '`', and a space's */
static bool s_letters, s_corners;

/* where the corners come from: numbers in the options' pack, and where they
 * are to lie there, which tells that they are the ones meant */
enum { RING_TL, RING_TR, RING_BL, RING_BR, BODY_TL, BODY_TR, BODY_BL, BODY_BR, ARROW_UP, ARROW_DOWN, ARROW_UP_LIT, ARROW_DOWN_LIT, CORNERS };
static const struct { u8 number, w, h, at; u16 x, y; } k_corner[CORNERS] = {
    { 76, 8, 13, 0, 889, 309 }, { 13, 8, 13, 8, 891, 309 }, { 14, 8, 13, 16, 880, 368 }, { 15, 8, 13, 24, 893, 309 },
    { 62, 12, 15, 32, 890, 322 }, { 1, 12, 15, 44, 883, 308 }, { 2, 12, 15, 56, 886, 276 }, { 3, 12, 15, 68, 886, 308 },
    { 0, 12, 14, 80, 889, 295 }, { 5, 12, 14, 92, 892, 295 }, { 6, 12, 19, 104, 892, 276 }, { 7, 12, 19, 116, 889, 276 },
};

static u32 texel(u32 image, u32 words, u32 x, u32 y) { return mem_r16(image + 2 * (words * y + (x >> 2))) >> 4 * (x & 3) & 15u; }
static void sheet_put(u32 x, u32 y, u32 v) { u16 *w = &s_sheet[y][x >> 2]; *w = (u16)((*w & ~(15u << 4 * (x & 3))) | v << 4 * (x & 3)); }

void kit_letters_take(u32 image, u32 place, u32 bits)
{
    if (s_letters || (bits & 7u) || mem_r16(place) != SHEET_X || mem_r16(place + 2) != SHEET_Y || mem_r16(place + 4) != SHEET_W || mem_r16(place + 6) != SHEET_H) return;
    for (u32 font = 0; font < 2; ++font) {
        const u32 from = font ? LARGE_FROM : SMALL_FROM, at = font ? LARGE_AT : SMALL_AT, rows = font ? LARGE_ROWS : SMALL_ROWS;
        for (u32 y = 0; y < rows; ++y) for (u32 w = 0; w < WORDS; ++w) s_sheet[at + y][w] = (u16)mem_r16(image + 2 * (SHEET_W * (from + y) + w));
        for (u32 c = 0; c < 64; ++c) {
            const u32 top = c < 32 ? 0 : font ? 20 : 16, bottom = c < 32 ? top + (font ? 19 : 15) : rows;
            u32 wide = 0;
            for (u32 y = top; y < bottom; ++y) for (u32 x = 0; x < 8; ++x) if (texel(image, SHEET_W, 8 * (c & 31) + x, from + y) && x + 1 > wide) wide = x + 1;
            s_wide[font][c] = (u8)(wide + 1);
        }
        s_wide[font][64] = 6;
    }
    /* sixteen greys, all but the first of them drawn; the marks */
    for (u32 k = 0; k < 16; ++k) s_sheet[RAMP_ROW][k] = (u16)(k ? 0x8000u | (31 * k / 15) * 0x421u : 0);
    for (u32 w = 0; w < WORDS; ++w) s_sheet[MARK_ROW][w] = (u16)(0x1234u * (w + 3) ^ 0x5A5Au);
    s_letters = true;
}

/* The options' pack holds the corners packed. Their palettes are greys: so the
 * letters' one does for all of them. */
static void corners_take(void)
{
    const u32 pack = mem_r32(mem_r32(K_MENU) + M_OPTIONS_PACK);
    if (s_corners || pack - 0x80000000u >= 0x1F0000u || mem_r32(pack) != 0x1A7A6C55u) return;
    GUEST_FRAME(f, 0x30);
    const u32 img = FRAME_AT(f, 0x10), buf = mem_alloc(0x30000);
    ulz_decode(pack, buf);
    const u32 dir = ld_relocate_dir(buf), n = mem_r32(buf);
    u32 good = 0;
    for (u32 c = 0; c < CORNERS; ++c) {
        if (k_corner[c].number >= n) break;
        open_tim(mem_r32(dir + 4u * k_corner[c].number));
        if (!read_tim(img)) break;
        const u32 greys = mem_r32(img + 8), place = mem_r32(img + 0xC), image = mem_r32(img + 0x10), words = k_corner[c].w / 4u;
        if (!greys || !image || mem_r16(place) != k_corner[c].x || mem_r16(place + 2) != k_corner[c].y || mem_r16(place + 4) != words || mem_r16(place + 6) != k_corner[c].h) break;
        for (u32 y = 0; y < k_corner[c].h; ++y) for (u32 x = 0; x < k_corner[c].w; ++x) {
            const u32 v = mem_r16(greys + 2 * texel(image, words, x, y));
            sheet_put(k_corner[c].at + x, CORNERS_AT + y, v ? AC3_MAX(1u, ((v & 31u) * 15 + 15) / 31) : 0);
        }
        ++good;
    }
    heap_set(buf);
    s_corners = good == CORNERS;
}

/* the page as the EE's copy of the texture memory has it */
u32 display_index4(u32 tpage, u32 u, u32 v);
static bool still_there(void)
{
    static const u8 k_at[] = { 0, 37, 74, 111, 148, 185, 222, 255 };
    const u32 page = dr_page(PAGE_X, PAGE_Y, 0, 0);
    for (u32 k = 0; k < sizeof k_at; ++k)
        if (display_index4(page, k_at[k], MARK_ROW) != (s_sheet[MARK_ROW][k_at[k] >> 2] >> 4 * (k_at[k] & 3) & 15u)) return false;
    return true;
}
bool kit_ready(bool art)
{
    static bool s_art_there;
    if (!s_letters) return false;
    if (art) corners_take();
    if (still_there() && s_art_there == s_corners) return !art || s_corners;
    GUEST_FRAME(f, 0x20);
    const u32 rect = FRAME_AT(f, 0x10), buf = mem_alloc(sizeof s_sheet);
    for (u32 w = 0; w < sizeof s_sheet / 4; ++w) mem_w32(buf + 4 * w, ((const u32 *)(const void *)s_sheet)[w]);
    mem_w16(rect, PAGE_X); mem_w16(rect + 2, PAGE_Y); mem_w16(rect + 4, WORDS); mem_w16(rect + 6, ROWS);
    psx_load_image(rect, buf);
    heap_set(buf);
    s_art_there = s_corners;
    return !art || s_corners;
}

/* ---- drawing ---- */

static u32 table(void) { return mem_r32(mem_r32(K_MENU) + 8); }
static u32 swapped(u32 rgb) { return (rgb >> 16 & 255u) | (rgb & 0xFF00u) | (rgb & 255u) << 16; }
/* The colour a picture's white comes out as: the hardware's 80h is as it is.
 * What is chosen the game tints past that: the red of all but the darkest
 * greys is full, and so the ring goes from red to amber, the letters to
 * yellow. */
enum { RING_TINT = 0xD45210, LETTER_TINT = 0xBC6B08 };
static u32 tinted(u32 rgb, u32 chosen) { return rgb == KIT_ORANGE ? chosen : (rgb >> 1) & 0x7F7F7Fu; }

static void picture(u32 page, u32 clut, u32 u, u32 v, u32 tw, u32 th, s32 x, s32 y, s32 w, s32 h, u32 tint, s32 blend)
{
    const u32 run = gr_pos();
    GsPoly *q = dr_poly((blend == KIT_SOLID ? 0x2C000000u : 0x2E000000u) | swapped(tint));
    dr_corners(q, (u32)x, (u32)y, (u32)(x + w), (u32)(y + h));
    /* (255 is the last there is: a picture at the page's edge ends one texel early) */
    dr_image(q, u, v, AC3_MIN(u + tw, 255u), AC3_MIN(v + th, 255u), clut, page | (blend == KIT_SOLID ? 0u : (u32)blend << 5));
    dr_put(table(), run);
}
void kit_piece(const KitPiece *p, s32 x, s32 y, s32 w, s32 h, u32 rgb, s32 blend)
{
    picture(dr_page(p->x / 4u, p->y, 0, 0), dr_clut(p->clut_x, p->clut_y), p->x & 255u, p->y & 255u, p->w, p->h, x, y, w, h, tinted(rgb, LETTER_TINT), blend);
}
static void corner(u32 c, s32 x, s32 y, u32 rgb)
{
    picture(dr_page(PAGE_X, PAGE_Y, 0, 0), dr_clut(PAGE_X, PAGE_Y + RAMP_ROW), k_corner[c].at, CORNERS_AT, k_corner[c].w, k_corner[c].h, x, y, k_corner[c].w, k_corner[c].h, tinted(rgb, RING_TINT), KIT_SOLID);
}

enum { NO_GLYPH = 64 };
static u32 glyph(char c)
{
    const u32 k = (u8)(c >= 'a' && c <= 'z' ? c - 32 : c) - 33u;
    return k < NO_GLYPH ? k : NO_GLYPH;
}
s32 kit_width(const char *text, u32 font)
{
    s32 w = 0;
    for (; *text; ++text) w += s_wide[font][glyph(*text)];
    return w - 1;
}
/* share: 256ths of the letters' own width */
static void letters(s32 x, s32 y, const char *text, u32 rgb, u32 font, s32 share)
{
    const bool black = rgb == KIT_BLACK;
    for (s32 at = 0; *text; ++text) {
        const u32 g = glyph(*text);
        const s32 wide = s_wide[font][g], from = x + (at * share >> 8), to = x + ((at + wide - 1) * share >> 8);
        if (g != NO_GLYPH) {
            const u32 low = g < 32 ? 0 : font ? 20 : 16, high = font ? (g < 32 ? 19 : 18) : 15;
            picture(dr_page(PAGE_X, PAGE_Y, 0, 0), dr_clut(PAGE_X, PAGE_Y + RAMP_ROW), 8 * (g & 31), (font ? LARGE_AT : SMALL_AT) + low, (u32)wide - 1, high,
                    from, y, AC3_MAX(to - from, 1), (s32)high, black ? 0x747474u : tinted(rgb, LETTER_TINT), black ? KIT_SUBTRACT : KIT_ADD);
        }
        at += wide;
    }
}
void kit_text(s32 x, s32 y, const char *text, u32 rgb, u32 font) { letters(x, y, text, rgb, font, 256); }
void kit_text_in(s32 x, s32 w, s32 y, const char *text, u32 rgb, u32 font)
{
    const s32 wide = kit_width(text, font);
    if (wide > w) letters(x, y, text, rgb, font, (w << 8) / wide);
    else letters(x + (w - wide) / 2, y, text, rgb, font, 256);
}

void kit_box(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    if (w > 0 && h > 0) put_box(table(), 0x60000000u | swapped(rgb), dr_pt((u32)x, (u32)y), dr_pt((u32)w, (u32)h));
}
void kit_frame(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    kit_box(x, y, w, 2, rgb); kit_box(x, y + h - 2, w, 2, rgb);
    kit_box(x, y + 2, 1, h - 4, rgb); kit_box(x + w - 1, y + 2, 1, h - 4, rgb);
}

static u32 part(u32 rgb, u32 k)          /* a ring's colour where the picture has k / 120 of white */
{
    const u32 tint = tinted(rgb, RING_TINT);
    u32 out = 0;
    for (u32 at = 0; at < 24; at += 8) out |= AC3_MIN(255u, (tint >> at & 255u) * 2u * k / 120u) << at;
    return out;
}
/* As the options' own: a ring four texels wide, seven lines high above and
 * below, a texel and two lines inside a black body. */
void kit_button(s32 x, s32 y, s32 w, s32 h, u32 ring)
{
    static const u8 k_side[4] = { 48, 120, 104, 16 }, k_above[7] = { 24, 80, 120, 120, 96, 24, 8 }, k_below[7] = { 24, 88, 120, 120, 104, 24, 8 };
    const s32 l = x + 1, t = y + 2, r = x + w - 1, b = y + h - 1;
    corner(RING_TL, l, t, ring); corner(RING_TR, r - 8, t, ring);
    corner(RING_BL, l, b - 14, ring); corner(RING_BR, r - 8, b - 14, ring);
    for (s32 k = 0; k < 4; ++k) {
        kit_box(l + k, t + 13, 1, b - t - 27, part(ring, k_side[k]));
        kit_box(r - 1 - k, t + 13, 1, b - t - 27, part(ring, k_side[k]));
    }
    for (s32 k = 0; k < 7; ++k) {
        kit_box(l + 8, t + k, w - 18, 1, part(ring, k_above[k]));
        kit_box(l + 8, b - 2 - k, w - 18, 1, part(ring, k_below[k]));
    }
    corner(BODY_TL, x, y, KIT_BLACK); corner(BODY_TR, x + w - 12, y, KIT_BLACK);
    corner(BODY_BL, x, y + h - 15, KIT_BLACK); corner(BODY_BR, x + w - 12, y + h - 15, KIT_BLACK);
    kit_box(x + 12, y, w - 24, 15, KIT_BLACK); kit_box(x + 12, y + h - 15, w - 24, 15, KIT_BLACK);
    kit_box(x, y + 15, w, h - 30, KIT_BLACK);
}
void kit_arrow(s32 x, s32 y, bool down, bool held)
{
    if (!held) corner(down ? ARROW_DOWN : ARROW_UP, x, down ? y + 2 : y + 3, KIT_WHITE);
    corner(down ? ARROW_DOWN_LIT : ARROW_UP_LIT, x, y, KIT_WHITE);
}

/* the simulator's own pictures, there as long as its menu is */
static const KitPiece k_circle = { 4 * 504, 48, 8, 16, 432, 1 }, k_to_decide = { 4 * 487, 12, 68, 8, 432, 13 };
void kit_footer(void)
{
    kit_piece(&k_circle, 109, 400, 8, 16, KIT_WHITE, KIT_SOLID);
    kit_box(109, 399, 8, 18, KIT_BLACK); kit_box(107, 403, 12, 10, KIT_BLACK); kit_box(108, 401, 10, 14, KIT_BLACK);
    kit_piece(&k_to_decide, 124, 403, 68, 8, KIT_WHITE, KIT_SOLID);
    kit_box(124, 401, 68, 13, KIT_BLACK); kit_box(123, 402, 70, 11, KIT_BLACK); kit_box(122, 403, 72, 9, KIT_BLACK);
    kit_box(0, 391, 205, 2, KIT_BLACK);
    kit_box(96, 393, 1, 31, KIT_BLACK); kit_box(204, 393, 1, 31, KIT_BLACK);
}

void kit_page(const char *title, const char *name, s32 arrows)
{
    if (!(arrows & 4)) {
        kit_arrow(274, 204, false, arrows & 1);
        kit_arrow(274, 246, true, arrows & 2);
    }
    if (kit_width(title, KIT_LARGE) > 150) kit_text_in(37, 148, 46, title, KIT_BLACK, KIT_LARGE);
    else kit_text(37, 46, title, KIT_BLACK, KIT_LARGE);
    kit_box(33, 43, 156, 23, KIT_CREAM);
    kit_box(27, 41, 172, 27, KIT_BLACK);
    /* the page's name, on a black tag that comes in from the right */
    const s32 wide = kit_width(name, KIT_SMALL), left = 320 - 14 - wide;
    kit_text(left, 48, name, KIT_ORANGE, KIT_SMALL);
    kit_box(left - 6, 46, 20 + wide, 16, KIT_BLACK); kit_box(left - 7, 47, 1, 14, KIT_BLACK); kit_box(left - 8, 49, 1, 10, KIT_BLACK);
    kit_box(0, 76, 263, 2, KIT_BLACK);
    kit_box(263, 76, 57, 318, KIT_BLACK);
    kit_footer();
}
