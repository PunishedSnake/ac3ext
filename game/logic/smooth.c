/*
 * smooth.c - FRAME RATE 60: the picture between two ticks.
 *
 * The game moves 30 times a second, a fixed step at a time; its logic cannot
 * run twice as often. So each tick is shown as two pictures: first everything
 * half-way between the tick before and this one, a field later the tick
 * itself. The one between is the game's own drawing, all of it (the design is
 * upstream's, engine/sim/game/smooth.cpp): the poses of the last two ticks are
 * mixed into the game's RAM, the draw passes run, and what they and the mixing
 * changed is put back before the tick's own picture is drawn
 * (flight_phase_frame, logic/frame.c).
 *
 * Mixed: the camera, 64 aircraft and vehicles, 32 missiles, 128 tracers, the
 * newest end of 64 trails, 448 sparks and lights. Whatever was not there in
 * both ticks, changed its kind or jumped stays where the tick has it. What a
 * draw pass works out from a count of ticks (how far a puff has grown, the
 * lines running down the speaker's picture) asks half_ticks for it (draw.h). When
 * the camera cuts, or did not move on by one tick, there is no picture
 * between.
 */
#include "logic/port.h"
#include "logic/settings.h"
#include "logic/split.h"
#include "logic/replay_player.h"

#define K_DIRECTOR      0x800BD0A8u
#define K_FX            0x800BCF90u
#define K_JET           0x800BD090u     /* -> the player's flames: how the nozzles point (two halfwords), +6 how long */
enum {
    BODIES = 64, WEAPONS = 32, SEGMENTS = 128, TRAILS = 32,
    LIVE_WEAPONS = 5448, WEAPON_BYTES = 164, WEAPON_FIRST = 200,
    SEGMENT_FIRST = 5584, SEGMENT_BYTES = 60, SEGMENT_MASKS = 13264,
    TRAIL_POOL_B = 74020, TRAIL_SAMPLES = 264, TRAIL_BYTES_A = 2312, TRAIL_BYTES_B = 1288,
    MOTE_GROUPS = 14
};
#define LOOK_JUMP  0xA00                /* eased, the way to look turns by a quarter of what is left at most: 802h */
#define FAR_JUMP   (1024 << 12)         /* a body that moved further than this was put there */

typedef struct { u32 id, kind; s32 pos[3]; s16 ang[3]; } Body;
typedef struct { u32 flags; s32 at[6]; } Segment;
typedef struct { u32 ring; s32 end; s32 at[4][3]; } Trail;
typedef struct { u32 what; s32 age, pos[3]; } Mote;     /* what: its kind and span */
typedef struct {
    u32 frame, world, map;
    u32 cut[9];                         /* the camera's flags, mode, subject, target, director and shots, and the aircraft it leaves out (one of the port's own cameras comes or goes) */
    s32 pos[3], rel[3];
    s16 ang[3], off[3], look[3], bars[4];   /* look: from the aircraft. What the player's own is drawn with, so half a turn must not come out as none */
    s32 speed; u32 jet; s16 nozzle[2], thrust;      /* the player's: on the dial, and his engines' flames */
    Body body[BODIES], weapon[WEAPONS];
    u32 weapons, segments[SEGMENTS / 32], motes[MOTE_GROUPS];
    Segment segment[SEGMENTS];
    Trail trail[2 * TRAILS];
    Mote mote[MOTE_GROUPS][32];
} Pose;

static Pose s_pose[2];
static int s_now;                       /* the newest */
static int s_have;                      /* poses in a row */
static s32 s_moved[3];
static int s_moved_known;
u32 g_smooth_pictures, g_smooth_cuts, g_smooth_held;     /* (heartbeat) */
int g_smooth_same;                      /* tests: the picture between is the tick's own */
int g_smooth_now;                       /* it is being made: the game's RAM is half a tick back */
int g_smooth_half;                      /* ... and what it draws by a count of ticks is half a tick back too (half_ticks, draw.h) */
int g_smooth_shown;                     /* it is being shown (the RAM is the game's again) */

