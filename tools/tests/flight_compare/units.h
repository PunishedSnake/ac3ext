/*
 * flight_compare/units.h - producers called one by one on the same random
 * state in both games: the ones a RAM image seldom shows (a missile's glow, a
 * dying light, the lens flare). Part of driver.c.
 */
typedef u32 (*Producer)(u32, u32, u32, u32, u32, u32);
static u32 *view[2];                    /* what they draw through (logic/geom.h): 31 words, as the PS1 numbered its control registers */
static u32 s_ot, s_packets, s_arg[6];
enum { SCRATCH = 0x1F800000, WORK = SCRATCH + 28, RECORD = 0x801E8000 };
#define WORLD rd(&game[0], 0x800BCE54u)
#define SCENE rd(&game[0], 0x800BCE60u)
#define EFFECTS rd(&game[0], 0x800BCF90u)

static u8 *at_guest(Game *g, u32 a) { return a >> 24 == 0x1F ? g->scratch + (a & 0x3FF) : g->ram + (a & 0x1FFFFF); }
static void set32(u32 a, u32 v) { for (int k = 0; k < 2; ++k) memcpy(at_guest(&game[k], a), &v, 4); }
static void set16(u32 a, s32 v) { const u16 h = (u16)v; for (int k = 0; k < 2; ++k) memcpy(at_guest(&game[k], a), &h, 2); }
static u32 get32(u32 a) { u32 v; memcpy(&v, at_guest(&game[0], a), 4); return v; }
static u32 point(s32 x, s32 y) { return ((u32)between(-x, x) & 0xFFFF) | (u32)between(-y, y) << 16; }
static void rotation(double pitch, double yaw, double roll, s16 out[10])
{
    const double a = yaw, b = pitch, c = roll;
    const double m[9] = { cos(a) * cos(c) + sin(a) * sin(b) * sin(c), -cos(a) * sin(c) + sin(a) * sin(b) * cos(c), sin(a) * cos(b),
                          cos(b) * sin(c), cos(b) * cos(c), -sin(b),
                          -sin(a) * cos(c) + cos(a) * sin(b) * sin(c), sin(a) * sin(c) + cos(a) * sin(b) * cos(c), cos(a) * cos(b) };
    for (int i = 0; i < 9; ++i) out[i] = (s16)(m[i] * 4095);
    out[9] = 0;
}
static void set_rotation(double pitch, double yaw, double roll)
{
    s16 r[10];
    rotation(pitch, yaw, roll, r);
    memcpy(view[0], r, sizeof r);
    view[0][4] = (u32)(s32)r[8];
}
/* a camera or an object before it: near (glows on the player's own aircraft) or anywhere */
static void random_view(int near_by)
{
    set_rotation(between(-3141, 3141) / 1000., between(-3141, 3141) / 1000., near_by ? 0 : between(-3141, 3141) / 1000.);
    view[0][5] = (u32)between(-1500, 1500); view[0][6] = (u32)between(-1500, 1500); view[0][7] = (u32)between(200, near_by ? 4000 : 24000);
    view[0][24] = view[0][25] = 0;
    view[0][26] = (u32)between(120, 500);
    view[0][27] = (u32)between(-4096, 4096); view[0][28] = (u32)between(0, 0x1400000);
    view[0][29] = 341; view[0][30] = 256;
}
static void view_to_world(void) { for (u32 k = 0; k < 8; ++k) set32(WORLD + 76 + 4 * k, k < 5 ? view[0][k] : 0); }
static void no_translation(void) { view[0][5] = view[0][6] = view[0][7] = 0; }

