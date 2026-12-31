/*
 * gs/gs_vu1_far.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * The far terrain rings (view distance option) on VU1
 * (runtime/src/vu/vu1_far.vsm). game/logic far_terrain.c picks the tiles
 * and hands over each one's model and view-space origin (ac3/far_vu.h);
 * per tile VU1 transforms and projects the vertices in place, then draws
 * the quads in chunks of 24: back faces, vertices it cannot draw and quads
 * wholly past the far end are dropped there, and the depth cue (the GTE's,
 * from the quad's cue vertex), the fade alpha, Z and perspective ST are
 * VU1's. The EE copies the tile's words into the stream and notes each
 * quad's material (texture page, palette, kind: at most 8 a frame, each in
 * an opaque and a fading version). A material carries HD ground (the page
 * at 2x, gs_texrep.c) and the page's smaller levels (MIPMAPS, gs_imgcache.c):
 * the GS picks the level from depth (a tile's texel density is the same
 * everywhere: K once a frame).
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#include "ac3/far_vu.h"

static int s_vuf_near;                   /* these are the near ground's tiles (TERRAIN DRAW VU1) */
static int s_vuf_dblk = -1;               /* GROUND DETAIL's texture for this batch, -1: none */
static int s_vuf_plain;                  /* (of the second terrain view: no ground detail) */
void gsb_vu_far_near(int near) { s_vuf_near = near != 0; s_vuf_plain = near == 2; }

#define VUF_CONSTS 13
#define VUF_MAT0   13
#define VUF_MATS   FAR_VU_MATS                           /* (x 2: opaque, fading) */
#define VUF_MATQ   8                           /* qwords a material: A+D tag, 2 or 6 registers, the quad tag */
#define VUF_VTX    141
#define VUF_QUADS  397
#define VUF_CHUNK  24                          /* (output from 613: 13 qwords a quad, EOP tags) */
#define VUF_CHUNK_D 12                         /* with GROUND DETAIL: 26 qwords a quad; its tag and k at 600 */

/* Mode 2 leaves the transformed vertices in place for mode 1. Both
 * chunk sizes keep the next REF aligned. V4-8 expands one word per
 * vector, including up to three words of tail padding. */
_Static_assert(VUF_VTX + 256 <= VUF_QUADS, "vertex overlap");
_Static_assert(VUF_QUADS + ((VUF_CHUNK * FAR_VU_QUAD_WORDS + 3) & ~3) <= 613, "quad overlap");
_Static_assert(VUF_QUADS + ((VUF_CHUNK_D * FAR_VU_QUAD_WORDS + 3) & ~3) <= 600, "detail overlap");
_Static_assert(613 + VUF_CHUNK * 14 <= 1024 && 613 + VUF_CHUNK_D * 27 <= 1024, "strip overflow");
int g_vu_small_groups = 1;
int g_vu_wide_groups = 1;
int g_vu_near_grid = 1;
int g_vu_far_first_chunk = 1;
int g_vu_far_banks = 1;
int g_far_mmi_tags = 1;
int g_far_tight_bounds = 1;
/* Keep VU IDs stable while skipping unused page, palette and mip work. */
static inline unsigned vuf_used(const FarVuTile *tiles, int n, unsigned nm)
{
    const unsigned all = (1u << nm) - 1u;
    unsigned mask = 0;
    for (int i = 0; i < n && mask != all; ++i) {
        if (!tiles[i].material_mask) return all;
        mask |= tiles[i].material_mask;
    }
    return mask && !(mask & ~all) ? mask : all;
}
/* For a fade-only batch the fading table lives at offset zero. */
static inline unsigned vuf_tables(const FarVuTile *tiles, int n, int *clips)
{
    unsigned mask = 0, clip = 0;
    for (int i = 0; i < n; ++i) { mask |= tiles[i].fade ? 2u : 1u; clip |= tiles[i].clip; }
    *clips = (int)clip;
    return mask;
}
static inline int vuf_shared(unsigned live, unsigned tables, const uint8_t *op,
                             const uint64_t *mip, const uint64_t *tex1)
{
    if (!live || tables == 3) return -1;
    int lead = -1;
    for (int m = 0; live; ++m, live >>= 1) {
        if (!(live & 1)) continue;
        if (lead < 0) lead = m;
        if ((op[m] & 2) || mip[m] != mip[lead] || tex1[m] != tex1[lead]) return -1;
    }
    return lead;
}

/* A batch with tiles that fade out and tiles that do not: all of it is drawn
 * with the fading materials. A tile short of the fade has alpha FFh from the
 * same ramp: it covers what is behind to 127/128. One material table then,
 * not two, and one blend for all of it. */
static int s_vuf_blend;                  /* the batch being built is such a one */

/* A short pair shares input memory but uses separate PATH1 outputs.
 * Every pair starts behind FLUSH. The second launch needs only FLUSHE
 * because it cannot overwrite the first kick or change its materials. */
#define VUF_BANK 192u
_Static_assert(613 + 2 * VUF_BANK <= 1022, "VU output banks overlap clip constants");
static inline unsigned vuf_bank(int *pending, uint32_t first, uint32_t total, int detail)
{
    const int small = g_vu_far_banks && first && first == total && first <= VUF_BANK / (detail ? 27u : 14u);
    const int second = small && *pending;
    *pending = small && !second;
    return second ? VUF_BANK : 0;
}

static inline uint32_t vuf_first(const FarVuTile *tl, uint32_t chunk)
{
    /* A split run can start between qwords. Inline the first chunk
     * with mode 2, ending on a REF boundary for the rest (9 words/quad). */
    const uint32_t skew = ((uintptr_t)tl->quads & 15) >> 2;
    if (skew) return !g_vu_far_first_chunk ? 0 : tl->nq <= chunk ? tl->nq : chunk - skew;
    if (tl->nq <= chunk) return tl->nq;
    return g_vu_far_first_chunk ? chunk : 0;
}

/* Small tiles share one transform/draw launch. The output capacity is
 * unchanged. Keep origins above the vertex slice and below the quads. */
#define VUF_ORIGINS 350
_Static_assert(VUF_ORIGINS + VUF_CHUNK - 1 <= VUF_QUADS, "origin overlap");
/* The tiles around the camera: those with corners behind it or past the GS's
 * range go to a program of their own (vu1_clip.vsm), which places, lights
 * and textures a corner by the same operations and cuts the quads that leave
 * the range. So do those that reach across Z_MEET (near_vu_tile), whose quads
 * are cut where the two depth curves meet. The EE used to cut the ground here into patches in whole PS1
 * pixels, without GROUND DETAIL, mip levels or the filter's half texel: a
 * tile changed its look as it came near (AC3LOG 22 Dec 2026), at 2 to 3.5
 * ms a picture. Its constants lie over the last quads' place, so its
 * chunks are shorter. */
#define VUF_CLIP_AT 584
#define VUF_CHUNK_C 20
_Static_assert(VUF_QUADS + ((VUF_CHUNK_C * FAR_VU_QUAD_WORDS + 3) & ~3) <= VUF_CLIP_AT, "clip constants");
uint32_t g_clip_tiles, g_clip_quads;     /* (cumulative) */
/* c: the batch's constants, lim: the picture's bounds (VU 1022, 1023) */
static void vuf_clip_constants(float (*k)[4], const float (*c)[4], const float *lim)
{
    const float sx = c[0][3], sy = c[1][3], lo = 64.0f, hi = 65520.0f - 64.0f;   /* (four pixels inside the GS's range) */
    const float a = c[5][0] * sx, b = c[5][2] * sx + c[2][3], d = c[5][1] * sy, e = c[5][3] * sy + c[10][2];
    k[0][0] = a; k[0][1] = -a; k[0][2] = d; k[0][3] = -d;
    k[1][0] = b - lo; k[1][1] = hi - b; k[1][2] = e - lo; k[1][3] = hi - e;
    k[2][0] = b - lim[0]; k[2][1] = lim[4] - b; k[2][2] = e - lim[1]; k[2][3] = lim[5] - e;
    k[3][0] = sx; k[3][1] = sy; k[3][2] = c[2][3]; k[3][3] = c[10][2];
    k[4][0] = 0.5f; k[4][1] = 65520.0f; k[4][2] = 0.0f; k[4][3] = Z_MEET;
}