static s32 absv(s32 v) { return v < 0 ? -v : v; }
static int in_ram(u32 at) { return at - 0x80000000u < 0x1F0000u; }

/* ---- reading a tick ---- */

static void read_place(Body *b, u32 pos, u32 ang)
{
    for (u32 k = 0; k < 3; ++k) { b->pos[k] = mem_r32s(pos + 4 * k); b->ang[k] = mem_r16s(ang + 2 * k); }
}

/* group g of the 14 effect groups: its live bits, the first of its 32 records and their size */
static u32 motes_of(u32 fx, u32 g, u32 *first, u32 *size)
{
    if (g < 3)  { *first = fx + 0x600 + 12 + 896 * g;         *size = 28; return mem_r32(fx + 0x600 + 4 * g); }
    if (g < 13) { *first = fx + 0x1098 + 40 + 896 * (g - 3);  *size = 28; return mem_r32(fx + 0x1098 + 4 * (g - 3)); }
    *first = fx + 0x33C0 + 4; *size = 24;
    return mem_r32(fx + 0x33C0);
}
#define EACH_BIT(i, mask) for (u32 left_ = (mask), i; left_ && (i = (u32)__builtin_ctz(left_), 1); left_ &= left_ - 1)

static void read_pose(Pose *p)
{
    const u32 scene = mem_r32(G_SCENE), world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    p->frame = mem_r32(scene + 36); p->world = world; p->map = g_map_generation;
    const u32 cut[9] = { mem_r32(v) & 0x13Fu, mem_r32(v + 80), mem_r32(v + 52), mem_r32(v + 192), mem_r32(K_DIRECTOR), mem_r32(v + 236), mem_r32(v + 240),
                         mem_r32(v + 196), mem_r32(v + 200) };
    memcpy(p->cut, cut, sizeof cut);
    for (u32 k = 0; k < 3; ++k) {
        p->pos[k] = mem_r32s(v + 4 + 4 * k); p->rel[k] = mem_r32s(v + 56 + 4 * k);
        p->ang[k] = mem_r16s(v + 20 + 2 * k); p->off[k] = mem_r16s(v + 44 + 2 * k); p->look[k] = mem_r16s(v + 180 + 2 * k);
    }
    for (u32 k = 0; k < 4; ++k) p->bars[k] = mem_r16s(world + 652 + 2 * k);
    p->speed = mem_r32s(mem_r32(G_PLAYER) + 72);
    p->jet = mem_r32(K_JET);
    if (!in_ram(p->jet)) p->jet = 0;
    else { p->nozzle[0] = mem_r16s(p->jet); p->nozzle[1] = mem_r16s(p->jet + 2); p->thrust = mem_r16s(p->jet + 6); }
    const u32 slots = mem_r32(G_SLOTS);
    for (u32 i = 0; i < BODIES; ++i) {
        const u32 e = slots ? mem_r32(slots + 4 * i) : 0;
        Body *b = &p->body[i];
        b->id = in_ram(e) && (mem_r32(e) & 0x4000u) ? e : 0;
        if (!b->id) continue;
        b->kind = mem_r8(e + 4) | mem_r16(e + 72) << 8;
        read_place(b, e + 8, e + 24);
    }
    const u32 weapons = mem_r32(G_WEAPONS), armed = in_ram(weapons);
    p->weapons = armed ? mem_r32(weapons + LIVE_WEAPONS) : 0;
    EACH_BIT(i, p->weapons) {
        const u32 w = weapons + WEAPON_FIRST + WEAPON_BYTES * i;
        p->weapon[i].kind = mem_r8(w + 52);
        read_place(&p->weapon[i], w + 28, w + 44);
    }
    for (u32 m = 0; m < SEGMENTS / 32; ++m) {
        p->segments[m] = armed ? mem_r32(weapons + SEGMENT_MASKS + 4 * m) : 0;
        EACH_BIT(i, p->segments[m]) {
            const u32 at = weapons + SEGMENT_FIRST + SEGMENT_BYTES * (32 * m + i);
            Segment *s = &p->segment[32 * m + i];
            s->flags = mem_r32(at);
            for (u32 k = 0; k < 3; ++k) { s->at[k] = mem_r32s(at + 8 + 4 * k); s->at[3 + k] = mem_r32s(at + 24 + 4 * k); }
        }
    }
    const u32 pool = mem_r32(G_TRAILS);
    for (u32 set = 0; set < 2; ++set) {
        const u32 base = pool + (set ? TRAIL_POOL_B : 0), mask = in_ram(pool) ? mem_r32(base) : 0;
        for (u32 i = 0; i < TRAILS; ++i) {
            Trail *t = &p->trail[TRAILS * set + i];
            const u32 ring = base + 4 + i * (set ? TRAIL_BYTES_B : TRAIL_BYTES_A);
            t->ring = 0;
            if (!(mask >> i & 1u) || mem_r32s(ring) <= mem_r32s(ring + 4)) continue;
            t->ring = ring; t->end = mem_r32s(ring);
            const u32 sample = ring + TRAIL_SAMPLES + (set ? 32u : 64u) * ((u32)(t->end - 1) & 31u);
            for (u32 q = 0; q < (set ? 2u : 4u); ++q) for (u32 k = 0; k < 3; ++k) t->at[q][k] = mem_r32s(sample + 16 * q + 4 * k);
        }
    }
    const u32 fx = mem_r32(K_FX);
    for (u32 g = 0; g < MOTE_GROUPS; ++g) {
        u32 first, size;
        p->motes[g] = in_ram(fx) ? motes_of(fx, g, &first, &size) : 0;
        EACH_BIT(i, p->motes[g]) {
            const u32 at = first + size * i;
            Mote *o = &p->mote[g][i];
            o->age = mem_r16s(at);
            o->what = mem_r16(at + 2) | mem_r16(at + size - 4) << 16;
            for (u32 k = 0; k < 3; ++k) o->pos[k] = mem_r32s(at + 4 + 4 * k);
        }
    }
}

