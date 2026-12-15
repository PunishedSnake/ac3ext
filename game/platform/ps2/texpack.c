/*
 * texpack.c - the texture pack: the game's images recognised by content
 * (docs/ASSETS.md, stage 1; the pack format: tools/ac3lib/texpack.py).
 *
 * The builder writes TEXPACK.BIN from the user's ACE.BPB: one record per
 * distinct TIM pixel block, keyed by a 64-bit hash of the bytes the game
 * hands LoadImage. Each LoadImage whose size is a pack size is hashed here;
 * a match is noted in the live table (where the image now sits in PS1
 * VRAM), and any other write over that spot retires it. That table is what
 * replacement drawing (stage 1b: the record's PSMCT16 image at 1, 2 or 4x,
 * sampled with scaled UVs) will look up; for now it is counted.
 *
 * Only the index (24 bytes a record) is read at start; replacement images
 * stay in the file until a draw needs them.
 */
#include "core/mem.h"
#include "platform/machine.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

typedef struct {
    uint64_t hash;
    uint16_t w, h;
    uint8_t depth, scale;
    uint16_t flags;
    uint32_t off, size;
} TexRec;

typedef struct { int16_t x, y, w, h; int32_t rec; } TexLive;

#define LIVE_N 512
#define DIMS_N 1024                        /* open-addressed set of w << 16 | h */
static TexRec *s_rec;
static uint32_t s_nrec, s_data_at;
static uint32_t s_dims[DIMS_N];
static TexLive s_live[LIVE_N];
static int s_nlive, s_state;               /* 0 not tried, 1 loaded, -1 none */
static uint64_t s_live_tiles[2];           /* 64x64 VRAM tiles (row * 16 + column) the live images touch */
uint32_t g_texpack_loads, g_texpack_hits;  /* LoadImages of pack sizes, matches */

static inline uint32_t dims_slot(uint32_t k) { return (k * 2654435761u) >> 22; }

static void texpack_open(void)
{
    s_state = -1;
    FILE *f = storage_open_mode("TEXPACK.BIN", "rb");
    if (!f) return;
    uint32_t head[4];
    if (fread(head, 4, 4, f) != 4 || memcmp(head, "TPK1", 4) || !head[1] || head[1] > 65536) { fclose(f); return; }
    s_rec = (TexRec *)malloc(head[1] * sizeof(TexRec));
    if (!s_rec || fread(s_rec, sizeof(TexRec), head[1], f) != head[1]) { free(s_rec); s_rec = NULL; fclose(f); return; }
    fclose(f);
    s_nrec = head[1];
    s_data_at = head[2];
    for (uint32_t i = 0; i < s_nrec; i++) {
        const uint32_t k = (uint32_t)s_rec[i].w << 16 | s_rec[i].h;
        for (uint32_t j = dims_slot(k); ; j = (j + 1) & (DIMS_N - 1)) {
            if (s_dims[j] == k) break;
            if (!s_dims[j]) { s_dims[j] = k; break; }
        }
    }
    s_state = 1;
    rt_log("texpack: %u images\n", (unsigned)s_nrec);
}

static int dims_known(uint32_t k)
{
    for (uint32_t j = dims_slot(k); s_dims[j]; j = (j + 1) & (DIMS_N - 1))
        if (s_dims[j] == k) return 1;
    return 0;
}

/* (the builder's pixel_hash: FNV-1a over little-endian 64-bit words) */
static uint64_t pixel_hash(u32 src, u32 bytes)
{
    uint64_t h = 0xcbf29ce484222325ull;
    const u8 *p = mem_ptr(src, bytes);
    if (p) {
        u32 i = 0;
        for (; i + 8 <= bytes; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h = (h ^ w) * 0x100000001b3ull; }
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
    return lo < s_nrec && s_rec[lo].hash == hash && s_rec[lo].w == w && s_rec[lo].h == h ? (int32_t)lo : -1;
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

/* Any write over (x, y, w, h) of PS1 VRAM: images there are gone. Called
 * for every EE-side VRAM write (bands of a LoadImage, copies, rows), so
 * the tile mask turns almost all of them away at once. */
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
        s_live_tiles[0] = s_live_tiles[1] = 0;
        for (int i = 0; i < s_nlive; i++) {
            tiles_of(s_live[i].x, s_live[i].y, s_live[i].w, s_live[i].h, m);
            s_live_tiles[0] |= m[0]; s_live_tiles[1] |= m[1];
        }
    }
}

/* After a LoadImage of rect (x, y, w, h) from guest src. */
void texpack_note(int x, int y, int w, int h, u32 src)
{
    if (!s_state) texpack_open();
    texpack_forget(x, y, w, h);
    if (s_state < 0 || !dims_known((uint32_t)w << 16 | (uint32_t)h)) return;
    g_texpack_loads++;
    const int32_t r = find(pixel_hash(src, (u32)(w * h * 2)), w, h);
#ifdef AC3_TEST_SCRIPT
    if (!(g_texpack_loads & 255)) rt_log("texpack: %u loads of pack sizes, %u recognised\n", (unsigned)g_texpack_loads, (unsigned)g_texpack_hits);
#endif
    if (r < 0) return;
    g_texpack_hits++;
    if (s_nlive == LIVE_N) s_live[0] = s_live[--s_nlive];   /* (full: the oldest-ish goes) */
    s_live[s_nlive++] = (TexLive){ (int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, r };
    uint64_t m[2];
    tiles_of(x, y, w, h, m);
    s_live_tiles[0] |= m[0]; s_live_tiles[1] |= m[1];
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
