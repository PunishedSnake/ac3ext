/* code_layout.py's two inner loops.
 *
 * -DFILTER: a valgrind (lackey) memory trace on stdin; writes the addresses
 *   of the instructions executed between the two stores to g_flight_mark,
 *   one for every 16 bytes of code gone through, as 32-bit words.
 *   filter MARK OUT
 * else a library: the misses of the EE's instruction cache (16 KB, two ways,
 *   lines of 64 bytes) for a trace and a layout, and the annealing. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef FILTER
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const uint64_t mark = strtoull(argv[1], 0, 16);
    FILE *out = fopen(argv[2], "wb");
    static char line[256], buffer[1 << 20];
    setvbuf(stdin, buffer, _IOFBF, sizeof buffer);
    int on = 0;
    uint32_t last = 0;
    while (out && fgets(line, sizeof line, stdin)) {
        if (line[0] == 'I') {
            const uint32_t pc = (uint32_t)strtoull(line + 2, 0, 16);
            if (on == 1 && pc >> 4 != last) { last = pc >> 4; fwrite(&pc, 4, 1, out); }
        } else if (line[0] == ' ' && (line[1] == 'S' || line[1] == 'M') && strtoull(line + 3, 0, 16) == mark) ++on;
    }
    return !out || fclose(out);
}
#else
#include <math.h>
#include <time.h>

typedef struct { int n; const int32_t *f, *lo, *hi; } Trace;   /* function, first and last byte in it */

static long run(const Trace *t, const int64_t *base, long *per)
{
    static uint32_t tag[128][2];
    static uint8_t lru[128];
    memset(tag, 0xFF, sizeof tag); memset(lru, 0, sizeof lru);
    long misses = 0;
    uint32_t last = ~0u;
    for (int i = 0; i < t->n; ++i) {
        const int64_t at = base[t->f[i]];
        for (uint32_t l = (uint32_t)((at + t->lo[i]) >> 6), end = (uint32_t)((at + t->hi[i]) >> 6); l <= end; ++l) {
            if (l == last) continue;
            last = l;
            const int s = l & 127;
            if (tag[s][0] == l) lru[s] = 1;
            else if (tag[s][1] == l) lru[s] = 0;
            else { tag[s][lru[s]] = l; lru[s] ^= 1; ++misses; if (per) ++per[t->f[i]]; }
        }
    }
    return misses;
}

long layout_misses(int n, const int32_t *f, const int32_t *lo, const int32_t *hi, const int64_t *base, long *per)
{
    const Trace t = { n, f, lo, hi };
    return run(&t, base, per);
}

static uint64_t s_random = 88172645463325252ull;
static uint32_t rnd(void) { s_random ^= s_random << 13; s_random ^= s_random >> 7; s_random ^= s_random << 17; return (uint32_t)(s_random >> 16); }

static int64_t s_base[16384];
static const int32_t *s_lead;                    /* (functions of one name share a section name and stay together) */
static double cost(const int *order, int nf, const int32_t *size, const Trace *t, int nt, long *per)
{
    int64_t at = 0x100000;
    for (int i = 0; i < nf; ++i) { s_base[order[i]] = at + s_lead[order[i]]; at += size[order[i]]; }
    double sum = 0;
    for (int k = 0; k < nt; ++k) sum += run(&t[k], s_base, per);
    return sum;
}

/* order: nf of the functions, improved for `seconds`. size: what each takes up
 * with those of its name, lead: where it begins in that; base: where the
 * functions stay that have no section of their own (all: functions) */
double layout_anneal(int all, int nf, const int32_t *size, const int32_t *lead, const int64_t *base, int *order, int nt, const int *n, const int32_t *const *f,
                     const int32_t *const *lo, const int32_t *const *hi, double seconds, uint64_t seed, double heat)
{
    Trace t[16];
    if (all > 16384 || nt > 16) return -1;
    s_lead = lead;
    memcpy(s_base, base, all * sizeof *base);
    for (int k = 0; k < nt; ++k) t[k] = (Trace){ n[k], f[k], lo[k], hi[k] };
    s_random ^= seed * 0x9E3779B97F4A7C15ull;
    long *per = calloc(all, sizeof *per);
    int *best = malloc(nf * sizeof *best), *next = malloc(nf * sizeof *next);
    double now = cost(order, nf, size, t, nt, per), least = now, done;
    memcpy(best, order, nf * sizeof *best);
    const clock_t start = clock();
    for (long step = 1; (done = (double)(clock() - start) / CLOCKS_PER_SEC / seconds) < 1; ++step) {
        const double temperature = heat * (1 - done) * (1 - done) + 1;
        memcpy(next, order, nf * sizeof *next);
        long total = 0;                              /* a function, by its misses */
        for (int i = 0; i < nf; ++i) total += per[order[i]] + 1;
        long pick = (long)(((uint64_t)rnd() << 20 ^ rnd()) % (uint64_t)total);
        int p = 0;
        while ((pick -= per[order[p]] + 1) >= 0) ++p;
        const int kind = rnd() % 4;
        if (kind < 2) {                              /* it, or it and some after it, elsewhere */
            int len = kind ? 1 + rnd() % 6 : 1, moved[8], q;
            if (p + len > nf) len = nf - p;
            memcpy(moved, next + p, len * sizeof *next);
            memmove(next + p, next + p + len, (nf - p - len) * sizeof *next);
            q = rnd() & 1 ? p + (int)(rnd() % 31) - 15 : (int)(rnd() % (nf - len + 1));
            if (q < 0) q = 0;
            if (q > nf - len) q = nf - len;
            memmove(next + q + len, next + q, (nf - len - q) * sizeof *next);
            memcpy(next + q, moved, len * sizeof *next);
        } else {                                     /* two change places */
            int q = kind == 2 ? (int)(rnd() % nf) : p + (int)(rnd() % 21) - 10;
            if (q < 0) q = 0;
            if (q >= nf) q = nf - 1;
            const int x = next[p]; next[p] = next[q]; next[q] = x;
        }
        const double then = cost(next, nf, size, t, nt, NULL);
        if (then <= now || exp((now - then) / temperature) > (rnd() & 0xFFFFFF) / 16777216.0) {
            now = then;
            memcpy(order, next, nf * sizeof *next);
            if (now < least) { least = now; memcpy(best, order, nf * sizeof *best); }
        }
        if (step % 256 == 0) { memset(per, 0, all * sizeof *per); cost(order, nf, size, t, nt, per); }
    }
    memcpy(order, best, nf * sizeof *best);
    free(per); free(best); free(next);
    return least;
}
#endif
