/*
 * texpack.c - the texture pack: the game's images recognised by content
 * (docs/ASSETS.md, stages 1 and 1b; the pack format: tools/ac3lib/texpack.py).
 *
 * The builder writes TEXPACK.BIN from the user's ACE.BPB: one record per
 * distinct TIM pixel block, keyed by a 64-bit hash of the bytes the game
 * hands LoadImage, with the hash of the image's first palette row and,
 * if the user made one, a replacement image (PSMCT16 at 1, 2 or 4x).
 *
 * Each LoadImage whose size is a pack size is hashed here; a match is noted
 * in the live table (where the image now sits in PS1 VRAM). Any other write
 * over a spot retires what was there. The GS backend (runtime/src/gs/
 * gs_texrep.c) asks texpack_lookup whether a polygon samples inside one
 * live image that has a replacement; it checks the palette itself (a
 * replacement with colours of its own is drawn only through the palette it
 * was made with) and draws the replacement instead.
 *
 * Only the index (32 bytes a record) is read at start; a replacement is
 * read from the file when its image loads (mission loading) and stays in
 * EE memory, up to a budget.
 */
#include "core/mem.h"
#include "ac3/bit_scan.h"
#include "ac3/emotion_pool.h"
#include "platform/machine.h"

#include <malloc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

typedef struct {
    uint64_t hash, pal;
    uint16_t w, h;
    uint8_t depth, scale;
    uint16_t flags;
    uint32_t off, size;
} TexRec;

typedef struct { int16_t x, y, w, h; int32_t rec; } TexLive;

/* what texpack_lookup tells the GS backend (runtime/src/gs/gs_texrep.c) */
typedef struct {
    int32_t rec;
    int16_t x, y;              /* the image in PS1 VRAM (halfwords) */
    int16_t tw, th;            /* the replacement in texels */
    int16_t scale;             /* replacement texels per original texel */
    int16_t fmt;               /* 0 PSMCT16, 1 PSMT8, 2 PSMT4 (indices after a 256 / 16 colour palette), 3 PSMT4, 4 PSMT8 (the game's palette) */
    int16_t pal_n;             /* formats 0-2 of a 4- or 8-bit image: the palette it was made with, */
    uint64_t pal_hash;         /* pal_n colours from the polygon's palette position (the GS side checks) */
    const uint16_t *pixels;    /* the record's data: texels, or palette then indices */
} TexRepInfo;

#define LIVE_N 512
#define DIMS_N 1024                        /* open-addressed set of w << 16 | h */
#define REP_BUDGET (2u << 20)              /* EE bytes of replacement images (the release ELF leaves ~5 MB of the 32 for heap and stack) */
static TexRec *s_rec;
static uint16_t **s_rep_px;                /* per record: the replacement, once read */
static uint32_t s_nrec, s_data_at, s_nrep, s_rep_bytes;
static uint32_t s_dims[DIMS_N];
static TexLive s_live[LIVE_N];
static int s_nlive, s_state;       /* 0 not tried, 1 loaded, -1 none */
static uint64_t s_live_tiles[2];           /* 64x64 VRAM tiles (row * 16 + column) the live images touch */
static uint32_t s_ver;                     /* changes with the live images and palettes */
uint32_t g_texpack_loads, g_texpack_hits;  /* LoadImages of pack sizes, matches */

static inline uint32_t dims_slot(uint32_t k) { return (k * 2654435761u) >> 22; }

static int dims_full;
static int valid_pixels(const TexRec *r, uint32_t available)
{
    if (!r->scale) return 1;
    if (!r->w || !r->h || r->w > 1024 || r->h > 512 ||
        (r->depth != 4 && r->depth != 8 && r->depth != 16) ||
        (r->scale != 1 && r->scale != 2 && r->scale != 4) ||
        r->off > available || r->size > available - r->off || r->size > REP_BUDGET) return 0;
    const uint32_t n = (uint32_t)r->w * (16 / r->depth) * r->h * r->scale * r->scale;
    switch (r->flags & 255) {
    case 0: return r->size == 2 * n;
    case 1: return r->size == 512 + n;
    case 2: return r->size == 32 + (n + 1) / 2;
    case 3: return r->depth == 4 && r->size == (n + 1) / 2;
    case 4: return r->depth == 8 && r->size == n;
    default: return 0;
    }
}

