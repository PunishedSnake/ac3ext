/* game_options.c - logic/game_options.c, the game's own options in AC3EXT.CFG:
 *
 *   gcc -std=gnu11 -O2 -ffunction-sections -fdata-sections -Igame -Igame/include tools/tests/game_options.c \
 *       game/logic/settings.c game/core/mem.c -Wl,--gc-sections -lm -o /tmp/game_options && /tmp/game_options
 */
#undef NDEBUG
#include <assert.h>
#include "logic/game_options.c"

int g_widescreen, g_terrain_fade, g_view_distance, g_ot_watch;
u8 *g_mem_ram, *g_mem_scratch;
static u8 ram[MEM_RAM_SIZE + 64], scratch[MEM_SCRATCH_SIZE];
void ot_watch_write(uint32_t a, uint32_t v) { (void)a; (void)v; abort(); }
u32 mem_slow_read(u32 a, u32 n) { (void)a; (void)n; abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { (void)a; (void)v; (void)n; abort(); }
static u32 s_stereo, s_applied, s_saves;
void req_stereo_set(u32 v) { s_stereo = v; }
void req_volume_apply(void) { ++s_applied; }

static int fail_save;
static char s_file[SETTINGS_TEXT];
int platform_settings_save(void) { ++s_saves; if (fail_save) return 0; assert(settings_format(s_file, sizeof s_file) < SETTINGS_TEXT - 200); return 1; }
static void load(void)
{
    static char text[SETTINGS_TEXT];
    memcpy(text, s_file, sizeof text);
    memset(&s_options, 0, sizeof s_options);
    settings_defaults();
    for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n")) {
        assert(strlen(line) < 255);
        settings_parse_line(line);
    }
}

enum { SCENE = 0x800BF2D0, DISPLAY = 0x800BE000 };
static u32 s_seed;
static u32 rnd(void) { return (s_seed = s_seed * 1664525u + 1013904223u) >> 8; }
static void scene_random(void)
{
    for (u32 a = 280; a < 3000; ++a) mem_w8(SCENE + a, rnd());
    mem_w8(SCENE + 922, rnd() & 1);
    mem_w8(SCENE + 2394, rnd() & 1);
    mem_w32(DISPLAY, rnd() & ~2u);
    mem_w32(DISPLAY + 8, (u32)((s32)(rnd() % 41) - 20));
    mem_w32(DISPLAY + 12, (u32)((s32)(rnd() % 41) - 20));
}
/* what a pilot's record takes of the scene (ports/o2_b/pilot_snapshot.c), and all else */
static u32 options(u8 *out)
{
    u32 n = 0;
    for (u32 pad = 0; pad < 6; ++pad) {
        for (u32 k = 0; k < 40; ++k) out[n++] = mem_r8(SCENE + 370 + 92 * pad + k);
        for (u32 k = 0; k < 28; ++k) out[n++] = mem_r8(SCENE + 412 + 92 * pad + k);
    }
    out[n++] = mem_r32(SCENE + 288) & 7;
    out[n++] = mem_r8(SCENE + 924) & 1;
    for (u32 k = 0; k < 3; ++k) out[n++] = mem_r8(SCENE + 920 + k);
    out[n++] = mem_r8(SCENE + 2394);
    out[n++] = mem_r8(DISPLAY + 8);
    out[n++] = mem_r8(DISPLAY + 12);
    return n;
}
static bool is_option(u32 a)
{
    for (u32 pad = 0; pad < 6; ++pad) if (a - (370 + 92 * pad) < 40 || a - (412 + 92 * pad) < 28) return true;
    return a - 920 < 3 || a == 2394;
}

