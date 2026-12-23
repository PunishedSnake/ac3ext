/*
 * draw_list.c - part of the GPU front end (runtime/src/gpu.c): a picture's
 * tables (draw_tables.c) drawn.
 *
 * Compiled as part of gpu.c (shares its private state); not built on its own.
 */

/* the chain head for the world's waiting polygons: at entry slot + 1 of the
 * table (their base: its second entry) as it stands now, or at a node of an
 * aircraft's table. NULL: the pool's own */
static uint16_t *dl_polys(uint32_t ot, uint32_t slot)
{
    if (!s_dl.open || ot != s_dl.ot + 4 || slot >= DL_WORLD - 1) return NULL;
    dl_use(slot + 1);
    const uint16_t top = s_dl.world[slot + 1];
    return top ? &s_dl.item[top - 1].polys : NULL;
}
/* polygons were added to the pool's own chain at slot, the list being drawn */
static void dl_slot_used(uint32_t ot, uint32_t slot)
{
    if (ot == s_dl.ot + 4 && slot < DL_WORLD - 1) dl_use(slot + 1);
}
static uint16_t *dl_table_polys(uint32_t node)
{
    uint32_t e;
    const int t = dl_find(node & 0xFFFFFF, &e);
    return t >= 0 && t < DL_TABLES ? &s_dl.polys[s_dl.table[t].at + e] : NULL;
}

static void dl_draw_polys(NativePool *pl, uint16_t *polys)
{
    if (!*polys || !pl) return;
#ifdef AC3_GS
    gsb_native_polys(&s_rs, pl->p, *polys, pl->done);
#endif
    *polys = 0;
}
static void dl_draw_table(NativePool *pl, uint32_t t, uint32_t from);

/* ---- what lies over the world ----
 * With pictures between the game's (gs/gs_between.c) the player's aircraft
 * and all that comes after the world are drawn twice: once over the world,
 * once over the world turned a little further. The records are noted as they
 * are drawn, the aircraft's table waits for the end of the world. */
#define OVER_RUNS 256
static struct {
    int on;                             /* the world is complete, runs are noted */
    uint32_t n, lost;
    struct { uint32_t at, n; } run[OVER_RUNS];
    int table, slot;                    /* the aircraft's (-1: none) and the world's entry it was at */
    NativePool *pl;
    struct OverState { RasterState rs; uint32_t reg[6]; } world, end;   /* the drawing state at that entry and at the end of the world */
} s_over = { .table = -1 };

static void over_keep(struct OverState *s)
{
    s->rs = s_rs;
    s->reg[0] = s_texpage; s->reg[1] = s_tex_window; s->reg[2] = s_draw_area_tl;
    s->reg[3] = s_draw_area_br; s->reg[4] = s_draw_offset; s->reg[5] = s_mask_bits;
}
static void over_restore(const struct OverState *s)
{
    for (int i = 0; i < 6; ++i) apply_draw_state((GsDrawState){ (GsDrawRegister)i, s->reg[i] });
    s_rs = s->rs;
}

/* the aircraft, in the world's space and depth; last: not again */
static void over_aircraft(int last)
{
    if (s_over.table < 0) return;
    const DrawTable *t = &s_dl.table[s_over.table];
    uint16_t head[64], polys[64], item_polys[128];
    const uint32_t n = t->n < 64 ? t->n : 64;
    uint32_t items = 0;
    if (!last) {
        memcpy(head, &s_dl.head[t->at], n * sizeof *head);
        memcpy(polys, &s_dl.polys[t->at], n * sizeof *polys);
        for (uint32_t e = 0; e < n; ++e)
            for (uint32_t i = head[e]; i && items < 128; i = s_dl.item[i - 1].next) item_polys[items++] = s_dl.item[i - 1].polys;
    }
    s_in_hud = 0; s_world_on = 1;
    over_restore(&s_over.world);
    gsb_set_world_z(last ? 2 : 1); gsb_set_entry(s_over.slot);
    dl_draw_table(s_over.pl, (uint32_t)s_over.table, n - 1);
    gsb_set_world_z(0); gsb_set_entry(-1);
    s_in_hud = 1; s_world_on = 0;
    if (last) return;
    memcpy(&s_dl.head[t->at], head, n * sizeof *head);
    memcpy(&s_dl.polys[t->at], polys, n * sizeof *polys);
    s_dl.live += items;
    items = 0;
    for (uint32_t e = 0; e < n; ++e) {
        for (uint32_t i = polys[e]; i; i = s_over.pl->p[i - 1].next) s_over.pl->done[i - 1] = 0;
        for (uint32_t i = head[e]; i && items < 128; i = s_dl.item[i - 1].next) {
            s_dl.item[i - 1].polys = item_polys[items++];
            for (uint32_t k = s_dl.item[i - 1].polys; k; k = s_over.pl->p[k - 1].next) s_over.pl->done[k - 1] = 0;
        }
    }
}
static void over_begin(void)
{
    if (!gsb_mid_on()) return;
    gsb_mid_world_done();
    s_over.n = 0; s_over.on = 1;
    over_keep(&s_over.end);
    over_aircraft(0);
    over_restore(&s_over.end);
}
static void over_end(void)
{
    if (!gsb_mid_on()) { s_over.on = 0; s_over.table = -1; return; }
    if (!s_over.on && s_over.table >= 0) over_begin();      /* (a world without a HUD) */
    const int again = s_over.on && !s_over.lost;
    s_over.on = 0;
    if (gsb_mid_end(again)) {
        over_aircraft(1);
        over_restore(&s_over.end);
        for (uint32_t i = 0; i < s_over.n; ++i) draw_records(s_over.run[i].at, s_over.run[i].n);
        gsb_mid_end(0);
    } else if (s_over.table >= 0) {                         /* (its items were kept for it) */
        const DrawTable *t = &s_dl.table[s_over.table];
        for (uint32_t e = 0; e < t->n; ++e) dl_forget(&s_dl.head[t->at + e]);
    }
    s_over.table = -1; s_over.lost = 0;
}
static inline void over_note(uint32_t at, uint32_t n)
{
    if (!s_over.on || s_world_on) return;                   /* (the aircraft's own come with its table) */
    if (s_over.n == OVER_RUNS) { ++s_over.lost; return; }
    s_over.run[s_over.n].at = at; s_over.run[s_over.n++].n = n;
}
static void dl_draw_items(NativePool *pl, uint16_t *head)
{
    const uint32_t first = *head;
    *head = 0;
    for (uint32_t i = first; i; i = s_dl.item[i - 1].next) {
        DrawItem *it = &s_dl.item[i - 1];
        --s_dl.live;
        dl_draw_polys(pl, &it->polys);
        if (it->kind == DI_RECORDS) {
            WALK_TRACE("records %u x%u", (unsigned)it->a, it->count);
            over_note(it->a, it->count);
            draw_records(it->a, it->count);
        } else if (it->count < DL_TABLES && s_dl.table[it->count].over && s_world_on && s_over.table < 0 && gsb_mid_on()) {
            s_over.table = it->count; s_over.slot = s_world_slot; s_over.pl = pl;
            over_keep(&s_over.world);
        } else dl_draw_table(pl, it->count, it->a);
    }
}