/* ---- half-way between two ticks ---- */

/* The replay's slow motion asks for other parts of the way: smooth_part. */
static s32 s_part = 1, s_parts = 2;
/* how far the picture being drawn is into its tick: 1, but for one between */
float smooth_share(void) { return g_smooth_now && !g_smooth_same ? (float)s_part / (float)s_parts : 1.0f; }
void smooth_part(u32 part, u32 parts) { s_part = (s32)part; s_parts = (s32)parts; }
static s32 some_of(s32 d) { return s_part == 1 && s_parts == 2 ? (d + 1) >> 1 : (s32)((s64)d * s_part / s_parts); }
static s32 mid(s32 a, s32 b) { return g_smooth_same ? b : (s32)((u32)a + (u32)some_of((s32)((u32)b - (u32)a))); }
static s32 turn(s32 d) { return ((d + 0x2000) & 0x3FFF) - 0x2000; }
static bool near_by(const s32 *a, const s32 *b, u32 n, s32 limit)
{
    for (u32 k = 0; k < n; ++k) {
        const s32 d = (s32)((u32)b[k] - (u32)a[k]);
        if (d > limit || d < -limit) return false;
    }
    return true;
}
/* Pitch, heading and roll (0x4000 a turn). A loop's top turns heading and
 * roll by half a turn in one tick with the pitch on its way back: the same
 * attitude is also the pitch beyond the vertical, and mixes from there. */
