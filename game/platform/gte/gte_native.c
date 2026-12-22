/*
 * gte/gte_native.c - part of the GTE (game/platform/gte.c): the native build's fast paths:
 * VU0 projection of vertex groups and streams, the packet side channel and
 * the one-call polygon notes for the GS backend.
 *
 * Compiled as part of gte.c (shares the GTE's registers and helpers); not
 * built on its own.
 */
/* ---- fast vertex groups (native build, enhancements on) -------------------
 * gte_rtpt_group_fast: the same results as gte_rtpt_group computed on VU0 in
 * floating point, plus each vertex's sub-pixel fraction (frac: fx | fy << 4 |
 * 0x100). Screen positions agree with the GTE to within a pixel; the game
 * only draws them, so this is used for terrain when the platform turns it on
 * (gte_fast_on) and never in the reference build. */
int gte_fast_on;
int g_mmi_vertices = 1;
void gte_rtpt_group(const uint32_t g[5], uint32_t out[7]);

/* Packet side channel: the sub-pixel fractions of a polygon's vertices,
 * noted by the game code that writes the packet, under the address of its
 * first command word. The GS backend asks for them by the address the GPU
 * list walk is at, so no value lookup (and no collision) is involved. */
#define PKT_BITS 14
static struct { uint32_t addr; uint8_t gen, n; uint8_t f[4]; } s_pkt_frac[1 << PKT_BITS];

/* Staged packets' notes (ac3/gs_rec.h): one slot per 16 bytes of the stage
 * (a polygon command is at least that long, so no two share one). A slot
 * holds the number of its note in this stage's list, and the note its slot:
 * no collisions, nothing from an older stage. The table above keys by the
 * address modulo 64 KB, and the stage's packets 64 KB apart took each
 * other's notes.
 *
 * A note also says where the corners' depth comes from (NOTE_DEPTH_*).
 * Found by screen position alone, a corner got the depth of whatever was
 * projected last to the same whole pixel: in Ghosts of the Past one to four
 * corners a picture of the water's glints took the player's own aircraft's
 * or a wall's depth, and the glint sank behind a bank or came out in front
 * of it for that one picture. */
#include "ac3/gs_rec.h"
#define STAGE_NOTES 3072
typedef struct { uint16_t slot; uint8_t n, kind; uint8_t f[4]; uint16_t z[4]; } StageNote;
static uint16_t s_stage_at[GR_STAGE_SIZE / 16];
static StageNote s_stage_note[STAGE_NOTES];
static uint32_t s_stage_notes;
uint32_t g_stage_notes_full;    /* polygons not noted: no room (by position, as before) */
void gte_stage_begin(void) { s_stage_notes = 0; }
void gte_packet_note(uint32_t cmd_addr, const uint16_t *frac, int n);
static inline int stage_slot(uint32_t a) { return (a >> 24) == (GR_STAGE_BASE >> 24) && (a & 0xFFFFFF) < GR_STAGE_SIZE ? (int)((a & 0xFFFFFF) >> 4) : -1; }
static inline StageNote *stage_find(int k)
{
    const uint32_t i = s_stage_at[k];
    return i < s_stage_notes && s_stage_note[i].slot == k ? &s_stage_note[i] : 0;
}
/* a staged polygon's notes: its fractions (NULL or incomplete: found by
 * position) and its depths (kind, ac3/gs_rec.h) */
static void stage_note(int k, const uint16_t *frac, const uint16_t *z, int n, int kind)
{
    int have = frac != 0;
    for (int i = 0; have && i < n; i++) if (!(frac[i] & 0x100)) have = 0;
    StageNote *e = stage_find(k);
    if (!have && kind == NOTE_DEPTH_BY_POSITION) { if (e) e->n = 0; return; }
    if (!e) {
        if (s_stage_notes >= STAGE_NOTES) { ++g_stage_notes_full; return; }
        s_stage_at[k] = (uint16_t)s_stage_notes;
        e = &s_stage_note[s_stage_notes++];
        e->slot = (uint16_t)k;
    }
    e->n = (uint8_t)n;
    e->kind = (uint8_t)(kind | (have ? NOTE_FRACTIONS : 0) | (gte_terrain_tag ? NOTE_TERRAIN : 0));
    for (int i = 0; i < n; i++) {
        e->f[i] = have ? (uint8_t)frac[i] : 0;
        e->z[i] = kind == NOTE_DEPTH_OWN ? z[i] : 0;
    }
}
/* The same for a packet in guest RAM (the flight's, while native links are
 * off), by its address: a slot per 16 bytes of a 32 KB window. A note is
 * taken when its packet is drawn, so an address used again two pictures
 * later never finds the old one. */
