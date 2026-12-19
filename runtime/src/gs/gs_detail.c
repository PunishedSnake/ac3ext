/*
 * gs/gs_detail.c - part of the GS backend (runtime/src/gs_backend.c):
 * GROUND DETAIL, a detail texture laid over the near ground.
 *
 * A second pass over the VU1 terrain's quads (vu1_terrain.vsm: each quad's
 * strip again, its texture coordinates times DETAIL_K, through context 1)
 * multiplies the ground by a fine grey pattern: Cd x As / 128, As from this
 * texture, around 128. Its smaller mip levels fade to exactly 128 (no
 * change), so the pattern goes with distance by itself: the GS picks the
 * level by the depth (LOD = log2(1/Q) + K). Fill rate is what it costs, and
 * the GS has that to spare; the EE adds a few register writes a batch.
 *
 * Where it goes: the ground's VU1 tiles (TERRAIN DRAW VU1: past the few
 * tiles around the camera, which keep the game's subdivided polygons and
 * get none). Measured in Mission 1 at 1,000 ft it changes 12% of the
 * picture, in 5-bit steps with 16-bit targets (finer with PRECISION
 * 32-BIT), and little shows: the tiles it reaches are already far enough
 * for the coarser levels. The ground nearest the camera would need a
 * second pass in the native polygon path, which costs EE time (scarce:
 * docs/FPS60_AUDIT.md). So it is off by default.
 *
 * The texture is our own: periodic value noise (three octaves), 64x64
 * PSMCT32 with six smaller levels, in the topmost texture slot (kept out of
 * the page cache while the setting is on, as MOTION BLUR's two below it).
 */

int g_gs_detail;                       /* GROUND DETAIL (settings_store.c; off by default) */
static float s_view_h = 256.0f;         /* the projection's H (gsb_set_view_h) */
void gsb_set_view_h(int h) { if (h > 0) s_view_h = (float)h; }

#define DETAIL_K    8.0f                /* detail period: 32 of the ground page's texels */
#define DETAIL_LEVELS 7                 /* 64 .. 1 */
#define DETAIL_AMP  30.0f               /* +-, of 128: about +-23% at the finest level */

static uint32_t s_detail_px[64 * 64 + 32 * 32 + 16 * 16 + 8 * 8 + 4 * 4 + 2 * 2 + 1];
static int s_detail_made;
static int s_neutral_level = DETAIL_LEVELS;
int g_detail_context_cache = 1;
int g_detail_neutral = 1;
static int s_detail_map;                /* (the map it was loaded under: slot positions move) */

static inline uint32_t detail_hash(int x, int y, int seed)
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)seed * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

/* periodic value noise, period p cells over 64 texels: -1..1 */
static float detail_noise(int x, int y, int p, int seed)
{
    const float cell = 64.0f / (float)p;
    const float fx = (float)x / cell, fy = (float)y / cell;
    const int x0 = (int)fx, y0 = (int)fy;
    float tx = fx - (float)x0, ty = fy - (float)y0;
    tx = tx * tx * (3.0f - 2.0f * tx); ty = ty * ty * (3.0f - 2.0f * ty);
    #define V(i, j) ((float)(detail_hash(((i) % p + p) % p, ((j) % p + p) % p, seed) & 0xFFFF) / 32767.5f - 1.0f)
    const float a = V(x0, y0), b = V(x0 + 1, y0), c = V(x0, y0 + 1), d = V(x0 + 1, y0 + 1);
    #undef V
    return (a + (b - a) * tx) + ((c + (d - c) * tx) - (a + (b - a) * tx)) * ty;
}

static void detail_make(void)
{
    static float lv[64 * 64];
    for (int y = 0; y < 64; y++)
        for (int x = 0; x < 64; x++) {
            const float n = 0.55f * detail_noise(x, y, 16, 1) + 0.3f * detail_noise(x, y, 32, 2) + 0.15f * detail_noise(x, y, 8, 3);
            lv[y * 64 + x] = n;
        }
    /* each level the mean of the one above, its swing halved again: the
     * last levels are flat 128 */
    uint32_t *o = s_detail_px;
    int w = 64;
    float amp = DETAIL_AMP;
    for (int l = 0; l < DETAIL_LEVELS; l++) {
        for (int i = 0; i < w * w; i++) {
            float a = 128.0f + lv[i] * amp;
            a = a < 0.0f ? 0.0f : a > 255.0f ? 255.0f : a;
            o[i] = 0x808080u | (uint32_t)(int)(a + 0.5f) << 24;
        }
        /* Sub-block levels are uploaded as 64 copies of texel zero.
         * Derive the trailing neutral run from the exact rounded bytes. */
        if (w >= 8 || (o[0] >> 24) != 128) s_neutral_level = l + 1;
        o += w * w;
        if (w == 1) break;
        const int n = w / 2;
        for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++)
                lv[y * n + x] = 0.25f * (lv[2 * y * w + 2 * x] + lv[2 * y * w + 2 * x + 1] + lv[(2 * y + 1) * w + 2 * x] + lv[(2 * y + 1) * w + 2 * x + 1]);
        w = n;
        amp *= l >= 1 ? 0.5f : 0.8f;
    }
    s_detail_made = 1;
}

/* the level's block within the slot: 64x64 is two pages (64 blocks), then
 * 32x32 (16), 16x16 (4), then a block each */
static const int k_detail_off[DETAIL_LEVELS] = { 0, 64, 80, 84, 85, 86, 87 };

