/* PS1 SPU (1F801C00-1F801DFF), mixed in software on the EE.
 *
 * Follows the psx-spx SPU notes:
 *   24 voices: 4-bit ADPCM blocks (16 bytes, 28 samples, filters 0-4), loop
 *   start/end/repeat flags, ENDX, pitch counter (1000h = 44.1 kHz), pitch
 *   modulation from the previous voice, noise, ADSR (linear/exponential
 *   attack, exponential decay, sustain, release), fixed/sweep volumes;
 *   manual (FIFO) and DMA4 transfers into the 512 KB sound RAM; the SPU IRQ
 *   address; CD audio input (XA, see cdrom.c) mixed with the CD volume.
 * Interpolation is linear (the hardware's 4-point Gaussian is a later
 * refinement); reverb is not mixed yet.
 *
 * Timing: the SPU clock is 33.8688 MHz / 768 = 44100 Hz exactly. The mixer
 * catches up to the current guest time before every register access, so
 * key-ons land on the right sample; at each VBlank the produced samples go
 * to the audio output (audio_out.c).
 */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"
#include "spu_gauss.h"
#include <stdio.h>

#define SPU_RAM_SIZE 0x80000u
static uint8_t  s_ram[SPU_RAM_SIZE];
static uint16_t s_reg[0x200];                 /* 1F801C00..1F801FFF as halfwords */
#define R(off) s_reg[((off) - 0xC00) >> 1]

typedef struct {
    uint32_t addr, repeat;                    /* byte addresses in sound RAM */
    uint32_t counter;                         /* 12-bit fraction + sample index within the block */
    int16_t  hist[3 + 28];                    /* 3 samples of history, then the decoded block */
    int16_t  p1, p2;                          /* ADPCM filter state */
    uint8_t  flags, on, phase;                /* phase: 0 off, 1 attack, 2 decay, 3 sustain, 4 release */
    uint8_t  stale;                           /* hist not decoded: blocks were skipped while silent */
    int32_t  env;                             /* 0..7FFFh */
    int32_t  env_wait;
    int16_t  out;                             /* last output, for pitch modulation of the next voice */
} Voice;
enum { PH_OFF, PH_ATTACK, PH_DECAY, PH_SUSTAIN, PH_RELEASE };

static Voice    s_v[24];
static uint32_t s_endx, s_xfer_addr;
static uint64_t s_mix_cycles;                 /* guest cycle the mixer has produced output up to */
static int32_t  s_noise = 1, s_noise_wait;

/* output ring: stereo int16, consumed at VBlank */
#define OUT_RING 8192u
static int16_t  s_out[OUT_RING][2];
static uint32_t s_out_w, s_out_r;

/* CD audio input ring (44.1 kHz stereo, filled by cdrom.c) */
#define CD_RING 16384u
static int16_t  s_cd[CD_RING][2];
static uint32_t s_cd_w, s_cd_r;

static inline int16_t clamp16(int32_t v) { return (int16_t)(v < -32768 ? -32768 : v > 32767 ? 32767 : v); }

/* ---- ADPCM ---- */
static const int32_t k_pos[5] = { 0, 60, 115, 98, 122 };
static const int32_t k_neg[5] = { 0, 0, -52, -55, -60 };

static void check_irq(uint32_t addr, uint32_t len)
{
    uint16_t cnt = R(0xDAA);
    if (!(cnt & 0x40)) return;
    uint32_t irq = (uint32_t)R(0xDA4) * 8;
    if (irq - addr < len && !(R(0xDAE) & 0x40)) {
        R(0xDAE) |= 0x40;
        irq_raise(RT_IRQ_SPU);
    }
}

/* Decoded-block cache: looping sounds decode the same blocks with the same
 * filter history again and again. Keyed by block and incoming history, so a
 * hit is exactly what decoding would give; sound RAM writes drop entries. */
#define DCACHE 1024
typedef struct { uint32_t blk1; int16_t p1, p2, np1, np2; int16_t s[28]; } DecEntry;
static DecEntry s_dcache[DCACHE];

static void dcache_invalidate(uint32_t addr, uint32_t len)
{
    if (len >= DCACHE * 16) { for (int i = 0; i < DCACHE; i++) s_dcache[i].blk1 = 0; return; }
    for (uint32_t a = addr & ~15u; a < addr + len; a += 16) {
        DecEntry *e = &s_dcache[(a >> 4) & (DCACHE - 1)];
        if (e->blk1 == (((a & (SPU_RAM_SIZE - 1)) >> 4) + 1)) e->blk1 = 0;
    }
}