static int vuf_group(const FarVuTile *t, int n, uint32_t chunk, uint32_t *count)
{
    uint32_t total = t->nq, vertices = t->nv;
    int k = 1;
    /* Rebases fit in one byte because the whole group ends before 350.
     * Each tile retains its own origin, fade mode and vertex format. */
    if (g_vu_small_groups && !t->clip && t->nv && total && total < chunk &&
        (g_vu_wide_groups || (t->nv <= 24 && total <= 8))) {
        while (k < n && t[k].nv && !t[k].clip && (g_vu_wide_groups || t[k].nv == t->nv) && t[k].packed == t->packed &&
               (s_vuf_blend || (g_vu_table_order ? !t[k].fade == !t->fade : t[k].fade == t->fade)) &&
               t[k].nq && t[k].nq <= chunk - total &&
               vertices <= VUF_ORIGINS - VUF_VTX && t[k].nv <= VUF_ORIGINS - VUF_VTX - vertices) {
            vertices += t[k].nv;
            total += t[k++].nq;
        }
    }
    *count = total;
    return k;
}

/* Only the final tile in a joined group may need a remap. Local
 * material numbering is private to the immutable source model. */
static inline void vuf_apply_ids(uint32_t *end, const uint8_t *ids, uint32_t nq)
{
    uint32_t *q = end - nq * FAR_VU_QUAD_WORDS;
    for (uint32_t j = 0; j < nq; ++j, q += FAR_VU_QUAD_WORDS)
        q[8] = (q[8] & ~255u) | ids[j];
}

static uint32_t *vuf_rebase(uint32_t *out, const FarVuTile *tiles, int n)
{
    uint32_t base = 0;
    for (int i = 0; i < n; base += tiles[i++].nv) {
        const uint32_t *q = tiles[i].quads;
        for (uint32_t j = 0; j < tiles[i].nq; ++j, q += FAR_VU_QUAD_WORDS) {
            /* The nine-word stride only guarantees word alignment. Fuse
             * the two adjustments into the copy to avoid packet reads. */
            _Static_assert(FAR_VU_QUAD_WORDS == 9, "terrain quad layout");
            out[0] = q[0] + base * 0x01010101u;
            out[1] = q[1]; out[2] = q[2]; out[3] = q[3];
            out[4] = q[4]; out[5] = q[5]; out[6] = q[6];
            out[7] = q[7]; out[8] = q[8] + (base << 8);
            out += FAR_VU_QUAD_WORDS;
        }
    }
    return out;
}

#if defined(AC3_TEST_SCRIPT) && !defined(AC3_NO_GS_CHECK)
/* Validate the finished packet against the original quads, independently
 * of the ID plan. Inspect individual byte indices to detect any carry. */
static int vuf_check_remap(const FarVuFrame *f, const FarVuTile *tiles, int n,
                           const uint32_t *packet, uint32_t words)
{
    uint32_t base = 0;
    for (int i = 0; i < n; base += tiles[i++].nv) {
        const uint32_t *src = tiles[i].quads;
        for (uint32_t j = 0; j < tiles[i].nq; ++j, src += 9, packet += 9) {
            if (words < 9) return 0;
            words -= 9;
            for (int k = 0; k < 32; k += 8)
                if (((packet[0] >> k) & 255) != ((src[0] >> k) & 255) + base) return 0;
            if (memcmp(packet+1, src+1, 7 * sizeof *src)) return 0;
            const uint32_t id = packet[8] & 255;
            if ((packet[8] >> 8) != (src[8] >> 8) + base ||
                id >= f->nmat || id >= FAR_VU_MATS ||
                f->mat_key[id] != ((src[1] & 0xffff0000u) | (src[2] >> 16)) ||
                f->mat_op[id] != ((src[4] >> 24) & 3)) return 0;
        }
    }
    return words == 0;
}
#endif

void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n);

int gsb_vu_far_ready(void) { return s_world_z; }

/* Compare final GS words after page pinning, mip selection and CLUT
 * resolution. Identical addresses still execute TEX0 and reload the CLUT.
 * Never retain pointers into the DMA packet ring. */
static unsigned char s_vuf_last[2 * VUF_MATS * VUF_MATQ * 16] __attribute__((aligned(64)));
static int vuf_material_upload(const void *src, int count)
{
    unsigned char *last = s_vuf_last;
    /* Constants and materials share a contiguous UNPACK. Leave an
     * identical tail resident, including when a shorter table follows. */
    int sent = count;
    if (s_far_material_qw >= count) {
        while (sent > 0) {
            unsigned off = (sent - VUF_MATQ) * 16;
            if (memcmp(last + off, (const unsigned char *)src + off, VUF_MATQ * 16)) break;
            sent -= VUF_MATQ;
        }
    } else {
        s_far_material_qw = count;
    }
    if (sent) memcpy(last, src, sent * 16);
    return sent;
}

/* Track physical slots, including holes and a changing opaque/fade
 * boundary. 0 invalidates on other VU programs, positive counts denote
 * the legacy prefix path. Its shadow cannot be reused after sparse writes. */
int g_vu_sparse_materials = 1;
int g_vu_material_delta = 1;
/* Trim only the outer edges of existing UNPACK runs. The packet bound,
 * number of commands and the contents of every live VU slot are unchanged. */
static int s_vuf_trim;
static unsigned char s_vuf_lo[2*VUF_MATS], s_vuf_hi[2*VUF_MATS];
static unsigned vuf_material_delta(const void *src, unsigned live)
{
    static unsigned resident;
    if (s_far_material_qw != -1) resident = 0;
    s_far_material_qw = -1;
    unsigned dirty = 0;
    for (unsigned slot = 0; live; ++slot, live >>= 1) {
        if (!(live & 1u)) continue;
        const unsigned bit = 1u << slot, off = slot * VUF_MATQ * 16;
        const unsigned char *now = (const unsigned char *)src + off;
        if ((resident & bit) && !memcmp(s_vuf_last + off, now, VUF_MATQ * 16)) continue;
        if (s_vuf_trim) {
            unsigned lo=0, hi=VUF_MATQ;
            if (resident & bit) {
                /* A changed slot has at least one differing qword. */
                const unsigned char *old=s_vuf_last+off;
                if (slot && !(dirty & (bit>>1)))
                    while (lo+1<hi && !memcmp(old+16*lo,now+16*lo,16)) ++lo;
                while (hi>lo+1 && !memcmp(old+16*(hi-1),now+16*(hi-1),16)) --hi;
            }
            s_vuf_lo[slot]=lo;
            s_vuf_hi[slot]=hi;
        }
        memcpy(s_vuf_last + off, now, VUF_MATQ * 16);
        dirty |= bit;
    }
    resident |= dirty;
    return dirty;
}

/* A batch's constants and materials as VU1 has them (from qword 1 on), put
 * together here and then written into the packet in one go, without what VU1
 * still holds: the packet is only ever written (gs_core.c, packet_window). */
static qword s_vuf_head[1 + VUF_MAT0 + 2 * VUF_MATS * VUF_MATQ] __attribute__((aligned(64)));