#define GUEST_NOTES 2048
static struct { uint32_t addr; uint8_t gen, n, kind, pad; uint16_t z[4]; } s_guest_note[GUEST_NOTES];
int gte_own_depth = 1;          /* 0: by position, as before (native_batch +128) */
uint32_t g_guest_own_polys, g_guest_entry_polys, g_guest_notes_lost;   /* (cumulative; the last: another packet's note took the slot first) */
/* The polygon's own depths (SZ, terrain's scale), or none to be had
 * (NOTE_DEPTH_ENTRY: corners placed around a projected point) */
void gte_packet_note_depth(uint32_t cmd_addr, const uint16_t *frac, const uint16_t *z, int n, int kind)
{
    const int k = stage_slot(cmd_addr);
    if (k >= 0) { stage_note(k, frac, z, n, kind); return; }
    if (frac) gte_packet_note(cmd_addr, frac, n);
    else {
        const uint32_t p = (cmd_addr & 0x00FFFFFFu) >> 2 & ((1u << PKT_BITS) - 1);
        if (s_pkt_frac[p].addr == (cmd_addr & 0x00FFFFFFu)) s_pkt_frac[p].addr = 0;
    }
    if (!gte_own_depth || (kind != NOTE_DEPTH_OWN && kind != NOTE_DEPTH_ENTRY)) return;
    const uint32_t a = cmd_addr & 0x00FFFFFFu, h = (a >> 4) & (GUEST_NOTES - 1);
    if (s_guest_note[h].n && s_guest_note[h].addr != a && s_guest_note[h].gen == subpx_gen) ++g_guest_notes_lost;
    s_guest_note[h].addr = a; s_guest_note[h].gen = subpx_gen; s_guest_note[h].n = (uint8_t)n;
    s_guest_note[h].kind = (uint8_t)(kind | (gte_terrain_tag ? NOTE_TERRAIN : 0));
    for (int i = 0; i < n; i++) s_guest_note[h].z[i] = kind == NOTE_DEPTH_OWN ? z[i] : 0;
}
/* a staged polygon's notes, taken (its address is used again next stage):
 * NOTE_* bits, 0 none */
int gte_packet_take(uint32_t cmd_addr, int n, uint8_t f[4], uint16_t z[4])
{
    const int k = stage_slot(cmd_addr);
    StageNote *e = k >= 0 ? stage_find(k) : 0;
    if (!e || e->n < n) return 0;
    for (int i = 0; i < n; i++) { f[i] = e->f[i]; z[i] = e->z[i]; }
    e->n = 0;
    return e->kind;
}
void gte_packet_note(uint32_t cmd_addr, const uint16_t *frac, int n)
{
    {   const int k = stage_slot(cmd_addr);
        if (k >= 0) { stage_note(k, frac, 0, n, NOTE_DEPTH_BY_POSITION); return; }
    }
    cmd_addr &= 0x00FFFFFFu;
    const uint32_t h = (cmd_addr >> 2) & ((1u << PKT_BITS) - 1);
    for (int i = 0; i < n; i++) if (!(frac[i] & 0x100)) { s_pkt_frac[h].addr = 0; return; }
    s_pkt_frac[h].addr = cmd_addr;
    s_pkt_frac[h].gen = subpx_gen;
    s_pkt_frac[h].n = (uint8_t)n;
    for (int i = 0; i < n; i++) s_pkt_frac[h].f[i] = (uint8_t)frac[i];
}

