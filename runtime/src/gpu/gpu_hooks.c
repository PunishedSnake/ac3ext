/*
 * gpu_hooks.c - part of the GPU front end (runtime/src/gpu.c): the native
 * build's hooks into the ordering-table walk.
 *
 *   - widescreen HUD: entries from the HUD's on are squeezed into the middle
 *   - far terrain list (legacy command stream) and fade settings
 *   - native polygons: per-entry pools drawn in batches
 *   - the walk's per-entry check (hud_node), cheap outside the hooked range
 *
 * Compiled as part of gpu.c (shares its private state); not built on its own.
 */
#include "ac3/bit_scan.h"
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

/* ---- widescreen HUD ----
 * The game (draw_passes) names the ordering-table entry where its HUD starts
 * and the screen rectangle; everything the GPU draws from that entry to the
 * end of the list is squeezed horizontally into the middle of the screen by
 * the GS backend, so the HUD keeps its 4:3 shape on a 16:9 picture. The hint
 * lapses after a few fields with DMA walks without it (menus reuse the same memory). */
static uint32_t s_hud_ot[2];
#ifndef AC3_HUD_SKIP
static int s_in_hud;
#endif
static int s_hud_x, s_hud_y, s_hud_w, s_hud_h, s_hud_squeeze, s_hud_lists;

void display_retire_geometry(void)
{
#ifdef AC3_GS
    void gsb_retire_geometry(void);
    gsb_retire_geometry();
#endif
}

/* far_terrain.c wrote into its vertex and quad pools, which the GS stream's
 * DMA reads in place (REF tags): the data cache goes back to memory first */
void display_far_written(void)
{
#ifdef AC3_GS
    void gsb_ref_written(void);
    gsb_ref_written();
#endif
}

void display_far_range(const void *p, uint32_t bytes)
{
#ifdef AC3_GS
    void gsb_ref_range(const void *, uint32_t);
    gsb_ref_range(p, bytes);
#else
    (void)p; (void)bytes;
#endif
}

/* the projection's H, per frame (GROUND DETAIL's mip levels: gs_detail.c) */
void display_view_h(int32_t h)
{
#ifdef AC3_GS
    void gsb_set_view_h(int h);
    gsb_set_view_h(h);
#else
    (void)h;
#endif
}

/* the sun's screen point (centred PS1 pixels), per frame: kept by the
 * world's ordering table, as the HUD hint, so the frame drawn gets its own
 * (LIGHT SHAFTS, gs_post.c) */
static struct { uint32_t key; int32_t x, y; int on; } s_sun[2];
void display_sun(uint32_t key, int32_t x, int32_t y, int on)
{
    int k = s_sun[0].key == key ? 0 : s_sun[1].key == key ? 1 : -1;
    if (k < 0) { s_sun[1] = s_sun[0]; k = 0; s_sun[0].key = key; }
    s_sun[k].x = x; s_sun[k].y = y; s_sun[k].on = on;
}

void display_hud_hint(uint32_t ot_entry, int32_t x, int32_t y, int32_t w, int32_t h, int32_t squeeze)
{
    if (s_hud_ot[0] != ot_entry && s_hud_ot[1] != ot_entry) { s_hud_ot[1] = s_hud_ot[0]; s_hud_ot[0] = ot_entry; }
    s_hud_x = x; s_hud_y = y; s_hud_w = w; s_hud_h = h; s_hud_squeeze = squeeze;
    s_hud_lists = 3;
}

/* Squeeze (16.16) for a primitive drawn now, 0 if none; centre in pixels;
 * *part: the draw area is only part of the screen's width (a panel's clip). */
int gpu_hud_squeeze(const RasterState *rs, int *centre, int *part)
{
    if (!s_in_hud || rs->clip_x0 < s_hud_x || rs->clip_x1 >= s_hud_x + s_hud_w ||
        rs->clip_y0 < s_hud_y || rs->clip_y1 >= s_hud_y + s_hud_h)
        return 0;
    if (s_hud_squeeze == 0x10000) return 0;           /* (no widescreen: the hint only marks the HUD) */
    *centre = s_hud_x + s_hud_w / 2;
    *part = rs->clip_x0 > s_hud_x || rs->clip_x1 < s_hud_x + s_hud_w - 1;
    return s_hud_squeeze;
}

/* ---- far terrain (view distance) ----
 * game/logic far_terrain.c builds PS1 polygon commands for the terrain past
 * the game's cut, outside guest RAM, sorted far to near, and names the
 * ordering-table entry before which they are drawn (the world's farthest:
 * after the sky, before the game's terrain). Up to two a frame buffer
 * (FAR DETAIL hangs its tiles at the farthest fog band's entry, apart from
 * the mesh); each lapses like the HUD hint. */
#define FAR_SLOTS 4
static struct { uint32_t node; const uint32_t *words; uint32_t count; int lists;
                const FarVuFrame *vf; const FarVuTile *vt; uint32_t vn;
                const FarMeshVert *mv; const uint16_t *ms; uint32_t mvn, msn; const FarMeshFrame *mf;
                const FarLandStrip *ls; uint32_t lsn; } s_far[FAR_SLOTS];
static int s_hooks;            /* any of the hooks below may be active */

void display_far_list(uint32_t ot_entry, const uint32_t *words, uint32_t count)
{
    /* The same output buffer is reused when the camera or fog range
     * moves the tile hook. Retire its old submission before reusing it. */
    for (int i = 0; i < FAR_SLOTS; ++i)
        if (words && s_far[i].words == words && s_far[i].vn && s_far[i].node != ot_entry)
            s_far[i].vn = 0;
    int k = -1;
    for (int i = 0; i < FAR_SLOTS && k < 0; i++) if (s_far[i].node == ot_entry) k = i;
    if (k < 0) { k = 0; for (int i = 1; i < FAR_SLOTS; i++) if (s_far[i].lists < s_far[k].lists) k = i; }
    s_far[k].node = ot_entry; s_far[k].words = words; s_far[k].count = count; s_far[k].lists = 3;
    s_far[k].vn = 0; s_far[k].mvn = s_far[k].msn = 0; s_far[k].mf = NULL; s_far[k].lsn = 0;
    s_hooks = 1;
}

/* The far mesh (after display_far_list for the same entry): drawn first
 * there, behind the far tiles; kept by the caller until the list is drawn. */
void display_far_mesh(uint32_t ot_entry, const FarMeshVert *v, uint32_t nv, const uint16_t *strips, uint32_t nstrips)
{
    for (int k = 0; k < FAR_SLOTS; k++)
        if (s_far[k].node == ot_entry && s_far[k].lists) { s_far[k].mv = v; s_far[k].mvn = nv; s_far[k].ms = strips; s_far[k].msn = nstrips; }
}

/* ...or the land from the baked grids (FarLandStrip, VU1: vu1_land.vsm) */
void display_far_land(uint32_t ot_entry, const FarLandStrip *s, uint32_t n)
{
    for (int k = 0; k < FAR_SLOTS; k++)
        if (s_far[k].node == ot_entry && s_far[k].lists) { s_far[k].ls = s; s_far[k].lsn = n; }
}

/* ...its vertices unprojected (FarMeshVertV), for VU1, with these numbers */
void display_far_mesh_frame(uint32_t ot_entry, const FarMeshFrame *f)
{
    for (int k = 0; k < FAR_SLOTS; k++)
        if (s_far[k].node == ot_entry && s_far[k].lists) s_far[k].mf = f;
}
int display_far_mesh_vu_ok(void)
{
#ifdef AC3_GS
    int gsb_far_mesh_vu_ok(void);
    return gsb_far_mesh_vu_ok();
#else
    return 0;
#endif
}