static void texpack_open(void)
{
    s_state = -1;
    FILE *f = storage_open_mode("TEXPACK.BIN", "rb");
    if (!f) return;
    uint32_t head[4];
    if (fread(head, 4, 4, f) != 4 || memcmp(head, "TPK2", 4) || !head[1] || head[1] > 65536) { fclose(f); return; }
    if (fseek(f, 0, SEEK_END)) { fclose(f); return; }
    const long end = ftell(f);
    if (end < 0 || head[2] < sizeof head + head[1] * sizeof(TexRec) ||
        head[2] > (uint32_t)end || fseek(f, sizeof head, SEEK_SET)) { fclose(f); return; }
    s_rec = (TexRec *)malloc(head[1] * sizeof(TexRec));
    if (!s_rec || fread(s_rec, sizeof(TexRec), head[1], f) != head[1]) { free(s_rec); s_rec = NULL; fclose(f); return; }
    fclose(f);
    s_nrec = head[1];
    s_data_at = head[2];
    for (uint32_t i = 0; i < s_nrec; i++) {
        if (i && s_rec[i].hash < s_rec[i-1].hash) {
            free(s_rec); s_rec = NULL; s_nrec = 0; return;
        }
        if (!valid_pixels(&s_rec[i], (uint32_t)end - s_data_at)) s_rec[i].scale = 0;
        if (s_rec[i].scale) s_nrep++;
        if (dims_full) continue;
        const uint32_t k = (uint32_t)s_rec[i].w << 16 | s_rec[i].h;
        for (uint32_t j = dims_slot(k), probes = 0; ; j = (j + 1) & (DIMS_N - 1)) {
            if (++probes > DIMS_N) { dims_full = 1; break; }
            if (s_dims[j] == k) break;
            if (!s_dims[j]) { s_dims[j] = k; break; }
        }
    }
    if (s_nrep) s_rep_px = (uint16_t **)calloc(s_nrec, sizeof *s_rep_px);
    s_state = 1;
    rt_log("texpack: %u images, %u with replacements\n", (unsigned)s_nrec, (unsigned)s_nrep);
}

/* The GS backend reserves texture memory for replacements only if there
 * are any (asked once, before the first texture is cached). */
int texpack_has_replacements(void)
{
    if (!s_state) texpack_open();
    return s_state > 0 && s_nrep && s_rep_px;
}

static int dims_known(uint32_t k)
{
    if (dims_full) return 1;
    for (uint32_t j = dims_slot(k), n = 0; n < DIMS_N; ++n, j = (j + 1) & (DIMS_N - 1)) {
        if (!s_dims[j]) return 0;
        if (s_dims[j] == k) return 1;
    }
    return 1;  /* saturated filter: let the exact search decide */
}

/* (the builder's pixel_hash: FNV-1a over little-endian 64-bit words) */
static uint64_t pixel_hash(u32 src, u32 bytes)
{
    uint64_t h = 0xcbf29ce484222325ull;
    const u8 *p = mem_ptr(src, bytes);
    if (p) {
        u32 i = 0;
        /* The EE has LD but no unaligned 64-bit load. Expose alignment
         * to GCC for TIM payloads and keep memcpy for arbitrary guest data. */
        if (!((uintptr_t)p & 7)) {
            const u8 *aligned = __builtin_assume_aligned(p, 8);
            for (; bytes - i >= 16; i += 16) {
                uint64_t a, b;
                memcpy(&a, aligned + i, 8);
                memcpy(&b, aligned + i + 8, 8);
                h = (h ^ a) * 0x100000001b3ull;
                h = (h ^ b) * 0x100000001b3ull;
            }
        }
        for (; bytes - i >= 8; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h = (h ^ w) * 0x100000001b3ull; }
        if (i < bytes) { uint64_t w = 0; memcpy(&w, p + i, bytes - i); h = (h ^ w) * 0x100000001b3ull; }
    } else {
        for (u32 i = 0; i < bytes; i += 8) {
            uint64_t w = 0;
            for (u32 b = 0; b < 8 && i + b < bytes; b++) w |= (uint64_t)mem_r8(src + i + b) << (8 * b);
            h = (h ^ w) * 0x100000001b3ull;
        }
    }
    return h;
}