/* the effects' context in the scratchpad: table, cursor, eye, its angles, focal length; the rest noise */
static void context(void)
{
    for (u32 i = 0; i < 0x400; i += 4) set32(SCRATCH + i, rnd() << 16 | rnd());
    set32(SCRATCH, s_ot); set32(SCRATCH + 4, s_packets);
    for (u32 i = 0; i < 3; ++i) set32(SCRATCH + 8 + 4 * i, (u32)between(-0x2000000, 0x2000000));
    set16(SCRATCH + 26, between(120, 500));
}
static void glow(void) { context(); set32(SCRATCH + 12, rnd() & 3); set32(SCRATCH + 1016, s_ot + 4 * (u32)between(100, 3900)); s_arg[0] = SCRATCH; }
static void fan(void) { glow(); set32(EFFECTS + 1480, 4); set32(rd(&game[0], WORLD + 580) + 112, rnd() << 16 | rnd() | 1); }
static void segments(void)
{
    const u32 n = (u32)between(1, 12);
    for (u32 i = 0; i < n; ++i) {
        const u32 s = RECORD + 16 * i;
        set32(s, point(180, 140)); set32(s + 4, rnd() & 7 ? point(180, 140) : get32(s));
        set16(s + 8, between(1, 9000)); set16(s + 10, between(1, 9000)); set32(s + 12, (u32)between(0, 60));
    }
    set32(RECORD + 16 * n + 12, 0xFFFFFFFFu);
    s_arg[0] = RECORD; s_arg[1] = s_ot; s_arg[2] = s_packets;
}
static void screen(void) { set32(SCENE + 4, rnd() & 1); s_arg[0] = s_ot + 4; s_arg[1] = s_packets; s_arg[2] = (u32)between(0, 4400); }
static void area(void)
{
    set32(RECORD, point(160, 120)); set32(RECORD + 4, (u32)between(0, 320) | (u32)between(0, 240) << 16);
    s_arg[0] = s_ot + 4 * (u32)between(1, 4000); s_arg[1] = s_packets; s_arg[2] = RECORD; s_arg[3] = (u32)between(-4096, 4096);
}
static void area_noise(void) { area(); s_arg[3] = (u32)between(0, 4096); }
static void masked(void) { screen(); s_arg[2] = rnd() & 1; s_arg[3] = (u32)between(0, 4200); }
static void muzzle(void)
{
    context();
    const u32 view = rd(&game[0], WORLD + 40);
    set32(view + 80, 1); set32(view, 0); set32(SCENE + 40, rnd());
    set32(RECORD, 2 + (rnd() & 3)); set16(RECORD + 4, between(0, 4));
    for (u32 i = 8; i < 28; i += 4) set32(RECORD + i, point(160, 120));
    s_arg[0] = RECORD;
}
static void sprite(void)
{
    const s32 life = between(1, 200);
    context();
    set32(WORK, s_ot); set32(WORK + 4, s_packets); set32(WORK + 8, rnd() & 3); set32(WORK + 12, rnd() & 3);
    set32(WORK + 16, rnd() & 3 ? rnd() : 0); set32(WORK + 88, 0xFFFFFFFFu); set32(WORK + 96, 0x2E000000u | rnd() | (rnd() & 0xFF) << 16);
    set32(RECORD, point(180, 140)); set16(RECORD + 4, between(0, 4094)); set16(RECORD + 6, between(1, 200));
    set16(RECORD + 16, between(0, life - 1)); set16(RECORD + 18, life);
    s_arg[0] = WORK; s_arg[1] = RECORD; s_arg[2] = RECORD + 16;
}
static void near_eye(u32 at, s32 reach) { for (u32 i = 0; i < 3; ++i) set32(at + 4 * i, get32(SCRATCH + 8 + 4 * i) + (u32)(between(-reach, reach) * 4096)); }
static void light(void)
{
    const s32 life = between(1, 100);
    context();
    for (u32 k = 0; k < 41; ++k) set16(WORK + 0x24 + 2 * k, (s16)rd(&game[0], 0x800B7104u + 0x200 * (k & 31)));
    set32(WORK + 0x78, 0xE6000000u | (rnd() & 1));
    for (u32 k = 0; k < 5; ++k) set32(WORK + 0x88 + 4 * k, view[0][k]);
    set16(RECORD, between(0, life)); set16(RECORD + 2, life); near_eye(RECORD + 4, 3000);
    set32(RECORD + 16, rnd()); set16(RECORD + 20, (s32)(rnd() % 3)); set16(RECORD + 22, between(1, 900));
    s_arg[0] = RECORD; s_arg[1] = WORK;
}
static void segment(void)
{
    context();
    set16(RECORD, between(-4096, 4096)); set16(RECORD + 2, between(0, 3)); near_eye(RECORD + 4, 9000); near_eye(RECORD + 16, 9000);
    for (u32 k = 0; k < 5; ++k) set32(WORK + 252 + 4 * k, view[0][k]);
    s_arg[0] = SCRATCH; s_arg[1] = WORK; s_arg[2] = RECORD;
}
static void debris(void)
{
    const s32 life = between(1, 200);
    context();
    set16(RECORD, between(0, life - 1)); set16(RECORD + 2, life); near_eye(RECORD + 4, 1500);
    set16(RECORD + 22, (s32)rnd()); set16(RECORD + 24, (s32)((rnd() & 0x1F07) | 0x100)); set16(RECORD + 26, between(1, 900));
    for (u32 k = 0; k < 5; ++k) set32(WORK + 4 * k, view[0][k]);
    s_arg[0] = RECORD; s_arg[1] = SCRATCH; s_arg[2] = WORK;
}
static void ground_mesh(void)
{
    const s32 columns = between(4, 32), rows = between(4, 30), x = between(55, 100), z = between(80, 140);
    set_rotation(between(-300, 500) / 1000., between(-400, 400) / 1000., 0);
    no_translation(); view_to_world();
    set32(RECORD, (u32)((x + columns / 2) * 2048 + between(-3000, 3000))); set32(RECORD + 4, (u32)between(-6000, -3000)); set32(RECORD + 8, (u32)(z * 2048 + between(-9000, 3000)));
    set32(RECORD + 56, (u32)x); set32(RECORD + 72, 0); set32(RECORD + 60, (u32)z); set32(RECORD + 76, 0);
    set32(RECORD + 88, (u32)columns); set32(RECORD + 92, (u32)rows);
    for (u32 i = 0; i < 32; ++i) set32(RECORD + 96 + 4 * i, rnd() << 16 | rnd());
    s_arg[0] = RECORD; s_arg[1] = s_ot + 16380; s_arg[2] = s_packets;
}
static void weather(void)
{
    const u32 sky = rd(&game[0], WORLD + 616);
    context(); no_translation();
    set32(SCRATCH + 12, (u32)(between(-9000, 0) * 4096));
    for (u32 layer = 0; layer < 2; ++layer) set32(sky + 8 + 4 * layer, ((u32)between(-9000, 3000) & 0xFFFF) | (u32)between(0, 127) << 25 | (u32)between(1, 200) << 16);
    set32(sky + 20, (rnd() & 1) << 24 | (rnd() & 0xFF) << 16 | rnd());
    set32(sky + 28, (rnd() & 0xFFFF) | (u32)between(0, 5000) << 16);
    set32(rd(&game[0], 0x800BCEB0u) + 4, (u32)between(-0x2000000, 0x4000000));
}
static void model_quads(u32 code)
{
    const u32 n = (u32)between(1, 20), vertices = RECORD + 0x1000;
    set32(RECORD, n);
    for (u32 i = 0; i < 165; ++i) { set32(vertices + 4 * i, point(160, 120)); set16(vertices + 0x294 + 2 * i, between(1, 30000)); }
    for (u32 i = 0; i < 9 * n; ++i) set32(RECORD + 4 + 4 * i, code | (rnd() & 0x7F) << 16 | (rnd() & 0x7F7F));
    s_arg[0] = RECORD; s_arg[1] = vertices; s_arg[2] = s_packets; s_arg[3] = s_ot; s_arg[4] = rnd() % 3;
}
static void flat_quads(void) { model_quads(0x2C000000u); }
static void shaded_quads(void) { model_quads(0x3C000000u); }
static void sky(void)
{
    const u32 view = rd(&game[0], WORLD + 40);
    context(); view_to_world();
    for (u32 i = 0; i < 3; ++i) set32(view + 4 + 4 * i, (u32)(between(-9000, i == 1 ? 0 : 9000) * 4096));
    set16(view + 20, between(-4096, 4096)); set16(view + 22, (s32)rnd()); set16(view + 24, rnd() & 1 ? 0 : (s32)rnd()); set16(view + 36, between(120, 500));
    set32(EFFECTS + 1480, rnd() & 7); set16(rd(&game[0], WORLD + 580) + 2, (s32)(1 | (rnd() & 0x700))); set32(SCENE + 40, rnd() % 900);
    s_arg[0] = s_ot + 16380; s_arg[1] = s_packets;
}