/* The game's own tiles that VU1 takes whole (far_terrain.c, near_vu_*).
 * The game swaps the terrain's palettes per depth band as the walk goes, so
 * a tile is drawn when the walk reaches its entry (its centre's depth / 8,
 * as the game files polygons, per palette band: far_terrain.c): the tiles waiting at that entry and beyond
 * go to VU1 in one call, before anything else there (s_near). */
#define NEAR_MAX 1024
typedef struct {
    uint32_t base;                      /* the world table (its entry 0) */
    const FarVuFrame *frame;
    FarVuTile tiles[NEAR_MAX];          /* far to near */
    uint16_t slot[NEAR_MAX];
    uint32_t n, next;
    int lists;
} NearList;
static void register_ground(uint32_t base);
static NearList s_nears[2];             /* one per ordering-table buffer */
/* a slot's top bit: a tile without GROUND DETAIL (the terrain's second view) */
#define NEAR_SLOT 0x7FFFu
#define NEAR_PLAIN 0x8000u
static inline uint32_t near_slot(uint32_t s) { return (s & NEAR_SLOT) > 4093u ? 4093u : s & NEAR_SLOT; }

void display_near_vu(uint32_t ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, const uint16_t *slots, uint32_t n)
{
    const uint32_t base = (ot_entry - 4 * 4093) & 0xFFFFFF;
    const int k = s_nears[0].base == base ? 0 : s_nears[1].base == base ? 1 : (s_nears[0].lists <= s_nears[1].lists ? 0 : 1);
    NearList *nl = &s_nears[k];
    nl->base = base;
    nl->frame = frame; nl->n = 0; nl->next = 0; nl->lists = n ? 3 : 0;
    if (n > NEAR_MAX) n = NEAR_MAX;
    if (!n) return;
    register_ground(base);
    /* Already ordered lists (including a single palette) need no scatter. */
    uint32_t prefix = 1;
    /* In an entry: the first view's tiles by table (far_vu.h), then the
     * second's. The higher key first. */
    #define NEAR_ORDER(i) (((slots[i] & NEAR_PLAIN) ? FAR_VU_ORDERS : 0u) + far_vu_order(&tiles[i]))
    #define NEAR_KEY(i) (near_slot(slots[i]) << 10 | (1023u - NEAR_ORDER(i)))
    _Static_assert(2 * FAR_VU_ORDERS <= 1024, "a tile's order in its key");
    while (prefix < n && NEAR_KEY(prefix) <= NEAR_KEY(prefix - 1)) ++prefix;
    if (prefix == n) {
        memcpy(nl->tiles, tiles, n * sizeof *tiles);
        for (uint32_t i = 0; i < n; ++i) nl->slot[i] = (uint16_t)(near_slot(slots[i]) | (slots[i] & NEAR_PLAIN));
        nl->n = n;
        s_hooks = 1;
        return;
    }
    /* Stable descending radix sort. The previous high-nine-bit sort
     * could strand an earlier palette behind a lower slot in the same bin. */
    static uint16_t first[NEAR_MAX], order[NEAR_MAX];
    uint16_t place[2 * FAR_VU_ORDERS] = {0}, count[64] = {0}, high[64] = {0};
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t sl = near_slot(slots[i]);
        place[NEAR_ORDER(i)]++;
        count[63 - (sl & 63)]++;
        high[63 - (sl >> 6)]++;
    }
    for (uint32_t b = 0, at = 0; b < 2 * FAR_VU_ORDERS; b++) { const uint32_t c = place[b]; place[b] = (uint16_t)at; at += c; }
    for (uint32_t i = 0; i < n; i++) first[place[NEAR_ORDER(i)]++] = (uint16_t)i;
    for (int b = 1; b < 64; b++) count[b] += count[b - 1];
    for (uint32_t j = n; j-- > 0;) {
        const uint32_t i = first[j], sl = near_slot(slots[i]);
        order[--count[63 - (sl & 63)]] = (uint16_t)i;
    }
    #undef NEAR_KEY
    #undef NEAR_ORDER
    for (int b = 1; b < 64; b++) high[b] += high[b - 1];
    for (uint32_t j = n; j-- > 0;) {
        const uint32_t i = order[j], sl = near_slot(slots[i]);
        const uint32_t at = --high[63 - (sl >> 6)];
        nl->tiles[at] = tiles[i]; nl->slot[at] = (uint16_t)(sl | (slots[i] & NEAR_PLAIN));
    }
    nl->n = n;
    if (n) s_hooks = 1;
}

/* ---- the whole near ground at once ----
 * Its tiles waited for their band's palettes: a call to VU1 a band and table,
 * each between other drawing, all of the drawing state set up again and the
 * EE's code cache started over. The palettes of every band are known before
 * the first is drawn (gs_fogpal.c), so the opaque tiles all go when the first
 * is due, far to near, under everything else of the world: the depth buffer
 * settles the rest. The game's producers say which set belongs to which entry
 * and what the blinking lights are (display_fog_light, display_fog_bands).
 * In their place stay: tiles with a half transparent material, and what lies
 * nearer than a copy of the screen (s_copy_thr, as gsb_native_world).
 * g_near_at_once 0 (native_batch +1048576): band by band, as before. */
#define FOG_LIGHTS 32
int g_near_at_once = 1;
uint32_t g_near_once_tiles, g_near_once_left;
static struct { uint32_t base; int begun, ready, full; int16_t slot[16]; uint8_t n[16]; uint32_t light[16][FOG_LIGHTS]; } s_bands[2];
static int bands_of(uint32_t base) { return s_bands[0].base == base ? 0 : s_bands[1].base == base ? 1 : -1; }
/* light place (row << 4 | x) of band i in colour px, for the table at base */
void display_fog_light(uint32_t base, uint32_t i, uint32_t place, uint32_t px)
{
    static int last;
    base &= 0xFFFFFF;
    int k = bands_of(base);
    if (k < 0) { k = last ^= 1; s_bands[k].base = base; s_bands[k].begun = 0; }
    if (!s_bands[k].begun) { s_bands[k].begun = 1; s_bands[k].full = 0; memset(s_bands[k].n, 0, sizeof s_bands[k].n); }
    if (i >= 16) return;                          /* (just the start of a picture's lights) */
    if (s_bands[k].n[i] == FOG_LIGHTS) { s_bands[k].full = 1; return; }
    s_bands[k].light[i][s_bands[k].n[i]++] = place << 16 | (px & 0xFFFFu);
}
/* band i's set is copied at entry slots[i] */
void display_fog_bands(uint32_t base, const int16_t *slots)
{
    display_fog_light(base, 16, 0, 0);
    const int k = bands_of(base & 0xFFFFFF);
    memcpy(s_bands[k].slot, slots, sizeof s_bands[k].slot);
    s_bands[k].begun = 0; s_bands[k].ready = !s_bands[k].full;
}
static int near_eligible(const NearList *nl, const FarVuTile *t)
{
    if (t->local_mats) return 0;
    if (t->table) return 1;                       /* (a map's table has no half transparent material: far_terrain.c) */
    uint32_t glass = 0;
    for (uint32_t m = 0; m < nl->frame->nmat; ++m) if (nl->frame->mat_op[m] & 2) glass |= 1u << m;
    return !(t->material_mask & glass) && (t->material_mask || !glass);
}
static int near_all(NearList *nl)
{
#ifdef AC3_GS
    int gsb_fog_use(int set, const uint32_t *lights, int n), gsb_copy_threshold(void);
    void gsb_fog_keep(void), gsb_fog_back(void), gsb_vu_far_near(int near);
    const int k = bands_of(nl->base);
    if (k < 0 || !s_bands[k].ready) return 0;
    s_bands[k].ready = 0;
    const int stop = gsb_copy_threshold();
    uint32_t left = 0, at = 0;
    int bad = 0;
    gsb_fog_keep();
    while (at < nl->n) {
        const int slot = (int)near_slot(nl->slot[at]);
        /* the set last copied by then: the lowest entry above its own (at one entry the first band's comes last) */
        int set = -1;
        for (int i = 15; i >= 0; --i) if (s_bands[k].slot[i] > slot && (set < 0 || s_bands[k].slot[i] <= s_bands[k].slot[set])) set = i;
        uint32_t end = at;
        while (end < nl->n && (int)near_slot(nl->slot[end]) == slot) ++end;
        if (slot <= stop || set < 0 || bad || !gsb_fog_use(set, s_bands[k].light[set], s_bands[k].n[set])) {
            bad |= slot <= stop;
            for (; at < end; ++at, ++left) { nl->tiles[left] = nl->tiles[at]; nl->slot[left] = nl->slot[at]; }
            continue;
        }
        while (at < end) {
            if (!near_eligible(nl, &nl->tiles[at])) { nl->tiles[left] = nl->tiles[at]; nl->slot[left++] = nl->slot[at++]; continue; }
            const uint32_t plain = nl->slot[at] & NEAR_PLAIN, from = at;
            while (at < end && (nl->slot[at] & NEAR_PLAIN) == plain && near_eligible(nl, &nl->tiles[at])) ++at;
            gsb_vu_far_near(plain ? 2 : 1);
            gsb_vu_far(&s_rs, nl->frame, &nl->tiles[from], (int)(at - from));
            g_near_once_tiles += at - from;
        }
    }
    gsb_vu_far_near(0);
    gsb_fog_back();
    nl->n = left;
    g_near_once_left += left;
    return 1;
#else
    (void)nl;
    return 0;
#endif
}