static void decode_block_irq(Voice *v, int irq)
{
    const uint8_t *b = &s_ram[v->addr & (SPU_RAM_SIZE - 1)];
    if (irq) check_irq(v->addr, 16);
    v->stale = 0;
    int shift = b[0] & 15, filter = (b[0] >> 4) & 7;
    if (shift > 12) shift = 9;
    if (filter > 4) filter = 4;
    v->flags = b[1];
    if (v->flags & 4) v->repeat = v->addr;    /* loop start */
    v->hist[0] = v->hist[28]; v->hist[1] = v->hist[29]; v->hist[2] = v->hist[30];
    uint32_t blk = (v->addr & (SPU_RAM_SIZE - 1)) >> 4;
    DecEntry *e = &s_dcache[blk & (DCACHE - 1)];
    if (e->blk1 == blk + 1 && e->p1 == v->p1 && e->p2 == v->p2) {
        memcpy(&v->hist[3], e->s, sizeof e->s);
        v->p1 = e->np1; v->p2 = e->np2;
        return;
    }
    e->blk1 = blk + 1; e->p1 = v->p1; e->p2 = v->p2;
    int32_t pos = k_pos[filter], neg = k_neg[filter];
    for (int i = 0; i < 28; i++) {
        int32_t n = (int16_t)((((b[2 + i / 2] >> ((i & 1) * 4)) & 15) << 12));
        n >>= shift;
        int32_t s = n + ((v->p1 * pos + v->p2 * neg + 32) >> 6);
        s = clamp16(s);
        v->p2 = v->p1; v->p1 = (int16_t)s;
        v->hist[3 + i] = (int16_t)s;
    }
    memcpy(e->s, &v->hist[3], sizeof e->s);
    e->np1 = v->p1; e->np2 = v->p2;
}

static void decode_block(Voice *v) { decode_block_irq(v, 1); }

/* end of the current block: flags decide where the next one comes from */
static void advance_block(Voice *v, int idx)
{
    if (v->flags & 1) {                       /* loop end */
        s_endx |= 1u << idx;
        if (v->flags & 2) v->addr = v->repeat;
        else { v->addr = v->repeat; v->phase = PH_RELEASE; v->env = 0; }   /* end without repeat: muted */
    } else {
        v->addr = (v->addr + 16) & (SPU_RAM_SIZE - 1);
    }
}

static void next_block(Voice *v, int idx) { advance_block(v, idx); decode_block(v); }

/* a silent voice walks its blocks without decoding: flags, loop start and IRQ only */
static void skip_block(Voice *v, int idx)
{
    advance_block(v, idx);
    const uint8_t *b = &s_ram[v->addr & (SPU_RAM_SIZE - 1)];
    check_irq(v->addr, 16);
    v->flags = b[1];
    if (v->flags & 4) v->repeat = v->addr;
    v->stale = 1;
}

static inline void refresh(Voice *v) { if (v->stale) decode_block_irq(v, 0); }

/* ---- ADSR (psx-spx "Envelope Operation", stepping as hardware-tested by
 * DuckStation) ----
 * rate = shift << 2 | step bits; a step happens when a 15-bit counter, advanced
 * by CounterIncrement each sample and cleared on every step, reaches 8000h.
 * env_wait holds the samples left until that step (it is recomputed at each
 * step and phase start), so env_tick() is a countdown on most samples. A phase
 * that can no longer change (sustain at its limit, rate 7Fh) is parked
 * (env_wait = INT32_MAX) until the next key-on/off or ADSR write. */
typedef struct { int32_t step; uint32_t inc; int dec; } EnvP;