static int32_t find(uint64_t hash, int w, int h)
{
    uint32_t lo = 0, hi = s_nrec;
    while (lo < hi) {
        const uint32_t m = (lo + hi) >> 1;
        if (s_rec[m].hash < hash) lo = m + 1; else hi = m;
    }
    for (; lo < s_nrec && s_rec[lo].hash == hash; ++lo)
        if (s_rec[lo].w == w && s_rec[lo].h == h) return (int32_t)lo;
    return -1;
}

/* The 64x64 VRAM tiles a rectangle touches (row * 16 + column; wrapping). */
static void tiles_of(int x, int y, int w, int h, uint64_t m[2])
{
    m[0] = m[1] = 0;
    const int tw = w >= 1024 ? 16 : ((x & 63) + w + 63) >> 6, th = h >= 512 ? 8 : ((y & 63) + h + 63) >> 6;
    for (int j = 0; j < th && j < 8; j++)
        for (int i = 0; i < tw && i < 16; i++) {
            const int t = (((y >> 6) + j) & 7) * 16 + (((x >> 6) + i) & 15);
            m[t >> 6] |= 1ull << (t & 63);
        }
}

/* Any write over (x, y, w, h) of PS1 VRAM: images there are gone. Called for every EE-side VRAM write (bands of a LoadImage, copies,
 * rows), so the tile mask turns almost all of them away at once. */
void texpack_forget(int x, int y, int w, int h)
{
    if (!s_nlive) return;
    uint64_t m[2];
    tiles_of(x, y, w, h, m);
    if (!(m[0] & s_live_tiles[0]) && !(m[1] & s_live_tiles[1])) return;
    int gone = 0;
    for (int i = 0; i < s_nlive; ) {
        const TexLive *l = &s_live[i];
        if (x < l->x + l->w && l->x < x + w && y < l->y + l->h && l->y < y + h) s_live[i] = s_live[--s_nlive], gone = 1;
        else i++;
    }
    if (gone) {   /* (the mask again from what is left) */
        s_ver++;
        s_live_tiles[0] = s_live_tiles[1] = 0;
        for (int i = 0; i < s_nlive; i++) {
            tiles_of(s_live[i].x, s_live[i].y, s_live[i].w, s_live[i].h, m);
            s_live_tiles[0] |= m[0]; s_live_tiles[1] |= m[1];
        }
    }
}

/* The renderer may need memory while building its ordering table.
 * Do not allocate a bitmap on the failure path or touch live images. */
static uint32_t s_resident[2048], s_protected[2048];
/* Pressure service examines at most sixteen bitmap words and frees at
 * most one record. Protect every live use, including duplicate records. */
uint32_t texpack_trim_one(void)
{
    static uint32_t cursor;
    if (!s_rep_px || !s_rep_bytes || !s_nrec) return 0;
    const uint32_t words = (s_nrec + 31) / 32;
    uint32_t n = 0;
    for (int i = 0; i < s_nlive; ++i) {
        const uint32_t k = s_live[i].rec;
        s_protected[k >> 5] |= 1u << (k & 31);
    }
    for (unsigned j = 0; j < 16 && j < words; ++j) {
        if (cursor >= words) cursor = 0;
        const uint32_t w = cursor++, cold = s_resident[w] & ~s_protected[w];
        if (!cold) continue;
        const uint32_t k = 32 * w + ac3_low_bit(cold);
        n = s_rec[k].size;
        free(s_rep_px[k]); s_rep_px[k] = NULL;
        s_rep_bytes -= n;
        s_resident[w] &= ~(1u << (k & 31));
        ++s_ver;
        break;
    }
    for (int i = 0; i < s_nlive; ++i) s_protected[(uint32_t)s_live[i].rec >> 5] = 0;
    return n;
}
static void trim_to(uint32_t limit)
{
    for (int i = 0; i < s_nlive; ++i) {
        uint32_t k = s_live[i].rec;
        s_protected[k >> 5] |= 1u << (k & 31);
    }
    for (uint32_t w = 0; w < (s_nrec + 31) / 32 && s_rep_bytes > limit; ++w) {
        uint32_t bits = s_resident[w] & ~s_protected[w];
        for (; bits && s_rep_bytes > limit; bits &= bits - 1) {
            uint32_t k = 32 * w + ac3_low_bit(bits);
            free(s_rep_px[k]); s_rep_px[k] = NULL;
            s_rep_bytes -= s_rec[k].size;
            s_resident[w] &= ~(1u << (k & 31));
        }
    }
    for (int i = 0; i < s_nlive; ++i) s_protected[(uint32_t)s_live[i].rec >> 5] = 0;
}
int texpack_trim_cold(void)
{
    const uint32_t before = s_rep_bytes;
    if (!s_rep_px || !before) return 0;
    trim_to(0);
    if (before == s_rep_bytes) return 0;
    ++s_ver;
    return 1;
}