/* the waiting tiles of list nl at entries >= slot */
static void near_flush(NearList *nl, int slot)
{
#ifdef AC3_GS
    /* Leave the cursor pending across temporary non-world/fade states.
     * The next world entry (or the final pre-HUD flush) retries it. */
    if (nl->next >= nl->n || (int)near_slot(nl->slot[nl->next]) < slot) return;
    int gsb_vu_far_ready(void);
    if (!gsb_vu_far_ready()) return;
    if (!nl->next && g_near_at_once && near_all(nl) && (!nl->n || (int)near_slot(nl->slot[0]) < slot)) return;
#endif
    const uint32_t first = nl->next;
    while (nl->next < nl->n && (int)near_slot(nl->slot[nl->next]) >= slot) nl->next++;
#ifdef AC3_GS
    if (nl->next > first) {
        void gsb_vu_far_near(int near);
        for (uint32_t at = first; at < nl->next; ) {
            const uint32_t plain = nl->slot[at] & NEAR_PLAIN, from = at;
            while (at < nl->next && (nl->slot[at] & NEAR_PLAIN) == plain) ++at;
            gsb_vu_far_near(plain ? 2 : 1);   /* (1, the near ground: GROUND DETAIL, gs_detail.c) */
            gsb_vu_far(&s_rs, nl->frame, &nl->tiles[from], (int)(at - from));
        }
        gsb_vu_far_near(0);
    }
#endif
}
static inline NearList *near_of(uint32_t base)
{
    for (int k = 0; k < 2; k++)
        if (s_nears[k].lists && s_nears[k].base == base && s_nears[k].next < s_nears[k].n) return &s_nears[k];
    return NULL;
}

/* The far rings for VU1 instead (after display_far_list for the same entry):
 * the frame and its tiles, kept by the caller until the list is drawn. */
int g_vu_far = 1;
int display_far_vu_ok(void)
{
#ifdef AC3_GS
    return g_vu_far && gsb_vu_far_ok();
#else
    return 0;
#endif
}
void display_far_vu(uint32_t ot_base, uint32_t ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, uint32_t n)
{
    for (int k = 0; k < FAR_SLOTS; k++)
        if (s_far[k].node == ot_entry && s_far[k].lists) {
            s_far[k].vf = frame; s_far[k].vt = tiles; s_far[k].vn = n;
            if (n) register_ground(ot_base & 0xFFFFFF);
        }
}

/* Far terrain's fade band (depth / 4) */
void display_far_band(int32_t start, int32_t end)
{
#ifdef AC3_GS
    gsb_set_fade_band(2, start, end);
#else
    (void)start; (void)end;
#endif
}

/* Terrain fade near the original cut (0 = off); lapses like the hints. */
static int s_fade_lists;
void display_terrain_fade(int32_t cut)
{
    gsb_set_terrain_fade(cut);
    s_fade_lists = cut ? 3 : 0;
}

static void run_far(const uint32_t *w, uint32_t n)
{
    for (uint32_t i = 0; i < n; ) {
        uint32_t len = w[i] & 0xFF, fade = w[i] >> 24;
        if (len == 0 || len > 16 || i + 1 + len > n) break;
#if defined(AC3_NATIVE_PS2) && defined(AC3_GS) && !defined(AC3_PROF_NATIVE)
        const uint32_t op = w[i+1] >> 24;
        if (g_direct_packets && op >= 0x20 && op < 0x40 && len == (uint32_t)gp0_length(w[i+1])) {
            gsb_set_fade((int)fade);
            ++g_render_route[0];
            g_render_route[5] += len;
            submit_draw(w+i+1,op);
            i += 1+len;
            continue;
        }
#endif
        for (uint32_t k = 0; k < len; k++) s_cmd[k] = w[i + 1 + k];
        s_cmd_need = (int)len; s_cmd_len = (int)len;
        gsb_set_fade((int)fade);
        exec_gp0();
        s_cmd_len = 0;
        i += 1 + len;
    }
    gsb_set_fade(0);
}

/* ---- draw records (ac3/gs_rec.h): primitives without PS1 words ----
 * One picture's, in EE memory: written while it is built, drawn when its
 * list is (draw_list.c), begun again with the next. Full, a producer writes
 * into a spare record that is not drawn: loud. */
#define GR_N 3072
#define GRW_N 8192
static GsRec s_gr[GR_N + 1];
static uint32_t s_gr_pos;
static uint32_t s_grw[GRW_N], s_grw_pos;   /* the pixels of image uploads, dots */
uint32_t g_gr_peak, g_gr_lost;
GsRec *gr_add(void)
{
    if (s_gr_pos == GR_N) {
        static int told;
        if (!g_gr_lost++ && told++ < 8) rt_log("draw records: full at %d\n", GR_N);
        return &s_gr[GR_N];
    }
    return &s_gr[s_gr_pos++];
}
uint32_t gr_pos(void) { return s_gr_pos; }
GsRec *gr_at(uint32_t n) { return &s_gr[n < GR_N ? n : GR_N]; }
/* back to position n: what came after is gone (written out as packets) */
void gr_drop(uint32_t n) { s_gr_pos = n; if (!n) s_grw_pos = 0; }
/* room for n words; at: their place (GsTransfer.at, GsDots.at) */
uint32_t *gr_words(uint32_t n, uint32_t *at)
{
    static uint32_t none[GRW_N / 8];
    if (n > GRW_N - s_grw_pos) { ++g_gr_lost; *at = ~0u; return n <= GRW_N / 8 ? none : NULL; }
    *at = s_grw_pos;
    s_grw_pos += n;
    return &s_grw[*at];
}
const uint32_t *gr_words_at(uint32_t at, uint32_t n) { return at <= GRW_N && n <= GRW_N - at ? &s_grw[at] : NULL; }
static void draw_records(uint32_t start, uint32_t count);
static void walk_packet(uint32_t addr, uint32_t n);
/* (draw_list.c) */
static uint16_t *dl_polys(uint32_t ot, uint32_t slot);
static uint16_t *dl_table_polys(uint32_t node);
static void dl_slot_used(uint32_t ot, uint32_t slot);