static const struct { const char *name; void (*make)(void); int near_by; } units[] = {
    { "draw_central_annular_glow", glow, 1 }, { "draw_small_annular_glow", glow, 1 }, { "draw_paired_annular_glows", glow, 1 },
    { "projected_glow", glow, 1 }, { "draw_sun_cross", glow, 1 }, { "draw_horizon_fan", fan, 0 },
    { "draw_beam_squares", segments, 0 }, { "draw_fading_lines", segments, 0 }, { "draw_narrow_beams", segments, 0 },
    { "draw_medium_beams", segments, 0 }, { "draw_broad_beams", segments, 0 },
    { "effect_letterbox", screen, 0 }, { "effect_red_flash", screen, 0 }, { "flash_red", screen, 0 }, { "fade_overlay", screen, 0 },
    { "noise_overlay", screen, 0 }, { "noise_overlay_green", screen, 0 }, { "noise_fade", screen, 0 }, { "framebuffer_filter", screen, 0 },
    { "effect_flash_tile", area, 0 }, { "flash_tile", area, 0 }, { "effect_masked_flash", masked, 0 },
    { "noise_rect_0", area_noise, 0 }, { "noise_rect_1", area_noise, 0 }, { "draw_muzzle", muzzle, 0 },
    { "particle_puff", sprite, 0 }, { "particle_growing_puff", sprite, 0 }, { "particle_splash", sprite, 0 }, { "particle_pulse", sprite, 0 },
    { "particle_debris", debris, 0 }, { "particle_smoke", debris, 0 },
    { "light_glow", light, 0 }, { "light_ring", light, 0 }, { "light_flash", light, 0 }, { "draw_effect_segment", segment, 0 },
    { "draw_cloud_layers", weather, 0 }, { "draw_high_cloud_streaks", weather, 0 }, { "draw_rain_streaks", weather, 0 },
    { "draw_snow_flakes", weather, 0 }, { "draw_large_flecks", weather, 0 }, { "draw_speed_streaks", weather, 0 },
    { "draw_terrain_mesh", ground_mesh, 0 }, { "draw_sky", sky, 0 }, { "draw_ground_horizon", sky, 0 }, { "draw_night_sky", sky, 0 }, { "draw_warp_sky", sky, 0 },
};

