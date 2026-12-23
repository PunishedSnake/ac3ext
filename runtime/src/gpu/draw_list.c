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
static void dl_draw_packets(NativePool *pl, uint32_t p, uint32_t last)
{
    (void)last;
    for (int guard = 0; guard < 8192; ++guard) {
        uint32_t e;
        const int t = dl_find(p, &e);
        if (t >= 0) { dl_draw_table(pl, (uint32_t)t, e); return; }   /* (a chain that leads into a table) */
        const uint32_t tag = ((const uint32_t *)g_ram)[(p & 0x1FFFFC) >> 2];
        draw_packet(p, tag >> 24);
        if (tag & 0x800000u) return;
        p = tag & 0xFFFFFF;
    }
    static int told;
    if (told++ < 8) rt_log("draw list: a packet chain to %06X has no end\n", (unsigned)last);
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
            draw_records(it->a, it->count);
        } else if (it->kind == DI_PACKETS) dl_draw_packets(pl, it->a, it->b);
        else dl_draw_table(pl, it->count, it->a);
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