/* Each skipped slot frees eight qwords and a new UNPACK costs one. */
static int vuf_pack(qword *b, const qword *head, int prefix, unsigned live)
{
    const int slots = live ? prefix / VUF_MATQ : 0;
    int first = 0;
    while (first < slots && (live & (1u << first))) ++first;
    int out = 1 + VUF_CONSTS + first * VUF_MATQ;
    if (s_vuf_trim && first) out-=VUF_MATQ-s_vuf_hi[first-1];
    vif_qword(b, VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(out - 1, 0));
    memcpy(b + 1, head + 1, (out - 1) * sizeof *b);
    while (first < slots) {
        while (first < slots && !(live & (1u << first))) ++first;
        if (first == slots) break;
        int end = first + 1;
        while (end < slots && (live & (1u << end))) ++end;
        const int skip=s_vuf_trim ? s_vuf_lo[first] : 0;
        const int tail=s_vuf_trim ? VUF_MATQ-s_vuf_hi[end-1] : 0;
        const int addr = VUF_MAT0 + first * VUF_MATQ + skip;
        const int n = (end - first) * VUF_MATQ - skip - tail;
        vif_qword(b + out++, VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(n, addr));
        memcpy(b + out, head + 1 + addr, n * sizeof *b);
        out += n;
        first = end;
    }
    return out;
}

/* Only float near tiles use ground detail. An origin is a cheap reject,
 * never proof. Check the depth of every input vertex before dropping the
 * multiply pass. A neutral source can still dither a CT16 destination. */
static int vuf_neutral(const FarVuFrame *f, const FarVuTile *tiles, int n,
                       float cut, int dither16)
{
    if (dither16 || tiles[0].o[2] <= cut) return 0;
#ifdef AC3_TERRAIN_DEMAND_H
    const int bounded = (ep_stats.stages & EP_BOUNDS) && demand_basis(f);
#endif
    for (int i = 0; i < n; ++i) {
        const FarVuTile *t = &tiles[i];
        if (t->packed || t->o[2] <= cut || !t->nv || t->nv > 256) return 0;
#ifdef AC3_TERRAIN_DEMAND_H
        if (bounded && t->radius && t->o[2] - demand_extent(t) > cut) {
            ++ep_stats.bound_hits;
            continue;
        }
        if (bounded) ++ep_stats.bound_scans;
#endif
        const float *v = (const float *)t->verts;
        for (uint32_t j = 0; j < t->nv; ++j, v += 4) {
            const float z = t->o[2] + (f->r[2][0]*v[0] + f->r[2][1]*v[1] + f->r[2][2]*v[2]);
            if (!(z > cut)) return 0;
        }
    }
    return 1;
}

/* A material's page, levels and level rule: the same for every batch of a
 * picture (the bands differ in the palette's address alone: gs_fogpal.c).
 * Found once a picture and kept until a page or level goes or changes
 * (s_page_epoch); one without its levels goes without them for the picture. */
int g_vuf_keep = 1;
int g_vu_table_order = 1;                /* far_vu.h */
static struct {
    uint32_t stamp, key;                /* (key: page, raw and blended bits, palette) */
    uint64_t tex0, mip, tex1, pins;     /* TEX0 without the palette's buffer; the slots they lie in */
} s_vuf_kept[128];
static uint32_t s_vuf_stamp;
static struct { uint32_t epoch; int dither, hr; RasterState rs; } s_vuf_state AC3_HOT;   /* (of the last batch; epoch: s_state_epoch at its end) */
static int vuf_keep_at(uint32_t key)
{
    const int h = (int)((tile_page_named(key) ? key >> 16 : key >> 22) + (key & 31) * 37) & 127;   /* (the palette's row; up to a dozen pages) */
    if (s_vuf_kept[h].key == key) return h;
    if (s_vuf_kept[h ^ 1].key == key || s_vuf_kept[h].stamp == s_vuf_stamp) return h ^ 1;
    return h;
}

