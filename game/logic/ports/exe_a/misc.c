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

/* 80025724 */
void main_nothing(void)
{  }

/* 80027064 */
void pads_stop(void)
{
    
    GUEST_FRAME(f, 24);
    pad_stop_com_api();
}

/* 80025FE8 */
void flow_shutdown(void)
{
    
    GUEST_FRAME(f, 24);
    psx_vsync_callback(0);
    pads_stop();
    psx_stop_card();
    psx_reset_graph(3);
}

/* 800267A8 */
u32 bytes3_differ(u32 a, u32 b)
{
    
    if (mem_r8(a) != mem_r8(b)) return 1;
    if (mem_r8(a + 1) != mem_r8(b + 1)) return 1;
    return mem_r8(a + 2) != mem_r8(b + 2) ? 1u : 0u;
}

/* 800273BC */
u32 record_checksum(u32 data, u32 size, u32 expected)
{
    
    u32 sum = 0;
    u32 p = data + 4;
    for (u32 left = size - 4; left != 0; left -= 2, p += 2) sum += mem_r8(p) + 0x10001u + left;
    return sum - expected;
}

/* 800274E0 */
u32 mem_low_check(u32 n)
{
    
    GUEST_FRAME(f, 24);
    const u32 sc = mem_r32(G_SCENE);
    if (mem_r32(sc + 28) + (n & ~3u) < mem_r32(sc + 24)) return 0;
    return mem_r32(sc + 28);
}

/* 800275FC */
void debug_font_page(u32 page)
{
    
    mem_w32(mem_r32(K_DEBUG_TEXT) + 0xE20, page);
}

static u32 tab_advance(s32 printed)
{ return ((u32)(24 * ((printed / 6 + 4) >> 2))); }

/* 80027990 */
u32 debug_print_at(u32 x, u32 y, u32 fmt, u32 first)
{
    
    mem_w32(g_ac3.sp + 8, fmt);
    mem_w32(g_ac3.sp + 12, first);
    const u32 args = g_ac3.sp + 12;
    GUEST_FRAME(f, 0x230);
    const u32 buf = FRAME_AT(f, 0x10);
    const s32 n = ((s32)(lib_vsprintf(buf, fmt, args)));
    u32 start = 0, px = x, py = y;
    for (s32 i = 0; i < n; ++i) {
        const u32 at = buf + ((u32)(i));
        const u32 c = mem_r8(at);
        if (c == '\t') {
            mem_w8(at, 0);
            const u32 end = debug_text(px, py, buf + start);
            start = ((u32)(i)) + 1;
            const s32 cells = ((s16)(((s16)(end - px)) / 6));
            px += ((u32)(24 * ((cells + 4) >> 2)));
        } else if (c == '\n') {
            mem_w8(at, 0);
            debug_text(px, py, buf + start);
            start = ((u32)(i)) + 1;
            py += 6;
            px = ((u32)(((s32)(((s16)(x))))));
        }
    }
    const u32 end = debug_text(px, py, buf + start);
    return (end & 0xFFFFu) | (py << 16);
}

/* 80027AE0 */
u32 debug_print(u32 fmt, u32 a1, u32 a2, u32 a3)
{
    
    mem_w32(g_ac3.sp, fmt);
    mem_w32(g_ac3.sp + 4, a1);
    mem_w32(g_ac3.sp + 8, a2);
    mem_w32(g_ac3.sp + 12, a3);
    const u32 args = g_ac3.sp + 4;
    GUEST_FRAME(f, 0x228);
    const u32 buf = FRAME_AT(f, 0x10);
    const u32 cursor = mem_r32(K_DEBUG_CURSOR);
    u32 px = cursor & 0xFFFFu, py = cursor >> 16;
    const s32 n = ((s32)(lib_vsprintf(buf, fmt, args)));
    u32 start = 0;
    for (s32 i = 0; i < n; ++i) {
        const u32 at = buf + ((u32)(i));
        const u32 c = mem_r8(at);
        if (c == '\t') {
            mem_w8(at, 0);
            const u32 end = debug_text(px, py, buf + start);
            start = ((u32)(i)) + 1;
            px += tab_advance(((s32)((end & 0xFFFFu) - px)));
        } else if (c == '\n') {
            mem_w8(at, 0);
            debug_text(px, py, buf + start);
            start = ((u32)(i)) + 1;
            py += 6;
            px = 16;
        }
    }
    const u32 end = debug_text(px, py, buf + start);
    const u32 pen = (end & 0xFFFFu) | (py << 16);
    mem_w32(K_DEBUG_CURSOR, pen);
    return pen;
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

/* 800296F0 */
void hud_alert_burning_hard(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 p = hud_alert_take(161);
    if (!p) return;
    mem_w8(p, 1);
    mem_w8(p + 2, ((u32)((lib_rand() & 0x3F) + 97)));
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

/* 8002B718 */
u32 kcd_ring_release(u32 rec)
{
    
    const u32 step = mem_r32(mem_r32(K_RING_STATE));
    const s32 n = ((s32)(mem_r8(rec + 2)));
    for (s32 i = 0; i < n;) {
        if (mem_r8(rec) != 2) return 1;
        ++i;
        mem_w8(rec, 0);
        rec += step;
    }
    return 0;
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

/* 8002BD88 */
u32 req_stereo(void)
{
    
    return mem_r32(mem_r32(K_REQ) + 0x160);
}

/* 8002BD34 */
void req_volume_set(s32 v)
{
    
    mem_w32(mem_r32(K_REQ) + 0x164, ((u32)(v < 0 ? 0 : v >= 256 ? 255 : v)));
}

/* 8002BD9C */
u32 req_volume(void)
{
    
    return mem_r32(mem_r32(K_REQ) + 0x164);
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

/* 8002D6E8 */
void spu_memory_clear(void)
{
    
    GUEST_FRAME(f, 24);
    psx_spu_init();
    psx_spu_set_transfer_start_addr(0x1010);
    psx_spu_write0(0x7EFF0);
}

/* 8002D71C */
void spu_on(void)
{
    
    GUEST_FRAME(f, 24);
    psx_spu_start();
}

/* 8002D73C */
void spu_off(void)
{
    
    GUEST_FRAME(f, 24);
    psx_spu_quit();
}

/* 8002D8C8 */
void snd_cd_reverb(u32 on)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_COMMON_ATTR, 0x100);
    mem_w32(K_COMMON_ATTR + 20, on ? 1u : 0u);
    psx_spu_set_common_attr(K_COMMON_ATTR);
}

/* 8002DA60 */
void reverb_none(void)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 attr = FRAME_AT(f, 0x10);
    mem_w32(attr, 1);
    mem_w32(attr + 4, 0);
    psx_spu_set_reverb_mode_param(attr);
    psx_spu_set_reverb(0);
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

/* 80031E08 */
u32 height_curve(s32 y)
{
    
    s32 h = ((s32)(0u - ((u32)(y)))) >> 12;
    if (h < 0) h = 0;
    if (h > 0xD6D8) h = 0xD6D8;
    const s32 t = h * 0x7899;
    const s32 hi = ((s32)((((s64)(t)) * ((s32)(0x98852841u))) >> 32));
    const s32 q = ((hi + t) >> 15) - (t >> 31);
    return ((u32)(0x38B73 - q));
}

void phase_hook_nothing(u32 addr)
{  }