static EnvP env_params(const Voice *v, int idx)
{
    uint16_t a1 = R(0xC08 + idx * 16), a2 = R(0xC0A + idx * 16);
    int exp, dec, rate, never = 0;
    switch (v->phase) {
    case PH_ATTACK:  exp = a1 >> 15; dec = 0; rate = (a1 >> 8) & 0x7F; never = rate == 0x7F; break;
    case PH_DECAY:   exp = 1; dec = 1; rate = ((a1 >> 4) & 0xF) << 2; break;
    case PH_SUSTAIN: exp = a2 >> 15; dec = (a2 >> 14) & 1; rate = (a2 >> 6) & 0x7F; never = rate == 0x7F; break;
    case PH_RELEASE: exp = (a2 >> 5) & 1; dec = 1; rate = (a2 & 0x1F) << 2; never = rate == 0x7C; break;
    default: { EnvP p = { 0, 0, 0 }; return p; }
    }
    int shift = rate >> 2;
    int32_t step = 7 - (rate & 3);
    if (dec) step = ~step;                                   /* +7..+4 -> -8..-5 */
    uint32_t inc = 0x8000;
    if (shift < 11) step <<= 11 - shift;
    else if (shift > 11) { inc = shift - 11 >= 16 ? 0 : 0x8000u >> (shift - 11); if (!never && !inc) inc = 1; }
    if (never) inc = 0;
    if (exp) {
        if (dec) step = (step * v->env) >> 15;               /* arithmetic shift: reaches 0 */
        else if (v->env >= 0x6000) {
            if (shift < 10) step >>= 2;
            else if (shift >= 11) inc >>= 2;
            else { step >>= 1; inc >>= 1; }
        }
    }
    EnvP p = { step, inc, dec };
    return p;
}

static void env_wait_set(Voice *v, int idx)
{
    EnvP p = env_params(v, idx);
    int limit = v->phase == PH_SUSTAIN && ((!p.dec && v->env >= 0x7FFF) || (p.dec && v->env <= 0));
    v->env_wait = (!p.inc || limit) ? 0x7FFFFFFF : (int32_t)((0x8000u + p.inc - 1) / p.inc);
}

static void env_step(Voice *v, int idx);
static inline void env_tick(Voice *v, int idx)
{
    if (v->env_wait > 1) { v->env_wait--; return; }
    env_step(v, idx);
}

static void env_step(Voice *v, int idx)
{
    if (v->phase == PH_OFF) return;
    EnvP p = env_params(v, idx);
    if (!p.inc) { v->env_wait = 0x7FFFFFFF; return; }
    int32_t e = v->env + p.step;
    if (e < 0) e = 0;
    if (e > 0x7FFF) e = 0x7FFF;
    v->env = e;
    uint16_t a1 = R(0xC08 + idx * 16);
    if (v->phase == PH_ATTACK && e >= 0x7FFF) v->phase = PH_DECAY;
    else if (v->phase == PH_DECAY && e <= (int32_t)(((a1 & 15) + 1) * 0x800)) v->phase = PH_SUSTAIN;
    else if (v->phase == PH_RELEASE && e == 0) { v->phase = PH_OFF; v->on = 0; return; }
    env_wait_set(v, idx);
}

static uint32_t s_kon_count;
#ifdef AC3_TRACE
static uint32_t s_st_on, s_st_run, s_st_sil;
#endif
#ifdef AC3_TRACE
static int32_t  s_voice_peak;
#endif
static void key_on(int i)
{
    s_kon_count++;
    Voice *v = &s_v[i];
    v->addr = (uint32_t)R(0xC06 + i * 16) * 8;            /* the repeat address is left alone: games set it first */
    v->counter = 0;
    v->stale = 0;
    v->p1 = v->p2 = 0;
    memset(v->hist, 0, sizeof v->hist);
    v->on = 1;
    v->phase = PH_ATTACK;
    v->env = 0;
    env_wait_set(v, i);
    s_endx &= ~(1u << i);
    decode_block(v);
}

static void key_off(int i)
{
    if (s_v[i].on && s_v[i].phase != PH_RELEASE) { s_v[i].phase = PH_RELEASE; env_wait_set(&s_v[i], i); }
}

/* an ADSR register write may un-park a sustaining voice */
static void adsr_written(int i) { if (s_v[i].phase != PH_OFF) env_wait_set(&s_v[i], i); }

static inline int32_t vol(uint16_t r)
{
    if (!(r & 0x8000)) return (int16_t)(r << 1);             /* fixed: bits 14-0 = volume / 2 */
    return (r & 0x1000) ? -0x7FFF : 0x7FFF;                  /* sweep: approximated by its end level */
}

/* ---- one output sample ---- */
static void noise_tick(void)
{
    uint16_t cnt = R(0xDAA);
    int shift = (cnt >> 10) & 15, step = ((cnt >> 8) & 3) + 4;
    s_noise_wait -= step;
    if (s_noise_wait < 0) {
        int fb = ((s_noise >> 15) ^ (s_noise >> 12) ^ (s_noise >> 11) ^ (s_noise >> 10) ^ 1) & 1;
        s_noise = (s_noise << 1) | fb;
        s_noise_wait += 0x20000 >> shift;
        if (s_noise_wait < 0) s_noise_wait += 0x20000 >> shift;
    }
}