static void vuf_batch(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n,
                      const uint8_t *tail_ids)
{
    if (n <= 0 || !gsb_vu_far_ready()) return;
    DBG_TRACE("far tiles %d (VU1)", n);
    ZONE(Z_G_VUF);
    /* the materials (the quads carry their ids) */
    int nm = (int)(f->nmat < VUF_MATS ? f->nmat : VUF_MATS);
    const uint32_t *key = f->mat_key;
    const uint8_t *op = f->mat_op;
    if (!nm) return;
    const unsigned live = tail_ids ? (1u << nm) - 1u : vuf_used(tiles, n, nm);
    while (!(live & (1u << (nm - 1)))) --nm;
    gsb_vu_close();
    s_in_native = 1;
    const int follows = s_vuf_state.epoch == s_state_epoch;
    gsb_set_filter(1);
    s_sq = 0;
    uint64_t texclut[VUF_MATS], tex0[VUF_MATS], alpha[VUF_MATS], zbuf[VUF_MATS], prim[VUF_MATS], mip[VUF_MATS], tex1[VUF_MATS];
    RasterState pages[VUF_MATS];
    unsigned own = 0;
    for (int m = 0; m < nm; ++m) {
        if (!(live & (1u << m))) continue;
        /* Only the four page fields and two CLUT coordinates are consumed. */
        if (tile_page_named(key[m])) {             /* a page of our own maps (gs_tile_pages.c) */
            own |= 1u << m;
            pages[m].tp_x = (int)(key[m] & (TILE_PAGES - 1)); pages[m].tp_y = 0; pages[m].tp_depth = TP_DEPTH; pages[m].semi_mode = 0;
            pages[m].clut_x = pages[m].clut_y = 0;
            continue;
        }
        gpu_set_texpage(&pages[m], key[m] & 0xffff);
        pages[m].clut_x = (int)((key[m] >> 16) & 63) * 16;
        pages[m].clut_y = (int)((key[m] >> 22) & 511);
    }
    {
        int m = 0;
        while (!(live & (1u << m))) ++m;
        const RasterState *r = &pages[m];
        const int semi = (op[m] & 2) != 0, raw = op[m] & 1;
        PrimState q = { 1, raw, semi, 1, 0, r->tp_x, r->tp_y, r->tp_depth, r->clut_x, r->clut_y, 0 };
        q.dither_ok = dither_now();
        /* (a batch right after another: the target, scissor, TEST and dither
         * are the last one's, the rest comes with the materials) */
        if (!follows || s_vuf_state.dither != q.dither_ok || s_vuf_state.hr != s_hr_draw ||
            words_differ(&s_vuf_state.rs, rs, sizeof *rs)) {
            apply_state(rs, &q, 0);
            if (s_hr_draw < 0) { s_in_native = 0; return; }
            mark_drawn(rs);
            s_vuf_state.rs = *rs; s_vuf_state.dither = q.dither_ok; s_vuf_state.hr = s_hr_draw;
        }
        z_apply(1);
        set_flag(GS_REG_PABE, 0, &s_pabe);   /* (fading texels are under 80h alpha) */
        texa_fade(1);                        /* (STP texels too: gs_core.c) */
    }
    int blocks[VUF_MATS];
    /* the mip level's K (1/16 units): see the materials below */
    static float s_kb_h = -1.0f;
    static int s_kb_sfy = -1, k_base;   /* (log2f is slow on the EE: worked out when h or the scale moves) */
    if (f->h != s_kb_h || s_sfy != s_kb_sfy) {
        s_kb_h = f->h; s_kb_sfy = s_sfy;
        k_base = (int)(-log2f(32.0f * f->h * ((float)s_sfy / 65536.0f)) * 16.0f);
    }
    s_rep_batch = s_rep_clock + 1;   /* (gs_texrep.c: 2x pages used from here on stay) */
    const int keeps = g_vuf_keep && !s_rep_slots;
    unsigned known = 0;
    uint8_t at[VUF_MATS] = { 0 };
    if (keeps) {
        static struct { uint32_t frame, epoch; int sfy; float h; uint64_t base; } now AC3_HOT;
        if (now.frame != s_img_frame || now.epoch != s_page_epoch || now.sfy != s_sfy || now.h != f->h || now.base != s_tex1_base) {
            now.frame = s_img_frame; now.epoch = s_page_epoch; now.sfy = s_sfy; now.h = f->h; now.base = s_tex1_base;
            if (!++s_vuf_stamp) ++s_vuf_stamp;
        }
        for (int m = 0; m < nm; m++) {
            if (!(live & (1u << m))) continue;
            const uint32_t mk = (key[m] & 0x7FFF3FFFu) | (uint32_t)(op[m] & 3) << 14;
            const __typeof__(s_vuf_kept[0]) *k = &s_vuf_kept[at[m] = (uint8_t)vuf_keep_at(mk)];
            if (k->key != mk || k->stamp != s_vuf_stamp) continue;
            /* Taken out here: one of this batch that is looked up below may
             * get this place (a wall had its neighbour's page for a picture). */
            mip[m] = k->mip; tex1[m] = k->tex1; tex0[m] = k->tex0;
            known |= 1u << m;
            pinned_slots |= k->pins;
        }
    }
    const unsigned find = live & ~known;
    int near_only = 0;
#ifdef AC3_TERRAIN_DEMAND_H
    if ((ep_stats.stages & EP_NEAR) && (find & ~own) && s_vuf_near && !s_rep_slots &&
        g_gs_mipmaps && g_mip_lanes && g_mip_shared && s_nmpl && k_base > -2047 && k_base < 2047)
        near_only = demand_near(f, tiles, n, s_sfy);
    /* Give the first pump the batch's whole visible request set. No
     * speculative page access, vote or extra pump. Exclude custom pages. */
    if (!near_only && (find & ~own) && s_mpl_first && s_mpl_pumped!=s_img_frame &&
        (ep_stats.stages & EP_PRIORITY) && (ep_stats.policy & EP_JOBS) &&
        g_gs_mipmaps && g_mip_lanes && g_mip_shared && !s_rep_slots && !demand_pressure()) {
        for (int m=0;m<nm;++m) {
            if (!(find & ~own & (1u<<m)) || pages[m].tp_depth) continue;
            const RasterState *r=&pages[m];
            const int li=mpl_find((r->tp_x>>6) | (r->tp_y>>8)<<4, r->clut_y<<6 | r->clut_x>>4);
            if (li>=0) demand_request((unsigned)li);
        }
    }
#endif
#ifdef AC3_NATIVE_PS2
    hw_stats.mats_kept += __builtin_popcount(known); hw_stats.mats_found += __builtin_popcount(find);
#endif
    /* Pin every page until the material table is complete, cache hits and
     * the slots of multi-slot pages included. */
    for (int size = 2; find && size >= 0; size--) {                /* (larger pages first: they need aligned runs) */
        for (int m = 0; m < nm; m++) {
            if (!(find & (1u << m))) continue;
            const RasterState *r = &pages[m];
            if (own >> m & 1) {
                if (size) continue;
                blocks[m] = tp_slot(r->tp_x);
                if (blocks[m] >= 0) pinned_slots |= tp_pin(blocks[m]);
                continue;
            }
            if ((r->tp_depth >= 2 ? 2 : r->tp_depth) != size) continue;
            /* Palette variants share the already pinned page. */
            int prior = 0;
            while (prior < m && (!(find & (1u << prior)) || pages[prior].tp_x != r->tp_x ||
                   pages[prior].tp_y != r->tp_y || pages[prior].tp_depth != r->tp_depth)) ++prior;
            if (prior < m) { blocks[m] = blocks[prior]; continue; }
            if (s_hybrid) adaptive_keep_full(r->tp_x, r->tp_y, r->tp_depth);
            blocks[m] = texture_slot(r->tp_x, r->tp_y, r->tp_depth);
            int slot = (blocks[m] - TEXC_BLOCK0) / TEXC_SLOT_BLKS;
            pinned_slots |= span_mask(r->tp_depth) << slot;
        }
    }
    for (int m = 0; m < nm; m++) {
        if (!(live & (1u << m))) continue;
        const RasterState *r = &pages[m];
        const int semi = (op[m] & 2) != 0, raw = op[m] & 1;
        __typeof__(s_vuf_kept[0]) *const k = &s_vuf_kept[at[m]];
        if (known & (1u << m)) {
            if (own >> m & 1) tex0[m] |= (uint64_t)tp_clut(key[m] >> 16, &texclut[m]) << 37;
            else if (r->tp_depth < 2) tex0[m] |= (uint64_t)clut_ref(r->clut_x, r->clut_y, r->tp_depth == 0 ? 16 : 256, &texclut[m]) << 37;
            else texclut[m] = s_texclut == ~0ull ? GS_SET_TEXCLUT(4, 0, 0) : s_texclut;
            goto registers;
        }
        const int blk = blocks[m];
        if (own >> m & 1) {
            mip[m] = 0;
            tex1[m] = s_tex1_base == ~0ull ? GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0) : s_tex1_base;
            const int cbp = tp_clut(key[m] >> 16, &texclut[m]), n = r->tp_x % 3;
            tex0[m] = GS_SET_TEX0(blk < 0 ? TEXC_BLOCK0 : blk, 4, GS_PSM_4, 8, 8, 1, raw, cbp, GS_PSM_16, 1, 0, 1);
            uint64_t pins = blk < 0 ? 0 : tp_pin(blk);
            const int lv = g_gs_mipmaps ? tp_slot(TP_LEVELS + r->tp_x / 3) : -1;
            if (lv >= 0) {
                pins |= tp_pin(lv);
                pinned_slots |= pins;
                mip[m] = GS_SET_MIPTBP1(lv + tp_level_block(n, 0), 2, lv + tp_level_block(n, 1), 2, lv + tp_level_block(n, 2), 2);
                const int ki = k_base < -2047 ? -2047 : k_base > 2047 ? 2047 : k_base, lin = (int)((tex1[m] >> 5) & 1);
                tex1[m] = GS_SET_TEX1(0, 3, lin, lin ? 5 : 2, 0, 0, (unsigned)ki & 0xFFF);
            }
            if (keeps) {
                k->stamp = s_vuf_stamp; k->key = (key[m] & 0x7FFF3FFFu) | (uint32_t)(op[m] & 3) << 14;
                k->tex0 = tex0[m] & ~(0x3FFFull << 37); k->mip = mip[m]; k->tex1 = tex1[m]; k->pins = pins;
            }
            goto registers;
        }
        uint64_t pins = span_mask(r->tp_depth >= 2 ? 2 : r->tp_depth) << ((blk - TEXC_BLOCK0) / TEXC_SLOT_BLKS);
        mip[m] = 0;
        tex1[m] = s_tex1_base == ~0ull ? GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0) : s_tex1_base;
        if (r->tp_depth >= 2) {
            tex0[m] = GS_SET_TEX0(blk, 4, GS_PSM_16, 8, 8, 1, raw, 0, 0, 0, 0, 0);
            texclut[m] = s_texclut == ~0ull ? GS_SET_TEXCLUT(4, 0, 0) : s_texclut;
        } else {
            const int cbp = clut_ref(r->clut_x, r->clut_y, r->tp_depth == 0 ? 16 : 256, &texclut[m]);
            tex0[m] = GS_SET_TEX0(blk, 4, r->tp_depth == 0 ? GS_PSM_4 : GS_PSM_8, 8, 8, 1, raw, cbp, GS_PSM_16, 1, 0, 1);
            if (r->tp_depth == 0) {
                /* HD ground: the page at 2x (gs_texrep.c); mipmaps: its smaller
                 * levels (gs_imgcache.c), the page itself level 1 under an HD one */
                const int hd = texrep_page(r->tp_x, r->tp_y);
                if (hd >= 0) tex0[m] = GS_SET_TEX0(hd, 8, GS_PSM_4, 9, 9, 1, raw, cbp, GS_PSM_16, 1, 0, 1);
#ifdef AC3_TERRAIN_DEMAND_H
                if (near_only && hd < 0) {
                    const int li = mpl_find((r->tp_x >> 6) | (r->tp_y >> 8) << 4,
                                            r->clut_y << 6 | r->clut_x >> 4);
                    if (li >= 0) {
                        ++ep_stats.near_only;
                        if (demand_enabled()) demand_request((unsigned)li);
                        /* No kept entry. A later distant batch using this
                         * same key must be free to bind its full chain. */
                        goto registers;
                    }
                }
#endif
                int b3[3];
                uint64_t used = 0;
                if (page_mips(r->tp_x, r->tp_y, r->clut_x, r->clut_y, b3, &used)) {
                    pinned_slots |= used;
                    pins |= used;
                    mip[m] = hd >= 0 ? GS_SET_MIPTBP1(blk, 4, b3[0], 2, b3[1], 2) : GS_SET_MIPTBP1(b3[0], 2, b3[1], 2, b3[2], 2);
                    /* the level: log2(texels per pixel) = log2(vz) - log2(32 h s) (a tile: 64 texels over 2048
                     * units; h: the projection, s: the target's scale), so K = -log2(32 h s), one more at 2x */
                    int ki = k_base + (hd >= 0 ? 16 : 0);
                    ki = ki < -2047 ? -2047 : ki > 2047 ? 2047 : ki;
                    const int lin = (int)((tex1[m] >> 5) & 1);
                    tex1[m] = GS_SET_TEX1(0, 3, lin, lin ? 5 : 2, 0, 0, (unsigned)ki & 0xFFF);
                }
            }
        }
        if (keeps) {
            /* (a page or level replaced on the way moved the epoch: the next batch looks again) */
            k->stamp = s_vuf_stamp; k->key = (key[m] & 0x7FFF3FFFu) | (uint32_t)(op[m] & 3) << 14;
            k->tex0 = tex0[m] & ~(0x3FFFull << 37); k->mip = mip[m]; k->tex1 = tex1[m]; k->pins = pins;
        }
    registers:
        alpha[m] = semi ? layer_alpha(r->semi_mode) : GS_SET_ALPHA(0, 1, 2, 1, 0x80);
        zbuf[m] = GS_SET_ZBUF(ZBUF_FBP, Z_PSM, (layer_zmode(1, semi) != 1));
        prim[m] = GS_SET_PRIM(4, 1, 1, 0, semi, 0, 0, 1, 0);   /* strip, gouraud, ST and Q, context 2 */
    }