/* ---- native polygons ----
 * Terrain polygons in the native build arrive here as command words for an
 * entry of the world's ordering table (display_native_poly) instead of guest
 * packets. They are drawn when the list walk reaches that entry, in one batch
 * per entry (gsb_native_polys). Two pools, one per ordering-table buffer; a
 * pool is emptied when its list has been drawn. */
int g_native_polys = 1;
int g_gs_zsort;                 /* experimental: whole-frame texture sort with the Z buffer */
#include <stdlib.h>
#define NP_INITIAL 1024
#define VUT_Q 2048
#define KEY_N 2048
typedef struct {
    uint32_t ot; int lists, count, drawn, world, ground; uint16_t head[4096]; int capacity, blocked; uint8_t *done; NativePoly *p;
    /* the VU1 terrain's quads (gs_vu1_terrain.c), waiting per entry */
    int nvq, vu_done, vu_hi; VutMaterials mats; uint16_t vhead[4096], vnext[VUT_Q]; VutQuad vq[VUT_Q];
    uint32_t vused[4096 / 32]; /* occupied terrain ordering-table slots */
    /* polygons that go before a given node of the walk (a guest address):
     * the game's packet that headed their entry when they were added (the
     * PS1 walks an entry newest first: they come before it and after what
     * was added later), or an aircraft table's entry. The game's packets in
     * an entry and these keep their order: the engines' heat haze copies
     * the screen between them. Open addressing on the address. */
    /* The high byte tags 24-bit guest keys with this pool's lifetime. */
    uint32_t nkey, key_lo, key_hi, key_cap, tag, pending;
    uint32_t touched[4];   /* one bit per 32 native head slots */
    uint32_t *kaddr, base_addr[KEY_N];
    uint16_t *khead, base_head[KEY_N];
} NativePool;
static NativePool s_np[2];
static NativePool *s_walk_pl;   /* the pool whose world the walk is in */
static inline int pool_busy(const NativePool *pl) { return pl->count || pl->nvq || (pl->lists && pl->ground); }

static void vut_clear(NativePool *pl)
{
    if (pl->nvq || pl->vu_hi >= 0) {
        /* Ordinary flushes already zero consumed heads. Handle aborted lists. */
        for (int w = 0; w < 128; ++w) if (pl->vused[w]) {
            memset(pl->vhead + 32*w, 0, 32 * sizeof *pl->vhead);
            pl->vused[w] = 0;
        }
    }
    pl->nvq = 0; pl->vu_done = 0; pl->vu_hi = -1; pl->mats.n = 0;
}

/* the pool for ordering table ot (emptied for a new frame) */
static NativePool *pool_for(uint32_t ot)
{
    int k = s_np[0].ot == ot ? 0 : s_np[1].ot == ot ? 1 : (s_np[0].lists <= s_np[1].lists ? 0 : 1);
    NativePool *pl = &s_np[k];
    if (pl->ot != ot || pl->drawn || !pl->lists) {
        pl->ot = ot; pl->count = 0; pl->drawn = 0; pl->world = 0; pl->ground = 0;
        vut_clear(pl);
        for (unsigned w = 0; w < 4; ++w) {
            if (pl->touched[w] == 0xffffffffu) {
                memset(pl->head + 1024*w, 0, 1024 * sizeof *pl->head);
                pl->touched[w] = 0;
                continue;
            }
            for (uint32_t bits = pl->touched[w]; bits; bits &= bits - 1) {
                unsigned group = 32*w + ac3_low_bit(bits);
                memset(pl->head + 32*group, 0, 32 * sizeof *pl->head);
            }
            pl->touched[w] = 0;
        }
        pl->blocked = 0;
        pl->pending = 0;
        pl->tag += 0x01000000u;
        if (!pl->tag) {
            if (pl->key_cap) memset(pl->kaddr, 0, pl->key_cap * sizeof *pl->kaddr);
            pl->tag = 0x01000000u;
        }
        pl->nkey = 0; pl->key_lo = 0xFFFFFFFFu; pl->key_hi = 0;
    }
    pl->lists = 3;
    return pl;
}

/* A view can consist entirely of whole VU tiles. It still needs a Z
 * clear and a world walk even when there are no native model polygons. */
static void register_ground(uint32_t base)
{
    pool_for(base)->ground = 1;
}

static int native_add(NativePool *pl, uint32_t slot, const uint32_t *words, uint32_t n, const uint16_t *frac, int32_t depth, uint32_t fade,
                       const uint16_t *vz, uint32_t band, uint16_t *link);
static uint16_t *key_link(NativePool *pl, uint32_t addr);
void display_native_poly(uint32_t ot, uint32_t slot, const uint32_t *words, uint32_t n, const uint16_t *frac, int32_t depth, uint32_t fade,
                         const uint16_t *vz, uint32_t band)
{
    NativePool *pl = pool_for(ot & 0xFFFFFF);
    uint16_t *link = slot < 4096 ? &pl->head[slot] : NULL;
    int keyed = 0;
    uint16_t *item = link ? dl_polys(pl->ot, slot) : NULL;
    if (item) link = item;       /* before the newest item of the entry (draw_list.c) */
    else if (link) {             /* the same in guest RAM: before the newest packet */
        const uint32_t e = (pl->ot + 4u * slot) & 0x1FFFFC;
        const uint32_t first = ((const uint32_t *)g_ram)[e >> 2] & 0xFFFFFF;
        if (first != ((pl->ot + 4u * slot - 4u) & 0xFFFFFF) && first != 0xFFFFFF) {
            /* (the table full: drawn at the entry, as before. A NULL here
             * stopped the game: the Electrosphere's dense frames filled it) */
            uint16_t *k = key_link(pl, first);
            if (k) { link = k; keyed = !*k; }
        }
    }
    if (native_add(pl, slot, words, n, frac, depth, fade, vz, band, link)) pl->pending += keyed;
}

/* Mix the upper bits too. Aircraft tables are often separated by a
 * power-of-two stride, the worst case for a low-bit-only hash. */
static inline uint32_t key_hash(uint32_t addr, uint32_t mask)
{
    return ((addr >> 2) ^ (addr >> 13)) & mask;
}

static int key_grow(NativePool *pl)
{
    if (pl->key_cap >= 131072u) return 0;
    const uint32_t cap = 2 * pl->key_cap;
    uint32_t *a = calloc(cap, sizeof(uint32_t) + sizeof(uint16_t));
    if (!a) return 0;
    uint16_t *h = (uint16_t *)(a + cap);
    for (uint32_t i = 0; i < pl->key_cap; ++i) if ((pl->kaddr[i] & 0xFF000000u) == pl->tag) {
        uint32_t j = key_hash(pl->kaddr[i] & 0xFFFFFFu, cap - 1);
        while (a[j]) j = (j + 1) & (cap - 1);
        a[j] = pl->kaddr[i]; h[j] = pl->khead[i];
    }
    if (pl->kaddr != pl->base_addr) free(pl->kaddr);
    pl->kaddr = a; pl->khead = h; pl->key_cap = cap;
    return 1;
}

