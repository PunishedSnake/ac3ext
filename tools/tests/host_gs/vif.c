/* host_gs/vif.c - what the VIF1 chain of a frame draws with vu1_far: every quad with its tile's origin, its corners, words
 * and the GS registers its material sets; the texture registers by the quad's own page and palette */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
extern void (*g_on_chain)(const uint64_t *, int);
static uint32_t vu[1024][4]; static uint64_t reg[256]; static uint8_t known[256];
static uint32_t *st; static int nst, cap;
static void put(const void *p, int words) { if (nst + words > cap) { cap = (nst + words) * 2 + 65536; st = realloc(st, 4ul * cap); } memcpy(st + nst, p, 4ul * words); nst += words; }
typedef struct { float o[4]; float v[4][3], cue[3]; uint32_t w[7]; uint64_t tex1, alpha, zbuf, prim, k1, k2; } Rec;
typedef struct { uint32_t key; uint64_t tex0, clut, mip; } Tex;
static Rec *rec; static int nrec, crec; static Tex tex[4096]; static int ntex; unsigned vif_bad, vif_kicks, vif_launch_quads;
static uint64_t q64(const uint32_t *q) { return q[0] | (uint64_t)q[1] << 32; }
static void kick(void)
{
    ++vif_kicks;
    const uint32_t *cnt = vu[4]; const float *o0 = (float *)vu[3]; uint32_t nq = cnt[1]; const uint32_t matbase = cnt[3] & 15, mode = cnt[2];
    static float org[32][4]; static uint32_t base[33]; static int tiles; 
    if (mode != 1) { /* transform: tiles of the group */
        const int group = mode >= 4 ? mode / 2 : 1;
        tiles = group; base[0] = 0; memcpy(org[0], o0, 16); base[1] = cnt[0];
        for (int i = 1; i < group; i++) { memcpy(org[i], vu[350 + i - 1], 12); org[i][3] = o0[3]; base[i + 1] = base[i] + vu[350 + i - 1][3]; }
    }
    vif_launch_quads += nq;
    for (uint32_t j = 0; j < nq; j++) {
        uint32_t w[9]; for (int k = 0; k < 9; k++) { const uint32_t *b = vu[397 + 9 * j + k]; w[k] = b[0] | b[1] << 8 | b[2] << 16 | b[3] << 24; }
        const uint32_t i0 = w[0] & 255; int t = 0; while (t + 1 < tiles && i0 >= base[t + 1]) t++;
        if (nrec == crec) rec = realloc(rec, sizeof *rec * (crec = crec * 2 + 4096));
        Rec *r = &rec[nrec++]; memset(r, 0, sizeof *r); memcpy(r->o, org[t], 16);
        const int packed = 0;
        for (int k = 0; k < 4; k++) { const uint32_t i = w[0] >> (8 * k) & 255; if (i < base[t] || i >= base[t + 1]) { ++vif_bad; if (getenv("VERB")) printf("index %u of quad %u tile %d base %u..%u mode %u\n", i, j, t, base[t], base[t+1], mode); } if (cnt[3] & 16) for (int c = 0; c < 3; c++) r->v[k][c] = (float)(int32_t)vu[141 + i][c]; else memcpy(r->v[k], vu[141 + i], 12); }
        const uint32_t c = w[8] >> 8 & 255; if (c < base[t] || c >= base[t + 1]) { ++vif_bad; if (getenv("VERB")) printf("cue %u base %u..%u\n", c, base[t], base[t+1]); }
        if (cnt[3] & 16) for (int k = 0; k < 3; k++) r->cue[k] = (float)(int32_t)vu[141 + c][k]; else memcpy(r->cue, vu[141 + c], 12);
        memcpy(r->w, w + 1, 28);
        const uint32_t m = 13 + 8 * ((w[8] & 255) + matbase); if (matbase && 0) ++vif_bad;
        const int regs = vu[m][0] & 0x7FFF; uint64_t R[256]; memcpy(R, reg, sizeof R);
        if (regs != 2 && regs != 6) { ++vif_bad; if (getenv("VERB")) printf("regs %d m %u id %u matbase %u nq %u mode %u nv %u key %08x lo %08x %08x\n", regs, m, w[8]&255, matbase, nq, mode, cnt[0], w[1]>>16<<16|w[2]>>16, vu[m][0], vu[m][1]); continue; }
        for (int k = 1; k <= regs; k++) R[vu[m + k][2] & 255] = q64(vu[m + k]);
        r->tex1 = R[0x15]; r->alpha = R[0x43]; r->zbuf = R[0x4F]; r->prim = q64(vu[m + 7]); r->k1 = q64((uint32_t *)vu[7]) ^ q64((uint32_t *)vu[8]); r->k2 = q64((uint32_t *)vu[5]) ^ q64((uint32_t *)vu[9]) ^ q64((uint32_t *)vu[0]);
        const uint32_t key = w[1] >> 16 << 16 | w[2] >> 16;
        int x = 0; while (x < ntex && tex[x].key != key) x++;
        if (x == ntex) tex[ntex++] = (Tex){ key, R[0x07], R[0x1C], R[0x35] };
        else if (tex[x].tex0 != R[0x07] || tex[x].clut != R[0x1C] || tex[x].mip != R[0x35]) { ++vif_bad; if (getenv("VERB")) printf("mat: quad %u of %u id %u key %08x regs %d mode %u tiles %d tex0 %llx/%llx clut %llx/%llx mip %llx/%llx\n", j, nq, w[8], key, regs, mode, tiles, tex[x].tex0, R[7], tex[x].clut, R[0x1c], tex[x].mip, R[0x35]); }
        if (regs == 6) for (int k = 1; k <= regs; k++) reg[vu[m + k][2] & 255] = q64(vu[m + k]); else for (int k = 1; k <= 2; k++) reg[vu[m + k][2] & 255] = q64(vu[m + k]);
    }
}
static void on_chain(const uint64_t *c, int n)
{
    nst = 0;
    for (int i = 0; i < n;) {
        const uint64_t t = c[2 * i]; const int id = t >> 28 & 7, qwc = t & 0xFFFF; put(&c[2 * i + 1], 2);
        if (id == 1) { put(&c[2 * i + 2], 4 * qwc); i += 1 + qwc; } else if (id == 3) { put((void *)(uintptr_t)(uint32_t)(t >> 32), 4 * qwc); i++; } else if (id == 7) break; else { printf("dma tag %d\n", id); abort(); }
    }
    for (int i = 0; i < nst;) {
        const uint32_t v = st[i++], cmd = v >> 24, num = v >> 16 & 255, imm = v & 0xFFFF;
        if (cmd == 0 || cmd == 1 || cmd == 0x10 || cmd == 0x11 || cmd == 0x13) continue;
        if (cmd == 0x14) { if (imm == 0) kick(); else kick(); continue; }
        if (cmd == 0x4A) { i += 2 * (num ? num : 256); continue; }
        if (cmd == 0x50) { const uint32_t *q = st + i; const int k = imm ? imm : 65536; i += 4 * k;
            for (int j = 0; j < k;) { const uint64_t g = q64(q + 4 * j); const int nl = g & 0x7FFF, flg = g >> 58 & 3, nr = g >> 60 ? g >> 60 : 16; j++;
                if (flg == 2) { j += nl; continue; } if (flg == 0) { if (nr == 1 && (q[4 * (j - 1) + 2] & 15) == 14) for (int a = 0; a < nl; a++) reg[q[4 * (j + a) + 2] & 255] = q64(q + 4 * (j + a)); j += nl * nr; } else j += (nl * nr + 1) / 2; }
            continue; }
        if (cmd >= 0x60 && cmd < 0x80) { const int cnt = num ? num : 256, vn = cmd >> 2 & 3, vl = cmd & 3, usn = imm >> 14 & 1; uint32_t at = imm & 1023; assert(vn == 3);
            const int bytes = vl == 0 ? 16 : vl == 1 ? 8 : 4; const uint8_t *p = (uint8_t *)(st + i);
            for (int k = 0; k < cnt; k++, at = (at + 1) & 1023, p += bytes) for (int c = 0; c < 4; c++) vu[at][c] = vl == 0 ? ((uint32_t *)p)[c] : vl == 1 ? usn ? ((uint16_t *)p)[c] : (uint32_t)(int32_t)((int16_t *)p)[c] : usn ? p[c] : (uint32_t)(int32_t)((int8_t *)p)[c];
            i += (cnt * bytes + 3) / 4; continue; }
        printf("vif %02x at %d of %d\n", cmd, i, nst); abort();
    }
}
static int cmp(const void *a, const void *b) { return memcmp(a, b, sizeof(Rec)); }
void vif_watch(void) { g_on_chain = on_chain; }
static int clash, nomip, nmat;
void vif_start(void) { nrec = ntex = clash = nomip = nmat = 0; vif_bad = vif_kicks = vif_launch_quads = 0; }
/* the palettes change here: until now one image a page, one palette a clut word */
void vif_band(void)
{
    for (int a = 0; a < ntex; a++) { nomip += !(tex[a].mip); for (int b = 0; b < a; b++) {
        const int same_page = (tex[a].key & 0x9F) == (tex[b].key & 0x9F), same_pal = tex[a].key >> 16 == tex[b].key >> 16;
        if (same_page != ((tex[a].tex0 & 0x3FFF) == (tex[b].tex0 & 0x3FFF))) clash++;
        if (same_pal && !((tex[a].tex0 >> 37 & 0x3FFF) == (tex[b].tex0 >> 37 & 0x3FFF) && tex[a].clut == tex[b].clut)) clash++; } }
    nmat += ntex;
    ntex = 0;
}
void vif_report(const char *file)
{
    vif_band();
    qsort(rec, nrec, sizeof *rec, cmp);
    uint64_t h = 1469598103934665603ull; for (size_t i = 0; i < nrec * sizeof(Rec); i++) h = (h ^ ((uint8_t *)rec)[i]) * 1099511628211ull;
    printf("vif: kicks %u, quads %d, bad %u, materials %d (clashes %d, without levels %d), set %016llx\n", vif_kicks, nrec, vif_bad, nmat, clash, nomip, (unsigned long long)h);
    if (file) { FILE *f = fopen(file, "wb"); fwrite(rec, sizeof *rec, nrec, f); fclose(f); }
}