#ifdef AC3_TERRAIN_DEMAND_H
    /* Include memoized bindings. Native tile pages, HD replacements and
     * independent palette chains have different level numbering or IDs. */
    if ((ep_mode & EP_LEVELS) && g_mip_lanes && g_gs_mipmaps &&
        g_mip_shared && s_nmpl && demand_ready()) {
        const uint32_t start = prof_now();
        unsigned range = 0;
        for (int m = 0; m < nm; ++m) {
            if (!(live & (1u << m)) || (own & (1u << m))) continue;
            const RasterState *r = &pages[m];
            if (r->tp_depth) continue;
            if (((tex0[m] >> 26) & 15) != 8) { ++ep_stats.untracked; continue; }
            const int li = mpl_find((r->tp_x >> 6) | (r->tp_y >> 8) << 4, r->clut_y << 6 | r->clut_x >> 4);
            if (li < 0) { ++ep_stats.untracked; continue; }
            if (!range) {
                range = near_only ? 1 : demand_range(f, tiles, n, s_sfy);
                if (range == 15) ++ep_stats.broad;
            }
            demand_record((unsigned)li, range, mip[m] != 0);
        }
        s_demand.ticks += prof_now() - start;
    }
#endif
    /* GROUND DETAIL on the near ground (gs_detail.c): context 1, and the
     * detail strip's tag and k for vu1_far.vsm (600, 601) */
    s_vuf_dblk = s_vuf_near && !s_vuf_plain ? detail_block() : -1;
    if (s_vuf_dblk >= 0) {
        const int k = detail_lod();
        if (g_detail_neutral && s_neutral_level < DETAIL_LEVELS &&
            vuf_neutral(f, tiles, n, s_detail_cut, s_dthe)) {
            s_vuf_dblk = -1;
#ifdef AC3_NATIVE_PS2
            ++hw_stats.detail_neutral;
#endif
        } else detail_context(s_vuf_dblk, k);
    }
    /* the frame's constants and materials (opaque m, fading nm + m) */
    pinned_slots = 0;
    if (f->fog) ad(GS_REG_FOGCOL, f->fogcol);   /* (only these quads set FGE) */
    int clips;
    unsigned tables = vuf_tables(tiles, n, &clips);
    s_vuf_blend = tables == 3 && g_vu_table_order;
    if (s_vuf_blend) tables = 2;
    /* A single opaque family can share the depth, blend and mip state.
     * Keep TEXCLUT + TEX0 paired even when their addresses repeat (CLD). */
    const int lead = vuf_shared(live, tables, op, mip, tex1);
    const int compact = lead >= 0;
    if (compact) {
        set_reg(GS_REG_MIPTBP1_2, mip[lead], &s_miptbp);
        set_reg(GS_REG_TEX1_2, tex1[lead], &s_tex1_2);
        set_reg(GS_REG_ALPHA_2, tables == 2 ? GS_SET_ALPHA(0, 1, 0, 1, 0) : alpha[lead], &s_alpha);
        /* z_apply(1) already enabled writes for every opaque material. */
    }
    close_direct();
    const int variants = tables == 3 ? 2 : 1;
    const int head_qw = VUF_CONSTS + VUF_MATQ * variants * nm;
    room(1 + head_qw);
    qword *const b = s_vuf_head;
    float (*c)[4] = (float (*)[4])&b[1];
    for (int i = 0; i < 3; i++) {   /* columns */
        c[i][0] = f->r[0][i]; c[i][1] = f->r[1][i]; c[i][2] = f->r[2][i]; c[i][3] = 0.0f;
    }
    c[3][0] = c[3][1] = c[3][2] = 0.0f; c[3][3] = 0.0f;
    memset(c[4], 0, 16);
    const float sx = (float)s_sfx / 65536.0f, sy = (float)s_sfy / 65536.0f;
    c[5][0] = f->h * f->squeeze * 16.0f * sx; c[5][1] = f->h * 16.0f * sy;
    c[5][2] = (f->ofx + (float)rs->off_x) * 16.0f * sx + 16384.0f;
    c[5][3] = (f->ofy + (float)rs->off_y) * 16.0f * sy + 16384.0f;
    /* VU0 fast_group truncates biased screen coordinates to sixteenths
     * before the GS path applies the draw offset and output scale.
     * Use the same grid at the subdivision boundary. Rotation only
     * consumes XYZ, leaving the W lanes free for the final conversion. */
    const int near_grid = s_vuf_near && g_vu_near_grid;
    if (near_grid) {
        c[5][0] = f->h * f->squeeze * 16.0f;
        c[5][1] = f->h * 16.0f;
        c[5][2] = (f->ofx + 2048.0f) * 16.0f;
        c[5][3] = (f->ofy + 2048.0f) * 16.0f;
        c[0][3] = sx;
        c[1][3] = sy;
        c[2][3] = 16384.0f + ((float)rs->off_x - 2048.0f) * 16.0f * sx;
    }
    for (int i = 0; i < 3; i++) c[6][i] = f->fog ? 0.0f : (float)f->fc[i] / 65536.0f;
    c[6][3] = f->fog ? 0.0f : 1.0f / 4096.0f;   /* (fog: the colours stay; ir0 is the vertices' F x 16) */
    c[7][0] = f->A; c[7][1] = f->qmax; c[7][2] = f->K1; c[7][3] = f->K0;
    c[8][0] = f->farthest > f->fade_from ? 256.0f / (f->farthest - f->fade_from) : 0.0f;
    c[8][1] = 0.0f; c[8][2] = 121.0f; c[8][3] = f->farthest;
    ((uint32_t *)c[8])[1] = s_vuf_dblk >= 0;   /* (GROUND DETAIL: a second strip a quad, gs_detail.c) */
    /* Z = min(c9.y + c9.x / vz, c11.z / vz), at most c11.w (gs_core.c, zval_sz) */
    /* (fog: XYZF2, whose Z sits 4 bits up: the Z constants x 16) */
    const float zk = f->fog ? 16.0f : 1.0f;
    /* Only bias the backdrop. Equal depths can reject near fragments
     * where the fogged XYZF2 and ordinary XYZ2 paths round differently. */
    c[9][0] = Z_B * zk; c[9][1] = Z_A * zk; c[9][2] = f->fog ? 4080.0f : 4096.0f; c[9][3] = 255.0f;
    c[10][0] = 65520.0f; c[10][1] = 65520.0f; c[10][2] = 0.0f; c[10][3] = -1.0f;
    if (near_grid) c[10][2] = 16384.0f + ((float)rs->off_y - 2048.0f) * 16.0f * sy;
    c[11][0] = 128.0f; c[11][1] = 1.0f / 256.0f; c[11][2] = (s_vuf_near ? Z_C : Z_C / Z_FAR_F) * zk; c[11][3] = Z_GROUND * zk;
    b[1 + 12].lo = GIF_TAG(0, 1, 0, 0, 0, 0); b[1 + 12].hi = 0;   /* EOP */
    const int delta = g_vu_sparse_materials && g_vu_material_delta;
    for (int table = 0; table < variants; table++)
        for (int m = 0; m < nm; m++) {
            qword *e = &b[1 + VUF_MAT0 + VUF_MATQ * (table * nm + m)];
            if (!(live & (1u << m))) {
                if (!delta) memset(e, 0, VUF_MATQ * sizeof *e);
                continue;
            }
            const int v = table || tables == 2;
            const int semi = (op[m] & 2) != 0;
            e[0].lo = GIF_TAG((compact ? 2 : 6), 1, 0, 0, 0, 1); e[0].hi = GIF_AD;
            e[1].lo = texclut[m]; e[1].hi = GS_REG_TEXCLUT;
            e[2].lo = tex0[m]; e[2].hi = GS_REG_TEX0_2;
            if (compact) memset(e + 3, 0, 4 * sizeof *e);
            else {
                e[3].lo = mip[m]; e[3].hi = GS_REG_MIPTBP1_2;
                e[4].lo = tex1[m]; e[4].hi = GS_REG_TEX1_2;
                /* fading: Cs As + Cd (1 - As), As from the vertices */
                e[5].lo = v && !semi ? GS_SET_ALPHA(0, 1, 0, 1, 0) : alpha[m]; e[5].hi = GS_REG_ALPHA_2;
                e[6].lo = zbuf[m]; e[6].hi = GS_REG_ZBUF_2;
            }
            const uint64_t pr = (v ? prim[m] | (1ull << 6) : prim[m]) | (f->fog ? 1ull << 5 : 0);   /* fading: ABE; fog: FGE */
            e[7].lo = GIF_TAG(4, 0, 1, pr & 0x7FF, 0, 3); e[7].hi = f->fog ? 0x412 : 0x512;   /* ST, RGBAQ, XYZ2 (fog: XYZF2) */
        }
    const int materials = head_qw - VUF_CONSTS;
    const unsigned active = variants == 2 ? live | (live << nm) : live;
    const int prefix = delta ? materials : vuf_material_upload(&b[1 + VUF_MAT0], materials);