/* the detail texture's first block, loaded now if needed; -1 when off */
static int detail_block(void)
{
    if (!g_gs_detail || s_post_slots < 1) return -1;
    const int blk = TEXC_BLOCK0 + (s_map.slots - 1) * TEXC_SLOT_BLKS;
    if (s_detail_at == blk && s_detail_map == s_map.slots) return blk;
    if (!s_detail_made) detail_make();
    const uint32_t *src = s_detail_px;
    int w = 64;
    for (int l = 0; l < DETAIL_LEVELS; l++) {
        /* (the levels under 8x8 go as a whole 8x8 block: their texels are
         * 128 alike, and transfers stay a block wide) */
        const int tw = w < 8 ? 8 : w, qw = tw * tw * 4 / 16;
        image_begin(GS_SET_BITBLTBUF(0, 0, 0, blk + k_detail_off[l], 1, GS_PSM_32), 0, 0, tw, tw, qw);
        uint32_t *d = (uint32_t *)&s_pkt[s_cur][s_n];
        for (int i = 0; i < tw * tw; i++) d[i] = w < 8 ? src[0] : src[i];
        s_n += qw;
        src += w * w;
        w = w > 1 ? w / 2 : 1;
    }
    ad(GS_REG_TEXFLUSH, 0);
    s_detail_at = blk;
    s_detail_map = s_map.slots;
    rt_log("gs: GROUND DETAIL texture at block %d\n", blk);
    return blk;
}

static float s_detail_cut;
static int detail_lod(void)
{
    /* the level: log2(detail texels per pixel) = log2(sz) + log2(k / (128 h s))
     * (the ground page: 64 texels over 2048 units; the detail k/4 of those) */
    static float s_kh = -1.0f;
    static int s_ks = -1, s_k;
    if (s_view_h != s_kh || s_sfy != s_ks) {
        s_kh = s_view_h; s_ks = s_sfy;
        s_k = (int)(log2f(DETAIL_K / (128.0f * s_view_h * ((float)s_sfy / 65536.0f))) * 16.0f);
        s_k = s_k < -2047 ? -2047 : s_k > 2047 ? 2047 : s_k;
        /* Require one full extra level beyond the first flat mip. This
         * keeps both trilinear taps neutral despite Q and LOD rounding. */
        s_detail_cut = exp2f((float)(s_neutral_level + 1) - (float)s_k / 16.0f);
    }
    return s_k;
}

typedef struct {
    uint64_t frame, offset, scissor, zbuf;
    int block, k;
} DetailState;

static int detail_changed(DetailState now)
{
    static DetailState prev;
    if (g_detail_context_cache && s_detail_valid &&
        prev.block == now.block && prev.k == now.k && prev.frame == now.frame &&
        prev.offset == now.offset && prev.scissor == now.scissor && prev.zbuf == now.zbuf)
        return 0;
    prev = now;
    s_detail_valid = 1;
    return 1;
}

/* Context 1 uses CT32 without CLUT reloads. Every varying register is
 * in the key. A W blit, map change or new picture invalidates it. */
static void detail_context(int blk, int k)
{
    const HiresTarget *h = &s_hr[s_hr_draw];
    const DetailState now = {
        GS_SET_FRAME(h->fbp, target_fbw(), psm_at(h->fbp), 0xFF000000u),
        GS_SET_XYOFFSET(txx((1024 + h->x) << 4), txy((1024 + h->y) << 4)),
        s_scissor2 != ~0ull ? s_scissor2 : GS_SET_SCISSOR(0, sxp(h->w) - 1, 0, syp(h->h) - 1),
        GS_SET_ZBUF(ZBUF_FBP, zpsm(), 1), blk, k
    };
    if (!detail_changed(now)) {
#ifdef AC3_NATIVE_PS2
        ++hw_stats.detail_reuse;
#endif
        return;
    }
#ifdef AC3_NATIVE_PS2
    ++hw_stats.detail_setups;
#endif
    qword *q = ad_reserve(12);
    AD_PUT(q, GS_REG_FRAME_1, now.frame);
    AD_PUT(q, GS_REG_XYOFFSET_1, now.offset);
    AD_PUT(q, GS_REG_SCISSOR_1, now.scissor);
    AD_PUT(q, GS_REG_ZBUF_1, now.zbuf);
    AD_PUT(q, GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));             /* Z: greater or equal */
    AD_PUT(q, GS_REG_FBA_1, 0);
    AD_PUT(q, GS_REG_ALPHA_1, GS_SET_ALPHA(1, 2, 0, 2, 0));                    /* (Cd - 0) As + 0 */
    AD_PUT(q, GS_REG_TEX0_1, GS_SET_TEX0(blk, 1, GS_PSM_32, 6, 6, 1, 1, 0, 0, 0, 0, 0));   /* RGBA, DECAL */
    AD_PUT(q, GS_REG_MIPTBP1_1, GS_SET_MIPTBP1(blk + k_detail_off[1], 1, blk + k_detail_off[2], 1, blk + k_detail_off[3], 1));
    AD_PUT(q, GS_REG_MIPTBP2_1, GS_SET_MIPTBP2(blk + k_detail_off[4], 1, blk + k_detail_off[5], 1, blk + k_detail_off[6], 1));
    AD_PUT(q, GS_REG_TEX1_1, GS_SET_TEX1(0, DETAIL_LEVELS - 1, 1, 5, 0, 0, (unsigned)k & 0xFFF));   /* trilinear */
    AD_PUT(q, GS_REG_CLAMP_1, GS_SET_CLAMP(0, 0, 0, 0, 0, 0));                 /* repeat */
}