static uint16_t *key_link(NativePool *pl, uint32_t addr)
{
    addr &= 0xFFFFFF;
    if (!pl->tag) pl->tag = 0x01000000u;
    if (!pl->key_cap) {
        pl->key_cap = KEY_N; pl->kaddr = pl->base_addr; pl->khead = pl->base_head;
    }
    const uint32_t mask = pl->key_cap - 1;
    for (uint32_t i = key_hash(addr, mask), k = 0; k < pl->key_cap; ++k, i = (i + 1) & mask) {
        if (pl->kaddr[i] == (pl->tag | addr)) return &pl->khead[i];
        if ((pl->kaddr[i] & 0xFF000000u) != pl->tag) {
            if (pl->nkey == pl->key_cap * 3 / 4 && key_grow(pl)) return key_link(pl, addr);
            pl->kaddr[i] = pl->tag | addr;
            pl->khead[i] = 0;
            pl->nkey++;
            if (addr < pl->key_lo) pl->key_lo = addr;
            if (addr > pl->key_hi) pl->key_hi = addr;
            return &pl->khead[i];
        }
    }
    return NULL;
}

/* the same, for a polygon of an aircraft's table: drawn when the walk comes
 * to that table's entry `node` (a guest address), kept with world entry
 * `slot` for its depth and the opaque batch */
void display_native_local(uint32_t ot, uint32_t slot, uint32_t node, const uint32_t *words, uint32_t n, const uint16_t *frac,
                          int32_t depth, const uint16_t *vz)
{
    NativePool *pl = pool_for(ot & 0xFFFFFF);
    uint16_t *link = dl_table_polys(node);
    int keyed = 0;
    if (!link && (link = key_link(pl, node))) keyed = !*link;
    if (!link) link = slot < 4096 ? &pl->head[slot] : NULL;
    if (native_add(pl, slot, words, n, frac, depth, 0, vz, 0, link)) pl->pending += keyed;
}
/* The world's walk is over: polygons waiting for a node it never reached
 * (a packet the game took out again, an aircraft table not linked in) are
 * drawn now rather than lost. The opaque batch covered most; half-transparent
 * ones (canopies, effects) went missing. */
static void key_flush_world(void)
{
    for (int k = 0; k < 2; k++) {
        NativePool *pl = &s_np[k];
        if (pl != s_walk_pl || !pl->pending) continue;
        for (uint32_t i = 0; i < pl->key_cap; i++)
            if ((pl->kaddr[i] & 0xFF000000u) == pl->tag && pl->khead[i]) {
#ifdef AC3_GS
                gsb_native_polys(&s_rs, pl->p, pl->khead[i], pl->done);
#endif
                pl->khead[i] = 0;
                if (!--pl->pending) break;
            }
    }
}
/* the walk at node addr: the polygons that go before it */
static inline void key_node(uint32_t addr)
{
    addr &= 0xFFFFFF;
    for (int k = 0; k < 2; k++) {
        NativePool *pl = &s_np[k];
        if (pl != s_walk_pl || !pl->pending || addr < pl->key_lo || addr > pl->key_hi) continue;
        const uint32_t mask = pl->key_cap - 1;
        for (uint32_t i = key_hash(addr, mask), j = 0; j < pl->key_cap && (pl->kaddr[i] & 0xFF000000u) == pl->tag; j++, i = (i + 1) & mask)
            if (pl->kaddr[i] == (pl->tag | addr)) {
                if (pl->khead[i]) {
                    WALK_TRACE("native keyed before %06X", addr);
#ifdef AC3_GS
                    gsb_native_polys(&s_rs, pl->p, pl->khead[i], pl->done);
#endif
                    pl->khead[i] = 0;
                    --pl->pending;
                }
                break;
            }
    }
}

/* One allocation keeps the records and their drawn flags atomic across
 * realloc failure. The VU fallback can append during a walk, so move the
 * flags already set by that walk before writing the first new record. */
static int native_reserve(NativePool *pl)
{
    if (pl->blocked) return 0;
    int cap = pl->capacity ? 2 * pl->capacity : NP_INITIAL;
    if (cap > 65535) cap = 65535;
    int trimmed = 0;
    while (cap > pl->capacity) {
        NativePoly *p = realloc(pl->p, (size_t)cap * (sizeof *p + 1));
        if (p) {
            uint8_t *done = (uint8_t *)(p + cap);
            if (pl->count) memmove(done, p + pl->capacity, (size_t)pl->count);
            pl->p = p; pl->done = done; pl->capacity = cap;
            return 1;
        }
#ifdef AC3_NATIVE_PS2
        if (!trimmed) {
            int texpack_trim_cold(void);
            trimmed = 1;
            if (texpack_trim_cold()) continue;
        }
#else
        (void)trimmed;
#endif
        cap = pl->capacity + (cap - pl->capacity) / 2;
    }
    /* Preserve submitted geometry. Retry on the next list, never spin
     * on every remaining polygon of a frame under pressure. */
    pl->blocked = 1;
    static unsigned logged;
    if (logged++ < 8) rt_log("GPU: native list full at %d polygons, skipping excess\n", pl->count);
    return 0;
}

static int native_add(NativePool *pl, uint32_t slot, const uint32_t *words, uint32_t n, const uint16_t *frac, int32_t depth, uint32_t fade,
                       const uint16_t *vz, uint32_t band, uint16_t *link)
{
    if (slot >= 4096 || !link || !n || n > 12) {
        /* (a bad slot or size from a caller: dropped and logged, not a stop) */
        static unsigned logged;
        if (logged++ < 8) rt_log("GPU: native polygon dropped: slot %u, words %u\n", (unsigned)slot, (unsigned)n);
        return 0;
    }
    if (pl->count == pl->capacity && !native_reserve(pl)) return 0;
#ifdef AC3_NATIVE_PS2
    hw_stats.native_in++;
    hw_max(&hw_stats.native_peak, pl->count + 1);
#endif
    /* A pool can expire by losing count before it gets reused. Reset each
     * live flag when the entry is written, not when the pool is switched. */
    pl->done[pl->count] = 0;
    NativePoly *q = &pl->p[pl->count];
    q->n = (uint8_t)n;
    if (n == 12) memcpy(q->w, words, 12 * sizeof *words);
    else if (n == 9) memcpy(q->w, words, 9 * sizeof *words);
    else for (uint32_t i = 0; i < n; i++) q->w[i] = words[i];
    for (int i = 0; i < 4; i++) q->frac[i] = (uint8_t)frac[i];
    /* which corners have their sub-pixel fraction (bit v): each corner on
     * its own. All or none per polygon put a shared vertex at its fraction
     * in one polygon and on the whole pixel in its neighbour (a triangle
     * also asked a fourth corner it does not have): cracks along the edges
     * between them, in models and the ground. A vertex found is found for
     * every polygon using it, so edges stay shared. */
    const uint32_t op = words[0] >> 24, corners = (op & 0x08) ? 4 : 3;
    q->fvalid = 0;
    for (uint32_t i = 0; i < corners; i++)
        if (frac[i] & 0x100) q->fvalid |= (uint8_t)(1u << i);
    q->depth = depth;
    q->fade = (uint8_t)fade;
    q->band = (uint8_t)band;
    for (int i = 0; i < 4; i++) q->vz[i] = vz ? vz[i] : 0;
    q->slot = (uint16_t)slot;
    if (link == &pl->head[slot]) pl->touched[slot >> 10] |= 1u << ((slot >> 5) & 31);
    q->next = *link;
    *link = (uint16_t)(++pl->count);
    s_hooks = 1;
    return 1;
}