#ifdef AC3_EMOTION_POOL_H
    s_vuf_trim = delta && (ep_stats.stages & EP_PAIR) && (ep_stats.policy & EP_MATERIAL) &&
        (s_world.state<=0 || ((ep_stats.stages & EP_CLOUD) && (ep_stats.policy & EP_REPLAY)));
#endif
    const unsigned changed = delta ? vuf_material_delta(&b[1 + VUF_MAT0], active)
                                   : g_vu_sparse_materials ? active : ~0u;
#ifdef AC3_EMOTION_POOL_H
    if (delta && (ep_stats.stages & EP_PAIR) && (ep_stats.policy & EP_MATERIAL)) {
        ++ep_stats.material_runs;
        ep_stats.material_slots+=__builtin_popcount(active);
        ep_stats.material_dirty+=__builtin_popcount(active & changed);
    }
#endif
    const int packet = vuf_pack(&s_pkt[s_cur][s_n], b, prefix, changed);
#ifdef AC3_NATIVE_PS2
#ifdef AC3_EMOTION_POOL_H
    if (s_vuf_trim) {
        const unsigned starts=changed & ~(changed<<1) & ~1u;
        ep_stats.trimmed_qw+=1+VUF_CONSTS+VUF_MATQ*__builtin_popcount(changed)+__builtin_popcount(starts)-packet;
    }
#endif
    /* Include additional UNPACK headers in the cost. */
    const int sent = packet - 1 - VUF_CONSTS;
    hw_stats.material_unchanged += delta && !changed;
    hw_stats.material_sent += sent;
    hw_stats.material_saved += materials - sent;
