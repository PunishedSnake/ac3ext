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
    int32_t pos = k_pos[filter], neg = k_neg[filter];
    for (int i = 0; i < 28; i++) {
        int32_t n = (int16_t)((((b[2 + i / 2] >> ((i & 1) * 4)) & 15) << 12));
        n >>= shift;
        int32_t s = n + ((v->p1 * pos + v->p2 * neg + 32) >> 6);
        s = clamp16(s);
        v->p2 = v->p1; v->p1 = (int16_t)s;
        v->hist[3 + i] = (int16_t)s;
    }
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

/* ---- ADSR ----
 * env_tick() is the per-sample entry: most samples only count down the wait;
 * the step itself (env_step) runs when the wait expires. A sustain phase that
 * has reached its limit (7FFFh rising, 0 falling) no longer changes and is
 * parked (env_wait = INT32_MAX) until the next key-on/off. */
static void env_step(Voice *v, int idx);
static inline void env_tick(Voice *v, int idx)
{
    if (v->env_wait > 1) { v->env_wait--; return; }
    env_step(v, idx);
}

static void env_step(Voice *v, int idx)
{
    uint16_t a1 = R(0xC08 + idx * 16), a2 = R(0xC0A + idx * 16);
    int exp, dec, shift, step;
    switch (v->phase) {
    case PH_ATTACK:  exp = a1 >> 15; dec = 0; shift = (a1 >> 10) & 31; step = 7 - ((a1 >> 8) & 3); break;
    case PH_DECAY:   exp = 1; dec = 1; shift = (a1 >> 4) & 15; step = -8; break;
    case PH_SUSTAIN: exp = a2 >> 15; dec = (a2 >> 14) & 1; shift = (a2 >> 9) & 31;
                     step = dec ? -8 + ((a2 >> 6) & 3) : 7 - ((a2 >> 6) & 3); break;
    case PH_RELEASE: exp = (a2 >> 5) & 1; dec = 1; shift = a2 & 31; step = -8; break;
    default: return;
    }
    if (v->phase == PH_SUSTAIN && ((!dec && v->env >= 0x7FFF) || (dec && v->env <= 0))) { v->env_wait = 0x7FFFFFFF; return; }
    v->env_wait = 0;
    int32_t cycles = 1 << (shift > 11 ? shift - 11 : 0);
    int32_t delta = step << (shift < 11 ? 11 - shift : 0);
    if (exp && !dec && v->env > 0x6000) cycles *= 4;
    if (exp && dec) delta = delta * v->env / 0x8000;
    v->env_wait = cycles;
    int32_t e = v->env + delta;
    if (e < 0) e = 0;
    if (e > 0x7FFF) e = 0x7FFF;
    if (e == v->env && e && v->phase != PH_ATTACK) {
        v->env_wait = 0x7FFFFFFF;             /* exponential decrease stuck at a small level: */
        return;                               /* nothing changes until a register write */
    }
    v->env = e;
    if (v->phase == PH_ATTACK && e >= 0x7FFF) { v->phase = PH_DECAY; v->env_wait = 0; }
    else if (v->phase == PH_DECAY && e <= (int32_t)(((a1 & 15) + 1) * 0x800)) { v->phase = PH_SUSTAIN; v->env_wait = 0; }
    else if (v->phase == PH_RELEASE && e == 0) { v->phase = PH_OFF; v->on = 0; }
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
    v->env_wait = 0;
    s_endx &= ~(1u << i);
    decode_block(v);
}

static void key_off(int i)
{
    if (s_v[i].on && s_v[i].phase != PH_RELEASE) { s_v[i].phase = PH_RELEASE; s_v[i].env_wait = 0; }
}

/* an ADSR register write may un-park a sustaining voice */
static void adsr_written(int i) { if (s_v[i].phase != PH_OFF) s_v[i].env_wait = 0; }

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

/* Plain voice (no noise, no pitch modulation) over a run with a constant
 * envelope. Returns the samples done: fewer when a block end changed the
 * envelope (end without repeat) or stopped the voice. */