/* ---- VU1 terrain ----
 * The terrain pass hands each tile's list over here (vu_terrain_begin, then
 * every far quad outside the fade band, vu_terrain_quad): each becomes a
 * record with its four vertices, waiting in its ordering-table entry. The
 * game rewrites the terrain's palette (and other VRAM) between entries as
 * the walk goes (a palette per depth band), so a quad has to be drawn after
 * everything at the entries beyond its own and before everything nearer:
 * when the walk comes to an entry with anything else to draw, the quads
 * waiting at that entry and beyond go to VU1 in one call (gsb_vu_terrain).
 * Without VU1 (no Z buffer, a screen fade) they become native polygons in
 * their own entries instead. */
extern uint16_t g_proj_frac[256];
int g_vu_terrain = 1;
static struct { NativePool *pl; uint32_t verts, nverts; int gouraud; } s_vut;

/* a guest word: main RAM or the scratchpad (where the projected vertices are) */
static inline uint32_t vut_word(uint32_t a)
{
    const uint32_t p = a & 0x1FFFFFFFu;
    extern uint8_t *g_mem_scratch;
    if (p - 0x1F800000u < 0x400u) return *(const uint32_t *)(g_mem_scratch + (p & 0x3FCu));
    return ((const uint32_t *)g_ram)[(p & 0x1FFFFC) >> 2];
}

/* a tile's list: its projected vertices (16 bytes each: xy, sz, ir0) */
int vu_terrain_begin(uint32_t ot, uint32_t verts, uint32_t nverts, int gouraud, const int32_t fc[3])
{
    s_vut.pl = NULL;
    if (!g_vu_terrain || nverts == 0 || nverts > 256) return 0;
    NativePool *pl = pool_for(ot & 0xFFFFFF);
    if (pl->vu_done) return 0;                       /* (the walk has begun) */
    VutMaterials *m = &pl->mats;
    if (!m->n && !pl->nvq) for (int c = 0; c < 3; c++) m->fc[c] = fc[c];
    else if (m->fc[0] != fc[0] || m->fc[1] != fc[1] || m->fc[2] != fc[2]) return 0;   /* one far colour per frame */
    s_vut.pl = pl; s_vut.verts = verts; s_vut.nverts = nverts; s_vut.gouraud = gouraud;
    return 1;
}

/* one far quad of the current list: its words (host pointer) and the
 * list's projected vertices (16 bytes each: xy, sz, ir0); its entry. 0 if
 * VU1 cannot take it (the caller draws it the usual way) */
int vu_terrain_quad_g(const uint32_t *w, const uint32_t *pv, uint32_t slot, int gouraud);
int vu_terrain_quad_p(const uint32_t *w, const uint32_t *pv, uint32_t slot)
{
    return vu_terrain_quad_g(w, pv, slot, s_vut.gouraud);
}

/* the same, Gouraud or flat as given (TERRAIN VARIETY hands Gouraud copies
 * of flat quads over) */
int vu_terrain_quad_g(const uint32_t *w, const uint32_t *pv, uint32_t slot, int gouraud)
{
    NativePool *pl = s_vut.pl;
    if (!pl || pl->nvq >= VUT_Q || slot >= 4096) return 0;
    const uint32_t idx = w[4];
    VutQuad *q = &pl->vq[pl->nvq];
    const int band = gsb_terrain_band_start();
    for (int k = 0; k < 4; k++) {
        const uint32_t i = (idx >> (8 * k)) & 255;
        if (i >= s_vut.nverts) return 0;
        const uint32_t *e = pv + 4 * i, xy = e[0], f = g_proj_frac[i];
        const int32_t sz = (int32_t)e[1], ir0 = (int32_t)e[2];
        if (band && sz > band) return 0;             /* fading: the native path's per-vertex alpha */
        const int fx = (f & 0x100) ? (f & 15) : 0, fy = (f & 0x100) ? ((f >> 4) & 15) : 0;
        const int x16 = (int16_t)xy * 16 + fx, y16 = (int16_t)(xy >> 16) * 16 + fy;
        q->v[2 * k] = ((uint32_t)x16 & 0xFFFF) | (uint32_t)y16 << 16;
        q->v[2 * k + 1] = (uint32_t)(sz < 0 ? 0 : sz > 32767 ? 32767 : sz) | ((uint32_t)ir0 & 0xFFFF) << 16;
    }
    const uint32_t uv0 = w[5], uv1 = w[6], rgbc = w[8];
    const uint32_t key = (uv1 >> 16) | (uv0 >> 16) << 16, op = (rgbc >> 24) & 3;
    VutMaterials *m = &pl->mats;
    int mi = 0;
    while (mi < m->n && (m->key[mi] != key || m->op[mi] != op)) mi++;
    if (mi == m->n) {
        if (mi == VUT_MATS) return 0;
        m->key[mi] = key; m->op[mi] = (uint8_t)op; m->n++;
    }
    q->r[0] = uv0; q->r[1] = uv1; q->r[2] = w[7];
    q->r[3] = rgbc;
    if (gouraud) { q->r[4] = w[9]; q->r[5] = w[10]; q->r[6] = w[11]; }
    else q->r[4] = q->r[5] = q->r[6] = rgbc;
    q->r[7] = (uint32_t)mi;
    pl->vnext[pl->nvq] = pl->vhead[slot];
    pl->vhead[slot] = (uint16_t)(++pl->nvq);
    pl->vused[slot >> 5] |= 1u << (slot & 31);
    if ((int)slot > pl->vu_hi) pl->vu_hi = (int)slot;
    return 1;
}

/* the same from guest addresses */
int vu_terrain_quad(uint32_t polygon, uint32_t slot)
{
    if (!s_vut.pl) return 0;
    uint32_t w[12], pv[4 * 256];
    for (int k = 0; k < 12; k++) w[k] = vut_word(polygon + 4 * k);
    const uint32_t idx = w[4];
    for (int k = 0; k < 4; k++) {
        const uint32_t i = (idx >> (8 * k)) & 255;
        if (i >= s_vut.nverts) return 0;
        for (int j = 0; j < 3; j++) pv[4 * i + j] = vut_word(s_vut.verts + 16 * i + 4 * j);
    }
    return vu_terrain_quad_p(w, pv, slot);
}

/* A waiting quad as a native polygon in its entry (no VU1 now), depth-cued
 * like the game's own path (the GTE's DPCS with vertex 0's ir0). */