#ifdef _EE
static float s_fast[8][4] __attribute__((aligned(16)));
static uint32_t s_fast_key[12];
static int s_fast_ready;

static void fast_setup(CPUState *cpu)
{
    /* Offset, projection distance and aspect can change together on a
     * view switch. Folding them with XOR can reuse the previous view. */
    const uint32_t key[12] = { C(0), C(1), C(2), C(3), C(4), C(5), C(6), C(7),
                               C(24), C(25), C(26), (uint32_t)gte_x_squeeze };
    if (s_fast_ready && !memcmp(key, s_fast_key, sizeof key)) return;
    s_fast_ready = 1;
    memcpy(s_fast_key, key, sizeof key);
    const float k = 1.0f / 4096.0f;
    const int32_t r[9] = { lo16(C(0)), hi16(C(0)), lo16(C(1)), hi16(C(1)), lo16(C(2)), hi16(C(2)), lo16(C(3)), hi16(C(3)), lo16(C(4)) };
    for (int col = 0; col < 3; col++) {          /* columns of R: vf20..vf22 */
        s_fast[col][0] = r[col] * k; s_fast[col][1] = r[3 + col] * k; s_fast[col][2] = r[6 + col] * k; s_fast[col][3] = 0;
    }
    s_fast[3][0] = (float)(int32_t)C(5); s_fast[3][1] = (float)(int32_t)C(6); s_fast[3][2] = (float)(int32_t)C(7); s_fast[3][3] = 0;
    s_fast[4][0] = (float)(uint16_t)C(26); s_fast[4][1] = s_fast[4][2] = s_fast[4][3] = 0;            /* h */
    s_fast[5][0] = (float)gte_x_squeeze / 65536.0f; s_fast[5][1] = 1.0f; s_fast[5][2] = s_fast[5][3] = 1.0f;
    s_fast[6][0] = (float)(int32_t)C(24) / 65536.0f + 2048.0f; s_fast[6][1] = (float)(int32_t)C(25) / 65536.0f + 2048.0f;
    s_fast[6][2] = s_fast[6][3] = 0;
    s_fast[7][0] = 32767.0f; s_fast[7][1] = 32767.0f; s_fast[7][2] = 1e9f; s_fast[7][3] = 131071.0f / 65536.0f;   /* limits */
}

static void fast_group(CPUState *cpu, const uint32_t g[5], uint16_t frac[3], int load);

void gte_rtpt_group_fast(const uint32_t g[5], uint32_t out[7], uint16_t frac[3])
{
    CPUState *cpu = &g_gte_regs;
    fast_setup(cpu);
    fast_group(cpu, g, frac, 1);
    for (int c = 0; c < 3; ++c) {
        out[c] = D(12+c);
        out[3+c] = D(17+c);
    }
    out[6] = D(8);
}

/* A whole vertex stream (count vertices in 5-word groups of three) projected
 * into the game's projected-vertex records (16 bytes: SXY, SZ, IR0), with the
 * fractions: one set-up for all of it. */
void gte_project_stream_fast(const uint32_t *src, int32_t count, uint32_t *dst, uint16_t *frac, int max_slots)
{
    CPUState *cpu = &g_gte_regs;
    fast_setup(cpu);
    int load = 1, slot = 0;
    do {
        if (slot + 3 > max_slots) break;
        fast_group(cpu, src, &frac[slot], load);
        load = 0;
        for (int c = 0; c < 3; c++) { dst[4 * c] = D(12+c); dst[4 * c + 1] = D(17+c); dst[4 * c + 2] = D(8); }
        src += 5; dst += 12; slot += 3; count -= 3;
    } while (count > 0);
}

