/*
 * flight_compare/fight.c - how the enemy fights: the game's own code flies on
 * from a RAM image against a pilot written here, faster than time by a
 * hundred, and what the enemy's aircraft do to him is counted
 * (fight_bench.py builds it, runs it and has the table).
 *
 *   fight GAME.so LEVEL PILOT SEED TICKS "key=value ..." image...
 *
 * LEVEL 0 to 3 (EASY to VERY HARD). PILOT: circle flies a wide circle, fight
 * goes for the nearest enemy with missiles and gun and never evades, evade
 * breaks across a missile that is near as well and has flares, sites is put over
 * the enemy's guns and missile sites, where most are near, and circles there (its line: SITES). RECORD=file
 * writes his buttons, a line a tick, for a script of golden_frames.py;
 * TRACK=file where everybody is, whom he is after and what he does.
 */
#define main compare_main
#include "driver.c"
#undef main

static float place(u32 a) { return (float)(s32)rd(cur, a) / 4096.0f; }
static u32 word_of(u32 a) { return rd(cur, a & ~3u) >> 8 * (a & 2); }
static s32 half_at(u32 a) { return (s16)word_of(a); }
static u32 byte_at(u32 a) { return rd(cur, a & ~3u) >> 8 * (a & 3) & 255; }
static void half_put(u32 a, u32 v)
{
    const u32 k = 8 * (a & 2);
    wr(cur, a & ~3u, (rd(cur, a & ~3u) & ~(0xFFFFu << k)) | (v & 0xFFFF) << k);
}
/* (game_consts.h: slots, their AI, their flags, weapons, the player) */
static u32 craft_of(u32 i) { return rd(cur, rd(cur, 0x800BCE5Cu) + 4 * i); }
static u32 mind_of(u32 i) { return rd(cur, 0x800BCEC0u) + 184 * i; }
static bool in_play(u32 i) { return rd(cur, 0x800C6FD0u + 4 * i) & 1u; }
static u32 weapon_of(u32 n) { return rd(cur, 0x800BD080u) + 200 + 164 * n; }
static u32 clock_of(void) { return rd(cur, rd(cur, 0x800BCE54u) + 12); }
static bool down(void) { return rd(cur, rd(cur, 0x800BD094u)) & 0x7000u; }
u32 platform_button_pressure(u32 button) { return s_pad.buttons & button ? 255 : 0; }

