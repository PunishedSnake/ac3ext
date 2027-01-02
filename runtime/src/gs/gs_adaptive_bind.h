/* Included by gs_imgcache.c after imgc_upload. Compact rectangles use
 * the ordinary image arena, transfer and retirement rules. No registry
 * lookup, rectangle search or image eviction pass on a draw. */
static int adaptive_space(int blocks)
{
    int vacant = -1, stale = -1, cold = -1;
    for (int i = 0; i < TEXC_SLOTS; ++i) {
        const TexSlot *s = &s_slots[i];
        if ((pinned_slots >> i) & 1) continue;
        if (!s->valid) {
            if (vacant < 0) vacant = i;
        } else if (s->tpx == -2) {
            for (int j = 0; j < TEXC_SLOT_BLKS; j += blocks) {
                const int off = i*TEXC_SLOT_BLKS + j;
                /* A 32-block region below 96 is either empty or owned
                 * throughout. The last region also holds L2/L3 starts.
                 * Only a record starting at off can be a cold victim. */
                const int owner = imgc_owner(off);
                if (!owner) {
                    if (blocks == 64 && imgc_owner(off+32)) continue;
                    if (j + blocks == TEXC_SLOT_BLKS) {
                        const int base = i*TEXC_SLOT_BLKS;
                        if (imgc_owner(base+104) || imgc_owner(base+112) ||
                            imgc_owner(base+120) || imgc_owner(base+122) ||
                            imgc_owner(base+124)) continue;
                    }
                    return off;
                }
                /* Only an entire cold compact entry of the same size.
                 * Never move a mip chain or split a larger allocation. */
                const int id = owner - 1;
                const ImgEnt *g = &s_imgc[id];
                if (g->depth != 8 && g->off == off && (1 << g->order) == blocks &&
                    s_img_frame - g->frame > 2 && (cold < 0 || g->used < s_imgc[cold].used)) cold = id;
            }
        } else if (s->tpx >= 0 && !s->depth && s->used < s_clut_frame) {
            const int k = adaptive_key(s->tpx,s->tpy,s->depth);
            if (k >= 0 && !s_adapt[k].cooldown &&
                (stale < 0 || s->used < s_slots[stale].used)) stale = i;
        }
    }
    if (vacant < 0 && cold >= 0) {
        const int off = s_imgc[cold].off;
        imgc_free(&s_imgc[cold]);
        return off;
    }
    if (vacant < 0) vacant = stale;
    if (vacant < 0) return -1;
    TexSlot *s = &s_slots[vacant];
    if (s->valid) {
        world_reuses(s->used, SPOILT_SLOT);
        adaptive_evict(s);
    }
    ++s_page_epoch;
    for (int m = 0; m < TMEMO_N; ++m)
        if (s_tmemos[m].slot == vacant) s_tmemos[m].valid = 0;
    *s = (TexSlot){ .valid=1, .head=vacant, .tpx=-2, .tpy=-2 };
    owner_fill(vacant*TEXC_SLOT_BLKS, TEXC_SLOT_BLKS, 0);
    return vacant*TEXC_SLOT_BLKS;
}