static void mid_angles(const s16 before[3], const s16 b[3], s16 out[3])
{
    s32 a[3] = { before[0], before[1], before[2] }, r[3];
    if (g_smooth_same) { memcpy(out, b, 6); return; }
    if (absv(turn(b[1] - a[1])) > 0x1000 && absv(turn(b[2] - a[2])) > 0x1000) {
        a[0] = (a[0] >= 0 ? 0x2000 : -0x2000) - a[0];
        a[1] += 0x2000; a[2] += 0x2000;
    }
    r[0] = mid(a[0], b[0]);
    for (u32 k = 1; k < 3; ++k) r[k] = a[k] + some_of(turn(b[k] - a[k]));
    if (r[0] > 0x1000 || r[0] < -0x1000) {
        r[0] = (r[0] > 0 ? 0x2000 : -0x2000) - r[0];
        r[1] += 0x2000; r[2] += 0x2000;
    }
    out[0] = (s16)r[0]; out[1] = (s16)turn(r[1]); out[2] = (s16)turn(r[2]);
}
/* what the mixing writes, to be put back word by word: the poses lie all over
 * 200 KB of heap */
#define UNDO_MAX (32 + 6 * (BODIES + WEAPONS) + 6 * SEGMENTS + 12 * 2 * TRAILS + 3 * 32 * MOTE_GROUPS)
static struct { u32 at, was; } s_undo[UNDO_MAX];
static u32 s_undos;
static bool noted(u32 at)
{
    if (s_undos == UNDO_MAX) return false;
    s_undo[s_undos].at = at; s_undo[s_undos++].was = mem_r32(at);
    return true;
}
static void put32(u32 at, u32 v) { if (noted(at)) mem_w32(at, v); }
static void put16(u32 at, u32 v) { if (noted(at & ~3u)) mem_w16(at, v); }
static void undo(void) { while (s_undos) { --s_undos; mem_w32(s_undo[s_undos].at, s_undo[s_undos].was); } }

static void put_place(const Body *a, const Body *b, u32 pos, u32 ang)
{
    if (a->kind != b->kind || !near_by(a->pos, b->pos, 3, FAR_JUMP)) return;
    s16 t[3];
    mid_angles(a->ang, b->ang, t);
    for (u32 k = 0; k < 3; ++k) { put32(pos + 4 * k, (u32)mid(a->pos[k], b->pos[k])); put16(ang + 2 * k, (u16)t[k]); }
}