static inline __attribute__((always_inline))
int render_plain_t(Voice *v, int idx, int32_t *al, int32_t *ar, int16_t *co, int run,
                   int32_t vl, int32_t vr, uint32_t step, const int store)
{
    refresh(v);
    const int32_t env = v->env;
    const int16_t *h = v->hist;
    uint32_t ctr = v->counter;
    for (int k = 0; k < run; k++) {
        uint32_t ix = ctr >> 12;
        int32_t a = h[2 + ix], b = h[3 + ix];
        int32_t smp = ((a + (((b - a) * (int32_t)(ctr & 0xFFF)) >> 12)) * env) >> 15;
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
    return co ? render_plain_t(v, idx, al, ar, co, run, vl, vr, step, 1)
              : render_plain_t(v, idx, al, ar, NULL, run, vl, vr, step, 0);
}

/* Silent voice (envelope 0): only the play position moves. */
static int skip_silent(Voice *v, int idx, int16_t *co, int run, uint32_t step)
{
    memset(co, 0, (size_t)run * 2);
    uint32_t ctr = v->counter + step * (uint32_t)run;
    while (ctr >= (28u << 12)) {
        ctr -= 28u << 12;
        skip_block(v, idx);
        if (!v->on || v->env) break;                  /* (positions past here are approximate) */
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
    static int32_t accl[SPAN], accr[SPAN];
    static int16_t prev_out[SPAN], cur_out[SPAN], noise[SPAN];
    uint32_t pmon = (uint32_t)R(0xD90) | (uint32_t)R(0xD92) << 16;
    uint32_t non = (uint32_t)R(0xD94) | (uint32_t)R(0xD96) << 16;
    memset(accl, 0, (size_t)n * 4); memset(accr, 0, (size_t)n * 4);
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
            for (int k = 0; k < n && v->on; ) {
                int run = 0;
                if (!use_pmon && !use_noise && v->env_wait > 1) run = v->env_wait - 1 < n - k ? v->env_wait - 1 : n - k;
                if (run) {                                   /* envelope constant for the run */
#ifdef AC3_TRACE
                    s_st_run += run; if (!v->env) s_st_sil += run;
#endif
                    int done = v->env ? render_plain(v, i, accl + k, accr + k, need_out ? cur_out + k : NULL, run, vl, vr, pstep)
                                      : skip_silent(v, i, cur_out + k, run, pstep);
                    if (v->env_wait != 0x7FFFFFFF) v->env_wait -= done;
                    k += done;
                    continue;
                }
#ifdef AC3_TRACE
                s_st_on++;
#endif
                refresh(v);
                uint32_t idx = v->counter >> 12, frac = v->counter & 0xFFF;
                int32_t a = v->hist[2 + idx], b = v->hist[3 + idx];
                int32_t smp = use_noise ? noise[k] : a + (((b - a) * (int32_t)frac) >> 12);
                smp = smp * v->env >> 15;
                cur_out[k] = (int16_t)smp;
                accl[k] += smp * vl >> 15;
                accr[k] += smp * vr >> 15;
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
    for (int k = 0; k < n; k++) {
        int32_t l = accl[k], r = accr[k];
        if (s_cd_r != s_cd_w) {
            if (cd_on) {
                l += s_cd[s_cd_r % CD_RING][0] * cdl >> 15;
                r += s_cd[s_cd_r % CD_RING][1] * cdr >> 15;
            }
            s_cd_r++;
        }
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
        { char buf[256]; int o = 0; for (int i = 0; i < 24 && o < 230; i++) if (s_v[i].on) o += snprintf(buf + o, sizeof buf - o, " %d:%X/p%d/v%X", i, s_v[i].env, s_v[i].phase, R(0xC00 + i * 16) & 0x7FFF); rt_log("spu voices%s\n", buf); }
        s_kon_count = 0; s_voice_peak = 0; } }
#endif
    while (s_out_r != s_out_w) {
        uint32_t r = s_out_r % OUT_RING, n = s_out_w - s_out_r;
        if (r + n > OUT_RING) n = OUT_RING - r;
        audio_out_push(&s_out[r][0], n);
        s_out_r += n;
    }
}