/* ---- reverb (psx-spx "SPU Reverb Formula"), 22050 Hz: one step every
 * other output sample, its result held for both ---- */
static uint32_t s_rev_addr;
static int s_rev_phase;
static int32_t s_rev_out_l, s_rev_out_r;

static inline uint32_t rev_ea(uint32_t off_bytes)  /* off may be "negative" (mod 2^32) */
{
    int32_t base = (int32_t)R(0xDA2) * 8, size = (int32_t)SPU_RAM_SIZE - base;
    int32_t rel = (int32_t)(s_rev_addr - (uint32_t)base) + (int32_t)off_bytes;
    if (__builtin_expect(rel >= size || rel < 0, 0)) {   /* wrap inside [mBASE, 80000h) */
        if (size <= 0) return 0;
        rel %= size;
        if (rel < 0) rel += size;
    }
    return (uint32_t)(base + rel) & (SPU_RAM_SIZE - 2);
}
static inline int32_t rev_rd(uint32_t off) { int16_t v; memcpy(&v, &s_ram[rev_ea(off)], 2); return v; }
static void dcache_invalidate(uint32_t addr, uint32_t len);
static inline void rev_wr(uint32_t off, int32_t v)
{
    int16_t s = clamp16(v);
    uint32_t a = rev_ea(off);
    memcpy(&s_ram[a], &s, 2);
    if (__builtin_expect(s_dcache[(a >> 4) & (DCACHE - 1)].blk1 == (a >> 4) + 1, 0)) s_dcache[(a >> 4) & (DCACHE - 1)].blk1 = 0;
}
#define RR(o) ((uint32_t)R(o) * 8u)                 /* address register, bytes */
#define RV(o) ((int32_t)(int16_t)R(o))              /* volume register */

static void reverb(int32_t inl, int32_t inr, int32_t *outl, int32_t *outr)
{
    if (s_rev_phase ^= 1) {
        uint32_t base = (uint32_t)R(0xDA2) * 8;
        if (s_rev_addr < base) s_rev_addr = base;
        int32_t lin = inl * RV(0xDFC) >> 15, rin = inr * RV(0xDFE) >> 15;
        int32_t iir = RV(0xDC4), wall = RV(0xDCE);
        /* same side / different side reflections */
        rev_wr(RR(0xDD4), (((lin + (rev_rd(RR(0xDE0)) * wall >> 15) - rev_rd(RR(0xDD4) - 2)) * iir) >> 15) + rev_rd(RR(0xDD4) - 2));
        rev_wr(RR(0xDD6), (((rin + (rev_rd(RR(0xDE2)) * wall >> 15) - rev_rd(RR(0xDD6) - 2)) * iir) >> 15) + rev_rd(RR(0xDD6) - 2));
        rev_wr(RR(0xDE4), (((lin + (rev_rd(RR(0xDF2)) * wall >> 15) - rev_rd(RR(0xDE4) - 2)) * iir) >> 15) + rev_rd(RR(0xDE4) - 2));
        rev_wr(RR(0xDE6), (((rin + (rev_rd(RR(0xDF0)) * wall >> 15) - rev_rd(RR(0xDE6) - 2)) * iir) >> 15) + rev_rd(RR(0xDE6) - 2));
        /* early echo */
        int32_t lo = (RV(0xDC6) * rev_rd(RR(0xDD8)) + RV(0xDC8) * rev_rd(RR(0xDDC)) + RV(0xDCA) * rev_rd(RR(0xDE8)) + RV(0xDCC) * rev_rd(RR(0xDEC))) >> 15;
        int32_t ro = (RV(0xDC6) * rev_rd(RR(0xDDA)) + RV(0xDC8) * rev_rd(RR(0xDDE)) + RV(0xDCA) * rev_rd(RR(0xDEA)) + RV(0xDCC) * rev_rd(RR(0xDEE))) >> 15;
        /* late reverb all-pass filters */
        int32_t apf1 = RV(0xDD0), apf2 = RV(0xDD2);
        uint32_t d1 = RR(0xDC0), d2 = RR(0xDC2);
        int32_t t;
        t = rev_rd(RR(0xDF4) - d1); lo = clamp16(lo - (apf1 * t >> 15)); rev_wr(RR(0xDF4), lo); lo = (lo * apf1 >> 15) + t;
        t = rev_rd(RR(0xDF6) - d1); ro = clamp16(ro - (apf1 * t >> 15)); rev_wr(RR(0xDF6), ro); ro = (ro * apf1 >> 15) + t;
        t = rev_rd(RR(0xDF8) - d2); lo = clamp16(lo - (apf2 * t >> 15)); rev_wr(RR(0xDF8), lo); lo = (lo * apf2 >> 15) + t;
        t = rev_rd(RR(0xDFA) - d2); ro = clamp16(ro - (apf2 * t >> 15)); rev_wr(RR(0xDFA), ro); ro = (ro * apf2 >> 15) + t;
        s_rev_out_l = clamp16(lo) * RV(0xD84) >> 15;
        s_rev_out_r = clamp16(ro) * RV(0xD86) >> 15;
        s_rev_addr += 2;
        if (s_rev_addr >= SPU_RAM_SIZE) s_rev_addr = base;
    }
    *outl = s_rev_out_l; *outr = s_rev_out_r;
}

