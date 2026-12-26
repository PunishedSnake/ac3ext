/*
 * ports/o2_c/cinematic_textures.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/cinematic_textures.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"
#include "logic/settings.h"
#include "logic/mission_names.h"

#define K_CINEMATIC (0x80112E1Cu)
#define K_MENU (0x80112DC4u)
#define K_SCREENS (0x80112DC0u)

#define K_SECTION_IDS (6)
#define K_SECTIONS (0x42)
#define K_PAGE (5)
#define K_COLUMN (4)

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 0x5C); }

static u32 texture(u32 idsOffset, u32 bank)
{
    const u32 id = mem_r8(mem_r32(K_CINEMATIC) + idsOffset + K_SECTION_IDS);
    return mem_r32(mem_r32(mem_r32(K_MENU) + bank) + 4 * id);
}

/* 800FD770 */
u32 o2_cinematic_section(u32 page, u32 column)
{
    
    GUEST_FRAME(frame, 32);
    mem_w32(FRAME_AT(frame, 16), 6);
    const u32 result = o2_upload_tim_positioned(texture(4 * page + column, 0x1D4), 960, 340, 384, 6);
    o2x_mission_picture(mem_r8(mem_r32(K_CINEMATIC) + 4 * page + column + K_SECTION_IDS), 0);
    return result;
}

/* 800FD7D0 */
u32 o2_cinematic_page(u32 page)
{
    
    GUEST_FRAME(frame, 48);
    for (u32 column = 0; column < 4; ++column) mem_w8(flags() + 53 + column, 0);
    const s32 sections = mem_r16s(mem_r32(K_CINEMATIC) + K_SECTIONS), fullPages = sections / 4;
    const s32 remainder = sections - 4 * fullPages;
    const s32 count = ((s32)(page)) < fullPages ? 4 : remainder;
    if (count <= 0) return ((u32)(remainder)) << 16;
    for (s32 column = 0; column < count; ++column) {
        mem_w32(FRAME_AT(frame, 16), 6);
        o2_upload_tim_positioned(texture(4 * page + ((u32)(column)), 0x1D4), 960, 340 + 18 * ((u32)(column)), 384, 6);
        o2x_mission_picture(mem_r8(mem_r32(K_CINEMATIC) + 4 * page + (u32)column + K_SECTION_IDS), (u32)column);
        mem_w8(flags() + 53 + ((u32)(column)), 2);
    }
    return 0;
}

/* 800FD8F4 */
u32 o2_cinematic_detail(u32 column)
{
    
    GUEST_FRAME(frame, 32);
    const u32 page = mem_r8(mem_r32(K_CINEMATIC) + K_PAGE);
    mem_w32(FRAME_AT(frame, 16), 1);
    return o2_upload_tim_positioned(texture(4 * page + column, 0x1DC), 960, 256, 768, 1);
}

/* 800FD958 */
u32 o2_cinematic_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w8(mem_r32(K_CINEMATIC), 1);
    o2_cinematic_page(mem_r8(mem_r32(K_CINEMATIC) + K_PAGE));
    o2_cinematic_detail(mem_r8(mem_r32(K_CINEMATIC) + K_COLUMN));
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 1);
    return screenFlags;
}

/* 800FDE78 */
u32 o2_cinematic_leave(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r16s(mem_r32(K_CINEMATIC) + 2) == 1) {
        mem_w8(mem_r32(K_CINEMATIC), 3);
        o2_group_set(0, 0x08000003);
        const u32 state = mem_r32(K_CINEMATIC);
        o2_cinematic_section(mem_r8(state + K_PAGE), mem_r8(state + K_COLUMN));
    }
    const u32 state = mem_r32(K_CINEMATIC);
    if (mem_r16s(state + 2) == 2) mem_w8(state + 1, 2);
    for (u32 flag = 49; flag < 57; ++flag) mem_w8(flags() + flag, 0);
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 0);
    return screenFlags;
}

/* 800FE0D4 */
u32 o2_cinematic_transition(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 state = mem_r32(K_CINEMATIC);
    const s32 action = mem_r16s(state + 2);
    if (action == 1) mem_w8(state, mem_r8(state) + 1);
    else if (action == 2) {
        o2_cinematic_page(mem_r8(state + K_PAGE));
        o2_cinematic_detail(mem_r8(mem_r32(K_CINEMATIC) + K_COLUMN));
        o2_group_set(0, 0x04000003);
        mem_w8(mem_r32(K_CINEMATIC), 0);
    }
    const u32 screenFlags = flags();
    mem_w8(screenFlags + 47, 0);
    return screenFlags;
}

/* 800FE180 */
u32 o2_cinematic_play_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(mem_r32(K_MENU) + 0x264, 0);
    const u32 state = mem_r32(K_CINEMATIC);
    const u32 id = mem_r8(state + K_SECTION_IDS + 4 * mem_r8(state + K_PAGE) + mem_r8(state + K_COLUMN));
    o2_transition_duration(id);
    const u32 current = mem_r32(K_CINEMATIC), next = mem_r8(current) + 1;
    mem_w8(current, next);
    return next;
}

/* The missions of a tab (ports/o2_c/mission_tabs.c), those of the original's
 * list first: every one the pilot has completed at some difficulty. */
