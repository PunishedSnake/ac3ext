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
/* ---- widescreen HUD ----
 * The game (draw_passes) names the ordering-table entry where its HUD starts
 * and the screen rectangle; everything the GPU draws from that entry to the
 * end of the list is squeezed horizontally into the middle of the screen by
 * the GS backend, so the HUD keeps its 4:3 shape on a 16:9 picture. The hint
 * lapses after a few lists without it (menus reuse the same memory). */
static uint32_t s_hud_ot[2];
static int s_hud_x, s_hud_y, s_hud_w, s_hud_h, s_hud_squeeze, s_hud_lists, s_in_hud;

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
 * after the sky, before the game's terrain). Two lists, one per frame
 * buffer; each lapses like the HUD hint. */
static struct { uint32_t node; const uint32_t *words; uint32_t count; int lists; } s_far[2];
static int s_hooks;            /* any of the hooks below may be active */

void display_far_list(uint32_t ot_entry, const uint32_t *words, uint32_t count)
{
    int k = s_far[0].node == ot_entry ? 0 : s_far[1].node == ot_entry ? 1 : (s_far[0].lists <= s_far[1].lists ? 0 : 1);
    s_far[k].node = ot_entry; s_far[k].words = words; s_far[k].count = count; s_far[k].lists = 3;
    s_hooks = 1;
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
        for (uint32_t k = 0; k < len; k++) s_cmd[k] = w[i + 1 + k];
        s_cmd_need = (int)len; s_cmd_len = (int)len;
        gsb_set_fade((int)fade);
        exec_gp0();
        s_cmd_len = 0;
        i += 1 + len;
    }
    gsb_set_fade(0);
}

/* ---- native polygons ----
 * Terrain polygons in the native build arrive here as command words for an
 * entry of the world's ordering table (display_native_poly) instead of guest
 * packets. They are drawn when the list walk reaches that entry, in one batch
 * per entry (gsb_native_polys). Two pools, one per ordering-table buffer; a
 * pool is emptied when its list has been drawn. */
int g_native_polys = 1;
int g_gs_zsort;                 /* experimental: whole-frame texture sort with the Z buffer */
#define NP_MAX 16384
typedef struct { uint32_t ot; int lists, count, drawn, world; uint16_t head[4096]; uint8_t done[NP_MAX]; NativePoly p[NP_MAX]; } NativePool;
static NativePool s_np[2];

void display_native_poly(uint32_t ot, uint32_t slot, const uint32_t *words, uint32_t n, const uint16_t *frac, int32_t depth, uint32_t fade,
                         const uint16_t *vz, uint32_t band)
{
    ot &= 0xFFFFFF;
    int k = s_np[0].ot == ot ? 0 : s_np[1].ot == ot ? 1 : (s_np[0].lists <= s_np[1].lists ? 0 : 1);
    NativePool *pl = &s_np[k];
    if (pl->ot != ot || pl->drawn) {
        pl->ot = ot; pl->count = 0; pl->drawn = 0; pl->world = 0;
        memset(pl->head, 0, sizeof pl->head);
        memset(pl->done, 0, sizeof pl->done);
    }
    pl->lists = 3;
    if (pl->count >= NP_MAX || slot >= 4096 || n > 12) return;
    NativePoly *q = &pl->p[pl->count];
    q->n = (uint8_t)n;
    for (uint32_t i = 0; i < n; i++) q->w[i] = words[i];
    for (int i = 0; i < 4; i++) q->frac[i] = (uint8_t)frac[i];
    q->fvalid = (frac[0] & frac[1] & frac[2] & frac[3] & 0x100) != 0;
    q->depth = depth;
    q->fade = (uint8_t)fade;
    q->band = (uint8_t)band;
    for (int i = 0; i < 4; i++) q->vz[i] = vz ? vz[i] : 0;
    q->next = pl->head[slot];
    pl->head[slot] = (uint16_t)(++pl->count);
    s_hooks = 1;
}

static void native_node(NativePool *pl, uint32_t addr)
{
    const uint32_t slot = (addr - pl->ot) >> 2;
    if (slot >= 4096 || !pl->head[slot]) return;
#ifdef AC3_GS
    gsb_native_polys(&s_rs, pl->p, pl->head[slot], pl->done);
#endif
    pl->head[slot] = 0;
    pl->drawn = 1;
}

static uint32_t s_hook_lo, s_hook_span;   /* every hooked entry is in [lo, lo + span] */
static void hooks_range(void)
{
    uint32_t a[8] = { s_hud_ot[0], s_hud_ot[1], s_far[0].node, s_far[1].node,
                      s_np[0].count ? s_np[0].ot : 0, s_np[0].count ? s_np[0].ot + 4 * 4095 : 0,
                      s_np[1].count ? s_np[1].ot : 0, s_np[1].count ? s_np[1].ot + 4 * 4095 : 0 }, lo = 0xFFFFFF, hi = 0;
    for (int i = 0; i < 8; i++) if (a[i]) { if (a[i] < lo) lo = a[i]; if (a[i] > hi) hi = a[i]; }
    s_hook_lo = lo; s_hook_span = hi >= lo ? hi - lo : 0;
}

static inline void hud_node(uint32_t addr)
{
    addr &= 0xFFFFFF;
    if (addr - s_hook_lo > s_hook_span) return;
    for (int k = 0; k < 2; k++)
        if (s_np[k].count && addr - s_np[k].ot < 4 * 4096) {
            /* the 3D world starts after the sky (entry 4094 of this table) */
            if (addr - s_np[k].ot <= 4 * 4093 && !s_in_hud) {
                gsb_set_world_z(1);
#ifdef AC3_GS
                /* (off: the city's ground decals lie on their base polygons and
                 * rely on being drawn after them; sorting the whole frame by
                 * texture puts some first. Needs per-layer depth bias first.) */
                if (g_gs_zsort && !s_np[k].world && gsb_world_z() && !s_cmd_len) {   /* the opaque batch, sorted by texture */
                    s_np[k].world = 1;
                    gsb_native_world(&s_rs, s_np[k].p, s_np[k].count, s_np[k].done);
                }
#endif
            }
            if (!s_cmd_len) native_node(&s_np[k], addr);
        }
    if (s_hud_lists && (addr == s_hud_ot[0] || addr == s_hud_ot[1])) { s_in_hud = 1; gsb_set_world_z(0); }
    for (int k = 0; k < 2; k++)
        if (s_far[k].lists && addr == s_far[k].node && s_far[k].count && !s_cmd_len) run_far(s_far[k].words, s_far[k].count);
}