/* 4-point Gaussian interpolation (psx-spx): h points at the sample position in
 * hist[] (h[0..3] = oldest, older, old, new), i = pitch counter bits 4-11. */
/* Set by the display pacing (EE) while the game runs behind real time: voices
 * then use linear interpolation, which costs a quarter of the Gaussian one. */
int g_behind;
static int16_t s_g4[256][4];                  /* per index: the four weights, adjacent */
static void gauss_init(void)
{
    for (int i = 0; i < 256; i++) {
        s_g4[i][0] = k_gauss[0x0FF - i]; s_g4[i][1] = k_gauss[0x1FF - i];
        s_g4[i][2] = k_gauss[0x100 + i]; s_g4[i][3] = k_gauss[0x000 + i];
    }
}
static inline int32_t gauss4(const int16_t *h, uint32_t ctr)
{
    const int16_t *g = s_g4[(ctr >> 4) & 0xFF];
    return ((g[0] * h[0]) >> 15) + ((g[1] * h[1]) >> 15) + ((g[2] * h[2]) >> 15) + ((g[3] * h[3]) >> 15);
}

/* Plain voice (no noise, no pitch modulation) over a run with a constant
 * envelope. Returns the samples done: fewer when a block end changed the
 * envelope (end without repeat) or stopped the voice. */
static inline __attribute__((always_inline))
int render_plain_t(Voice *v, int idx, int32_t *al, int32_t *ar, int16_t *co, int run,
                   int32_t vl, int32_t vr, uint32_t step, const int store, const int gauss)
{
    refresh(v);
    const int32_t env = v->env;
    const int16_t *h = v->hist;
    uint32_t ctr = v->counter;
    for (int k = 0; k < run; k++) {
        int32_t smp;
        if (gauss) smp = (gauss4(h + (ctr >> 12), ctr) * env) >> 15;
        else {
            int32_t a = h[2 + (ctr >> 12)], b = h[3 + (ctr >> 12)];
            smp = ((a + (((b - a) * (int32_t)(ctr & 0xFFF)) >> 12)) * env) >> 15;
        }
        if (store) co[k] = (int16_t)smp;
        al[k] += smp * vl >> 15;
        ar[k] += smp * vr >> 15;
        ctr += step;
        if (ctr >= (28u << 12)) {
            do { ctr -= 28u << 12; next_block(v, idx); } while (ctr >= (28u << 12));
            if (v->env != env || !v->on) { v->counter = ctr; return k + 1; }
        }
    }
    v->counter = ctr;
    return run;
}

/* the span output is only needed when the next voice is pitch-modulated by it */
static int render_plain(Voice *v, int idx, int32_t *al, int32_t *ar, int16_t *co, int run,
                        int32_t vl, int32_t vr, uint32_t step)
{
    if (__builtin_expect(g_behind, 0))                 /* running behind real time: cheaper linear */
        return co ? render_plain_t(v, idx, al, ar, co, run, vl, vr, step, 1, 0)
                  : render_plain_t(v, idx, al, ar, NULL, run, vl, vr, step, 0, 0);
    return co ? render_plain_t(v, idx, al, ar, co, run, vl, vr, step, 1, 1)
              : render_plain_t(v, idx, al, ar, NULL, run, vl, vr, step, 0, 1);
}

