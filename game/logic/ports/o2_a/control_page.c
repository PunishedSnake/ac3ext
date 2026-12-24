/*
 * ports/o2_a/control_page.c - MODERN on the game's own Key Config page.
 *
 * The page's first row, CONTROL, has EASY (turns bank by themselves) and
 * NORMAL. MODERN is a third choice there: NORMAL's flying with the buttons
 * where the later games have them (main_loop.c, input_map). It is no part of
 * the game's record for the controller: it lies in AC3EXT.CFG (SET_CONTROLS),
 * and the page's OK keeps it with the rest. It needs the DualShock's sticks,
 * so other controllers do not have it.
 */
#include "logic/screen_draw.h"

#define K_DIALOG 0x80112DDCu

static bool s_modern;                   /* as the page has it, until OK */

void o2x_control_open(void) { s_modern = g_setting[SET_CONTROLS] != 0; }

/* left (-1) or right (1) on the row; what the game's own two become comes
 * back: 0 EASY, 1 NORMAL */
u32 o2x_control_step(u32 now, s32 by, bool analog)
{
    const s32 count = analog ? 3 : 2, at = s_modern && analog ? 2 : (s32)now;
    const s32 next = (at + by + count) % count;
    if (analog) s_modern = next == 2;
    return next ? 1u : 0u;
}
bool o2x_control_modern(bool analog) { return s_modern && analog; }

void o2x_control_keep(void)
{
    settings_set(SET_CONTROLS, s_modern);
    settings_commit();
}

/* a shape like the page's own: its ends round, a black line around it */
static void pill(s32 x, s32 y, s32 w, s32 h, u32 rgb)
{
    static const u8 in[12] = { 6, 4, 3, 2, 2, 1, 1, 1, 0, 0, 0, 0 };
    for (u32 edge = 0; edge < 2; ++edge) {           /* (what is linked first lies on top) */
        const s32 o = edge ? 0 : 1, u = edge ? 0 : 2;
        for (s32 k = 0; k < 12 && 2 * k < h - 2 * u; ++k) {
            const s32 left = x + o + in[k], wide = w - 2 * (o + in[k]);
            o2x_rect(left, y + u + k, wide, 1, edge ? 0x000000u : rgb);
            o2x_rect(left, y + h - u - 1 - k, wide, 1, edge ? 0x000000u : rgb);
        }
    }
}

/* The choice itself, and while it is on, what the buttons do. */
void o2x_control_draw(bool analog, bool focus)
{
    enum { X = 207, Y = 70, W = 47, H = 23 };
    const bool on = s_modern && analog;
    o2x_letters(mem_r32(mem_r32(0x80112DC4u) + 8), X + (W - o2x_letters(0, 0, 0, "MODERN", 1)) / 2, Y + 7, "MODERN", 1);
    pill(X, Y, W, H, !on ? 0xA8A8A8u : focus ? 0xF06808u : 0xF5F5E0u);
    if (!on) return;
    static const char *const k_does[][2] = {
        { "R2", "THROTTLE" }, { "L2", "BRAKE" }, { "  BOTH", "HIGH-G TURN" }, { "L1 R1", "YAW" }, { "  BOTH", "AUTOPILOT" }, { "R3", "VIEW" }, { "R STICK", "LOOK" },
        { "CROSS", "GUN" }, { "CIRCLE", "MISSILE" }, { "  HELD", "FOLLOW IT" }, { "TRIANGLE", "TARGET" }, { "  HELD", "LOOK AT IT" }, { "SQUARE", "RADAR" }, { "SELECT", "SP. WEAPON" },
    };
    enum { TOP = 196, LINE = 15, ROWS = 7 };
    for (u32 i = 0; i < AC3_COUNT(k_does); ++i) {
        const s32 x = i < ROWS ? 26 : 158, y = TOP + 10 + LINE * (s32)(i % ROWS);
        o2x_text(x, y, k_does[i][0], 0xF08818u, 7, 1);
        o2x_text(x + (i < ROWS ? 54 : 62), y, k_does[i][1], 0xFFFFFFu, 7, 1);
    }
    o2x_box(18, TOP, 284, LINE * ROWS + 16, 0xB0B0B0u, 0x000000u);
}