static void vut_quad_native(NativePool *pl, const VutQuad *q, uint32_t slot)
{
    uint32_t xy[4], c[4], words[12];
    uint16_t frac[4], vz[4];
    int32_t depth = 0;
    for (int k = 0; k < 4; k++) {
        const int x16 = (int16_t)q->v[2 * k], y16 = (int16_t)(q->v[2 * k] >> 16);
        xy[k] = ((uint32_t)(x16 >> 4) & 0xFFFF) | (uint32_t)(y16 >> 4) << 16;
        frac[k] = (uint16_t)(0x100 | (x16 & 15) | (y16 & 15) << 4);
        vz[k] = (uint16_t)(q->v[2 * k + 1] & 0xFFFF);
        if (vz[k] > depth) depth = vz[k];
    }
    const int32_t ir0 = (int16_t)(q->v[1] >> 16);
    for (int k = 0; k < 4; k++) {
        const uint32_t rgb = q->r[3 + k];
        uint32_t out = rgb & 0xFF000000u;
        for (int ch = 0; ch < 3; ch++) {
            const int32_t val = (int32_t)((rgb >> (8 * ch)) & 0xFF);
            int32_t o = ((val << 16) + ir0 * (pl->mats.fc[ch] - (val << 4))) >> 16;
            o = o < 0 ? 0 : o > 255 ? 255 : o;
            out |= (uint32_t)o << (8 * ch);
        }
        c[k] = out;
    }
    const uint32_t uv23 = q->r[2];
    uint32_t n;
    if (q->r[3] & 0x10000000u) {   /* a gouraud quad */
        words[0] = c[0]; words[1] = xy[0]; words[2] = q->r[0];
        words[3] = c[1]; words[4] = xy[1]; words[5] = q->r[1];
        words[6] = c[2]; words[7] = xy[2]; words[8] = uv23;
        words[9] = c[3]; words[10] = xy[3]; words[11] = uv23 >> 16;
        n = 12;
    } else {
        words[0] = c[0]; words[1] = xy[0]; words[2] = q->r[0]; words[3] = xy[1]; words[4] = q->r[1];
        words[5] = xy[2]; words[6] = uv23; words[7] = xy[3]; words[8] = uv23 >> 16;
        n = 9;
    }
#ifdef AC3_NATIVE_PS2
    hw_stats.terrain_converted++;
#endif
    native_add(pl, slot, words, n, frac, depth, 0, vz, 1, &pl->head[slot]);   /* not via pool_for: the pool may be marked drawn already */
    dl_slot_used(pl->ot, slot);
}

/* Find the highest occupied entry at or below 'slot', skipping empty
 * groups of 32. The clz operand is explicitly never zero. */
static int vut_prev(const NativePool *pl, int slot)
{
    if (slot < 0) return -1;
    int word = slot >> 5;
    uint32_t bits = pl->vused[word] & (~0u >> (31 - (slot & 31)));
    while (!bits && word > 0) bits = pl->vused[--word];
    return bits ? word * 32 + 31 - (int)ac3_clz_nonzero(bits) : -1;
}

/* the world's first entry: VU1 now, or the waiting quads as native polygons */
static void vut_prepare(NativePool *pl)
{
    pl->vu_done = 1;
    if (gsb_vu_terrain_ok()) return;
    for (int s = pl->vu_hi; s >= 0; s = vut_prev(pl, s - 1)) {
        for (uint16_t i = pl->vhead[s]; i; i = pl->vnext[i - 1]) vut_quad_native(pl, &pl->vq[i - 1], (uint32_t)s);
        pl->vhead[s] = 0;
        pl->vused[s >> 5] &= ~(1u << (s & 31));
    }
    pl->vu_hi = -1; pl->nvq = 0;
}

/* draws the quads waiting at entries >= slot */
static void vut_flush(NativePool *pl, int slot)
{
    WALK_TRACE("vu terrain to %d", slot);
    static const VutQuad *list[VUT_Q];
    int n = 0, s = pl->vu_hi;
    for (; s >= slot && s >= 0; s = vut_prev(pl, s - 1)) {
        for (uint16_t i = pl->vhead[s]; i; i = pl->vnext[i - 1]) list[n++] = &pl->vq[i - 1];
        pl->vhead[s] = 0;
        pl->vused[s >> 5] &= ~(1u << (s & 31));
    }
    pl->vu_hi = s;
    if (s < 0) pl->nvq = 0;
#ifdef AC3_GS
    if (n) gsb_vu_terrain(&s_rs, list, n, &pl->mats);
#endif
}

static void native_node(NativePool *pl, uint32_t addr)
{
    WALK_TRACE("native at %06X", addr & 0xFFFFFF);
    const uint32_t slot = (addr - pl->ot) >> 2;
    if (slot >= 4096 || !pl->head[slot]) return;

#ifdef AC3_GS
    gsb_native_polys(&s_rs, pl->p, pl->head[slot], pl->done);
#endif
    pl->head[slot] = 0;
    pl->drawn = 1;
}

/* the end of the 3D world: what still waits */
static void vut_finish(void)
{
    for (int k = 0; k < 2; k++)
        if (&s_np[k] == s_walk_pl && s_np[k].nvq && s_np[k].vu_done && s_np[k].vu_hi >= 0 && !s_cmd_len) vut_flush(&s_np[k], 0);
}

static uint32_t s_hook_lo, s_hook_span;   /* every hooked entry is in [lo, lo + span] */
static void hooks_range(void)
{
    uint32_t a[10] = { s_hud_ot[0], s_hud_ot[1], s_far[0].node, s_far[1].node, s_far[2].node, s_far[3].node,
                      pool_busy(&s_np[0]) ? s_np[0].ot : 0, pool_busy(&s_np[0]) ? s_np[0].ot + 4 * 4095 : 0,
                      pool_busy(&s_np[1]) ? s_np[1].ot : 0, pool_busy(&s_np[1]) ? s_np[1].ot + 4 * 4095 : 0 }, lo = 0xFFFFFF, hi = 0;
    for (int i = 0; i < 10; i++) if (a[i]) { if (a[i] < lo) lo = a[i]; if (a[i] > hi) hi = a[i]; }
    s_hook_lo = lo; s_hook_span = hi >= lo ? hi - lo : 0;
}

static int s_world_on;   /* the walk is in the 3D world (set once per list) */

/* Where sub-pixel vertices apply to what the walk draws now: 2 in the 3D
 * world (fractions by packet or by value), 1 outside it (by packet only),
 * 0 in the HUD (none). A by-value lookup is keyed by a vertex's integer
 * screen position, so outside the world a 2D corner that happened to land
 * on a projected vertex took its fraction: menu panels and text shimmered
 * as the 3D background turned, and the HUD's lock boxes came out uneven
 * (one corner off by a fraction). The HUD stays whole pixels, as on the PS1. */
int display_subpixel_scope(void) { return s_in_hud ? 0 : s_world_on ? 2 : 1; }

/* An empty entry of the world's table with no native polygons there and
 * none of the special nodes: nothing to do (most of the 4096). */
static inline int hook_idle(uint32_t addr, uint32_t hdr)
{
    const NativePool *pl = s_walk_pl;
    if (!pl || (hdr >> 24) || (hdr & 0xFFFFFF) != ((addr - 4) & 0xFFFFFF)) return 0;
    const uint32_t off = (addr & 0xFFFFFF) - pl->ot;
    if (off >= 4 * 4096 || pl->head[off >> 2]) return 0;
    addr &= 0xFFFFFF;
    return addr != s_hud_ot[0] && addr != s_hud_ot[1] && addr != s_far[0].node && addr != s_far[1].node &&
           addr != s_far[2].node && addr != s_far[3].node;
}
/* addr is an idle entry (hook_idle): the run of idle entries below it, in a
 * tight loop (an empty ordering table links each entry to the one before
 * it). Returns the lowest idle entry of the run and its link in *hdr; what
 * follows is walked as before. ~4000 of the world table's 4096 entries are
 * idle, each took the full hook_idle test. */