#endif
    s_n += packet;
    /* Absolute GS 12.4 coordinates. Keep the near grid's full pixel
     * margin and one subpixel beyond the far scissor's exclusive edge.
     * Output ends before 1022 even at the largest chunk size. */
    _Static_assert(613 + VUF_CHUNK * 14 < 1022 && 613 + VUF_CHUNK_D * 27 < 1022, "clip bounds");
    room(3);
    qword *bounds = &s_pkt[s_cur][s_n];
    vif_qword(bounds, VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(2, 1022));
    const HiresTarget *target = &s_hr[s_hr_draw];
    const int bx = txx((1024 + target->x) << 4), by = txy((1024 + target->y) << 4);
    float limits[8] __attribute__((aligned(16)));
    const int pad = g_far_tight_bounds && !s_vuf_near && s_scissor2 != ~0ull ? 1 : 16;
    limits[0] = bx + 16 * (int)(s_scissor2 & 2047) - pad;
    limits[1] = by + 16 * (int)((s_scissor2 >> 32) & 2047) - pad;
    limits[4] = bx + 16 * (int)((s_scissor2 >> 16) & 2047) + 16 + pad;
    limits[5] = by + 16 * (int)((s_scissor2 >> 48) & 2047) + 16 + pad;
    limits[2] = limits[3] = limits[6] = limits[7] = 0;
    memcpy(&bounds[1], limits, sizeof limits);
    float clip[5][4];
    if (clips) vuf_clip_constants(clip, (const float (*)[4])c, limits);
    s_n += 3;
    if (s_vuf_dblk >= 0) {
        room(1 + 2);
        qword *dq = &s_pkt[s_cur][s_n];
        vif_qword(&dq[0], VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(2, 600));
        dq[1].lo = GIF_TAG(4, 0, 1, GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0) & 0x7FF, 0, 3); dq[1].hi = f->fog ? 0x412 : 0x512;   /* strip, ST, blended, context 1 (the ground's XYZ register: XYZF2 with fog, F unused) */
        float *kq = (float *)&dq[2];
        kq[0] = kq[1] = DETAIL_K; kq[2] = 1.0f; kq[3] = 0.0f;
        s_n += 3;
    }
    const uint32_t most = s_vuf_dblk >= 0 ? VUF_CHUNK_D : VUF_CHUNK;
    int pending = 0;
    /* the tiles */
    for (int t = 0; t < n; t++) {
        const FarVuTile *tl = &tiles[t];
        if (!tl->nq || !tl->nv || tl->nv > 256) continue;
        const uint32_t matbase = tables == 3 && tl->fade ? (uint32_t)nm : 0u;
        const uint32_t chunk = tl->clip && most > VUF_CHUNK_C ? VUF_CHUNK_C : most;
        const uint32_t prog = VIF_MSCAL(tl->clip ? VU_CLIP_PROG : VU_FAR_PROG);
        /* the vertices, transformed in place: read where they lie by the DMA
         * (a REF tag, gs_core.c), not copied */
        uint32_t total;
        const int group = vuf_group(tl, n - t, chunk, &total);
#ifdef AC3_NATIVE_PS2
        hw_stats.far_groups++;
        hw_stats.wide_joins += group > 1 && (tl->nv > 24 || tl->nq > 8) ? group - 1 : 0;
        hw_stats.far_tiles += group;
        hw_stats.far_vertices += tl->nv;
        hw_stats.far_quads += total;
#endif
        const uint32_t first = group > 1 ? total : vuf_first(tl, chunk);
        /* A remapped tail always fits even the detail chunk. Force its
         * words inline even if a future policy separates the last tile. */
        const int adjust = tail_ids && t + group == n;
        const int inline_first = adjust || group > 1 || (first && ((uintptr_t)tl->quads & 15));
        const uint32_t words = first * FAR_VU_QUAD_WORDS;
        room(3 + (tl->clip ? 6 : 0) + 2 * group + group + 2 + 1 + (inline_first ? (int)((words + 4) / 4) : 0));
        qword *h = &s_pkt[s_cur][s_n];
        /* (the clip program has two banks of its own: always behind a FLUSH) */
        const unsigned bank = tl->clip ? (pending = 0) : vuf_bank(&pending, first, total, s_vuf_dblk >= 0);
        const uint32_t sync = bank ? 0x10000000u /* FLUSHE */ : t ? VIF_FLUSH : VIF_NOP;
        vif_qword(&h[0], sync, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(2, 3));
        float *o = (float *)&h[1];
        o[0] = tl->o[0]; o[1] = tl->o[1]; o[2] = tl->o[2]; o[3] = s_vuf_blend || tl->fade ? 1.0f : 0.0f;
        uint32_t *cnt = (uint32_t *)&h[2];
        cnt[0] = tl->nv; cnt[1] = first; cnt[2] = first ? 2u * group + near_grid : near_grid ? 3 : 0; cnt[3] = matbase | bank | (tl->packed ? 16u : 0u);
        s_n += 3;
        if (tl->clip) {
            vif_qword(&s_pkt[s_cur][s_n], VIF_NOP, VIF_NOP, VIF_NOP, VIF_UNPACK_V4_32(5, VUF_CLIP_AT));
            memcpy(&s_pkt[s_cur][s_n + 1], clip, sizeof clip);
            s_n += 6;
            ++g_clip_tiles; g_clip_quads += tl->nq;
        }
        if (group > 1) {
            vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP,
                      VIF_UNPACK_V4_32(group - 1, VUF_ORIGINS));
            for (int i = 1; i < group; ++i) {
                float *v = (float *)&s_pkt[s_cur][s_n++];
                memcpy(v, tl[i].o, 3 * sizeof(float));
                /* Only the primary W is fade. xmore loads the next count as an integer. */
                ((uint32_t *)v)[3] = tl[i].nv;
#ifdef AC3_NATIVE_PS2
                hw_stats.far_vertices += tl[i].nv;
                hw_stats.mixed_joins += tl[i].nv != tl->nv;
#endif
            }
        }
        uint32_t dest = VUF_VTX;
        if (tl->packed) {
            /* room() reserved the entire group, including CNT and REF tags.
             * Close the origin block once, then emit adjacent REF templates. */
            cnt_close();
            for (int i = 0; i < group; dest += tl[i++].nv) {
                qword *tag = &s_pkt[s_cur][s_n++];
#ifdef _EE
                if (g_far_mmi_tags) {
                    /* PCPYLD puts the destination in bits 96..105. Both
                     * operands of the 128-bit copy are qword aligned. */
                    __asm__ volatile(
                        "lq $8, 0(%0)\n"
                        "pcpyld $9, %2, $0\n"
                        "por $8, $8, $9\n"
                        "sq $8, 0(%1)\n"
                        : : "r"(tl[i].verts), "r"(tag), "r"((uint64_t)dest << 32)
                        : "$8", "$9", "memory");
                    continue;
                }
#endif
                FarVertexRef ref = *(const FarVertexRef *)tl[i].verts;
                ref.unpack |= dest;
                memcpy(tag, &ref, sizeof ref);
            }
            s_cnt = s_n++;
            s_ref_pending |= f->arena_bit;
            s_ref_qw += ((dest - VUF_VTX) / 2);
#ifdef AC3_NATIVE_PS2
            hw_stats.packed_saved += ((dest - VUF_VTX) / 2);
#endif
        } else {
            for (int i = 0; i < group; dest += tl[i++].nv)
                dma_ref(f->arena_bit, tl[i].verts, (int)tl[i].nv, VIF_NOP, VIF_UNPACK_V4_32(tl[i].nv, dest));
        }
        if (inline_first) {
            uint32_t *x = (uint32_t *)&s_pkt[s_cur][s_n];
            *x++ = VIF_UNPACK(0x6E, words, 1, VUF_QUADS);
            if (group > 1) x = vuf_rebase(x, tl, group);
            else { memcpy(x, tl->quads, words * 4); x += words; }
            if (adjust) {
                vuf_apply_ids(x, tail_ids, tl[group - 1].nq);
#if defined(AC3_TEST_SCRIPT) && defined(AC3_NATIVE_PS2) && !defined(AC3_NO_GS_CHECK)
                ++hw_stats.remap_checked;
                if (!vuf_check_remap(f, tl, group, x-words, words)) ++hw_stats.remap_bad;
#endif
            }
            while ((uintptr_t)x & 15) *x++ = VIF_NOP;
            s_n = (int)((qword *)x - s_pkt[s_cur]);
        } else if (first) {
            const uint32_t qwc = (FAR_VU_QUAD_WORDS * first + 3) / 4;
            dma_ref(f->arena_bit, tl->quads, (int)qwc, VIF_NOP, VIF_UNPACK(0x6E, 4 * qwc, 1, VUF_QUADS));
        }
        vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP, prog);
        if (group > 1) { t += group - 1; continue; }
        /* the quads, in chunks, by reference where a chunk starts on 16
         * bytes (far_terrain.c aligns each tile's): read in whole qwords,
         * the up to three words past its last quad unpacked too, after it
         * in VU memory, where nothing reads them; the rest copied */
        for (uint32_t q0 = first; q0 < tl->nq; q0 += chunk) {
            const uint32_t k = tl->nq - q0 < chunk ? tl->nq - q0 : chunk;
            if (((uintptr_t)&tl->quads[FAR_VU_QUAD_WORDS * q0] & 15) == 0) {
                const uint32_t qwc = (FAR_VU_QUAD_WORDS * k + 3) / 4;
                room(2 + 1 + 1);
                qword *qh = &s_pkt[s_cur][s_n];
                vif_qword(&qh[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(1, 4));
                uint32_t *cq = (uint32_t *)&qh[1];
                cq[0] = tl->nv; cq[1] = k; cq[2] = 1; cq[3] = matbase;
                s_n += 2;
                dma_ref(f->arena_bit, &tl->quads[FAR_VU_QUAD_WORDS * q0], (int)qwc, VIF_NOP, VIF_UNPACK(0x6E, 4 * qwc, 1, VUF_QUADS));
                vif_qword(&s_pkt[s_cur][s_n++], VIF_NOP, VIF_NOP, VIF_NOP, prog);
                continue;
            }
            room(2 + (int)(9 * k + 8) / 4 + 2);
            qword *qh = &s_pkt[s_cur][s_n];
            vif_qword(&qh[0], VIF_FLUSH, VIF_STCYCL11, VIF_NOP, VIF_UNPACK_V4_32(1, 4));
            uint32_t *cq = (uint32_t *)&qh[1];
            cq[0] = tl->nv; cq[1] = k; cq[2] = 1; cq[3] = matbase;
            uint32_t *x = (uint32_t *)&qh[2];
            *x++ = VIF_UNPACK(0x6E, 9 * k, 1, VUF_QUADS);                 /* V4-8: every word of a quad */
            memcpy(x, &tl->quads[FAR_VU_QUAD_WORDS * q0], 4u * FAR_VU_QUAD_WORDS * k);
            x += FAR_VU_QUAD_WORDS * k;
            *x++ = prog;
            while (((uintptr_t)x & 15) != 0) *x++ = VIF_NOP;
            s_n = (int)((qword *)x - s_pkt[s_cur]);
        }
    }
    s_after_vu = 1;
    /* VU strips never change the target, scissor, TEST or CLAMP. */
    ++s_state_epoch;
    s_tex0 = s_texclut = ~0ull;
    if (!compact) {
        s_miptbp = s_tex1_2 = s_alpha = ~0ull;
        s_zmode_cur = -1;
    }
    s_in_native = 0;
    texa_fade(0);
    s_vuf_blend = 0;
    s_vuf_state.epoch = s_state_epoch;
}