static int units_all(int rounds, const char *image)
{
    static u8 start[RAM];
    FILE *file = fopen(image, "rb");
    if (!file || fread(start, 1, RAM, file) != RAM) die("%s: not a 2 MB image", image);
    fclose(file);
    for (int k = 0; k < 2; ++k) { view[k] = view_of(&game[k]); memcpy(game[k].ram, start, RAM); game[k].machine_init(); }
    int bad = 0;
    for (size_t t = 0; t < sizeof units / sizeof units[0]; ++t) {
        long prims = 0;
        int drawn = 0, differ = 0;
        s_fractions = s_depths = 0;
        Producer call[2];
        for (int k = 0; k < 2; ++k) *(void **)&call[k] = sym(&game[k], units[t].name);
        for (int r = 0; r < rounds && differ < 3; ++r) {
            s_seed = (u32)r * 1000003u + (u32)t * 77u;
            for (int i = 0; i < 4; ++i) rnd();
            if (!(r & 63)) for (int k = 0; k < 2; ++k) memcpy(game[k].ram, start, RAM);
            s_ot = rd(&game[0], WORLD + 24); s_packets = rd(&game[0], WORLD + 32) + 64;
            memset(s_arg, 0, sizeof s_arg);
            random_view(units[t].near_by);
            units[t].make();
            memcpy(view[1], view[0], 31 * sizeof(u32));
            for (int k = 0; k < 2; ++k) {
                game_is(k);
                cur->n = 0;
                cur->ac3->sp = 0x801FFE00u;
                for (int g = 0; g < 5 && cur->next_picture; ++g) cur->next_picture();
                display_picture_begin();
                draw_world_open(s_ot);
                if (sigsetjmp(s_crash, 1)) die("%s: signal %d in %s, round %d", units[t].name, s_signal, cur->name, r);
                call[k](s_arg[0], s_arg[1], s_arg[2], s_arg[3], s_arg[4], s_arg[5]);
                display_list_close();
                dev_gpu_draw_table(s_ot + 4 * 4095);
            }
            prims += game[0].n;
            drawn += game[0].n > 0;
            const int at = first_difference();
            if (at >= 0) { printf("%s, round %d:\n", units[t].name, r); show_difference(at); }
            /* (the view and the lights it leaves, for whoever draws next) */
            int registers = 0;
            for (int i = 0; i < 31; ++i) if ((i & 7) == 4 && i < 24 ? (s16)view[0][i] != (s16)view[1][i] : (i < 21 || i > 23) && view[0][i] != view[1][i]) {
                if (!registers++) printf("%s, round %d: the view differs after it:", units[t].name, r);
                printf(" %d: %08X %08X", i, view[0][i], view[1][i]);
            }
            if (registers) printf("\n");
            differ += at >= 0 || registers;
        }
        if (differ || !drawn) { ++bad; printf("%s: %s\n", units[t].name, differ ? "DIFFERENT" : "nothing drawn"); }
        else printf("%-28s the same, %ld primitives in %d of %d calls, %ld places in the pixel and %ld depths differ\n", units[t].name, prims, drawn, rounds, s_fractions, s_depths);
    }
    return bad;
}