static uint32_t idle_run(uint32_t addr, uint32_t *hdr, int *steps)
{
    const NativePool *pl = s_walk_pl;
    const uint32_t base = pl->ot;
    int i = (int)(((addr & 0xFFFFFF) - base) >> 2);
    /* the special nodes bound the run from below */
    int floor = 0;
    const uint32_t special[6] = { s_hud_ot[0], s_hud_ot[1], s_far[0].node, s_far[1].node, s_far[2].node, s_far[3].node };
    for (int k = 0; k < 6; k++) {
        const uint32_t off = special[k] - base;
        if (off < 4 * 4096 && (int)(off >> 2) < i && (int)(off >> 2) >= floor) floor = (int)(off >> 2) + 1;
    }
    const uint32_t *ot = (const uint32_t *)g_ram + ((base & 0x1FFFFC) >> 2);
    int j = i;
    /* Four consecutive links, all empty and below no special node.
     * Fall through to the scalar loop at the first discrepancy. */
    if (floor < 1) floor = 1;
    while (j >= floor + 4) {
        const uint32_t a = base + 4u * (uint32_t)(j - 2);
        if ((pl->head[j-1] | pl->head[j-2] | pl->head[j-3] | pl->head[j-4]) ||
            ot[j-1] != a || ot[j-2] != a-4 || ot[j-3] != a-8 || ot[j-4] != a-12) break;
        j -= 4;
    }
    while (j - 1 >= floor && j - 1 >= 1 && ot[j - 1] == ((base + 4u * (uint32_t)(j - 2)) & 0xFFFFFF) && !pl->head[j - 1])
        j--;
    *steps = i - j;
    *hdr = ot[j];
    return (base + 4u * (uint32_t)j) & 0xFFFFFF;
}

/* A palette upload can defer the distant tiles to any world entry.
 * Composite the backdrop first even when a fading near batch shares it. */
static inline void far_node(uint32_t addr)
{
    for (int k = 0; k < FAR_SLOTS; k++)
        if (s_far[k].lists && addr == s_far[k].node && !s_cmd_len) {
            /* The sky's ground band (ground_horizon.c) is drawn with the mask
             * bit set and what follows checks it: the land past the game's cut
             * would end under that band. With the far mesh there is land all
             * the way to the horizon, so the far land ignores the mask. */
            const int keep_check = s_rs.mask_check;
            if (s_far[k].msn || s_far[k].lsn || s_far[k].vn) s_rs.mask_check = 0;
#ifdef AC3_GS
            if (s_far[k].msn) gsb_far_mesh(&s_rs, s_far[k].mv, s_far[k].mvn, s_far[k].ms, s_far[k].msn, s_far[k].mf);
            if (s_far[k].lsn && s_far[k].mf) gsb_far_land(&s_rs, s_far[k].ls, s_far[k].lsn, s_far[k].mf);
#endif
            if (s_far[k].count) run_far(s_far[k].words, s_far[k].count);
#ifdef AC3_GS
            if (s_far[k].vn) gsb_vu_far(&s_rs, s_far[k].vf, s_far[k].vt, (int)s_far[k].vn);
#endif
            s_rs.mask_check = keep_check;
        }
}

/* The world's table at entry slot (addr its guest name): what is drawn there
 * before the entry's own packets or items. more: it has some. Returns 1 for
 * an entry of the 3D world (which starts after the sky, entry 4094). */
static inline int world_hooks(NativePool *pl, int slot, uint32_t addr, int more)
{
    int world_entry = 0;
    if (slot <= 4093 && !s_in_hud) {
        if (!s_world_on) { s_world_on = 1; s_walk_pl = pl; gsb_set_world_z(1); }
        pl->drawn = 1;   /* also for tables containing only tiles or keyed models */
        gsb_set_entry(slot);
        world_entry = 1;
        if (!s_cmd_len) {
            far_node(addr);
            NearList *nl = near_of(pl->ot);
            if (nl) near_flush(nl, slot);
        }
#ifdef AC3_GS
        if (pl->nvq && !s_cmd_len) {
            if (!pl->vu_done) vut_prepare(pl);
            /* anything else at this entry: what waits beyond it first */
            if (pl->vu_hi >= slot && (more || pl->head[slot])) vut_flush(pl, slot);
        }
        /* (off: the city's ground decals lie on their base polygons and
         * rely on being drawn after them; sorting the whole frame by
         * texture puts some first. Needs per-layer depth bias first.) */
        if (g_gs_zsort && !pl->world && gsb_world_z() && !s_cmd_len) {   /* the opaque batch, sorted by texture */
            pl->world = 1;
            gsb_native_world(&s_rs, pl->p, pl->count, pl->done);
        }
#endif
    }
    if (pl->head[slot] && !s_cmd_len) native_node(pl, addr);
    return world_entry;
}
/* the HUD's entry: the 3D world ends, what still waits first */
static void leave_world(uint32_t addr)
{
    if (s_walk_pl && !s_cmd_len) {
        NearList *nl = near_of(s_walk_pl->ot);
        if (nl) near_flush(nl, 0);
    }
    if (!s_cmd_len) key_flush_world();
    vut_finish();
#ifdef AC3_GS
    if (!s_in_hud) {   /* (bloom, motion blur, light shafts: gs_post.c) */
        void gsb_post_world(void), gsb_post_sun(int x, int y, int on);
        const int k = s_sun[0].key == addr ? 0 : s_sun[1].key == addr ? 1 : -1;
        gsb_post_sun(k >= 0 ? s_sun[k].x + s_rs.off_x : 0, k >= 0 ? s_sun[k].y + s_rs.off_y : 0, k >= 0 && s_sun[k].on);
        gsb_post_world();
    }
#endif
    s_in_hud = 1; s_world_on = 0; s_walk_pl = NULL; gsb_set_world_z(0); gsb_set_entry(-1);
}

/* The walk of a guest table (g_draw_list 0; the menus): its node at addr */
static inline void hud_node(uint32_t addr)
{
    addr &= 0xFFFFFF;
    if (!s_cmd_len) key_node(addr);
    if (addr - s_hook_lo > s_hook_span) return;
    int world_entry = 0;
    for (int k = 0; k < 2; k++) {
        NativePool *pl = &s_np[k];
        const uint32_t off = addr - pl->ot;
        if (off >= 4 * 4096 || !pool_busy(pl)) continue;
        const uint32_t hdr = ((const uint32_t *)g_ram)[(addr & 0x1FFFFC) >> 2];
        world_entry |= world_hooks(pl, (int)(off >> 2), addr, (hdr >> 24) || (hdr & 0xFFFFFF) != addr - 4);
    }
    if (s_hud_lists && (addr == s_hud_ot[0] || addr == s_hud_ot[1])) leave_world(addr);
    if (!world_entry) far_node(addr);
}

/* Called before the game clears its 4096-word world table. Its first
 * word is the HUD marker, and native slot zero lives one word later.
 * Retire skipped or interrupted lists here, even without a new field.
 * Keep field ageing for callers outside the flight path. */
static void forget_world(uint32_t ot)
{
    const uint32_t base = (ot + 4) & 0xFFFFFFu;
    for (int k = 0; k < 2; ++k) {
        if (s_nears[k].base == base) s_nears[k].lists = 0;
        if (s_sun[k].key == ot) s_sun[k].on = 0;
        NativePool *pl = &s_np[k];
        if (pl->ot == base) {
            pl->lists = pl->count = pl->ground = 0;
            vut_clear(pl);
        }
    }
    for (int k = 0; k < FAR_SLOTS; ++k)
        if (((s_far[k].node - ot) & 0xFFFFFFu) < 4096u * 4u)
            s_far[k].lists = 0;
}

void display_begin_world(uint32_t ot, uint32_t buf)
{
    static uint32_t previous[2], valid;
    const uint32_t bit = 1u << buf;
#ifdef AC3_GS
    void gsb_acquire_picture(uint32_t);
    gsb_acquire_picture(bit);
#endif
    if ((valid & bit) && previous[buf] != ot) forget_world(previous[buf]);
    forget_world(ot);
    /* A reused guest address may move to the other arena after a restart. */
    if (previous[buf ^ 1] == ot) valid &= ~(1u << (buf ^ 1));
    previous[buf] = ot;
    valid |= bit;
}
