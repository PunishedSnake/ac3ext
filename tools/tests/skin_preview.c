/* Exercise the selector's resident-pack path, including the separate unit CLUT. */
#undef NDEBUG
#include <assert.h>
#include "logic/skins.h"
#include "logic/own_mission.h"
#include "tile_pages.h"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
UnitPages g_unit_pages;
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }

enum { MENU = 0x80010000, SELECTOR = 0x80011000, MODEL = 0x80012000, PACK = 0x80013000 };
static s32 chosen;
static unsigned paints, uploads, reads, decodes;
static bool fail;
static const Ace reward = { .plane = 6 };
u32 aces(void) { return 1; }
const Ace *ace(u32 k) { assert(!k); return &reward; }
bool ace_beaten(u32 k) { return !k; }
u32 unit_models(void) { return 1; }
s32 o2x_hangar_skin(void) { return chosen; }
bool o2x_hangar_plane(u32 to) { return false; }
u32 o2_mission_aircraft_group_index(u32 mission, u32 index) { return 0; }
u32 ld_relocate_dir(u32 dir) { assert(dir == PACK); return PACK + 4; }
u32 ld_relocate_words(u32 base, u32 p, s32 n)
{
    assert(base == MODEL && p == MODEL + 4 && n == 6 && mem_r32(p) == 32);
    mem_w32(p, base + 32);
    return base;
}
u32 o2_upload_menu_palette(u32 pack) { assert(pack == 11); ++uploads; return 0; }
u32 ulz_decode(u32 src, u32 dst)
{
    assert(src == 22 && dst == MODEL);
    ++decodes;
    mem_w32(dst + 4, 32);
    mem_w32(dst + 32, 0);
    return dst + 64;
}
void vram_read(int x, int y, int w, int h, u16 *dst, int stride)
{
    assert(x == 768 && y == 256 && w == 32 && h == 128 && stride == w);
    ++reads;
    memset(dst, 0, 2 * h * stride);
}
bool paint_player(const Paint *paint, u32 type, u8 *pack, u32 bytes, bool flight,
                  const u8 *texels, const u8 *palettes, u32 target, u32 base,
                  u8 *page, u16 colours[PAINTED_PALETTES][16])
{
    assert(!flight && type == 6 && bytes == 64 && pack == mem_ptr(MODEL, bytes));
    assert(mem_r32(MODEL + 4) == 32 && palettes[0] == 42 && base == WING_PALETTES);
    ++paints;
    if (fail) return false;
    mem_w32(MODEL + 32, target);
    colours[0][1] = 0x801f;
    return true;
}

int main(void)
{
    mem_w32(0x80112DC4u, MENU);
    mem_w32(0x80112E10u, SELECTOR);
    mem_w32(SELECTOR + 4, MODEL);
    mem_w32(MENU + 0xF4, PACK - 4);
    mem_w32(PACK - 4, PACK);
    mem_w32(PACK + 4, 11);
    mem_w32(PACK + 8, 22);
    mem_w32(MENU + 0xD0, PACK + 64);
    mem_w8(PACK + 64, 42);
    mem_w32(G_SCENE, 0x80020000);
    mem_w32(G_WORLD, 0x80030000);
    mem_w32(0x80030250, 0x80031000);
    mem_w32(0x800BCE5C, 0x80032000);
    mem_w32(0x80032000, 0x80033000);
    mem_w32(0x80032008, 0x80034000);
    u16 *col = g_unit_pages.colours[WING_PALETTES];
    chosen = SKIN_FIRST;
    o2x_selector_model_load(false);
    assert(!reads && !paints && !mem_r32(MODEL + 32));
    o2x_selector_pick(true);
    assert(reads == 1 && paints == 1 && uploads == 1 && (mem_r32(MODEL + 32) & UNIT_PAGE));
    assert(col[0] == 0 && col[1] == 0xce73);
    skin_preview_fade(10);
    assert(col[1] == (0x8000 | 12 << 10 | 12 << 5 | 23));
    skin_preview_fade(25);
    assert(col[1] == 0x801f);
    skin_preview_fade(0);
    o2x_selector_pick(false);
    assert(!mem_r32(MODEL + 32) && decodes == 3 && uploads == 1 && paints == 1);
    skin_preview_fade(25);
    assert(col[1] == 0xce73); /* inactive */
    o2x_selector_pick(true);
    o2x_selector_model_load(true); /* return from wingmen */
    assert(col[1] == 0x801f && paints == 3);
    o2x_selector_pick(false);
    fail = true;
    o2x_selector_pick(true);
    assert(!mem_r32(MODEL + 32) && paints == 4);
    chosen = 0;
    o2x_selector_model_load(false);
    unsigned before = decodes;
    o2x_selector_pick(true);
    o2x_selector_pick(false);
    assert(decodes == before && reads == 4 && paints == 4);
    puts("skin preview ok");
    return 0;
}