/* Silent voice (envelope or both volumes 0): only the play position moves. */
static int skip_silent(Voice *v, int idx, int16_t *co, int run, uint32_t step)
{
    memset(co, 0, (size_t)run * 2);
    uint32_t ctr = v->counter + step * (uint32_t)run;
    int32_t env0 = v->env;
    while (ctr >= (28u << 12)) {
        ctr -= 28u << 12;
        skip_block(v, idx);
        if (!v->on || v->env != env0) break;          /* (positions past here are approximate) */
    }
    v->counter = ctr % (28u << 12);
    return run;
}

/* Mix n samples (n <= SPAN), voice by voice: each voice renders the whole span
 * with its state in registers; the previous voice's span output drives pitch
 * modulation, noise is precomputed for the span. */
#define SPAN 512
static void mix_span(int n)
{
    static int ready;
    if (!ready) { gauss_init(); ready = 1; }
    static int32_t accl[SPAN], accr[SPAN], waccl[SPAN], waccr[SPAN];   /* dry / reverb-send voices */
    static int16_t prev_out[SPAN], cur_out[SPAN], noise[SPAN];
    uint32_t pmon = (uint32_t)R(0xD90) | (uint32_t)R(0xD92) << 16;
    uint32_t non = (uint32_t)R(0xD94) | (uint32_t)R(0xD96) << 16;
    uint32_t eon = (uint32_t)R(0xD98) | (uint32_t)R(0xD9A) << 16;
    memset(accl, 0, (size_t)n * 4); memset(accr, 0, (size_t)n * 4);
    if (eon) { memset(waccl, 0, (size_t)n * 4); memset(waccr, 0, (size_t)n * 4); }
    memset(prev_out, 0, (size_t)n * 2);
    if (non) for (int k = 0; k < n; k++) { noise_tick(); noise[k] = (int16_t)s_noise; }
    for (int i = 0; i < 24; i++) {
        Voice *v = &s_v[i];
        int use_pmon = i > 0 && ((pmon >> i) & 1), use_noise = (non >> i) & 1;
        if (!v->on) { if (pmon & (2u << i)) memset(cur_out, 0, (size_t)n * 2); }
        else {
            int32_t vl = vol(R(0xC00 + i * 16)), vr = vol(R(0xC02 + i * 16));
            uint32_t pitch = R(0xC04 + i * 16);
            uint32_t pstep = pitch > 0x3FFF ? 0x3FFF : pitch;
            int need_out = (pmon >> (i + 1)) & 1;
            int32_t *AL = ((eon >> i) & 1) ? waccl : accl, *AR = ((eon >> i) & 1) ? waccr : accr;
            for (int k = 0; k < n && v->on; ) {
                int run = 0;
                if (!use_pmon && !use_noise && v->env_wait > 1) run = v->env_wait - 1 < n - k ? v->env_wait - 1 : n - k;
                if (run) {                                   /* envelope constant for the run */
#ifdef AC3_TRACE
                    s_st_run += run; if (!v->env) s_st_sil += run;
#endif
                    int audible = v->env && (vl | vr | need_out);   /* volume 0: only the position moves */
                    int done = audible ? render_plain(v, i, AL + k, AR + k, need_out ? cur_out + k : NULL, run, vl, vr, pstep)
                                      : skip_silent(v, i, cur_out + k, run, pstep);
                    if (v->env_wait != 0x7FFFFFFF) v->env_wait -= done;
                    k += done;
                    continue;
                }
#ifdef AC3_TRACE
                s_st_on++;
#endif
                refresh(v);
                uint32_t idx = v->counter >> 12;
                int32_t smp = use_noise ? noise[k] : gauss4(v->hist + idx, v->counter);
                smp = smp * v->env >> 15;
                cur_out[k] = (int16_t)smp;
                AL[k] += smp * vl >> 15;
                AR[k] += smp * vr >> 15;
                uint32_t step = pitch;
                if (use_pmon) step = (uint32_t)(((int32_t)(int16_t)step * (prev_out[k] + 0x8000)) >> 15) & 0xFFFF;
                if (step > 0x3FFF) step = 0x3FFF;
                v->counter += step;
                while ((v->counter >> 12) >= 28) { v->counter -= 28u << 12; next_block(v, i); }
                env_tick(v, i);
                k++;
            }
        }
        if (pmon & (2u << i)) {                      /* next voice is modulated by this one */
            if (!v->on) memset(cur_out, 0, (size_t)n * 2);
            memcpy(prev_out, cur_out, (size_t)n * 2);
        }
    }
    int cd_on = R(0xDAA) & 1;
    int32_t cdl = (int16_t)R(0xDB0), cdr = (int16_t)R(0xDB2);
    int32_t ml = vol(R(0xD80)), mr = vol(R(0xD82));
    if (!(R(0xDAA) & 0x4000)) ml = mr = 0;                   /* SPUCNT bit 14 = unmute */
    int rev_on = (R(0xDAA) & 0x80) != 0, cd_rev = (R(0xDAA) & 0x04) != 0;
    if (!eon) { memset(waccl, 0, (size_t)n * 4); memset(waccr, 0, (size_t)n * 4); }
    for (int k = 0; k < n; k++) {
        int32_t wl = waccl[k], wr = waccr[k];
        int32_t l = accl[k] + wl, r = accr[k] + wr;
        if (s_cd_r != s_cd_w) {
            if (cd_on) {
                int32_t a = s_cd[s_cd_r % CD_RING][0] * cdl >> 15, b = s_cd[s_cd_r % CD_RING][1] * cdr >> 15;
                l += a; r += b;
                if (cd_rev) { wl += a; wr += b; }
            }
            s_cd_r++;
        }
        if (rev_on) { int32_t ol, orr; reverb(clamp16(wl), clamp16(wr), &ol, &orr); l += ol; r += orr; }
        l = l * ml >> 15; r = r * mr >> 15;
        uint32_t w = s_out_w % OUT_RING;
        s_out[w][0] = clamp16(l); s_out[w][1] = clamp16(r);
        s_out_w++;
    }
    if (s_out_w - s_out_r > OUT_RING) s_out_r = s_out_w - OUT_RING;  /* drop the oldest */
}