static void fast_group(CPUState *cpu, const uint32_t g[5], uint16_t frac[3], int load)
{
    static int32_t vin[3][4] __attribute__((aligned(16)));
    static float view[3][4] __attribute__((aligned(16)));
    static int32_t fix[3][4] __attribute__((aligned(16)));
    static float qs[4] __attribute__((aligned(16)));
    if (!g_mmi_vertices) {
    vin[0][0] = (int16_t)g[0]; vin[0][1] = (int16_t)(g[0] >> 16); vin[0][2] = (int16_t)g[3];
    vin[1][0] = (int16_t)g[1]; vin[1][1] = (int16_t)(g[1] >> 16); vin[1][2] = (int16_t)(g[3] >> 16);
    vin[2][0] = (int16_t)g[2]; vin[2][1] = (int16_t)(g[2] >> 16); vin[2][2] = (int16_t)g[4];
    }
    if (load) __asm__ volatile(
        "lqc2 $vf20, 0x00(%0)\n"
        "lqc2 $vf21, 0x10(%0)\n"
        "lqc2 $vf22, 0x20(%0)\n"
        "lqc2 $vf23, 0x30(%0)\n"
        "lqc2 $vf24, 0x40(%0)\n"
        "lqc2 $vf25, 0x50(%0)\n"
        "lqc2 $vf26, 0x60(%0)\n"
        "lqc2 $vf27, 0x70(%0)\n"
        "vsub.xyzw $vf28, $vf0, $vf27\n"          /* -limits */
        : : "r"(s_fast) : "memory");
    for (int i = 0; i < 3; i++) {
        if (g_mmi_vertices) {
            /* Expand packed signed XYZ directly into the VU0 input.
             * PEXTLH interleaves each low halfword with its sign mask. */
            const uint32_t z = i == 2 ? g[4] : g[3] >> (16*i);
            const uint64_t xyz = g[i] | (uint64_t)(uint16_t)z << 32;
            __asm__ volatile(
                "pcgth $8, $0, %0\n"
                "pextlh $9, $8, %0\n"
                "qmtc2 $9, $vf11\n"
                : : "r"(xyz) : "$8","$9","memory");
        } else __asm__ volatile("lqc2 $vf11, 0(%0)" : : "r"(vin[i]) : "memory");
        __asm__ volatile(
            "vitof0.xyz  $vf11, $vf11\n"
            "vmulax.xyz  $ACC, $vf20, $vf11\n"
            "vmadday.xyz $ACC, $vf21, $vf11\n"
            "vmaddaz.xyz $ACC, $vf22, $vf11\n"
            "vmaddw.xyz  $vf12, $vf23, $vf0\n"     /* view = R v + T */
            "vdiv        $Q, $vf24x, $vf12z\n"     /* overlap division with the independent XY clamps */
            "vmini.xy    $vf13, $vf12, $vf27\n"    /* IR1, IR2 saturate */
            "vmax.xy     $vf13, $vf13, $vf28\n"
            "vwaitq\n"
            "vaddq.x     $vf14, $vf0, $Q\n"
            "vminiw.x    $vf14, $vf14, $vf27\n"   /* GTE divide limit (0x1FFFF/65536) */
            "vmulx.xy    $vf15, $vf13, $vf14\n"
            "vmul.xy     $vf15, $vf15, $vf25\n"    /* widescreen squeeze */
            "vadd.xy     $vf15, $vf15, $vf26\n"    /* + offset + 2048 */
            "vftoi4.xy   $vf15, $vf15\n"
            "sqc2        $vf12, 0(%0)\n"
            "sqc2        $vf15, 0(%1)\n"
            : : "r"(view[i]), "r"(fix[i]) : "memory");
    }
    /* RTPT exposes only the last quotient for depth cueing. */
    __asm__ volatile("sqc2 $vf14, 0(%0)" : : "r"(qs) : "memory");
    /* The register file is also the shared projection result. Preserve
     * the previous SZ3 before writing this group's depth FIFO. */
    D(16) = D(19);
    for (int i = 0; i < 3; i++) {
        const float z = view[i][2];
        int32_t sz = z <= 0.0f ? 0 : z >= 65535.0f ? 0xFFFF : (int32_t)z;
        int32_t x16 = fix[i][0], y16 = fix[i][1];
        if (z < 1.0f) {   /* SZ 0 (on or behind the eye): the GTE's divide overflows to 0x1FFFF, so
                           * the vertex lands at offset + IR * 1.99998, at the screen's edge (the old
                           * offset-only answer pulled the third-person view's plane into a spike) */
            const float q = 131071.0f / 65536.0f;
            float ix = view[i][0], iy = view[i][1];
            if (ix > 32767.0f) ix = 32767.0f; else if (ix < -32768.0f) ix = -32768.0f;
            if (iy > 32767.0f) iy = 32767.0f; else if (iy < -32768.0f) iy = -32768.0f;
            x16 = (int32_t)((ix * q * s_fast[5][0] + s_fast[6][0]) * 16.0f);
            y16 = (int32_t)((iy * q + s_fast[6][1]) * 16.0f);
            if (i == 2) qs[0] = q;
        }
        int32_t x = (x16 >> 4) - 2048, y = (y16 >> 4) - 2048;
        if (x < -0x400) x = -0x400; else if (x > 0x3FF) x = 0x3FF;
        if (y < -0x400) y = -0x400; else if (y > 0x3FF) y = 0x3FF;
        D(12+i) = ((uint32_t)y & 0xFFFF) << 16 | ((uint32_t)x & 0xFFFF);
        D(17+i) = (uint32_t)sz;
        frac[i] = (uint16_t)(0x100 | (x16 & 15) | (y16 & 15) << 4);
        if (gte_note_on) subpx_note(D(12+i), (int64_t)x16 * 4096, (int64_t)y16 * 4096, (uint32_t)sz);
    }
    /* depth cue from the last vertex, as RTPT */
    uint32_t q = (uint32_t)(qs[0] * 65536.0f);
    if (q > 0x1FFFF) q = 0x1FFFF;
    int64_t m0 = mul32((int16_t)C(27), fog_q(q)) + (int32_t)C(28);
    int64_t ir0 = m0 >> 12;
    if (ir0 < 0) ir0 = 0; else if (ir0 > 0x1000) ir0 = 0x1000;
    D(8) = (uint32_t)ir0; D(24) = (uint32_t)(int32_t)m0;
}
#else
void gte_rtpt_group_fast(const uint32_t g[5], uint32_t out[7], uint16_t frac[3])
{
    gte_rtpt_group(g, out);
    frac[0] = frac[1] = frac[2] = 0;
}
void gte_project_stream_fast(const uint32_t *src, int32_t count, uint32_t *dst, uint16_t *frac, int max_slots)
{
    int slot = 0;
    do {
        uint32_t out[7];
        if (slot + 3 > max_slots) break;
        gte_rtpt_group(src, out);
        frac[slot] = frac[slot + 1] = frac[slot + 2] = 0;
        for (int c = 0; c < 3; c++) { dst[4 * c] = out[c]; dst[4 * c + 1] = out[3 + c]; dst[4 * c + 2] = out[6]; }
        src += 5; dst += 12; slot += 3; count -= 3;
    } while (count > 0);
}
#endif

