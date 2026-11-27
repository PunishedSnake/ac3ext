/*
 * ports/exe_c/effect_segments.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/effect_segments.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WEAPON_BLOCK (0x800BD080u)

#define K_SEGMENTS (5584)

#define K_SEGMENT_MASKS (13264)

#define K_SEGMENT_BYTES (60)

/* 8006C20C */
u32 effect_segment_lists(u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)
{
    
    GUEST_FRAME(frame, 0x20);
    u32 cursor[6] = {first, second, third, fourth, fifth, sixth};
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    const s32 origin[3] = {mem_r32s(view + 4), mem_r32s(view + 8), mem_r32s(view + 12)};
    const s32 scaleRange = 12 * mem_r16s(view + 36);
    /* a world position relative to the camera, in 1/4096 units dropped */
    void relative(u32 position, s32 out[3]) {
        out[0] = wrap_sub(mem_r32s(position), origin[0]) >> 12;
        out[1] = wrap_sub(mem_r32s(position + 4), origin[1]) >> 12;
        out[2] = wrap_sub(mem_r32s(position + 8), origin[2]) >> 12;
    }
    /* every coordinate fits a GTE 16-bit vector component */
    bool fits(const s32 point[3]) {
        for (u32 k = 0; k < 3; ++k) if (point[k] < -32767 || point[k] > 32767) return false;
        return true;
    }
    /* GTE vector `vertex` from point, scaled up by `scale` bits */
    void load(u32 vertex, const s32 point[3], u32 scale) {
        const u32 x = ((u32)(point[0])) << scale, y = ((u32)(point[1])) << scale;
        gte_mtc2(2 * vertex, (x & 0xFFFFu) | (y << 16));
        gte_mtc2(2 * vertex + 1, ((u32)(point[2])) << scale);
    }
    for (u32 group = 0; group < 4; ++group) {
        const u32 mask = mem_r32(mem_r32(K_WEAPON_BLOCK) + K_SEGMENT_MASKS + 4 * group);
        for (u32 bit = 0; bit < 32; ++bit) {
            if (!(mask & (1u << bit))) continue;
            const u32 segment = mem_r32(K_WEAPON_BLOCK) + K_SEGMENTS + K_SEGMENT_BYTES * (32 * group + bit);
            s32 start[3];
            relative(segment + 8, start);
            if (!fits(start)) continue;
            s32 distance = 0;
            for (size_t _i2 = 0; _i2 < AC3_COUNT(start); ++_i2) { s32 coordinate = (start)[_i2]; distance += coordinate < 0 ? -coordinate : coordinate; }
            const u32 scale = distance > scaleRange ? 0u : distance > (scaleRange >> 1) ? 1u : 2u;
            load(0, start, scale);
            s32 end[3];
            relative(segment + 24, end);
            if (!fits(end)) continue;
            load(1, end, scale);
            gte_op(0x280030);
            const u32 flags = mem_r32(segment);
            u32 style = 0;
            while (style < 5 && !(flags & (0x10u << style))) ++style;
            const u32 output = cursor[style];
            cursor[style] += 16;
            u32 attribute = mem_r32(segment + 4);
            const u32 depth0 = gte_mfc2(17);
            if (depth0 - 1u >= 0x77F7u) attribute = 0;
            mem_w32(output, gte_mfc2(12));
            mem_w16(output + 8, ((u32)(((s32)(depth0)) >> scale)));
            const u32 depth1 = gte_mfc2(18);
            if (depth1 - 1u >= 0x77F7u) attribute = 0;
            mem_w32(output + 4, gte_mfc2(13));
            mem_w16(output + 10, ((u32)(((s32)(depth1)) >> scale)));
            mem_w32(output + 12, attribute);
        }
    }
    for (size_t _i3 = 0; _i3 < AC3_COUNT(cursor); ++_i3) { u32 output = (cursor)[_i3]; mem_w32(output + 12, 0xFFFFFFFFu); }
    return 0xFFFFFFFFu;
}

/* 8006C5EC */
u32 draw_effect_segments_0(u32 orderTable, u32 packets)
{
    
    GUEST_FRAME(frame, 0x3098);
    const u32 offsets[6] = {0x18, 0x828, 0x1038, 0x1848, 0x2058, 0x2868};
    mem_w32(FRAME_AT(frame, 0x10), FRAME_AT(frame, offsets[4]));
    mem_w32(FRAME_AT(frame, 0x14), FRAME_AT(frame, offsets[5]));
    effect_segment_lists(FRAME_AT(frame, offsets[0]), FRAME_AT(frame, offsets[1]), FRAME_AT(frame, offsets[2]), FRAME_AT(frame, offsets[3]), FRAME_AT(frame, offsets[4]), FRAME_AT(frame, offsets[5]));
    packets = draw_fading_lines(FRAME_AT(frame, offsets[0]), orderTable, packets);
    packets = draw_narrow_beams(FRAME_AT(frame, offsets[1]), orderTable, packets);
    packets = draw_medium_beams(FRAME_AT(frame, offsets[2]), orderTable, packets);
    packets = draw_beam_squares(FRAME_AT(frame, offsets[3]), orderTable, packets);
    return draw_broad_beams(FRAME_AT(frame, offsets[5]), orderTable, packets);
}