static void put_between(const Pose *a, const Pose *b)
{
    const u32 world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    s16 t[3];
    mid_angles(a->ang, b->ang, t);
    for (u32 k = 0; k < 3; ++k) {
        put32(v + 4 + 4 * k, (u32)mid(a->pos[k], b->pos[k]));
        put32(v + 56 + 4 * k, (u32)mid(a->rel[k], b->rel[k]));
        put16(v + 20 + 2 * k, (u16)t[k]);
        put16(v + 44 + 2 * k, (u16)mid(a->off[k], b->off[k]));
        put16(v + 180 + 2 * k, (u16)(g_smooth_same ? b->look[k] : a->look[k] + some_of(turn(b->look[k] - a->look[k]))));
    }
    for (u32 k = 0; k < 4; ++k) put16(world + 652 + 2 * k, (u16)mid(a->bars[k], b->bars[k]));
    put32(mem_r32(G_PLAYER) + 72, (u32)mid(a->speed, b->speed));
    if (b->jet && b->jet == a->jet) {
        for (u32 k = 0; k < 2; ++k) put16(b->jet + 2 * k, (u16)mid(a->nozzle[k], b->nozzle[k]));
        put16(b->jet + 6, (u16)mid(a->thrust, b->thrust));
    }
    for (u32 i = 0; i < BODIES; ++i) {
        const u32 e = b->body[i].id;
        if (e && e == a->body[i].id) put_place(&a->body[i], &b->body[i], e + 8, e + 24);
    }
    const u32 weapons = mem_r32(G_WEAPONS);
    EACH_BIT(i, a->weapons & b->weapons) {
        const u32 w = weapons + WEAPON_FIRST + WEAPON_BYTES * i;
        put_place(&a->weapon[i], &b->weapon[i], w + 28, w + 44);
    }
    for (u32 m = 0; m < SEGMENTS / 32; ++m) EACH_BIT(i, a->segments[m] & b->segments[m]) {
        const Segment *p = &a->segment[32 * m + i], *q = &b->segment[32 * m + i];
        if (p->flags != q->flags || !near_by(p->at, q->at, 6, FAR_JUMP)) continue;
        const u32 at = weapons + SEGMENT_FIRST + SEGMENT_BYTES * (32 * m + i);
        for (u32 k = 0; k < 3; ++k) {
            put32(at + 8 + 4 * k, (u32)mid(p->at[k], q->at[k]));
            put32(at + 24 + 4 * k, (u32)mid(p->at[3 + k], q->at[3 + k]));
        }
    }
    for (u32 i = 0; i < 2 * TRAILS; ++i) {
        const Trail *p = &a->trail[i], *q = &b->trail[i];
        const u32 set = i / TRAILS, n = set ? 2 : 4;
        if (!q->ring || p->ring != q->ring || (u32)(q->end - p->end) > 1 || !near_by(p->at[0], q->at[0], 3 * n, FAR_JUMP)) continue;
        const u32 sample = q->ring + TRAIL_SAMPLES + (set ? 32u : 64u) * ((u32)(q->end - 1) & 31u);
        for (u32 j = 0; j < n; ++j) for (u32 k = 0; k < 3; ++k) put32(sample + 16 * j + 4 * k, (u32)mid(p->at[j][k], q->at[j][k]));
    }
    const u32 fx = mem_r32(K_FX);
    for (u32 g = 0; g < MOTE_GROUPS; ++g) {
        const u32 both = a->motes[g] & b->motes[g];
        u32 first, size;
        if (!both) continue;
        motes_of(fx, g, &first, &size);
        EACH_BIT(i, both) {
            const Mote *p = &a->mote[g][i], *q = &b->mote[g][i];
            if (p->what != q->what || (u32)(q->age - p->age) > 2 || !near_by(p->pos, q->pos, 3, FAR_JUMP)) continue;
            for (u32 k = 0; k < 3; ++k) put32(first + size * i + 4 + 4 * k, (u32)mid(p->pos[k], q->pos[k]));
        }
    }
}

/* ---- the state that is put back ----
 * What the draw passes write in the game's RAM but for the tables and packets
 * of the picture (nobody reads those later): some HUD, map and message state,
 * the missiles' seeker and the speaker's picture (800BCE80),
 * the scene's record, the random seed, the start of a flight's heap (the world,
 * the HUD's records, the aircraft) up to the trails, and a cursor of the
 * weapons'. 75 KB. tools/tests/flight_compare.py --between runs the game with
 * and without the pictures between and compares all of its RAM, and a test
 * build looks for itself (whole_check). What is no state but an event, a
 * sound, a call, a mission's script, asks g_smooth_now and leaves it to the
 * tick's own picture. */
static const struct { u32 at, size; } k_keep[] = {
    { 0x800BCE80u, 0x200 }, { 0x800BF2C0u, 0x9C0 }, { 0x800C0400u, 0x40 }, { 0x800C57C0u, 0x2440 }, { 0x800CBF40u, 0x40 },
};
enum { KEEP_FIXED = 0x200 + 0x9C0 + 0x40 + 0x2440 + 0x40, HEAP_MAX = 0x18000, WEAPON_CURSOR = 0x3500, WEAPON_CURSOR_SIZE = 0x100, FX_FLAGS = 1480 };
static u8 s_keep[KEEP_FIXED + HEAP_MAX + WEAPON_CURSOR_SIZE + 8] __attribute__((aligned(64)));
static u8 s_keep_scratch[1024] __attribute__((aligned(64)));
static struct ac3_state s_keep_ac3;
static Geom s_keep_geom;
static u32 s_heap, s_heap_size, s_cursor;

