/*
 * ports/exe_c/fx_exact.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/fx_exact.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

void fx_begin(u32 word, const Exact* centre, double ratio)
{
    g_fx_on = g_gte_precise && NULL && (*centre).ok && isfinite(ratio) && ratio > 0.0 && ratio < 64.0;
    g_fx_word = word;
    g_fx_centre = (*centre);
    g_fx_ratio = ratio;
}

void fx_record(u32 from, u32 to)
{
    if (!g_fx_on) return;
    const double cx = ((s16)(g_fx_word & 0xFFFFu)), cy = ((s16)(g_fx_word >> 16));
    for (u32 packet = from, guard = 0; packet < to && guard < 4096; ++guard) {
        const u32 words = mem_r8(packet + 3);
        if (!words) break;
        for (u32 at = packet + 4, end = packet + 4 + 4 * words; at < end;) {
            const u32 code = mem_r8(at + 3);
            if (code >= 0xE0u) {
                at += 4;
                continue;
            }
            if (code < 0x20u || code >= 0x40u) break;
            const bool gouraud = code & 0x10u, quad = code & 0x08u, textured = code & 0x04u;
            const u32 n = quad ? 4u : 3u;
            PreciseCache::Packet kept;
            u32 v = at + 4;
            for (u32 i = 0; i < n; ++i) {
                if (gouraud && i) v += 4;
                const u32 xy = mem_r32(v);
                const double x = ((s16)(xy & 0xFFFFu)), y = ((s16)(xy >> 16));
                kept.v[i] = PreciseVertex{((float)(g_fx_centre.sx + (x - cx) * g_fx_ratio)),
                                          ((float)(g_fx_centre.sy + (y - cy) * g_fx_ratio)), g_fx_centre.vx,
                                          g_fx_centre.vy, g_fx_centre.vz};
                v += textured ? 8 : 4;
            }
            kept.ok = ((u8)((1u << n) - 1u));
            kept.fx = 1;
            g_gte_precise->record_packet(packet, kept);
            break;
        }
        packet += 4 * (words + 1);
    }
}