static void draw_world(void)
{
    s_dl.built = s_dl.open = 0;
    WALK_TRACE("the world at %06X", (unsigned)s_dl.ot);
    NativePool *pl = NULL;
    for (int k = 0; k < 2; k++) if (s_np[k].ot == s_dl.ot + 4 && pool_busy(&s_np[k])) pl = &s_np[k];
    dl_use(0);                          /* the HUD's entry: the world ends there */
    if (pl) dl_use(4094);               /* the world begins, whatever is in it */
    for (int k = 0; k < FAR_SLOTS; k++) {
        const uint32_t off = s_far[k].node - s_dl.ot;
        if (s_far[k].lists && off < 4 * DL_WORLD) dl_use(off >> 2);
    }
    for (int w = DL_WORLD / 32 - 1; w >= 0; --w)
        while (s_dl.used[w]) {          /* (read again: a tile that VU1 does not take adds polygons below) */
            const uint32_t bit = 31 - (uint32_t)ac3_clz_nonzero(s_dl.used[w]), e = 32 * (uint32_t)w + bit;
            const uint32_t at = s_dl.ot + 4 * e;
            s_dl.used[w] &= ~(1u << bit);
            int world_entry = 0;
            if (pl && e && pool_busy(pl)) world_entry = world_hooks(pl, (int)e - 1, at, s_dl.world[e] != 0);
            if (s_hud_lists && (at == s_hud_ot[0] || at == s_hud_ot[1])) leave_world(at);
            if (!world_entry) far_node(at);
            if (s_dl.world[e]) dl_draw_items(pl, &s_dl.world[e]);
        }
    vut_finish();
}

/* table t from its entry `from` down */
static void dl_draw_table(NativePool *pl, uint32_t t, uint32_t from)
{
    if (t >= DL_TABLES) { if (s_dl.built) draw_world(); return; }
    const uint32_t at = s_dl.table[t].at;
    for (int e = (int)from; e >= 0; --e) {
        dl_draw_polys(pl, &s_dl.polys[at + (uint32_t)e]);
        if (s_dl.head[at + (uint32_t)e]) dl_draw_items(pl, &s_dl.head[at + (uint32_t)e]);
    }
}

/* The table with the entry at addr, from there down (the game's DrawOTag). */
void gpu_draw_table(uint32_t addr)
{
    ZONE(Z_GPU_LIST);
    uint32_t e;
    const int t = dl_find(addr & 0xFFFFFF, &e);
    lists_begin();
    if (t >= 0) dl_draw_table(NULL, (uint32_t)t, e);
    else {
        static int told;
        if (told++ < 8) rt_log("draw list: no table at %06X\n", (unsigned)(addr & 0xFFFFFF));
    }
    if (s_gr_pos > g_gr_peak) g_gr_peak = s_gr_pos;
    if (s_dl.n > g_dl_peak) g_dl_peak = s_dl.n;
    over_end();
    /* everything linked is drawn: room for what the same picture draws next (a film's own table) */
    if (!s_dl.live) { s_dl.n = 0; gr_drop(0); }
    gte_subpixel_frame();
#if defined(AC3_TEST_SCRIPT) && defined(AC3_GS)
    debug_vram_dumps();
#endif
}

/* The records from start on, now, and gone (the boot menu). */
void gpu_draw_now(uint32_t start)
{
    lists_begin();
    draw_records(start, s_gr_pos - start);
    gr_drop(start);
}