/* The sub-pixel fraction of a value projected for the list being built:
 * 0x100 | fx | fy << 4, or 0 if unknown. For game code that places corners
 * at whole-pixel offsets from a projected point. */
uint32_t gte_value_frac(uint32_t xy)
{
    const SubpxNote *e = gte_note_on ? subpx_find(xy) : 0;
    if (!e) return 0;
    return 0x100u | e->fx | (uint32_t)e->fy << 4;
}

/* Everything the GS backend wants about a polygon's vertices, in one call:
 * sub-pixel fractions (from the packet side channel, else by value) and the
 * largest terrain depth (-1 unless every vertex is a terrain vertex).
 * Returns how many vertices have fractions, with a mask of which (bits 4-7),
 * 0x100 when they came from the packet side channel, 0x200 when one is a
 * terrain vertex and 0x400 when its producer noted its depth. */
/* the same for a draw record (ac3/gs_rec.h), which carries what its producer
 * knew: fractions (1/16 px, fx | fy << 4), depths, or that it has no depth of
 * its own (its entry's is used). Only what it does not say is found by
 * position. */
int gte_poly_notes_given(int notes, const uint8_t *frac, const uint16_t *own, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z)
{
    int found = 0, zm = 0, all_terrain = 1, any_terrain = 0, mask = 0;
    const int by_packet = gte_subpixel_on && (notes & NOTE_FRACTIONS);
    const int depth = notes & NOTE_DEPTH;
    if (by_packet)
        for (int i = 0; i < n; i++) { fx[i] = frac[i] & 15; fy[i] = frac[i] >> 4; }
    if (by_packet && depth) {
        for (int i = 0; i < n; i++) {
            z[i] = depth == NOTE_DEPTH_OWN ? own[i] : -1;
            if (z[i] > zm) zm = z[i];
        }
        const int land = depth == NOTE_DEPTH_OWN && (notes & NOTE_TERRAIN);
        *zmax = land ? zm : -1;
        return n | 0xF0 | 0x100 | (land ? 0x200 : 0);
    }
    for (int i = 0; i < n; i++) {
        const SubpxNote *e = subpx_find(xy[i]);
        const int hit = e != 0;
        if (!by_packet && hit && gte_subpixel_on) { fx[i] = e->fx; fy[i] = e->fy; found++; mask |= 1 << i; }
        z[i] = hit ? e->z : -1;
        if (hit && e->terrain) { any_terrain = 1; if (e->z > zm) zm = e->z; }
        else all_terrain = 0;
    }
    if (depth) {
        all_terrain = depth == NOTE_DEPTH_OWN && (notes & NOTE_TERRAIN);
        any_terrain = all_terrain; zm = 0;
        for (int i = 0; i < n; i++) { z[i] = depth == NOTE_DEPTH_OWN ? own[i] : -1; if (z[i] > zm) zm = z[i]; }
    }
    *zmax = all_terrain ? zm : -1;
    return (by_packet ? n | 0xF0 | 0x100 : found | mask << 4) | any_terrain << 9;
}
int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z)
{
    int found = 0, zm = 0, all_terrain = 1, any_terrain = 0, mask = 0;
    int by_packet = 0;
    if (cmd_addr) {
        const uint32_t a = cmd_addr & 0x00FFFFFFu, h = (a >> 2) & ((1u << PKT_BITS) - 1);
        by_packet = gte_subpixel_on && s_pkt_frac[h].addr == a && (uint8_t)(subpx_gen - s_pkt_frac[h].gen) <= 2 &&
                    s_pkt_frac[h].n >= n;
        if (by_packet)
            for (int i = 0; i < n; i++) { fx[i] = s_pkt_frac[h].f[i] & 15; fy[i] = s_pkt_frac[h].f[i] >> 4; }
        const uint32_t d = (a >> 4) & (GUEST_NOTES - 1);
        if (s_guest_note[d].addr == a && s_guest_note[d].n >= n && (uint8_t)(subpx_gen - s_guest_note[d].gen) <= 2) {
            s_guest_note[d].n = 0;
            if ((s_guest_note[d].kind & NOTE_DEPTH) == NOTE_DEPTH_OWN) ++g_guest_own_polys; else ++g_guest_entry_polys;
            return gte_poly_notes_given(s_guest_note[d].kind | (by_packet ? NOTE_FRACTIONS : 0), s_pkt_frac[h].f, s_guest_note[d].z,
                                        xy, n, fx, fy, zmax, z) | 0x400;
        }
    }
    for (int i = 0; i < n; i++) {
        const SubpxNote *e = subpx_find(xy[i]);
        const int hit = e != 0;
        if (!by_packet && hit && gte_subpixel_on) { fx[i] = e->fx; fy[i] = e->fy; found++; mask |= 1 << i; }
        z[i] = hit ? e->z : -1;                /* (SZ of any projected vertex: for the Z buffer) */
        if (hit && e->terrain) { any_terrain = 1; if (e->z > zm) zm = e->z; }
        else all_terrain = 0;
    }
    *zmax = all_terrain ? zm : -1;
    /* count, which vertices (bits 4..7), 0x100: all from the packet side
     * channel, 0x200: a terrain vertex among them */
    return (by_packet ? n | 0xF0 | 0x100 : found | mask << 4) | any_terrain << 9;
}