/* Run the mixer up to the current guest time. */
#define CYC_PER_SAMPLE 768u                                  /* 33.8688 MHz / 768 = 44100 Hz */
static void catch_up(uint32_t min_samples)
{
    uint64_t d = rt_cycles() - s_mix_cycles;
    if (d < (uint64_t)min_samples * CYC_PER_SAMPLE) return;
    uint32_t t0 = prof_now();
    PROF_IN(2);
    if (d > 44100u * CYC_PER_SAMPLE) {                       /* after long stalls: at most 1 s */
        s_mix_cycles += d - 44100u * CYC_PER_SAMPLE;
        d = 44100u * CYC_PER_SAMPLE;
    }
    uint32_t n = (uint32_t)d / CYC_PER_SAMPLE;
    s_mix_cycles += (uint64_t)n * CYC_PER_SAMPLE;
    if (R(0xDAA) & 0x8000)                                   /* SPU enabled */
        while (n) { uint32_t m = n > SPAN ? SPAN : n; mix_span((int)m); n -= m; }
    PROF_OUT();
    prof_add(PROF_SPU, t0);
}

/* Run the mixer up to the current guest time. */
void spu_catch_up(void) { catch_up(1); }

/* ---- registers ---- */
uint32_t spu_read(uint32_t off, int width)
{
    spu_catch_up();
    uint32_t a = off & ~1u;
    if (a < 0xD80 && (a & 15) == 0xC) return (uint32_t)s_v[(a - 0xC00) >> 4].env;   /* current ADSR level */
    if (a == 0xD9C) return s_endx & 0xFFFF;
    if (a == 0xD9E) return s_endx >> 16;
    if (a == 0xDAE) return (R(0xDAE) & 0x40) | (R(0xDAA) & 0x3F);                    /* SPUSTAT: never busy */
    if (a >= 0xE00 && a < 0xE60) {                                                    /* current voice volumes */
        int i = (int)(a - 0xE00) >> 2;
        return (uint16_t)(s_v[i].env);
    }
    uint32_t v = R(a);
    if (width == 4) v |= (uint32_t)R(a + 2) << 16;
    return v;
}

