/*
 * logic/split.c - two views in one picture, one above the other: the first stage
 * of two players (docs/MODES.md, "Two players").
 *
 * The passes that draw a flight run twice a tick, as they do for 60 pictures a
 * second (smooth.c), each time for another camera and half of the lines. The
 * game keeps two of everything it draws with, by the number of the picture it
 * builds; the halves take turns with those, but both go into the same picture
 * in video memory, whose number is a matter of its own here (picture_buffer).
 *
 * The lower half comes first, and goes to the renderer when the picture
 * between two ticks would: a field before the tick's own. What its passes change
 * in the game's memory is put back, and the upper half is then the tick's own
 * picture, with everything the game says and asks over it. So each half has a
 * field's time to be drawn, and the picture is shown when the next one begins,
 * with both in it: 30 a second.
 *
 * For now the lower half looks over the shoulder of the first wingman: it has a
 * view, but no player, no HUD, no pad. SPLIT SCREEN is on no page.
 */
#include "logic/split.h"
#include "logic/draw.h"
#include "logic/settings.h"

#define K_DISPLAY_BUFFERS 0x800BCE58u   /* two of 4116 bytes; first word: the drawing environment */
enum { VIEW_BYTES = 0x180, V_WIDE = 32, V_HIGH = 34, E_Y = 2, E_HIGH = 6, E_OFF_Y = 10, PAD_VIEW = 0x4000 };

int g_half;
static bool s_on;                       /* the last tick had two halves */
static u32 s_buffer;                    /* the picture they went into */
static struct { u32 world, who; u8 view[VIEW_BYTES]; } s_second;
static struct { u32 env; u16 y, high, off_y; } s_was;
static struct { u32 view; u16 high; } s_view;

u32 picture_buffer(void) { return g_half ? s_buffer : mem_r32(mem_r32(G_SCENE) + 4); }
u32 split_env(void) { return mem_r32(mem_r32(K_DISPLAY_BUFFERS) + 4116 * picture_buffer()); }

/* half of the lines of the drawing environment: for the passes, which read it, and for the renderer */
static void env_half(int half)
{
    if (s_was.env) {
        mem_w16(s_was.env + E_Y, s_was.y); mem_w16(s_was.env + E_HIGH, s_was.high); mem_w16(s_was.env + E_OFF_Y, s_was.off_y);
        s_was.env = 0;
    }
    g_half = half;
    if (!half) return;
    const u32 e = split_env();
    s_was.env = e; s_was.y = (u16)mem_r16(e + E_Y); s_was.high = (u16)mem_r16(e + E_HIGH); s_was.off_y = (u16)mem_r16(e + E_OFF_Y);
    const u32 down = half == HALF_LOWER ? HALF_LINES : 0;
    mem_w16(e + E_Y, s_was.y + down); mem_w16(e + E_OFF_Y, s_was.off_y + down); mem_w16(e + E_HIGH, HALF_LINES);
}

/* whose view the lower half has: the first wingman who flies; 0: nobody */
static u32 second(void)
{
    for (u32 i = 2; i < 32; ++i) if ((mem_r32(slot(i)) & 0x14040u) == 0x14040u && mem_r16s(slot(i) + 78) > 0) return i;
    return 0;
}

bool split_begin(u32 fn)
{
    const u32 world = mem_r32(G_WORLD), first = world ? mem_r32(world + 40) : 0;
    const u32 who = g_setting[SET_SPLIT_SCREEN] && fn == 0x80033EF0u && first ? second() : 0;
    if (!who || !smooth_keep()) { s_on = false; return false; }
    s_buffer = s_on ? s_buffer ^ 1u : mem_r32(mem_r32(G_SCENE) + 4);    /* (the one that is not shown now) */
    s_on = true;
    display_tick_noted();
    const u32 scene = mem_r32(G_SCENE);
    const uint32_t from[2] = { mem_r32(world + 16), mem_r32(scene + 12) };
    {
        GUEST_FRAME(f, VIEW_BYTES + 0x20);
        const u32 v = FRAME_AT(f, 0x10);
        u8 *const at = mem_ptr(v, VIEW_BYTES);
        mem_w32(scene + 300, mem_r32(scene + 300) & ~(u32)PAD_VIEW);      /* (the button that changes the view is the first player's) */
        if (s_second.world != world || s_second.who != who) {
            memcpy(at, mem_ptr(first, VIEW_BYTES), VIEW_BYTES);
            view_set(v, 1, slot(who));
            s_second.world = world; s_second.who = who;
        } else memcpy(at, s_second.view, VIEW_BYTES);
        mem_w32(world + 40, v);
        if (!(mem_r32(scene) & 0x20000000u)) view_update(v);
        memcpy(s_second.view, at, VIEW_BYTES);
        mem_w16(v + V_HIGH, HALF_LINES);
        view_matrices(v, world + 44, world + 76);
        env_half(HALF_LOWER);
        draw_passes();
    }
    env_half(HALF_NONE);
    mem_w32(world + 40, first);
    smooth_back();
    env_half(HALF_LOWER);
    picture_between();
    display_flip_buffers();
    env_half(HALF_UPPER);
    flight_picture_open();
    display_tick_again(from, (const uint32_t[2]){ mem_r32(mem_r32(G_WORLD) + 16), mem_r32(mem_r32(G_SCENE) + 12) }, 0);
    s_view.view = first; s_view.high = (u16)mem_r16(first + V_HIGH);
    mem_w16(first + V_HIGH, HALF_LINES);
    return true;
}
void split_upper_done(void)
{
    if (s_view.view) mem_w16(s_view.view + V_HIGH, s_view.high);
    s_view.view = 0;
}
void split_end(void) { env_half(HALF_NONE); }