/* where the flight's heap begins and how much of it is kept */
static bool heap_known(void)
{
    const u32 from = mem_r32(G_WORLD) & ~63u, to = (mem_r32(G_TRAILS) + 63) & ~63u, weapons = mem_r32(G_WEAPONS);
    if (!in_ram(from) || !in_ram(to) || to <= from || to - from > HEAP_MAX || !in_ram(weapons)) return false;
    s_heap = from; s_heap_size = to - from;
    s_cursor = (weapons + WEAPON_CURSOR) & ~63u;
    return true;
}
/* (on the console by DMA, past the cache: platform/ps2/block_copy.c. All blocks are of 64 bytes and lie so.) */
#if defined(_EE)
void blocks_begin(void), block_copy(void *to, const void *from, u32 size);
#else
#define blocks_begin() ((void)0)
#define block_copy memcpy
#endif
static u8 *keep_one(u8 *at, u32 from, u32 size, int back)
{
    u8 *ram = g_mem_ram + (from & 0x1FFFFFu);
    if (back) block_copy(ram, at, size); else block_copy(at, ram, size);
    return at + size;
}
static void keep(int back)
{
    u8 *at = s_keep;
    blocks_begin();
    for (u32 i = 0; i < AC3_COUNT(k_keep); ++i) at = keep_one(at, k_keep[i].at, k_keep[i].size, back);
    at = keep_one(at, s_heap, s_heap_size, back);
    at = keep_one(at, s_cursor, WEAPON_CURSOR_SIZE, back);
    u8 *const flags = g_mem_ram + ((mem_r32(K_FX) + FX_FLAGS) & 0x1FFFFFu);
    if (back) memcpy(flags, at, 8); else memcpy(at, flags, 8);      /* (what the tick asks of the sky, which takes it back once drawn; how deep the sun lies) */
    if (back) { memcpy(g_mem_scratch, s_keep_scratch, sizeof s_keep_scratch); g_ac3 = s_keep_ac3; geom = s_keep_geom; }
    else { memcpy(s_keep_scratch, g_mem_scratch, sizeof s_keep_scratch); s_keep_ac3 = g_ac3; s_keep_geom = geom; }
}

/* ---- the ways in ---- */

void smooth_reset(void) { s_have = 0; s_moved_known = 0; }

/* After the tick and the camera: is there a picture between the last tick and
 * this one? The last one was `since` pictures ago (1 but in the replay). With
 * `slow`, only whether the two can be mixed. */
bool smooth_capture(u32 since, bool slow)
{
    if ((!g_setting[SET_FRAME_RATE] && !slow) || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) || !mem_r32(mem_r32(G_WORLD) + 40)) {
        smooth_reset();
        return false;
    }
    s_now ^= 1;
    const Pose *a = &s_pose[s_now ^ 1];
    Pose *b = &s_pose[s_now];
    read_pose(b);
    const bool follows = s_have && b->frame == a->frame + since && b->world == a->world && b->map == a->map;
    bool cut = !follows || memcmp(a->cut, b->cut, sizeof a->cut);
    s32 moved[3];
    for (u32 k = 0; k < 3; ++k) moved[k] = (s32)((u32)b->pos[k] - (u32)a->pos[k]);
    for (u32 k = 0; k < 3 && !cut; ++k)      /* (a jump, or a jolt against how it moved before) */
        cut = absv(moved[k]) > 768 << 12 || (s_moved_known && absv(moved[k] - s_moved[k]) > (96 << 12) + absv(s_moved[k]));
    for (u32 k = 0; k < 2 && !cut; ++k)      /* (the view to the back, asked for by its button: there at once) */
        cut = absv(turn(b->look[k] - a->look[k])) > LOOK_JUMP;
    s_moved_known = follows && !cut;
    memcpy(s_moved, moved, sizeof moved);
    s_have = 1;
    if (cut) { ++g_smooth_cuts; return false; }
    if (slow) return heap_known();
    extern int g_tail_drew;             /* (what a tick's end drew over the last one would flicker) */
    if (g_tail_drew) return false;
    if (!heap_known()) return false;
    if (!display_room_between()) { ++g_smooth_held; return false; }
    return true;
}