void o2x_mission_list(u32 tab)
{
    const u32 pilot = mem_r32(G_SCENE) + 0x95C, state = mem_r32(K_CINEMATIC);
    u32 n = 0;
    for (u32 mission = 0; mission < 60; ++mission) {
        bool open = o2x_mission_always(mission);
        for (u32 difficulty = 0; difficulty < 4 && !open; ++difficulty) open = mem_r8(pilot + 0x2C0 + 60 * difficulty + mission) != 0;
        if (open && o2x_mission_tab(mission) == tab) mem_w8(state + K_SECTION_IDS + n++, mission);
    }
    mem_w16(state + K_SECTIONS, n);
    mem_w8(state + K_COLUMN, 0);
    mem_w8(state + K_PAGE, 0);
}

/* 800FE444 */
u32 o2_cinematic_catalogue(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(K_CINEMATIC, mem_alloc(68));
    mem_w8(mem_r32(K_CINEMATIC), 0); mem_w8(mem_r32(K_CINEMATIC) + 1, 0);
    mem_w8(mem_r32(K_CINEMATIC) + K_COLUMN, 0);
    mem_w16(mem_r32(K_CINEMATIC) + 2, 0); mem_w8(mem_r32(K_CINEMATIC) + K_PAGE, 0);
    o2x_mission_list(o2x_mission_tabs_open());
    o2_group_set(0, 0x04000003);
    const u32 menu = mem_r32(K_MENU), next = mem_r16(menu + 0x86) + 1;
    mem_w16(menu + 0x86, next);
    return next;
}

/* ---- the fourth level ----
 * The page has three, each a box of 32 lines under the mission's name, 43 from
 * one to the next, and no room for another. The simulator's has four, 40 from
 * one to the next and 28 further up. The game's script draws it (o2_op): its
 * commands are moved here, those of the third box come twice, and the name in
 * the new one is put together from the letters of the other three: they are
 * pictures, "easy", "normal" and "hard". */
enum { LEVEL_PAGE = 27, LEFT = 225, FIRST = 258, APART = 43, NAME = 222, LEVEL_FLAG = 52, WORDS_X = 576, WORDS_Y = 152 };
bool o2x_level_page(u32 page, u32 group) { return page == LEVEL_PAGE && !group && (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u); }
/* how far a command at x, y is moved */
s32 o2x_level_move(s32 x, s32 y)
{
    if (x >= LEFT) return 0;
    if (y == NAME) return -16;
    if (y < FIRST || y >= FIRST + 3 * APART) return 0;
    return -28 - 3 * ((y - FIRST) / APART);
}
/* one letter or more of a word, from u, v on, w by h, to x, y */
static void letters(u32 entry, u32 u, u32 v, u32 w, u32 h, u32 x, u32 y, u32 high)
{
    const u32 run = gr_pos();
    GsPoly *const q = dr_poly(0x2E808080u);
    dr_corners(q, x, y, x + w, y + high);
    dr_image(q, u, WORDS_Y + v, u + w, WORDS_Y + v + h, dr_clut(384, 6), dr_page(WORDS_X, WORDS_Y, 0, 2));
    dr_put(entry, run);
}
/* the third box's command again, for the fourth: a box (its flag at 0Ch), or the word */
void o2x_level_again(u32 op, u32 a, u32 entry)
{
    const s32 x = mem_r16s(a), y = mem_r16s(a + 2);
    if (x >= LEFT || y < FIRST + 2 * APART || y >= FIRST + 3 * APART) return;
    const u32 at = (u32)(y + o2x_level_move(x, y) + 40);
    if (op == 0) {
        if (mem_r16(a + 0xC) != LEVEL_FLAG || mem_r8(flags() + LEVEL_FLAG) == 3) screen_box(entry, a, dr_pt((u32)x, at), dr_pt_at(a + 4));
        return;
    }
    const u32 easy = 0, hard = 112;
    letters(entry, easy + 25, 2, 9, 8, 61, at + 6, 10);     /* v, a y without its foot */
    letters(entry, easy + 3, 2, 7, 10, 70, at + 6, 10);
    letters(entry, hard + 19, 6, 5, 10, 78, at + 6, 10);
    letters(entry, easy + 25, 2, 9, 13, 83, at + 6, 13);
    letters(entry, hard, 0, 36, 18, 95, at, 18);
}

/* 800FDF64 */
u32 o2_cinematic_difficulty(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(flags() + 51, 0);
    u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 2u) && mem_r32s(scene + 0x394) < 3) {      /* ("very hard" too: above) */
        mem_w32(scene + 0x394, mem_r32(scene + 0x394) + 1);
        sound_play(61);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 1u) && mem_r32s(scene + 0x394) > 0) {
        mem_w32(scene + 0x394, mem_r32(scene + 0x394) - 1);
        sound_play(61);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 16u) && !(mem_r32(scene + 0x128) & 32u)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 1);
        mem_w8(state, 5);
        sound_play(60);
    }
    scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x130) & 32u) && !(mem_r32(scene + 0x128) & 16u)) {
        const u32 state = mem_r32(K_CINEMATIC);
        mem_w16(state + 2, 2);
        mem_w8(state, 5);
        sound_play(59);
    }
    const u32 difficulty = mem_r8(mem_r32(G_SCENE) + 0x394);
    mem_w8(flags() + LEVEL_FLAG, difficulty);
    return difficulty;
}
