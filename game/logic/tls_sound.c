/*
 * logic/tls_sound.c - what the ADF-01's laser sounds like while it burns.
 *
 * The game has no sound for it. The O.S.L.'s, which it borrowed, is a shot: it
 * dies away and began again every 1.2 s. A beam that burns for five seconds
 * needs one that goes on, so this makes one: nothing of the disc's, a low
 * growl of two saw teeth a little apart, a ring above it, and a crackle that
 * comes and goes with the growl. Every part of it fits the loop a whole number
 * of times, the noise's filters are run in before the piece that is kept, and
 * so its end goes over into its beginning. The sound unit repeats it by itself
 * (platform/spu.h, the beam).
 *
 * Made once, when an aircraft that has the laser first takes off.
 */
#include "logic/tls.h"
#include "platform/spu.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { BLOCKS = 1716, SAMPLES = 28 * BLOCKS, RATE = 24000, WAVE = 1024 };     /* 2.002 s */

/* turns: whole times round in the loop, 0.4995 Hz each */
static float wave(const float *sine, u32 turns, u32 at, float from)
{
    const u32 k = (u32)((u64)turns * at % SAMPLES);
    return sine[(u32)((float)k * ((float)WAVE / SAMPLES) + from * WAVE) & (WAVE - 1)];
}

static void make(s16 *out)
{
    float *const sine = malloc(WAVE * sizeof *sine), *const noise = malloc(SAMPLES * sizeof *noise);
    if (!sine || !noise) { free(sine); free(noise); memset(out, 0, SAMPLES * sizeof *out); return; }
    for (u32 k = 0; k < WAVE; ++k) sine[k] = sinf((float)k * 6.2831853f / WAVE);
    /* noise between 1.5 and 7 kHz; twice round: the second time it goes on from its own end */
    float low = 0, high = 0, high2 = 0;
    for (u32 k = 0; k < 2 * SAMPLES; ++k) {
        u32 h = (k % SAMPLES) * 0x9E3779B1u;
        h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
        const float n = (float)(s32)h / 2147483648.0f;
        low += (n - low) * 0.55f;
        high += (low - high) * 0.32f;
        high2 += (low - high - high2) * 0.32f;
        noise[k % SAMPLES] = low - high - high2;
    }
    for (u32 k = 0; k < SAMPLES; ++k) {
        float growl = 0;
        for (u32 n = 1; n <= 14; ++n) growl += (wave(sine, 110 * n, k, 0.13f * (float)(n * n)) + 0.8f * wave(sine, 113 * n, k, 0.37f * (float)n)) / (float)n;
        const float breath = 0.72f + 0.28f * wave(sine, 62, k, 0), flutter = 0.5f + 0.5f * wave(sine, 223, k, 0.2f);
        const float ring = wave(sine, 1874, k, 0.12f * wave(sine, 13, k, 0)) + 0.6f * wave(sine, 2811, k, 0.10f * wave(sine, 9, k, 0.3f)) + 0.35f * wave(sine, 4204, k, 0);
        float v = 0.27f * growl * breath + 0.11f * ring * (0.7f + 0.3f * flutter) + 0.85f * noise[k] * (0.35f + 0.65f * flutter * flutter);
        v = v / (1.0f + 0.45f * fabsf(v));                              /* (a little of it is too much for the loudspeaker) */
        out[k] = (s16)(AC3_CLAMP(v, -1.0f, 1.0f) * 30000.0f);
    }
    free(sine); free(noise);
}

/* the sound unit's own form: 28 samples in 16 bytes, what is left after the better of five guesses */
static void pack(const s16 *in, u8 *out)
{
    static const s16 k_guess[5][2] = { { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 } };
    s32 a = 0, b = 0;                               /* the last two as the unit will have them */
    for (u32 n = 0; n < BLOCKS; ++n, in += 28, out += 16) {
        u32 best = 0, shift = 0;
        s32 least = 0x7FFFFFFF;
        for (u32 g = 0; g < (n ? 5u : 1u); ++g) {   /* (the first one stands by itself: it comes after the last) */
            s32 p = a, q = b, most = 0;
            for (u32 k = 0; k < 28; ++k) {
                const s32 left = in[k] - ((p * k_guess[g][0] + q * k_guess[g][1] + 32) >> 6);
                most = AC3_MAX(most, AC3_ABS(left));
                q = p; p = in[k];
            }
            if (most < least) { least = most; best = g; }
        }
        while (shift < 12 && least <= (0x7000 >> (shift + 1))) ++shift;
        out[0] = (u8)(best << 4 | shift);
        out[1] = n == 0 ? 6 : n == BLOCKS - 1 ? 3 : 2;                  /* it begins again here; it ends here and goes on */
        for (u32 k = 0; k < 28; ++k) {
            const s32 guess = (a * k_guess[best][0] + b * k_guess[best][1] + 32) >> 6, left = (in[k] - guess) * (1 << shift);
            const s32 four = AC3_CLAMP((left + 0x800) >> 12, -8, 7), got = AC3_CLAMP(((four << 12) >> shift) + guess, -32768, 32767);
            if (k & 1) out[2 + k / 2] |= (u8)((four & 15) << 4); else out[2 + k / 2] = (u8)(four & 15);
            b = a; a = got;
        }
    }
}

void tls_sound_make(void)
{
    static bool s_made;
    if (s_made) return;
    s16 *const pcm = malloc(SAMPLES * sizeof *pcm);
    u8 *const packed = malloc(16 * BLOCKS);
    if (pcm && packed) {
        make(pcm);
        pack(pcm, packed);
        snd_hw_beam_load(packed, 16 * BLOCKS);
        s_made = true;
    }
    free(pcm); free(packed);
}
/* Once a field, with how much of it there is to hear (0 to 1); what the game's
 * volumes leave of that. It starts from below and falls off again. */
void tls_sound(float strong)
{
    static float s_strong;
    s_strong += AC3_CLAMP(strong - s_strong, -0.07f, 0.16f);
    const u32 volume = (u32)(s_strong * 72.0f * (float)mem_r8(mem_r32(G_SCENE) + 920));       /* (of 3FFFh, at 128 a little over half) */
    snd_hw_beam(volume, (u32)((0.72f + 0.28f * s_strong) * (float)RATE));
}
