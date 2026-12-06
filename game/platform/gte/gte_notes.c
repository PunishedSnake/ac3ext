/*
 * gte/gte_notes.c - part of the GTE (game/platform/gte.c): the native build's per-vertex
 * notes (sub-pixel fractions, terrain depth, the exact projection FIFO), the
 * fog and widescreen adjustments applied during projection.
 *
 * Compiled as part of gte.c (shares the GTE's registers and helpers); not
 * built on its own.
 */
/* ---- enhancements (native PS2 build) ----------------------------------------
 * Sub-pixel vertices: projection computes screen X/Y in 16.16 fixed point and
 * the game keeps only the integer part (SXY). Each projected vertex's 1/16
 * pixel fraction is remembered here under its packed SXY value; the GS
 * backend looks it up when it draws a polygon with that vertex, so geometry
 * moves smoothly instead of snapping to whole pixels.
 * Widescreen: while the game draws the 3D world, projected X is squeezed
 * around the screen centre by gte_x_squeeze (16.16; 3/4 for 16:9), so a 4:3
 * frame holds a wider field of view, shown anamorphic on a 16:9 TV. The game
 * sets and clears it around its 3D passes (game/logic: draw_passes); the
 * option itself is gte_widescreen_on (game_vars.c).
 * Both are off unless the platform turns them on, so the game logic sees
 * exactly the PS1's results by default. */
int gte_subpixel_on;
extern int32_t gte_x_squeeze;
/* Terrain fade: while the game draws its terrain tiles (gte_terrain_tag set by
 * world_pass) each projected vertex's depth (SZ) is kept with it too, so the
 * GS backend can fade tiles in near the edge of the draw distance. */
int gte_note_on;
extern int gte_terrain_tag;

/* 4-way buckets: one slot per hash (32K) dropped a vertex whenever a later
 * one of the same frame landed on it, about one in five with a few thousand
 * a frame: its polygon's corners came out partly whole-pixel, and the 2D
 * backdrops and distant aircraft showed seams between neighbours. A vertex
 * replaces the oldest entry of its bucket (or its own). */
#define SUBPX_BITS 14
#define SUBPX_WAYS 4
typedef struct { uint32_t key; uint16_t z; uint8_t fx, fy, gen, terrain; } SubpxNote;
static SubpxNote subpx[(1 << SUBPX_BITS) * SUBPX_WAYS];
static uint8_t subpx_gen;

void gte_subpixel_frame(void) { subpx_gen++; }

static inline SubpxNote *subpx_bucket(uint32_t key)
{
    return &subpx[((key * 2654435761u) >> (32 - SUBPX_BITS)) * SUBPX_WAYS];
}
/* the note for xy from this list or the two before, or NULL */
static inline const SubpxNote *subpx_find(uint32_t key)
{
    const SubpxNote *b = subpx_bucket(key);
    for (int i = 0; i < SUBPX_WAYS; i++)
        if (b[i].key == key && (uint8_t)(subpx_gen - b[i].gen) <= 2) return &b[i];
    return 0;
}

static inline void subpx_note(uint32_t key, int64_t sx, int64_t sy, uint32_t z)
{
    SubpxNote *b = subpx_bucket(key), *e = &b[0];
    int age = -1;
    for (int i = 0; i < SUBPX_WAYS; i++) {
        if (b[i].key == key) { e = &b[i]; break; }
        const int a = (uint8_t)(subpx_gen - b[i].gen);
        if (a > age) { age = a; e = &b[i]; }
    }
    e->key = key;
    e->fx = (uint8_t)((sx >> 12) & 15);
    e->fy = (uint8_t)((sy >> 12) & 15);
    e->gen = subpx_gen;
    e->z = (uint16_t)z;
    e->terrain = (uint8_t)gte_terrain_tag;
}

/* Exact projections of the last three vertices (the game's Exact FIFO, which
 * its effects code hands to fx_begin): kept while notes are on. */
struct gte_exact { float sx, sy, vz, vx, vy; _Bool ok; };
__attribute__((weak)) struct gte_exact g_gte_exact_fifo[3];
static inline void exact_push(int64_t sx, int64_t sy, int32_t z)
{
    g_gte_exact_fifo[0] = g_gte_exact_fifo[1];
    g_gte_exact_fifo[1] = g_gte_exact_fifo[2];
    struct gte_exact *e = &g_gte_exact_fifo[2];
    e->sx = (float)(int32_t)(sx >> 4) * (1.0f / 4096.0f);   /* 16.16 -> float (|sx| < 2^31 after >> 4) */
    e->sy = (float)(int32_t)(sy >> 4) * (1.0f / 4096.0f);
    e->vz = (float)z;
    e->ok = z > 0;
}

/* Notes a vertex projected outside the GTE (far terrain, game/logic):
 * fractions in 1/16 pixel. */
void gte_note_vertex(uint32_t key, int fx, int fy)
{
    if (!gte_note_on) return;
    subpx_note(key, (int64_t)fx << 12, (int64_t)fy << 12, 0);
}

/* The GS backend's depth lookup: SZ of a terrain vertex projected this frame
 * or the last, -1 for anything else. */
int terrain_depth_lookup(uint32_t xy)
{
    const SubpxNote *e = subpx_find(xy);
    if (!e || !e->terrain) return -1;
    return e->z;
}

/* The GS backend's lookup: 1 and the fractions (1/16 px) if xy was projected
 * for the list being drawn (or the two before: gpu.c starts a generation
 * after each list it draws). */
int subpixel_lookup(uint32_t xy, int *fx, int *fy)
{
    const SubpxNote *e = gte_subpixel_on ? subpx_find(xy) : 0;
    if (!e) return 0;
    *fx = e->fx;
    *fy = e->fy;
    return 1;
}

/* View distance: while the 3D world is drawn the depth cue (fog) is computed
 * as if everything were 2^gte_fog_shift times nearer, so the haze moves out
 * with the drawn distance. 0 (PS1 fog) otherwise. */
extern int32_t gte_fog_shift;
static inline int32_t fog_q(uint32_t q) { return (int32_t)(q << gte_fog_shift); }   /* q < 2^17 */

static inline int64_t widescreen_x(int64_t sx, int32_t ofx)
{
    if (gte_x_squeeze == 0x10000) return sx;
    const int64_t d = sx - ofx;
    if (d == (int32_t)d) return (mul32((int32_t)d, gte_x_squeeze) >> 16) + ofx;   /* (no 64-bit multiply) */
    return ((d * gte_x_squeeze) >> 16) + ofx;
}