static int adaptive_bind(AdaptivePage *a, const PrimState *p, uint64_t page_tex0,
                         TexRepUse *out, uint64_t *clamp)
{
    const int d = p->depth, w = 32 << d;
    const int x = p->tpx + (a->quadrant & 1)*w, y = p->tpy + (a->quadrant >> 1)*128;
    int e = (int)a->entry - 1;
    ImgEnt *g = e >= 0 ? &s_imgc[e] : NULL;
    if (g && g->valid && g->gen == a->gen && g->depth == d && g->x == x &&
        g->y == y && g->w == w && g->h == 128) {
        ++s_adaptive.stats.hits;
    } else {
        /* Bound attempts including failures. Do not trade a full hit for
         * a second copy, or an active material record for a compact one. */
        if (s_adaptive.pressure < HY_PRESSURE) { ++s_adaptive.stats.quiet; goto full; }
        if (s_adaptive.admissions >= HY_BUDGET) { ++s_adaptive.stats.quota; goto full; }
        ++s_adaptive.admissions;
        for (int i = 0; i < TEXC_SLOTS; ++i) {
            const TexSlot *s = &s_slots[i];
            if (s->valid && s->tpx == p->tpx && s->tpy == p->tpy && s->depth == d) {
                ++s_adaptive.stats.full_hit;
                goto full;
            }
        }
        const int off = adaptive_space(32 << d);
        if (off < 0) { ++s_adaptive.stats.no_space; goto full; }
        e = imgc_id(off);
        g = &s_imgc[e];
        const uint16_t gen = g->gen + 1;
        *g = (ImgEnt){ .x=x, .y=y, .w=w, .h=128, .depth=d, .valid=1, .order=5+d,
                       .tbw=2, .off=off, .gen=gen };
        owner_fill(off, 32 << d, e+1);
        /* Subscribing to these versions ends mark_drawn's coalescing
         * interval just as in page_version. The next write must be seen. */
        for (int j = 0; j < 2; ++j) {
            const int t = a->tile + j*16;
            s_marked.word[t >> 5] &= ~(1u << (t & 31));
        }
        imgc_upload(g);
        a->entry = e+1;
        a->gen = gen;
        ++s_adaptive.stats.loads;
        s_adaptive.stats.bytes += 8192u << d;
    }
    g->frame = s_img_frame;       /* imgc_free invalidates same-frame SSAA replay */
    g->used = ++s_use_clock;
    s_slots[g->off / TEXC_SLOT_BLKS].used = g->used;
    out->u0 = (a->quadrant & 1)*128;
    out->v0 = (a->quadrant >> 1)*128;
    out->scale = 1;
    out->levels = 0;
    out->tw_log = out->th_log = 7;
    const uint64_t mask = (1ull << 34) - 1;
    const int psm = d ? GS_PSM_8 : GS_PSM_4;
    out->tex0 = (page_tex0 & ~mask) |
        (GS_SET_TEX0((TEXC_BLOCK0+g->off), 2, psm, 7, 7, 0, 0, 0, 0, 0, 0, 0) & mask);
    *clamp = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    return 1;
full:
    ++s_adaptive.stats.busy;
    adaptive_pin(a);
    return 0;
}

#ifdef AC3_TEST_SCRIPT
/* Compare the resolved compact source with the full-page address,
 * independently of the coverage mask. Every filter tap must still name
 * the same VRAM word and packed texel, using the same palette. */
static int adaptive_check(AdaptivePage *a, const PrimState *p, const int *u, const int *v,
                          int n, const TexRepUse *use, uint64_t page_tex0)
{
    const ImgEnt *g = &s_imgc[a->entry-1];
    const int per = imgc_per(p->depth);
    int ok = (use->tex0 >> 34) == (page_tex0 >> 34) &&
             (use->tex0 & 0x3fff) == (unsigned)(TEXC_BLOCK0+g->off) &&
             (use->tex0 >> 14 & 63) == g->tbw && adaptive_current(a);
    for (int i = 0; i < n && ok; ++i) {
        const int x = u[i] - use->u0, y = v[i] - use->v0;
        ok = x >= 1 && x+1 < g->w*per && y >= 1 && y+1 < g->h &&
             p->tpx*per + u[i] == g->x*per + x && p->tpy + v[i] == g->y + y;
    }
    for (int b = 0; b < (1 << g->order) && ok; ++b)
        ok = imgc_owner(g->off+b) == a->entry;
    ++s_adaptive.stats.checked;
    if (!ok) {
        if (!s_adaptive.stats.bad++) rt_log("gs check: adaptive source mismatch at %d,%d depth %d\\n", p->tpx, p->tpy, p->depth);
        adaptive_pin(a);
    }
    return ok;
}
#endif