static void write16(uint32_t a, uint16_t v)
{
#ifdef AC3_TRACE
    { static uint32_t n; if ((a == 0xD88 || a == 0xD8A || a == 0xD80 || a == 0xDAA) && v && n++ < 60) rt_log("spu: w %03X = %04X\n", a, v); }
#endif
    if (a < 0xD80 && (a & 15) == 0xE) {                      /* repeat address */
        R(a) = v;
        s_v[(a - 0xC00) >> 4].repeat = (uint32_t)v * 8;
        return;
    }
    if (a < 0xD80 && ((a & 15) == 0x8 || (a & 15) == 0xA)) { R(a) = v; adsr_written((int)(a - 0xC00) >> 4); return; }
    switch (a) {
    case 0xD88: for (int i = 0; i < 16; i++) if (v >> i & 1) key_on(i); return;
    case 0xD8A: for (int i = 0; i < 8; i++) if (v >> i & 1) key_on(16 + i); return;
    case 0xD8C: for (int i = 0; i < 16; i++) if (v >> i & 1) key_off(i); return;
    case 0xD8E: for (int i = 0; i < 8; i++) if (v >> i & 1) key_off(16 + i); return;
    case 0xD9C: case 0xD9E: return;                          /* ENDX: read-only */
    case 0xDA6: R(a) = v; s_xfer_addr = (uint32_t)v * 8; return;
    case 0xDA8:                                              /* manual transfer FIFO */
        check_irq(s_xfer_addr, 2);
        dcache_invalidate(s_xfer_addr, 2);
        memcpy(&s_ram[s_xfer_addr & (SPU_RAM_SIZE - 1)], &v, 2);
        s_xfer_addr = (s_xfer_addr + 2) & (SPU_RAM_SIZE - 1);
        return;
    case 0xDAA:
        R(a) = v;
        if (!(v & 0x40)) R(0xDAE) &= (uint16_t)~0x40;          /* IRQ disable acknowledges */
        return;
    case 0xDAE: return;
    }
    R(a) = v;
}

void spu_write(uint32_t off, uint32_t value, int width)
{
    spu_catch_up();
    write16(off & ~1u, (uint16_t)value);
    if (width == 4) write16((off & ~1u) + 2, (uint16_t)(value >> 16));
}

/* DMA4: words between RAM and sound RAM at the transfer address. */
void spu_dma(uint32_t addr, uint32_t words, int to_spu)
{
    spu_catch_up();
    if (to_spu) dcache_invalidate(s_xfer_addr & (SPU_RAM_SIZE - 1), words * 4);
    for (uint32_t i = 0; i < words; i++) {
        uint32_t a = 0x80000000u | ((addr + 4 * i) & 0x1FFFFC);
        uint32_t o = s_xfer_addr & (SPU_RAM_SIZE - 1);
        if (to_spu) { uint32_t w = psx_read_word(a); memcpy(&s_ram[o], &w, 4); }
        else { uint32_t w; memcpy(&w, &s_ram[o], 4); psx_write_word(a, w); }
        s_xfer_addr = (s_xfer_addr + 4) & (SPU_RAM_SIZE - 1);
    }
    check_irq(s_xfer_addr - words * 4, words * 4);
}

/* CD audio input (44.1 kHz stereo). */
void spu_cd_push(int16_t l, int16_t r)
{
    if (s_cd_w - s_cd_r >= CD_RING) return;                  /* full: drop */
    uint32_t w = s_cd_w % CD_RING;
    s_cd[w][0] = l; s_cd[w][1] = r;
    s_cd_w++;
}
uint32_t spu_cd_queued(void) { return s_cd_w - s_cd_r; }

/* VBlank: catch up and hand the new samples to the output. */
void spu_vblank(void)
{
    spu_catch_up();
#ifdef AC3_TRACE
    { static uint32_t f; if (++f % 600 == 0) { int act = 0; for (int i = 0; i < 24; i++) act += s_v[i].on;
        rt_log("spu: %u key-ons, %d voices active, voice peak %d, cd queued %u, generic %u run %u silent %u\n", s_kon_count, act, s_voice_peak, spu_cd_queued(), s_st_on, s_st_run, s_st_sil); s_st_on = s_st_run = s_st_sil = 0;
        { char buf[256]; int o = 0; for (int i = 0; i < 24 && o < 230; i++) if (s_v[i].on) o += snprintf(buf + o, sizeof buf - o, " %d:%X/p%d/v%X", i, s_v[i].env, s_v[i].phase, R(0xC00 + i * 16) & 0x7FFF); rt_log("spu voices%s | cnt %04X eon %04X%04X rvol %04X/%04X\n", buf, R(0xDAA), R(0xD9A), R(0xD98), R(0xD84), R(0xD86)); }
        s_kon_count = 0; s_voice_peak = 0; } }
#endif
    while (s_out_r != s_out_w) {
        uint32_t r = s_out_r % OUT_RING, n = s_out_w - s_out_r;
        if (r + n > OUT_RING) n = OUT_RING - r;
        audio_out_push(&s_out[r][0], n);
        s_out_r += n;
    }
}