/* Several LoadImages can request different records in one field. Keep
 * one stream for that burst only. Discard failed seeks and short reads. */
static FILE *s_pack_stream;
int g_pack_burst = 1;
uint32_t g_pack_bytes, g_pack_sequential;
uint32_t g_pack_opens, g_pack_reads, g_pack_seeks, g_pack_slowest_ticks, g_pack_slowest_record;
static uint32_t s_pack_pos;
static inline uint32_t pack_ticks(void)
{
#if defined(__mips__)
    uint32_t t;
    __asm__ volatile ("mfc0 %0, $9" : "=r"(t) :: "memory");
    return t;
#else
    return 0;
#endif
}
void texpack_end_burst(void)
{
    if (s_pack_stream) fclose(s_pack_stream);
    s_pack_stream = NULL;
}

/* the replacement of record r, read from the file the first time; when the
 * budget is spent, the replacements of images no longer in VRAM go first */
static void load_replacement(int32_t r)
{
    if (!s_rep_px || s_rep_px[r] || !s_rec[r].scale) return;
    if (s_rec[r].size > REP_BUDGET) return;
    const uint32_t start = pack_ticks();
    if (s_rec[r].size > REP_BUDGET - s_rep_bytes) {
        const uint32_t before = s_rep_bytes;
        trim_to(REP_BUDGET - s_rec[r].size);
        if (before != s_rep_bytes) ++s_ver;
        if (s_rec[r].size > REP_BUDGET - s_rep_bytes) return;
    }
    if (!s_pack_stream) {
        ++g_pack_opens;
        s_pack_pos = 0;
        s_pack_stream = storage_open_mode("TEXPACK.BIN", "rb");
        /* Bounded stdio read-ahead for neighbouring small records. The
         * buffer belongs only to this stream until texpack_end_burst. */
        if (s_pack_stream && g_pack_burst) {
            static char ahead[16384] __attribute__((aligned(64)));
            (void)setvbuf(s_pack_stream, ahead, _IOFBF, sizeof ahead);
        }
    }
    FILE *f = s_pack_stream;
    if (!f) return;
    ++g_pack_reads;
    uint16_t *px = (uint16_t *)memalign(16, s_rec[r].size);
    const uint32_t pos = s_data_at + s_rec[r].off;
    if (px && (pos == s_pack_pos || (++g_pack_seeks, !fseek(f, (long)pos, SEEK_SET))) &&
        fread(px, 1, s_rec[r].size, f) == s_rec[r].size) {
        g_pack_bytes += s_rec[r].size;
        g_pack_sequential += pos == s_pack_pos;
        s_pack_pos = pos + s_rec[r].size;
        s_resident[(uint32_t)r >> 5] |= 1u << (r & 31);
        const uint32_t elapsed = pack_ticks() - start;
        if (elapsed > g_pack_slowest_ticks) {
            g_pack_slowest_ticks = elapsed;
            g_pack_slowest_record = (uint32_t)r;
        }
        s_rep_px[r] = px;
        s_rep_bytes += s_rec[r].size;
        if (!g_pack_burst) texpack_end_burst();
    } else {
        free(px);
        texpack_end_burst();
    }
}