#ifdef AC3_TEST_SCRIPT
/* Test builds: the picture between must leave the game's RAM as it was, all
 * of it but the two buffers of tables and packets. What differs is state that a draw pass moves on twice a tick: the
 * missiles' seeker was, and never locked (December 2026). Each block of 64
 * bytes is reported once. */
#include <stdlib.h>
void rt_log(const char *fmt, ...);
static u8 *s_whole;
static u8 s_told[0x200000 / 64];
static void whole_note(void)
{
    if (!s_whole) s_whole = malloc(0x200000);
    if (s_whole) memcpy(s_whole, g_mem_ram, 0x200000);
}
static void whole_check(void)
{
    static u32 told;
    if (!s_whole) return;
    const u32 world = mem_r32(G_WORLD), table = mem_r32(world + 24) & 0x1FFFC0u;
    const u32 packets_end = (2 * mem_r32(world + 28) - mem_r32(world + 24) + 63) & 0x1FFFC0u;      /* (two of a size, one after the other) */
    const u32 stack = (g_ac3.sp + 63) & 0x1FFFC0u;      /* (below it: frames that are gone) */
    for (u32 a = 0; a < 0x200000; a += 64) {
        if ((a < stack && a >= stack - 0x4000) || (a >= table && a < packets_end) || s_told[a / 64] || !memcmp(s_whole + a, g_mem_ram + a, 64)) continue;
        s_told[a / 64] = 1;
        for (u32 k = 0; k < 64; k += 4) {
            const u32 at = 0x80000000u + a + k, was = *(const u32 *)(s_whole + a + k), is = *(const u32 *)(g_mem_ram + a + k);
            if (was != is && told++ < 200) rt_log("between check: %08X was %08X, is %08X\n", at, was, is);
        }
    }
}
#else
#define whole_note() ((void)0)
#define whole_check() ((void)0)
#endif

/* the same without mixing anything: another view of this tick (split.c) */
bool smooth_keep(void)
{
    if (!heap_known()) return false;
    whole_note();
    keep(0);
    return true;
}
void smooth_back(void) { keep(1); whole_check(); }

/* The tick's own camera, as its picture will have it: the ground of both
 * pictures is chosen with the first (far_terrain.c, ground_pair). */
TickView g_tick_view;
static void view_note(void)
{
    const u32 world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    g_tick_view.known = s_parts == 2 && !g_smooth_same;
    for (u32 k = 0; k < 3; ++k) { g_tick_view.pos[k] = mem_r32s(v + 4 + 4 * k); g_tick_view.ang[k] = mem_r16s(v + 20 + 2 * k); }
    for (u32 k = 0; k < 9; ++k) g_tick_view.rot[k] = mem_r16s(world + 76 + 2 * k);
}

/* from here to smooth_leave the game's RAM is half a tick back */
void smooth_enter(void)
{
    view_note();
    whole_note();
    keep(0);
    put_between(&s_pose[s_now ^ 1], &s_pose[s_now]);
    const u32 world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    if (s_parts > 2) {                  /* (a camera of the replay's follows the aircraft where it is now) */
        for (u32 k = 0; k < 6; ++k) (void)noted(v + 4 + 4 * k);
        (void)noted(v + 196);
        replay_player_look(v, (float)s_part / (float)s_parts);
    }
    view_matrices(v, world + 44, world + 76);
    ++g_smooth_pictures;
    g_smooth_now = 1;
    g_smooth_half = !g_smooth_same && 4 * s_part < 3 * s_parts;
}
void smooth_leave(void) { undo(); keep(1); whole_check(); g_smooth_now = g_smooth_half = 0; }
