/*
 * ports/exe_a/misc.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/misc.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DEBUG_TEXT (0x800BCB98u)

#define K_DEBUG_CURSOR (0x800BCE68u)

#define K_KCD (0x800BCBA8u)

#define K_STRM (0x800BCBACu)

#define K_RING_STATE (0x800BCBB4u)

#define K_REQ (0x800BCBBCu)

#define K_COMMON_ATTR (0x800C5800u)

#define K_ENGINE_COUNT (0x800C6610u)

#define K_EAR (0x800C6620u)

#define K_ENGINES (0x800C6630u)

/* 800267A8 */
u32 bytes3_differ(u32 a, u32 b)
{
    
    if (mem_r8(a) != mem_r8(b)) return 1;
    if (mem_r8(a + 1) != mem_r8(b + 1)) return 1;
    return mem_r8(a + 2) != mem_r8(b + 2) ? 1u : 0u;
}

/* 80027084 */
void load_tim_at(u32 tim, u32 px, u32 py, u32 cx, u32 cy)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 img = FRAME_AT(f, 0x10), rect = FRAME_AT(f, 0x28);
    open_tim(tim);
    read_tim(img);
    void upload(u32 rect_at, u32 data_at, u32 x, u32 y) {
        if (!mem_r32(data_at)) return;
        const u32 src = mem_r32(rect_at);
        for (u32 k = 0; k < 8; ++k) mem_w8(rect + k, mem_r8(src + k));
        mem_w16(rect, x);
        mem_w16(rect + 2, y);
        mem_w32(rect_at, rect);
        psx_load_image(rect, mem_r32(data_at));
    }
    upload(img + 4, img + 8, cx, cy);
    upload(img + 12, img + 16, px, py);
}

/* 8002B46C */
u32 kcd_lid_closed(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 k = mem_r32(K_KCD);
    if (mem_r8(k + 0x28) & 0x10u) return 0;
    if (mem_r32(k + 0xC) - 1u >= 2u) return 0;
    if (mem_r32(k) != 2 || mem_r32(k + 4) != 2) return 0;
    if (!psx_cd_control(7, 0, k + 0x28)) return 0;
    const u32 k2 = mem_r32(K_KCD);
    mem_w32(k2, 0);
    mem_w32(k2 + 4, 0);
    return 1;
}

/* 8002BCA4 */
u32 stream_ring_mark(void)
{
    
    if (mem_r32(mem_r32(K_STRM) + 0x20) != 0x40) return 0;
    return mem_r32(mem_r32(K_RING_STATE) + 0x34);
}

/* 8002BD28 */
void req_stereo_set(u32 v)
{
    
    mem_w32(mem_r32(K_REQ) + 0x160, v);
}

/* 8002BD5C */
void req_volume_apply(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 q = mem_r32(K_REQ);
    kcd_cd_volume(mem_r32s(q + 0x164), mem_r32(q + 0x160));
}

/* 8002CBA4 */
u32 stream_kind(u32 id)
{
    
    GUEST_FRAME(f, 24);
    return (mem_r32(kcd_entry(id)) >> 29) & 3u;
}

/* 8002D6E0 */
u32 snd_nothing_a(void)
{
    
    return 0;
}

/* 800304EC */
u32 snd_nothing_b(void)
{
    
    return 0;
}

/* 8002F6E4 */
void engine_set_word(u32 k, u32 v)
{
    
    mem_w32(K_ENGINES + 92 * k + 0x24, v);
}

/* 800304F4 */
u32 sound_scene_reset(void)
{
    
    GUEST_FRAME(f, 24);
    alert_channels_open(2);
    mem_w32(K_EAR + 8, 0);
    mem_w32(K_EAR + 4, 0);
    mem_w32(K_EAR, 0);
    return 0;
}

/* 80030750 */
u32 sound_scene_stop(void)
{
    
    GUEST_FRAME(f, 24);
    voices_off();
    alert_channels_stop();
    return 0;
}

/* 80030528 */
u32 sound_scene(u32 rec)
{
    
    GUEST_FRAME(f, 0x70);
    const u32 ear = FRAME_AT(f, 0x10), pos = FRAME_AT(f, 0x28), cand = FRAME_AT(f, 0x38), chosen = FRAME_AT(f, 0x48);
    for (u32 k = 0; k < 3; ++k) mem_w32(ear + 4 * k, mem_r32(rec + 12 + 4 * k) << 12);
    for (u32 k = 0; k < 3; ++k) mem_w16(ear + 16 + 2 * k, mem_r16(rec + 4 + 2 * k));
    const u32 list = rec + 24;
    vec_distance(ear, K_EAR);
    for (u32 k = 0; k < 4; ++k) mem_w32(K_EAR + 4 * k, mem_r32(ear + 4 * k));
    for (s32 i = 0; i < mem_r32s(K_ENGINE_COUNT); ++i)
        mem_w32(cand + 4 * ((u32)(i)), ((u32)(((s32)(mem_r16s(list + 24 * ((u32)(i))))))));
    engine_assign(cand, chosen);
    for (s32 i = 0; i < mem_r32s(K_ENGINE_COUNT); ++i) {
        const u32 e = list + 24 * ((u32)(i));
        const u32 k = mem_r32(chosen + 4 * ((u32)(i)));
        const u32 ch = K_ENGINES + 92 * k;
        mem_w32(ch + 12, mem_r32(e + 8) << 12);
        mem_w32(ch + 16, mem_r32(e + 12) << 12);
        mem_w32(ch + 20, mem_r32(e + 16) << 12);
        engine_set_word(k, mem_r32(e + 20));
        mem_w16(ch + 28, mem_r16(e + 2));
        mem_w16(ch + 30, mem_r16(e + 4));
        mem_w16(ch + 32, mem_r16(e + 6));
    }
    engine_mix(ear);
    const u32 shot = list + 96;
    while (mem_r16s(shot) != -1) {
        for (u32 k = 0; k < 3; ++k) mem_w32(pos + 4 * k, mem_r32(shot + 8 + 4 * k) << 12);
        sound_at(((u32)(((s32)(mem_r16s(shot))))), pos, 4);
    }
    return 0;
}

void phase_hook_nothing(u32 addr)
{  }