static float length(const float v[3]) { return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
static enum { CIRCLE, FIGHT, EVADE, SITES } s_pilot;
static float s_over[3];                 /* the middle of them */
static u32 site_of(u32 i) { return rd(cur, rd(cur, 0x800BCE4Cu) + 4 * i); }
/* one of the enemy's that stands there, and fires */
static bool site(u32 i)
{
    const u32 e = site_of(i), arms = rd(cur, rd(cur, 0x800BCEFCu) + 40 * i + 16);
    return (rd(cur, e) & 0x4080u) == 0x4080u && half_at(e + 78) > 0 && in_play(i + 32) && arms && byte_at(arms) && abs(half_at(arms + 8)) < 1024;
}
static u32 s_prey;

static void steer(int t)
{
    static void (*turned)(u32, u32);
    if (!turned) turned = (void (*)(u32, u32))sym(cur, "rot_matrix_yxz");
    s_pad = (struct psx_pad){ .connected = 1, .type = 0x73, .lx = 0x80, .ly = 0x80, .rx = 0x80, .ry = 0x80 };
    const u32 me = craft_of(0), m = 0x801F8000u;        /* (under the stack: the comparison's own use of it) */
    float at[3], r[3][3], goal[3], near = 1e9f;
    turned(me + 24, m);
    for (int k = 0; k < 9; ++k) r[k / 3][k % 3] = (float)half_at(m + 2 * k) / 4096.0f;
    for (int k = 0; k < 3; ++k) at[k] = place(me + 8 + 4 * k);
    u32 best = 255;
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = craft_of(i);
        if ((rd(cur, e) & 0xC1C0u) != 0xC080u || half_at(e + 78) <= 0 || half_at(e + 78) >= 10000 || !in_play(i)) continue;
        float to[3];
        for (int k = 0; k < 3; ++k) to[k] = place(e + 8 + 4 * k) - at[k];
        const float d = length(to) * (i == s_prey ? 0.6f : 1.0f);
        if (d < near) { near = d; best = i; }
    }
    s_prey = best;
    if (s_pilot == SITES) {
        const float a = (float)t / 260.0f;
        goal[0] = s_over[0] + 3000.0f * sinf(a); goal[1] = s_over[1] - 2500.0f; goal[2] = s_over[2] + 3000.0f * cosf(a);
    } else if (s_pilot == CIRCLE || best == 255) {
        const float a = (float)t / 900.0f;
        goal[0] = at[0] + 8000.0f * sinf(a); goal[1] = fminf(at[1], -8000.0f); goal[2] = at[2] + 8000.0f * cosf(a);
    } else {
        const u32 e = craft_of(best);
        for (int k = 0; k < 3; ++k) goal[k] = place(e + 8 + 4 * k) + place(e + 56 + 4 * k) * fminf(near / 120.0f, 25.0f);
    }
    if (s_pilot == EVADE) {
        const u32 mask = rd(cur, rd(cur, 0x800BD080u) + 5448);
        float closest = 3000.0f, away[3];
        for (u32 n = 0; n < 32; ++n) {
            const u32 target = rd(cur, weapon_of(n) + 112);
            if (!(mask >> n & 1) || target == 0xFFFFFFFFu || (target & 63)) continue;
            float to[3];
            for (int k = 0; k < 3; ++k) to[k] = place(weapon_of(n) + 28 + 4 * k) - at[k];
            if (length(to) < closest) { closest = length(to); memcpy(away, to, sizeof away); }
        }
        if (closest < 3000.0f) {        /* the part of his way that lies across its */
            float along = 0;
            for (int k = 0; k < 3; ++k) along += r[k][2] * away[k] / closest;
            for (int k = 0; k < 3; ++k) goal[k] = at[k] + 5000.0f * (r[k][2] - along * away[k] / closest) + 800.0f * r[k][0];
            if (closest < 1400.0f) s_pad.buttons |= PAD_L3 | PAD_R3;
        }
    }
    if (at[1] > -3500.0f && s_pilot != SITES) goal[1] = fminf(goal[1], at[1] - 1500.0f);   /* (the ground) */
    float mine[3] = { 0 };
    for (int k = 0; k < 9; ++k) mine[k % 3] += r[k / 3][k % 3] * (goal[k / 3] - at[k / 3]);
    const float off = acosf(fmaxf(fminf(mine[2] / (length(mine) + 1.0f), 1.0f), -1.0f)), roll = atan2f(mine[0], -mine[1]);
    if (off > 0.03f) s_pad.lx = (u8)(128 + 127 * fmaxf(fminf(roll * 1.6f, 1.0f), -1.0f));
    if (fabsf(roll) < 0.9f) s_pad.ly = (u8)(128 + 127 * fminf(off * 4.0f, 1.0f));
    if (near > 3500.0f || s_pilot == CIRCLE || s_pilot == SITES) s_pad.buttons |= PAD_R2;
    if (s_pilot == CIRCLE || s_pilot == SITES || best == 255) return;
    if (byte_at(0x800C6D6Eu) != best && t % 20 < 3) s_pad.buttons |= PAD_TRIANGLE;
    if (off < 0.35f && near < 8000.0f && t % 40 < 3) s_pad.buttons |= PAD_CIRCLE;
    if (off < 0.06f && near < 1800.0f) s_pad.buttons |= PAD_CROSS;
}