/* After a LoadImage of rect (x, y, w, h) from guest src. */
void texpack_note(int x, int y, int w, int h, u32 src)
{
    if (!s_state) texpack_open();
    texpack_forget(x, y, w, h);
    if (s_state < 0) return;
    if (!dims_known((uint32_t)w << 16 | (uint32_t)h)) return;
    g_texpack_loads++;
    const int32_t r = find(pixel_hash(src, (u32)(w * h * 2)), w, h);
#ifdef AC3_TEST_SCRIPT
    if (!(g_texpack_loads & 255)) rt_log("texpack: %u loads of pack sizes, %u recognised\n", (unsigned)g_texpack_loads, (unsigned)g_texpack_hits);
#endif
    if (r < 0) return;
    g_texpack_hits++;
    if (s_nlive == LIVE_N) s_live[0] = s_live[--s_nlive];   /* (full: the oldest-ish goes) */
    s_live[s_nlive++] = (TexLive){ (int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, r };
    s_ver++;
    uint64_t m[2];
    tiles_of(x, y, w, h, m);
    s_live_tiles[0] |= m[0]; s_live_tiles[1] |= m[1];
    load_replacement(r);
}

/* The pack record whose image covers PS1 VRAM (x, y), or -1. */
int texpack_at(int x, int y)
{
    for (int i = 0; i < s_nlive; i++) {
        const TexLive *l = &s_live[i];
        if (x >= l->x && x < l->x + l->w && y >= l->y && y < l->y + l->h) return l->rec;
    }
    return -1;
}

/* A polygon samples PS1 VRAM (x0, y0)..(x1, y1) inclusive, of the given
 * depth (0 4-bit, 1 8-bit, 2 16-bit): is that inside one live image with a
 * replacement? (The GS backend memoises the answer and checks the palette.) */
int texpack_lookup(int x0, int y0, int x1, int y1, int depth, TexRepInfo *out)
{
    if ((unsigned)depth > 2 || !s_rep_px || !s_nlive) return 0;
    const int t = ((y0 >> 6) & 7) * 16 + ((x0 >> 6) & 15);
    if (!((s_live_tiles[t >> 6] >> (t & 63)) & 1)) return 0;
    static const uint8_t k_depth[3] = { 4, 8, 16 };
    for (int i = 0; i < s_nlive; i++) {
        const TexLive *l = &s_live[i];
        if (x0 < l->x || y0 < l->y || x1 >= l->x + l->w || y1 >= l->y + l->h) continue;
        const TexRec *r = &s_rec[l->rec];
        if (r->depth != k_depth[depth] || !s_rep_px[l->rec]) return 0;
        const int texels = r->w * (depth == 0 ? 4 : depth == 1 ? 2 : 1);
        out->rec = l->rec; out->x = l->x; out->y = l->y;
        out->scale = r->scale; out->tw = (int16_t)(texels * r->scale); out->th = (int16_t)(r->h * r->scale);
        out->fmt = (int16_t)(r->flags & 0xFF);
        out->pal_n = depth < 2 && out->fmt < 3 ? (int16_t)((r->flags >> 8) * 16) : 0;   /* (formats 3, 4: any palette) */
        out->pal_hash = r->pal;
        out->pixels = s_rep_px[l->rec];
        return 1;
    }
    return 0;
}

/* The live images inside PS1 VRAM (x0, y0)..(x1, y1) inclusive (a texture
 * page) whose replacements keep the game's palette (formats 3 and 4) at 2x:
 * up to max of them into out; how many. (gs_texrep.c builds a 2x page of
 * them for the VU1 terrain.) */
int texpack_page_images(int x0, int y0, int x1, int y1, TexRepInfo *out, int max)
{
    int n = 0;
    if (!s_rep_px || !s_nlive) return 0;
    uint64_t mask[2];
    tiles_of(x0, y0, x1 - x0 + 1, y1 - y0 + 1, mask);
    if (!(mask[0] & s_live_tiles[0]) && !(mask[1] & s_live_tiles[1])) return 0;
    for (int i = 0; i < s_nlive && n < max; i++) {
        const TexLive *l = &s_live[i];
        if (l->x < x0 || l->y < y0 || l->x + l->w - 1 > x1 || l->y + l->h - 1 > y1) continue;
        const TexRec *r = &s_rec[l->rec];
        if (!s_rep_px[l->rec] || r->scale != 2 || (r->flags & 0xFF) != 3) continue;
        TexRepInfo *o = &out[n++];
        o->rec = l->rec; o->x = l->x; o->y = l->y; o->scale = 2;
        o->tw = (int16_t)(r->w * 4 * 2); o->th = (int16_t)(r->h * 2); o->fmt = 3; o->pal_n = 0; o->pal_hash = 0;
        o->pixels = s_rep_px[l->rec];
    }
    return n;
}

/* a version that changes whenever the live set or palettes change (the GS
 * backend's memo) */
uint32_t texpack_version(void)
{
    return s_ver;
}