int g_vu_join_local = 1;
int g_vu_remap;

/* Resolve a conflicting ID against the full (page, palette, operation)
 * tuple. A ninth material aborts without publishing the trial suffix. */
static int vuf_remap(FarVuFrame *local, const FarVuTile *next, uint8_t *ids)
{
    if (!next->nq || next->nq > VUF_CHUNK) return 0;
    uint32_t count = local->nmat;
    const uint32_t *q = next->quads;
    for (uint32_t j = 0; j < next->nq; ++j, q += FAR_VU_QUAD_WORDS) {
        const uint32_t key = (q[1] & 0xffff0000u) | (q[2] >> 16);
        const uint32_t op = (q[4] >> 24) & 3u;
        uint32_t id = 0;
        while (id < count && (local->mat_key[id] != key || local->mat_op[id] != op)) ++id;
        if (id == FAR_VU_MATS) return 0;
        if (id == count) {
            local->mat_key[id] = key;
            local->mat_op[id] = (uint8_t)op;
            ++count;
        }
        ids[j] = (uint8_t)id;
    }
    local->nmat = count;
    return 1;
}

/* Extend an existing local table only at the exact IDs already stored in
 * the tile. On a conflict, unpublished suffix entries are ignored. A
 * ninth distinct key necessarily disagrees with some occupied slot. */
static int vuf_join(FarVuFrame *local, const FarVuTile *next)
{
    if (!next->nq || next->nq > (g_vu_join_local ? VUF_CHUNK : 8)) return 0;
    const uint32_t *q = next->quads;
    uint32_t count = local->nmat;
    for (uint32_t k = 0; k < next->nq; ++k, q += FAR_VU_QUAD_WORDS) {
        const uint32_t id = q[8] & 255;
        const uint32_t key = (q[1] & 0xffff0000u) | (q[2] >> 16);
        const uint32_t op = (q[4] >> 24) & 3;
        if (id < count) {
            if (local->mat_key[id] != key || local->mat_op[id] != op) return 0;
        } else {
            if (!g_vu_join_local || id != count || count == FAR_VU_MATS) return 0;
            local->mat_key[count] = key;
            local->mat_op[count++] = (uint8_t)op;
        }
    }
    local->nmat = count;
    return 1;
}

void gsb_vu_far(RasterState *rs, const FarVuFrame *f, const FarVuTile *tiles, int n)
{
#ifdef AC3_NATIVE_PS2
    const uint32_t began = prof_now();
#endif
    /* Near and far share the local-table path. A near tile may hold
     * just one palette band of a model, so vertex identity and count
     * alone cannot prove it has the same material sequence. */
    int start = 0;
    for (int i = 0; i < n; ++i) {
        if (tiles[i].table && f->tables) {   /* a run of tiles with one of the map's tables */
            if (i > start) vuf_batch(rs, f, tiles + start, i - start, NULL);
            static FarVuFrame shared;   /* per-group frame copy, no scratchpad residency needed */
            const FarVuTable *t = &f->tables[tiles[i].table - 1];
            int end = i + 1;
            while (end < n && tiles[end].table == tiles[i].table) ++end;
            shared = *f;
            memcpy(shared.mat_key, t->key, sizeof shared.mat_key);
            memcpy(shared.mat_op, t->op, sizeof shared.mat_op);
            shared.nmat = FAR_VU_MATS;           /* (those no tile here names are left out: vuf_used) */
            vuf_batch(rs, &shared, tiles + i, end - i, NULL);
#ifdef AC3_NATIVE_PS2
            ++hw_stats.table_calls;
            hw_stats.table_tiles += end - i;
#endif
            i = end - 1;
            start = end;
            continue;
        }
        if (!tiles[i].local_mats) continue;
        if (i > start) vuf_batch(rs, f, tiles + start, i - start, NULL);
        /* One vertex slice identifies a decoded model for this list.
         * Per-cell colour and UV copies keep its material sequence intact.
         * Replay the plan in tile order, including translucent overlays. */
        int end = i + 1;
        while (!s_vuf_near && end < n && tiles[end].local_mats && tiles[end].verts == tiles[i].verts &&
               tiles[end].nq == tiles[i].nq) ++end;
        enum { PLAN = 8 };
        static FarVuFrame plan[PLAN];
        uint32_t lengths[PLAN], made = 0;
        for (int j = i; j < end; ++j) {
            FarVuTile part = tiles[j];
            uint32_t left = part.nq;
            for (uint32_t run = 0; left; ++run) {
                FarVuFrame extra;
                FarVuFrame *local = run < PLAN ? &plan[run] : &extra;
                if (run < made) part.nq = lengths[run];
                else {
                    *local = *f;
                    part.nq = far_material_run(local, part.quads, NULL, left);
                    if (run < PLAN) lengths[made++] = part.nq;
                }
                if (!run && part.nq == left) {
                    while (end < n && tiles[end].local_mats && vuf_join(local, &tiles[end])) {
#ifdef AC3_NATIVE_PS2
                        ++hw_stats.local_joins;
#endif
                        ++end;
                    }
                    uint8_t ids[VUF_CHUNK];
                    const uint8_t *tail = NULL;
                    if (g_vu_remap && g_vu_join_local && end < n && tiles[end].local_mats) {
                        uint32_t total;
                        const uint32_t limit = s_vuf_near ? VUF_CHUNK_D : VUF_CHUNK;
                        const int count = end - i + 1;
                        if (count <= (int)limit && vuf_group(tiles+i, count, limit, &total) == count &&
                            vuf_remap(local, &tiles[end], ids)) {
                            tail = ids;
                            ++end;
#ifdef AC3_NATIVE_PS2
                            ++hw_stats.remap_joins;
#endif
                        }
#ifdef AC3_NATIVE_PS2
                        else ++hw_stats.remap_splits;
#endif
                    }
                    vuf_batch(rs, local, tiles + i, end - i, tail);
                    j = end;
                    break;
                }
                vuf_batch(rs, local, &part, 1, NULL);
                left -= part.nq;
                part.quads += FAR_VU_QUAD_WORDS * part.nq;
            }
        }
        i = end - 1;
        start = i + 1;
    }
    if (n > start) vuf_batch(rs, f, tiles + start, n - start, NULL);
#ifdef AC3_NATIVE_PS2
    hw_stats.vuf_ticks += prof_now() - began;
#endif
}