/* one flight: its line */
static void fly(const char *name, u32 level, u32 seed, int ticks)
{
    const u32 scene = rd(cur, 0x800BCE60u);
    const s32 whole = half_at(craft_of(0) + 78) > 100 ? half_at(craft_of(0) + 78) : 100;
    long hunters = 0, near = 0, nose = 0, behind = 0, shots = 0, harm = 0, hits = 0, kills = 0, mine = 0, fooled = 0;
    long doing[4] = { 0 }, moves = 0, thrown = 0;
    double roll = 0;
    u32 flying = 0, armed = 0, after[32], did[32] = { 0 };
    enum { LOOP = 300 };                /* (ten seconds) */
    static float turned[32][LOOP];
    float round[32] = { 0 }, head[32] = { 0 };
    long circling = 0, close = 0;
    memset(turned, 0, sizeof turned);
    s32 lean[32] = { 0 };                /* (each one's roll a tick ago) */
    u32 (*const about)(u32) = (u32 (*)(u32))dlsym(cur->lib, "fight_doing");
    const u32 *const salvos = (const u32 *)dlsym(cur->lib, "g_flares_thrown");
    const u32 before = salvos ? *salvos : 0;
    void (*const fresh)(void) = (void (*)(void))dlsym(cur->lib, "enemies_reset"), (*const dice)(u32) = (void (*)(u32))dlsym(cur->lib, "lib_srand");
    FILE *const record = getenv("RECORD") ? fopen(getenv("RECORD"), "w") : NULL;
    FILE *const track = getenv("TRACK") ? fopen(getenv("TRACK"), "w") : NULL;
    wr(cur, scene + 916, level);
    if (fresh) fresh();
    if (dice) dice(seed);
    s_prey = 255;
    long sites = 0, aimed = 0, sams = 0;
    if (s_pilot == SITES) {
        long most = 0;
        for (u32 i = 0; i < 32; ++i) {
            long by = 0;
            if (!site(i)) continue;
            ++sites;
            for (u32 j = 0; j < 32; ++j) by += site(j) && hypotf(place(site_of(i) + 8) - place(site_of(j) + 8), place(site_of(i) + 16) - place(site_of(j) + 16)) < 4000.0f;
            if (by > most) { most = by; for (int k = 0; k < 3; ++k) s_over[k] = place(site_of(i) + 8 + 4 * k); }
        }
        if (!sites) return;
        for (int k = 0; k < 3; ++k) wr(cur, craft_of(0) + 8 + 4 * k, (u32)(s32)((s_over[k] - (k == 1 ? 2500.0f : 0)) * 4096.0f));
    }
    u32 phase = cur->frame_begin();
    int t = 0;
    const u32 from = clock_of();
    u32 last = from;
    long ticks_flown = 0;
    for (; t < ticks; ++t) {
        cur->n = 0; s_from = 0;
        steer(t);
        if (t == 20 && clock_of() == from) s_pad.buttons |= PAD_START;      /* (the image is from a pause) */
        ticks_flown += clock_of() != last; last = clock_of();
        if (t < (int)(seed % 7)) s_pad.lx = 0;                          /* (another flight for each seed) */
        if (record) fprintf(record, "%d %04X %02X %02X\n", t, s_pad.buttons, s_pad.ly, s_pad.lx);
        if (sigsetjmp(s_crash, 1)) { printf("%s: signal %d at tick %d, phase %08X\n", name, s_signal, t, phase); break; }
        if (!cur->phase_run(phase)) break;
        phase = cur->main_loop_step(cur->ac3->phase_result);
        if (down()) break;              /* (into the ground: he is not good at it) */
        const u32 me = craft_of(0), mask = rd(cur, rd(cur, 0x800BD080u) + 5448);
        const s32 left = half_at(me + 78);
        if (left < whole) { harm += whole - left; ++hits; half_put(me + 78, (u32)whole); }     /* (counted, and he flies on) */
        for (u32 n = 0; n < 32; ++n) {
            const u32 target = rd(cur, weapon_of(n) + 112), owner = rd(cur, weapon_of(n) + 108) & 63;
            if (!(mask >> n & 1)) continue;
            if (!(armed >> n & 1)) { mine += !owner; sams += owner >= 32 && target != 0xFFFFFFFFu && !(target & 63); shots += target != 0xFFFFFFFFu && !(target & 63) && owner && owner < 32; }
            else if (target == 0xFFFFFFFFu && after[n] != 0xFFFFFFFFu && !owner) ++fooled;
            after[n] = target;
        }
        armed = mask;
        for (u32 i = 0; i < 32; ++i) aimed += s_pilot == SITES && site(i) && !byte_at(site_of(i) + 91);
        float at[3], way[3];
        for (int k = 0; k < 3; ++k) { at[k] = place(me + 8 + 4 * k); way[k] = place(me + 56 + 4 * k); }
        if (track && t % 5 == 0) fprintf(track, "%d 0 %.0f %.0f %.0f 0 0 0 0\n", t, at[0], at[1], at[2]);
        u32 now = 0;
        bool is_near = false, on_him = false, from_behind = false;
        for (u32 i = 2; i < 32; ++i) {
            const u32 e = craft_of(i);
            if ((rd(cur, e) & 0x41C0u) != 0x4080u) continue;
            if (half_at(e + 78) > 0) now |= 1u << i;
            if (track && in_play(i) && t % 5 == 0) fprintf(track, "%d %u %.0f %.0f %.0f %u %u %u %d\n", t, i, place(e + 8), place(e + 12), place(e + 16), byte_at(mind_of(i) + 96), about ? about(i) : 0, byte_at(mind_of(i) + 99), half_at(e + 78));
            if (!in_play(i)) { lean[i] = half_at(e + 28); continue; }
            hunters += !byte_at(mind_of(i) + 96);
            const double leant = abs((s16)((half_at(e + 28) - lean[i]) << 4) >> 4) / 4096.0;
            lean[i] = half_at(e + 28);
            {                           /* round and round: more than three quarters of a circle one way in ten seconds */
                const float to_side = atan2f(place(e + 56), place(e + 64));
                float by = to_side - head[i];
                if (by > 3.1416f) by -= 6.2832f; else if (by < -3.1416f) by += 6.2832f;
                head[i] = to_side;
                round[i] += by - turned[i][t % LOOP];
                turned[i][t % LOOP] = by;
            }
            float to[3], its[3], his = 0, ours = 0;
            for (int k = 0; k < 3; ++k) { to[k] = at[k] - place(e + 8 + 4 * k); its[k] = place(e + 56 + 4 * k); his += to[k] * its[k]; ours += to[k] * way[k]; }
            const float d = length(to) + 0.01f;
            const u32 does = about ? about(i) : 0;
            if (!byte_at(mind_of(i) + 96) && d < 8000.0f) {
                ++close;
                ++doing[does];
                moves += does == 1 && did[i] != 1;
                roll += leant;
                circling += fabsf(round[i]) > 4.7f;
            }
            did[i] = does;
            if (d > 8000.0f) continue;
            is_near = true;
            if (his / (d * length(its) + 0.01f) < 0.87f) continue;
            on_him = true;
            from_behind |= ours / (d * length(way) + 0.01f) > 0.3f;
        }
        kills += t ? __builtin_popcount(flying & ~now) : 0;
        flying = now;
        near += is_near; nose += on_him; behind += from_behind;
    }
    if (record) fclose(record);
    if (track) fclose(track);
    thrown = salvos ? (long)(*salvos - before) : 0;
    if (s_pilot == SITES) {          /* mission, level, sites, ticks; how many fire at him at a time, their missiles a minute, damage a minute of 100 (all there is) */
        const double minutes = (ticks_flown ? ticks_flown : 1) / 1800.0;
        printf("SITES %d %u %ld %ld %.2f %.1f %.1f\n", half_at(scene + 908), level, sites, ticks_flown, (double)aimed / (ticks_flown ? ticks_flown : 1), sams / minutes, harm * 100.0 / whole / minutes);
        return;
    }
    printf("RUN %d %u %d %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", half_at(scene + 908), level, t, hunters, near, nose, behind, shots, harm * 100 / whole, hits,
           mine, fooled, kills, (long)down(), doing[1], doing[2], doing[3], moves, (long)roll, thrown, circling, close);
    fflush(stdout);
}

