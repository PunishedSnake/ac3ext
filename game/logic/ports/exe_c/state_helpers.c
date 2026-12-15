/*
 * ports/exe_c/state_helpers.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/state_helpers.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WORLD (0x800BCE54u)
#define K_ENTITIES (0x800BCE5Cu)
#define K_SCENE (0x800BCE60u)

#define K_WEAPON_WORK (0x800BD080u)

#define K_SCALE_LIMIT (86015)

static s32 scaledShort(s32 value, s32 scale)
{
    return wrap_mul(value, scale) / 4096;
}

/* 8005B648 */
void mission_status_clear(void)
{
    
    mem_w8(0x800BD05Cu, 0);
}

/* 8005EAB8 */
/* VIEW DISTANCE (option) moves the terrain's fog out with the far mesh: the
 * fog bands start a quarter farther and end 4x, 8x or 16x as far (at the
 * mesh's horizon; far_mesh.c fades it the same way), so the land past the
 * cut shows instead of a wall of haze. The last table made is kept and made
 * again when the setting changes (fog_table_refresh, every frame). */
static s32 s_fog_near, s_fog_far, s_fog_scale;
static u32 s_fog_out;
static void fog_range(s32 near, s32 far, s32 scale, s32 *n, s32 *f)
{
    *n = near; *f = far;
    if (scale > 1) {
        *n = near + (near >> 2);
        *f = far * scale;
        if (*f <= *n) *f = *n + 1;
    }
}
void fog_band_range(s32 *near, s32 *far)
{
    fog_range(s_fog_near, s_fog_far, g_view_distance ? 2 << g_view_distance : 1, near, far);
}
void fog_table_refresh(void)
{
    const s32 scale = g_view_distance ? 2 << g_view_distance : 1;
    if (s_fog_out && scale != s_fog_scale) fog_table(s_fog_near, s_fog_far, s_fog_out);
}

void fog_table(s32 near, s32 far, u32 out)
{
    
    s_fog_near = near; s_fog_far = far; s_fog_out = out;
    s_fog_scale = g_view_distance ? 2 << g_view_distance : 1;
    fog_range(near, far, s_fog_scale, &near, &far);
    const s32 distance = wrap_sub(far, near);
    for (s32 step = 1; step <= 16; ++step, out += 2) {
        const s32 interpolated = wrap_add(wrap_mul(step, distance) / 16, near) >> 3;
        mem_w16(out, ((u32)(AC3_CLAMP(interpolated, 0, 4093))));
    }
    mem_w16(out, 4094);
}

/* 8005EFF0 */
u32 terrain_draw_modes(u32 orderTable, u32 packets)
{
    
    GUEST_FRAME(frame, 0x18);
    for (u32 i = 0; i < 6; ++i) mem_w32(FRAME_AT(frame, 4 * i), mem_r32(0x80024580u + 4 * i));
    u32 indices = mem_r32(mem_r32(K_WORLD) + 0x288);
    for (u32 i = 0; i < 16; ++i, packets += 24, indices += 2) {
        const u32 bucket = orderTable + 4u * ((u32)(mem_r16s(indices)));
        for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 word = ((const u32[]){0u, 1u, 3u, 4u, 5u, 2u})[_i1]; mem_w32(packets + 4 * word, mem_r32(FRAME_AT(frame, 4 * word))); }
        mem_w32(packets, (mem_r32(packets) & 0xFF000000u) | (mem_r32(bucket) & 0xFFFFFFu));
        mem_w32(bucket, (mem_r32(bucket) & 0xFF000000u) | (packets & 0xFFFFFFu));
    }
    return packets;
}

/* 8006AF58 */
u32 weapon_queue_request(u32 first, u32 second, u32 third)
{
    
    const u32 work = mem_r32(K_WEAPON_WORK);
    const s32 count = mem_r32s(work + 0x154C);
    if (count >= 8) return 0;
    u32 word = 0;
    while (word < 4 && mem_r32(work + 0x33D0 + 4 * word) == 0xFFFFFFFFu) ++word;
    if (word == 4) return 0;
    const u32 bitmap = work + 0x33D0 + 4 * word;
    const u32 bit = ((u32)(AC3_CTO32(mem_r32(bitmap))));
    mem_w32(bitmap, mem_r32(bitmap) | (1u << bit));
    mem_w32(work + 0x154C, ((u32)(count)) + 1);
    const u32 request = work + 0x1550 + 16u * ((u32)(count));
    mem_w16(request, 32 * word + bit); mem_w16(request + 2, 0);
    mem_w32(request + 4, first); mem_w32(request + 8, second); mem_w32(request + 12, third);
    return 1;
}

/* 8006D078 */
u32 player_activate_parameter(void)
{
    
    GUEST_FRAME(frame, 0x18);
    const u32 player = mem_r32(mem_r32(K_ENTITIES));
    mem_w32(player, mem_r32(player) | 0x1C000u);
    const u32 definition = player_def(mem_r16s(player + 0x48));
    mem_w16(player + 0x4E, mem_r16(definition + 0x84));
    if (mem_r32s(mem_r32(K_SCENE) + 0x394) >= 2) mem_w16(player + 0x4E, 30);
    return 30;
}

/* 8006E7E0 */
u32 distance_scale_vector(s32 distance, u32 vector)
{
    
    const s32 gain = distance > K_SCALE_LIMIT ? 4096 : distance / 21;
    const s32 x = scaledShort(mem_r16s(vector + 4), gain);
    const s32 y = scaledShort(mem_r16s(vector + 6), gain);
    const s32 z = scaledShort(mem_r16s(vector + 8), gain);
    mem_w16(vector + 4, ((u32)(x))); mem_w16(vector + 6, ((u32)(y)));
    mem_w16(vector + 8, ((u32)(z)));
    return ((u32)(y));
}

/* 8006E874 */
u32 distance_scale_angles(s32 distance, u32 angles)
{
    
    const s32 gain = distance > K_SCALE_LIMIT ? 4096 : distance / 21;
    const s32 y = scaledShort(mem_r16s(angles + 2), gain);
    const s32 z = scaledShort(mem_r16s(angles + 4), gain);
    const s32 x = scaledShort(mem_r16s(angles), gain);
    mem_w16(angles + 2, ((u32)(y))); mem_w16(angles + 4, ((u32)(z)));
    mem_w16(angles, ((u32)(x)));
    return ((u32)(z));
}