int main(void)
{
    static u8 want[512], have[512], other[3000];
    g_mem_ram = (u8 *)(((uintptr_t)ram + 63) & ~(uintptr_t)63);
    g_mem_scratch = scratch;
    mem_w32(G_SCENE, SCENE);
    mem_w32(K_DISPLAY, DISPLAY);
    /* nothing saved: nothing is touched, and the file has no line of it */
    settings_defaults();
    assert(g_setting[SET_TEXCACHE] == 1 && g_setting[SET_EMOTION_POOL] == 15);
    assert(g_setting[SET_RENDERER_STAGES] == 8191 && g_setting[SET_RENDERER_POLICY] == 255);
    settings_format(s_file, sizeof s_file);
    assert(strstr(s_file, "renderer_stages=8191\n") && strstr(s_file, "renderer_policy=255\n"));
    load();
    assert(g_setting[SET_RENDERER_STAGES] == 8191 && g_setting[SET_RENDERER_POLICY] == 255);
    assert(settings_parse_line("renderer_stages=0") && !g_setting[SET_RENDERER_STAGES]);
    assert(settings_parse_line("renderer_policy=0") && !g_setting[SET_RENDERER_POLICY]);
    assert(settings_parse_line("emotion_pool=0") && !g_setting[SET_EMOTION_POOL]);
    assert(settings_parse_line("texcache=0") && !g_setting[SET_TEXCACHE]);
    settings_format(s_file, sizeof s_file);
    load();
    assert(!g_setting[SET_RENDERER_STAGES] && !g_setting[SET_RENDERER_POLICY]);
    assert(!g_setting[SET_EMOTION_POOL] && !g_setting[SET_TEXCACHE]);
    assert(settings_parse_line("texcache=2") && g_setting[SET_TEXCACHE] == 1);
    settings_format(s_file, sizeof s_file);
    assert(strstr(s_file, "texcache=1\n"));
    assert(settings_parse_line("layer_rules=31") && g_setting[SET_LAYER_RULES] == 31);
    for (int i = 0; i < 2; ++i) {
        g_setting[SET_TEXCACHE] = i;
        settings_format(s_file, sizeof s_file);
        load();
        assert(g_setting[SET_TEXCACHE] == i);
    }
    settings_defaults();
    scene_random();
    options(want);
    game_options_started();
    game_options_pilot_loaded();
    game_options_pilot_saved();
    const u32 n = options(have);
    assert(!memcmp(want, have, n) && !s_applied && !s_saves);
    assert(settings_save() && !strstr(s_file, "game_"));
    for (s_seed = 1; s_seed < 400; ++s_seed) {
        const u32 seed = s_seed;
        /* saved in the simulator, the game started again: as they were, the rest of the scene not touched */
        scene_random();
        options(want);
        const u32 pilot = mem_r32(SCENE + 2408);
        game_options_keep();
        assert(settings_save());
        scene_random();
        for (u32 a = 280; a < 3000; ++a) other[a] = mem_r8(SCENE + a);
        load();
        assert(s_options.have && s_options.pilot == pilot);
        game_options_started();
        options(have);
        assert(!memcmp(want, have, n) && (mem_r32(DISPLAY) & 2) && s_stereo == mem_r8(SCENE + 922));
        for (u32 a = 280; a < 3000; ++a)
            if (!is_option(a)) assert(!((other[a] ^ mem_r8(SCENE + a)) & (a == 288 ? 0xF8 : a == 924 ? 0xFE : 0xFF)));
        /* another pilot keeps his record's */
        scene_random();
        mem_w32(SCENE + 2408, pilot ^ 1);
        options(have);
        game_options_pilot_loaded();
        options(want);
        assert(!memcmp(want, have, n));
        /* that pilot has the newer ones, until his record is written */
        mem_w32(SCENE + 2408, pilot);
        game_options_pilot_loaded();
        options(want);
        assert(memcmp(want, have, n));
        mem_w8(SCENE + 920, mem_r8(SCENE + 920) ^ 0x55);
        const u32 saves = s_saves;
        game_options_pilot_saved();
        assert(s_saves == saves + 1);
        load();
        assert(s_options.have && !s_options.pilot && s_options.volume[0] == mem_r8(SCENE + 920));
        scene_random();
        mem_w32(SCENE + 2408, pilot);
        options(want);
        game_options_pilot_loaded();
        options(have);
        assert(!memcmp(want, have, n));
        s_seed = seed;
    }
    /* a file cut short, or edited badly, is no options at all */
    char *const last = strstr(s_file, "game_pad6");
    assert(last);
    last[20] = 0;
    load();
    assert(!s_options.have);
    assert(!game_options_parse_line("game_options=1 300 0 0 0 0 0") && !game_options_parse_line("game_options=1 2"));
    assert(!game_options_parse_line("game_pad7=00") && !game_options_parse_line("game_pad1=") && !game_options_parse_line("game_pad1=0"));
    const u32 before = s_saves;
    g_settings_dirty = fail_save = 1;
    settings_commit();
    assert(g_settings_dirty && s_saves == before + 1);
    fail_save = 0;
    settings_commit();
    settings_commit();
    assert(!g_settings_dirty && s_saves == before + 2);
    puts("game options: kept, read back, a pilot's own");
    return 0;
}