int main(int argc, char **argv)
{
    if (argc < 8) die("usage: fight GAME.so LEVEL circle|fight|evade|sites SEED TICKS \"key=value ...\" image...");
    s_pilot = argv[3][0] == 'c' ? CIRCLE : argv[3][0] == 'f' ? FIGHT : argv[3][0] == 's' ? SITES : EVADE;
    Game *g = &game[0];
    g->name = "the game";
    g->lib = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!g->lib) die("%s", dlerror());
    g->ram = calloc(1, RAM + 4096); g->scratch = calloc(1, 4096); g->prim = malloc(sizeof(Prim) * MAX_PRIMS);
    *(u8 **)sym(g, "g_mem_ram") = g->ram;
    *(u8 **)sym(g, "g_mem_scratch") = g->scratch;
    g->ac3 = sym(g, "g_ac3"); g->machine = sym(g, "g_psx"); g->machine_init = sym(g, "psx_machine_init");
    g->phase_run = sym(g, "phase_run"); g->frame_begin = sym(g, "frame_begin"); g->main_loop_step = sym(g, "main_loop_step");
    g->scaled = 1;
    cur = g;
    ((void (*)(void))sym(g, "settings_defaults"))();
    int (*const set)(const char *) = (int (*)(const char *))sym(g, "settings_parse_line");
    set("frame_rate=0"); set("controls=1"); set("flares=1");
    for (char *word = strtok(argv[6], " "); word; word = strtok(NULL, " ")) if (!set(word)) die("%s: no such setting", word);
    ((void (*)(void))sym(g, "settings_apply"))();
    cur = NULL;
    signal(SIGSEGV, on_signal); signal(SIGFPE, on_signal);
    for (int f = 7; f < argc; ++f) {
        static u8 start[RAM];
        FILE *file = fopen(argv[f], "rb");
        if (!file || fread(start, 1, RAM, file) != RAM) die("%s: not a 2 MB image", argv[f]);
        fclose(file);
        game_is(0);
        tables_begin();
        memcpy(cur->ram, start, RAM);
        memset(cur->scratch, 0, 1024);
        cur->machine_init();
        cur->machine->poll_input = poll_pad;
        memset(cur->ac3, 0, sizeof *cur->ac3);
        cur->ac3->sp = 0x801FFFF0u - 0x18;              /* (boot.c) */
        projection(cur);
        fly(argv[f], (u32)atoi(argv[2]), (u32)atoi(argv[4]), atoi(argv[5]));
    }
    return 0;
}
