/*
 * ports/exe_c/fx_exact.c - sub-pixel positions for effect primitives.
 *
 * Glows, flashes and lens discs are drawn around one projected centre: the
 * game projects the centre with the GTE and places every corner at whole-pixel
 * offsets from its integer position, scaled by a radius it also rounds. Its
 * code hands us the centre's exact projection and the ratio of the exact
 * radius to the rounded one around the packets it built (fx_begin, fx_record,
 * fx_end). Here each corner's exact position is
 *
 *     centre_exact + (corner - centre_integer) * ratio
 *
 * and its 1/16 pixel fraction over the integer corner goes to the GS backend
 * through the packet side channel (gte_packet_note), so the effect moves and
 * grows smoothly instead of in whole pixels. Nothing in guest memory changes.
 * Only active in the native build (gte_fast_on).
 */
#include "logic/port.h"

static struct { bool on; s32 cx, cy; float ex, ey, ratio; } s_fx;

void fx_begin(u32 word, const Exact *centre, float ratio)
{
    s_fx.on = gte_fast_on && centre->ok;
    if (!s_fx.on) return;
    s_fx.cx = (s16)word;
    s_fx.cy = (s16)(word >> 16);
    s_fx.ex = centre->sx;
    s_fx.ey = centre->sy;
    s_fx.ratio = ratio;
}

/* 1/16 fraction (0x100 | fx | fy << 4) of one corner over its integer position */
static u16 corner_frac(u32 xy)
{
    const s32 x = (s16)xy, y = (s16)(xy >> 16);
    const float ex = s_fx.ex + (float)(x - s_fx.cx) * s_fx.ratio;
    const float ey = s_fx.ey + (float)(y - s_fx.cy) * s_fx.ratio;
    s32 fx = (s32)((ex - (float)x) * 16.0f + 1024.0f) - 1024;   /* floor */
    s32 fy = (s32)((ey - (float)y) * 16.0f + 1024.0f) - 1024;
    fx = fx < 0 ? 0 : fx > 15 ? 15 : fx;
    fy = fy < 0 ? 0 : fy > 15 ? 15 : fy;
    return (u16)(0x100 | fx | fy << 4);
}

/* Notes every polygon command in the packets from `from` up to `to`: the
 * callers build them one after another in the packet buffer, so each packet
 * starts after the last (its tag's length). (Was: following the tags. A
 * packet linked natively (ot_link) leaves its tag's link alone, and the
 * walk stopped at the first one: the missile trails and the particles drew
 * at whole pixels with native links on.) */
void fx_record(u32 from, u32 to)
{
    if (!s_fx.on) return;
    u32 packet = from;
    for (int guard = 0; guard < 256 && (packet & 0x1FFFFC) < (to & 0x1FFFFC); ++guard) {
        const u32 tag = mem_r32(packet);
        const u32 words = tag >> 24;
        for (u32 i = 1; i <= words; ) {
            const u32 cmd = packet + 4 * i;
            const u32 op = mem_r32(cmd) >> 24;
            if (op >= 0x20 && op < 0x40) {
                const u32 n = (op & 0x08) ? 4 : 3, tex = (op & 0x04) != 0, g = (op & 0x10) != 0;
                const u32 stride = 1 + (tex ? 1 : 0) + (g ? 1 : 0);
                /* words: c v (uv) v (uv)... or, Gouraud, c v (uv) c v (uv)...: vertex v at 1 + v * stride */
                u16 f[4];
                for (u32 v = 0; v < n; ++v) f[v] = corner_frac(mem_r32(cmd + 4 * (1 + v * stride)));
                gte_packet_note_depth(cmd, f, NULL, (int)n, NOTE_DEPTH_ENTRY);   /* (placed corners: no depth of their own) */
                i += g ? n * stride : 1 + n * stride;
            } else {
                ++i;
            }
        }
        packet += 4 * (words + 1);
    }
}

void fx_end(void) { s_fx.on = false; }
